#include "SemanticAnalyzer.h"

#include <any>
#include <limits>
#include <string>

namespace semantic {

SemanticAnalyzer::SemanticAnalyzer() = default;

void SemanticAnalyzer::analyze(
    JazykParser::ProgramContext* program
) {
    errors_.clear();
    visitProgram(program);
}

const std::vector<SemanticError>&
SemanticAnalyzer::errors() const {
    return errors_;
}

bool SemanticAnalyzer::hasErrors() const {
    return !errors_.empty();
}

void SemanticAnalyzer::reportError(
    antlr4::ParserRuleContext* ctx,
    const std::string& message
) {
    if (ctx == nullptr || ctx->getStart() == nullptr) {
        errors_.push_back({0, 0, message});
        return;
    }

    const auto* token = ctx->getStart();

    errors_.push_back({
        token->getLine(),
        token->getCharPositionInLine() + 1,
        message
    });
}

bool SemanticAnalyzer::isInteger(Type type) {
    return type == Type::Integer;
}

bool SemanticAnalyzer::isBoolean(Type type) {
    return type == Type::Boolean;
}

Type SemanticAnalyzer::typeFromContext(
    JazykParser::TypeContext* ctx
) const {
    if (ctx->CELOCISSELNA() != nullptr) {
        return Type::Integer;
    }

    return Type::Boolean;
}

std::any SemanticAnalyzer::visitProgram(
    JazykParser::ProgramContext* ctx
) {
    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    return {};
}

std::any SemanticAnalyzer::visitVariableDeclaration(
    JazykParser::VariableDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Type declaredType = typeFromContext(ctx->type());
    const Type initializerType = expressionType(ctx->expression());

    if (declaredType != initializerType) {
        reportError(
            ctx,
            "Inicializacni vyraz promenne '" + name +
            "' ma nespravny typ."
        );
    }

    Symbol symbol{
        name,
        SymbolKind::Variable,
        declaredType,
        symbols_.currentScopeId(),
        {ctx->getStart()->getLine(),
         ctx->getStart()->getCharPositionInLine() + 1},
        std::nullopt
    };

    if (!symbols_.declare(std::move(symbol))) {
        reportError(
            ctx,
            "Identifikator '" + name +
            "' je v tomto rozsahu jiz deklarovan."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitConstantDeclaration(
    JazykParser::ConstantDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Type declaredType = typeFromContext(ctx->type());
    const Type initializerType = expressionType(ctx->expression());

    if (declaredType != initializerType) {
        reportError(
            ctx,
            "Inicializacni vyraz konstanty '" + name +
            "' ma nespravny typ."
        );
    }

    std::optional<ConstantValue> value;

    // Zatím ukládáme hodnotu pouze u přímých literálů:
    //   konstanta x je 10
    //   konstanta stav je pravda
    //
    // Složené výrazy budeme řešit při rozšíření
    // vyhodnocování konstantních výrazů.

    auto* expression = ctx->expression();
    auto* logicalOr = expression->logicalOr();

    if (logicalOr->logicalAnd().size() == 1) {
        auto* logicalAnd = logicalOr->logicalAnd(0);

        if (logicalAnd->comparison().size() == 1) {
            auto* comparison = logicalAnd->comparison(0);

            if (comparison->additive().size() == 1) {
                auto* additive = comparison->additive(0);

                if (additive->multiplicative().size() == 1) {
                    auto* multiplicative =
                        additive->multiplicative(0);

                    if (multiplicative->unary().size() == 1) {
                        auto* unary = multiplicative->unary(0);

                        if (unary->primary() != nullptr) {
                            auto* primary = unary->primary();

                            if (declaredType == Type::Integer &&
                                primary->INTEGER() != nullptr) {
                                try {
                                    value = std::stoll(
                                        primary->INTEGER()->getText()
                                    );
                                } catch (...) {
                                    reportError(
                                        ctx,
                                        "Ciselna konstanta '" + name +
                                        "' je mimo podporovany rozsah."
                                    );
                                }
                            } else if (
                                declaredType == Type::Boolean &&
                                primary->PRAVDA() != nullptr
                            ) {
                                value = true;
                            } else if (
                                declaredType == Type::Boolean &&
                                primary->NEPRAVDA() != nullptr
                            ) {
                                value = false;
                            }
                        }
                    }
                }
            }
        }
    }

    Symbol symbol{
        name,
        SymbolKind::Constant,
        declaredType,
        symbols_.currentScopeId(),
        {
            ctx->getStart()->getLine(),
            ctx->getStart()->getCharPositionInLine() + 1
        },
        value
    };

    if (!symbols_.declare(std::move(symbol))) {
        reportError(
            ctx,
            "Identifikator '" + name +
            "' je v tomto rozsahu jiz deklarovan."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitAssignment(
    JazykParser::AssignmentContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Symbol* symbol = symbols_.lookup(name);

    if (symbol == nullptr) {
        reportError(
            ctx,
            "Identifikator '" + name + "' nebyl deklarovan."
        );

        expressionType(ctx->expression());
        return {};
    }

    if (symbol->kind == SymbolKind::Constant) {
        reportError(
            ctx,
            "Do konstanty '" + name +
            "' nelze priradit hodnotu."
        );
    }

    const Type assignedType = expressionType(ctx->expression());

    if (symbol->type != assignedType) {
        reportError(
            ctx,
            "Prirazovana hodnota ma nespravny typ pro '" +
            name + "'."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitIfStatement(
    JazykParser::IfStatementContext* ctx
) {
    const Type conditionType = expressionType(ctx->expression());

    if (!isBoolean(conditionType)) {
        reportError(
            ctx,
            "Podminka prikazu 'pokud' musi byt logicka."
        );
    }

    const auto lists = ctx->statementList();

    for (auto* list : lists) {
        analyzeStatementList(list, ScopeKind::IfBlock);
    }

    return {};
}

std::any SemanticAnalyzer::visitWhileStatement(
    JazykParser::WhileStatementContext* ctx
) {
    const Type conditionType = expressionType(ctx->expression());

    if (!isBoolean(conditionType)) {
        reportError(
            ctx,
            "Podminka cyklu 'dokud' musi byt logicka."
        );
    }

    analyzeStatementList(
        ctx->statementList(),
        ScopeKind::WhileBlock
    );

    return {};
}

void SemanticAnalyzer::analyzeStatementList(
    JazykParser::StatementListContext* ctx,
    ScopeKind scopeKind
) {
    symbols_.enterScope(scopeKind);

    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    symbols_.leaveScope();
}

std::any SemanticAnalyzer::visitReadStatement(
    JazykParser::ReadStatementContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Symbol* symbol = symbols_.lookup(name);

    if (symbol == nullptr) {
        reportError(
            ctx,
            "Identifikator '" + name + "' nebyl deklarovan."
        );
    } else if (symbol->kind == SymbolKind::Constant) {
        reportError(
            ctx,
            "Do konstanty '" + name +
            "' nelze nacitat hodnotu."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitWriteStatement(
    JazykParser::WriteStatementContext* ctx
) {
    expressionType(ctx->expression());
    return {};
}

Type SemanticAnalyzer::expressionType(
    antlr4::ParserRuleContext* ctx
) {
    if (ctx == nullptr) {
        return Type::Integer;
    }

    const std::any result = visit(ctx);

    if (result.type() == typeid(Type)) {
        return std::any_cast<Type>(result);
    }

    return Type::Integer;
}

std::any SemanticAnalyzer::visitExpression(
    JazykParser::ExpressionContext* ctx
) {
    return visit(ctx->logicalOr());
}

std::any SemanticAnalyzer::visitLogicalOr(
    JazykParser::LogicalOrContext* ctx
) {
    const auto operands = ctx->logicalAnd();

    // Bez operátoru "nebo" výraz přebírá typ jediného operandu.
    if (operands.size() == 1) {
        return expressionType(operands[0]);
    }

    // Operátor "nebo" vyžaduje logické operandy.
    for (auto* operand : operands) {
        if (!isBoolean(expressionType(operand))) {
            reportError(
                ctx,
                "Operator 'nebo' vyzaduje logicke operandy."
            );
        }
    }

    return Type::Boolean;
}


std::any SemanticAnalyzer::visitLogicalAnd(
    JazykParser::LogicalAndContext* ctx
) {
    const auto operands = ctx->comparison();

    // Bez operátoru "a" výraz přebírá typ jediného operandu.
    if (operands.size() == 1) {
        return expressionType(operands[0]);
    }

    // Operátor "a" vyžaduje logické operandy.
    for (auto* operand : operands) {
        if (!isBoolean(expressionType(operand))) {
            reportError(
                ctx,
                "Operator 'a' vyzaduje logicke operandy."
            );
        }
    }

    return Type::Boolean;
}


std::any SemanticAnalyzer::visitComparison(
    JazykParser::ComparisonContext* ctx
) {
    const Type leftType = expressionType(ctx->additive(0));

    if (ctx->additive().size() == 1) {
        return leftType;
    }

    const Type rightType = expressionType(ctx->additive(1));

    if (!isInteger(leftType) || !isInteger(rightType)) {
        reportError(
            ctx,
            "Porovnavani vyzaduje celo-ciselne operandy."
        );
    }

    return Type::Boolean;
}

std::any SemanticAnalyzer::visitAdditive(
    JazykParser::AdditiveContext* ctx
) {
    const auto operands = ctx->multiplicative();

    // Bez plus nebo minus přebíráme typ operandu.
    if (operands.size() == 1) {
        return expressionType(operands[0]);
    }

    // Sčítání a odčítání pracuje pouze s celými čísly.
    for (auto* operand : operands) {
        if (!isInteger(expressionType(operand))) {
            reportError(
                ctx,
                "Scitani a odcitani vyzaduje celo-ciselne operandy."
            );
        }
    }

    return Type::Integer;
}

std::any SemanticAnalyzer::visitMultiplicative(
    JazykParser::MultiplicativeContext* ctx
) {
    const auto operands = ctx->unary();

    // Bez násobení nebo dělení přebíráme typ operandu.
    if (operands.size() == 1) {
        return expressionType(operands[0]);
    }

    // Pokud je použit operátor krát nebo děleno,
    // všechny operandy musí být celočíselné.
    for (auto* operand : operands) {
        if (!isInteger(expressionType(operand))) {
            reportError(
                ctx,
                "Nasobeni a deleni vyzaduje celo-ciselne operandy."
            );
        }
    }

    return Type::Integer;
}

std::any SemanticAnalyzer::visitUnary(
    JazykParser::UnaryContext* ctx
) {
    if (ctx->primary() != nullptr) {
        return visit(ctx->primary());
    }

    const Type operandType = expressionType(ctx->unary());

    if (ctx->NE() != nullptr) {
        if (!isBoolean(operandType)) {
            reportError(
                ctx,
                "Operator 'ne' vyzaduje logicky operand."
            );
        }

        return Type::Boolean;
    }

    if (!isInteger(operandType)) {
        reportError(
            ctx,
            "Unarni minus vyzaduje ciselny operand."
        );
    }

    return Type::Integer;
}

std::any SemanticAnalyzer::visitPrimary(
    JazykParser::PrimaryContext* ctx
) {
    if (ctx->INTEGER() != nullptr) {
        try {
            std::stoll(ctx->INTEGER()->getText());
        } catch (...) {
            reportError(
                ctx,
                "Ciselny literal je mimo podporovany rozsah."
            );
        }

        return Type::Integer;
    }

    if (ctx->PRAVDA() != nullptr || ctx->NEPRAVDA() != nullptr) {
        return Type::Boolean;
    }

    if (ctx->IDENTIFIER() != nullptr) {
        const std::string name = ctx->IDENTIFIER()->getText();

        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr) {
            reportError(
                ctx,
                "Identifikator '" + name + "' nebyl deklarovan."
            );

            return Type::Integer;
        }

        return symbol->type;
    }

    if (ctx->expression() != nullptr) {
        return visit(ctx->expression());
    }

    return Type::Integer;
}

} // namespace semantic


