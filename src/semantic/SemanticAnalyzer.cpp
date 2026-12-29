#include "SemanticAnalyzer.h"

#include <any>
#include <limits>
#include <string>
#include <stdexcept>
#include <unordered_set>
#include <algorithm>
#include <vector>

namespace semantic {

SemanticAnalyzer::SemanticAnalyzer() = default;

void SemanticAnalyzer::analyze(
    JazykParser::ProgramContext* program
) {
    errors_.clear();
    scopeIds_.clear();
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

bool SemanticAnalyzer::isError(Type type) {
    return type == Type::Error;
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
    // Zapamatujeme si globální scope.
    scopeIds_[ctx] = symbols_.currentScopeId();

    // Registrace všech procedur umožní dopředné i rekurzivní volání.
    registerProcedures(ctx);

    // Nejprve analyzujeme hlavní program a deklarujeme globální symboly.
    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    // Potom analyzujeme těla procedur, která již vidí globální symboly.
    for (auto* procedure : ctx->procedureDeclaration()) {
        visit(procedure);
    }

    return {};
}

void SemanticAnalyzer::registerProcedures(
    JazykParser::ProgramContext* ctx
) {
    for (auto* procedure : ctx->procedureDeclaration()) {
        const std::string name =
            procedure->IDENTIFIER()->getText();

        Symbol symbol{
            name,
            SymbolKind::Procedure,
            procedure->type() != nullptr
            ? typeFromContext(procedure->type())
            : Type::Void,
            symbols_.currentScopeId(),
            {
                procedure->getStart()->getLine(),
                procedure->getStart()->getCharPositionInLine() + 1
            },
            std::nullopt,
            {}
        };


        if (procedure->parameterList() != nullptr) {
            for (auto* parameter :
                 procedure->parameterList()->parameterDeclaration()) {
                symbol.parameterTypes.push_back(
                    typeFromContext(parameter->type())
                );
            }
        }

        if (!symbols_.declare(std::move(symbol))) {
            reportError(
                procedure,
                "Identifikator '" + name +
                "' je v tomto rozsahu jiz deklarovan."
            );
        }
    }
}

std::any SemanticAnalyzer::visitProcedureDeclaration(
    JazykParser::ProcedureDeclarationContext* ctx
) {
    symbols_.enterScope(ScopeKind::Procedure);

    scopeIds_[ctx] = symbols_.currentScopeId();

    const Type returnType =
        ctx->type() != nullptr
            ? typeFromContext(ctx->type())
            : Type::Void;

    procedureReturnTypes_.push_back(returnType);

    if (ctx->parameterList() != nullptr) {
        for (auto* parameter :
             ctx->parameterList()->parameterDeclaration()) {

            const std::string name =
                parameter->IDENTIFIER()->getText();

            Symbol symbol{
                name,
                SymbolKind::Variable,
                typeFromContext(parameter->type()),
                symbols_.currentScopeId(),
                {
                    parameter->getStart()->getLine(),
                    parameter->getStart()->getCharPositionInLine() + 1
                },
                std::nullopt,
                {}
            };

            if (!symbols_.declare(std::move(symbol))) {
                reportError(
                    parameter,
                    "Identifikator '" + name +
                    "' je v tomto rozsahu jiz deklarovan."
                );
            }
        }
    }

    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    procedureReturnTypes_.pop_back();

    symbols_.leaveScope();

    return {};
}

std::any SemanticAnalyzer::visitReturnStatement(
    JazykParser::ReturnStatementContext* ctx
) {
    if (procedureReturnTypes_.empty()) {
        reportError(
            ctx,
            "Prikaz 'vrat' lze pouzit pouze uvnitr podprogramu."
        );
        return {};
    }

    const Type expectedType = procedureReturnTypes_.back();
    const Type actualType = expressionType(ctx->expression());

    if (expectedType == Type::Void) {
        reportError(
            ctx,
            "Podprogram bez navratoveho typu nemuze vracet hodnotu."
        );
        return {};
    }

    if (actualType != expectedType && actualType != Type::Error) {
        reportError(
            ctx,
            "Typ navratove hodnoty neodpovida deklarovanemu typu podprogramu."
        );
    }

    return {};
}


std::any SemanticAnalyzer::visitFunctionCall(
    JazykParser::FunctionCallContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Symbol* symbol = symbols_.lookup(name);

    if (symbol == nullptr) {
        reportError(
            ctx,
            "Podprogram '" + name + "' nebyl deklarovan."
        );

        return Type::Error;
    }

    if (symbol->kind != SymbolKind::Procedure) {
        reportError(
            ctx,
            "Identifikator '" + name +
            "' neni podprogram."
        );

        return Type::Error;
    }

    if (symbol->type == Type::Void) {
        reportError(
            ctx,
            "Podprogram '" + name +
            "' nema navratovou hodnotu a nelze jej pouzit jako vyraz."
        );

        return Type::Error;
    }

    const auto arguments = ctx->argumentList()
        ? ctx->argumentList()->expression()
        : std::vector<JazykParser::ExpressionContext*>{};

    if (arguments.size() != symbol->parameterTypes.size()) {
        reportError(
            ctx,
            "Podprogram '" + name +
            "' ocekava " +
            std::to_string(symbol->parameterTypes.size()) +
            " argumentu, ale bylo predano " +
            std::to_string(arguments.size()) + "."
        );
    }

    const std::size_t count = std::min(
        arguments.size(),
        symbol->parameterTypes.size()
    );

    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const Type argumentType = expressionType(arguments[i]);

        if (i < count &&
            !isError(argumentType) &&
            argumentType != symbol->parameterTypes[i]) {
            reportError(
                arguments[i],
                "Argument " + std::to_string(i + 1) +
                " podprogramu '" + name +
                "' ma nespravny typ."
            );
        }
    }

    return symbol->type;
}

std::any SemanticAnalyzer::visitProcedureCall(
    JazykParser::ProcedureCallContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Symbol* symbol = symbols_.lookup(name);

    if (symbol == nullptr) {
        reportError(
            ctx,
            "Procedura '" + name + "' nebyla deklarovana."
        );

        return {};
    }

    if (symbol->kind != SymbolKind::Procedure) {
        reportError(
            ctx,
            "Identifikator '" + name +
            "' neni procedura."
        );

        return {};
    }

    const auto arguments = ctx->argumentList()
        ? ctx->argumentList()->expression()
        : std::vector<JazykParser::ExpressionContext*>{};

    if (arguments.size() != symbol->parameterTypes.size()) {
        reportError(
            ctx,
            "Procedura '" + name +
            "' ocekava " +
            std::to_string(symbol->parameterTypes.size()) +
            " argumentu, ale bylo predano " +
            std::to_string(arguments.size()) + "."
        );
    }

    const std::size_t count = std::min(
        arguments.size(),
        symbol->parameterTypes.size()
    );

    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const Type argumentType = expressionType(arguments[i]);

        if (i < count &&
            !isError(argumentType) &&
            argumentType != symbol->parameterTypes[i]) {
            reportError(
                arguments[i],
                "Argument " + std::to_string(i + 1) +
                " procedury '" + name +
                "' ma nespravny typ."
            );
        }
    }

    return {};
}

std::any SemanticAnalyzer::visitVariableDeclaration(
    JazykParser::VariableDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Type declaredType = typeFromContext(ctx->type());
    const Type initializerType = expressionType(ctx->expression());

    if (!isError(initializerType) && declaredType != initializerType) {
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
        std::nullopt,
        {}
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

    if (!isError(initializerType) && declaredType != initializerType) {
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
    if(!isError(initializerType)){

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
        value,
        {}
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

    if (symbol->kind == SymbolKind::Procedure) {
        reportError(
            ctx,
            "Do procedury '" + name +
            "' nelze priradit hodnotu."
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

    if (!isError(assignedType) && symbol->type != assignedType) {
        reportError(
            ctx,
            "Prirazovana hodnota ma nespravny typ pro '" +
            name + "'."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitMultipleAssignment(
    JazykParser::MultipleAssignmentContext* ctx
) {
    const auto identifiers = ctx->IDENTIFIER();
    const auto expressions = ctx->expression();

    if (identifiers.size() != expressions.size()) {
        reportError(
            ctx,
            "Pocet promennych a prirazovanych vyrazu musi byt stejny."
        );
    }

    std::unordered_set<std::string> assignedNames;

    // Nejprve ověříme všechny cílové proměnné.
    for (auto* identifier : identifiers) {
        const std::string name = identifier->getText();

        if (!assignedNames.insert(name).second) {
            reportError(
                ctx,
                "Promenna '" + name +
                "' je v nasobnem prirazeni uvedena vicekrat."
            );
        }

        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr) {
            reportError(
                ctx,
                "Identifikator '" + name + "' nebyl deklarovan."
            );
            continue;
        }

        if (symbol->kind == SymbolKind::Procedure) {
            reportError(
                ctx,
                "Do procedury '" + name +
                "' nelze priradit hodnotu."
            );
        } else if (symbol->kind == SymbolKind::Constant) {
            reportError(
                ctx,
                "Do konstanty '" + name +
                "' nelze priradit hodnotu."
            );
        }
    }

    // Vyhodnotíme typy všech pravých výrazů.
    for (std::size_t i = 0; i < expressions.size(); ++i) {
        const Type assignedType = expressionType(expressions[i]);

        if (i >= identifiers.size()) {
            continue;
        }

        const std::string name = identifiers[i]->getText();
        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr ||
            symbol->kind != SymbolKind::Variable) {
            continue;
        }

        if (!isError(assignedType) &&
            symbol->type != assignedType) {
            reportError(
                ctx,
                "Prirazovana hodnota ma nespravny typ pro '" +
                name + "'."
            );
        }
    }

    return {};
}

std::any SemanticAnalyzer::visitChainedAssignment(
    JazykParser::ChainedAssignmentContext* ctx
) {
    const Type assignedType = expressionType(ctx->expression());

    for (auto* identifier : ctx->IDENTIFIER()) {
        const std::string name = identifier->getText();

        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr) {
            reportError(
                ctx,
                "Identifikator '" + name + "' nebyl deklarovan."
            );
            continue;
        }

        if (symbol->kind == SymbolKind::Procedure) {
            reportError(
                ctx,
                "Do procedury '" + name +
                "' nelze priradit hodnotu."
            );
            continue;
        }

        if (symbol->kind == SymbolKind::Constant) {
            reportError(
                ctx,
                "Do konstanty '" + name +
                "' nelze priradit hodnotu."
            );
            continue;
        }

        if (!isError(assignedType) &&
            symbol->type != assignedType) {
            reportError(
                ctx,
                "Prirazovana hodnota ma nespravny typ pro '" +
                name + "'."
            );
        }
    }

    return {};
}

std::any SemanticAnalyzer::visitIfStatement(
    JazykParser::IfStatementContext* ctx
) {
    const Type conditionType = expressionType(ctx->expression());

    if (!isError(conditionType) && !isBoolean(conditionType)) {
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

    if (!isError(conditionType) && !isBoolean(conditionType)) {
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

std::any SemanticAnalyzer::visitForStatement(
    JazykParser::ForStatementContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const Symbol* symbol = symbols_.lookup(name);

    if (symbol == nullptr) {
        reportError(
            ctx,
            "Ridici promenna cyklu 'pro' nebyla deklarovana: '" +
            name + "'."
        );
    } else if (symbol->kind == SymbolKind::Procedure) {
        reportError(
            ctx,
            "Procedura '" + name +
            "' nemuze byt ridici promennou cyklu."
        );
    } else if (symbol->kind == SymbolKind::Constant) {
        reportError(
            ctx,
            "Ridici promenna cyklu '" + name +
            "' musi byt promenna, nikoliv konstanta."
        );
    } else if (!isInteger(symbol->type)) {
        reportError(
            ctx,
            "Ridici promenna cyklu '" + name +
            "' musi byt celociselna."
        );
    }

    const Type startType = expressionType(ctx->expression(0));
    const Type endType = expressionType(ctx->expression(1));

    if (!isError(startType) && !isInteger(startType)) {
        reportError(
            ctx,
            "Pocatecni hodnota cyklu 'pro' musi byt celociselna."
        );
    }

    if (!isError(endType) && !isInteger(endType)) {
        reportError(
            ctx,
            "Koncova hodnota cyklu 'pro' musi byt celociselna."
        );
    }

    analyzeStatementList(
        ctx->statementList(),
        ScopeKind::WhileBlock
    );

    return {};
}

std::any SemanticAnalyzer::visitRepeatUntilStatement(
    JazykParser::RepeatUntilStatementContext* ctx
) {
    // Tělo cyklu se analyzuje ve vlastním rozsahu.
    analyzeStatementList(
        ctx->statementList(),
        ScopeKind::WhileBlock
    );

    // Podmínka musí být logická a vyhodnocuje se
    // ve stejném okolním rozsahu jako tělo cyklu.
    const Type conditionType = expressionType(ctx->expression());

    if (!isError(conditionType) && !isBoolean(conditionType)) {
        reportError(
            ctx,
            "Podminka cyklu 'opakuj' musi byt logicka."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitDoWhileStatement(
    JazykParser::DoWhileStatementContext* ctx
) {
    // Tělo cyklu se analyzuje ve vlastním rozsahu.
    analyzeStatementList(
        ctx->statementList(),
        ScopeKind::WhileBlock
    );

    // Podmínka musí být logická.
    const Type conditionType = expressionType(ctx->expression());

    if (!isError(conditionType) && !isBoolean(conditionType)) {
        reportError(
            ctx,
            "Podminka cyklu 'do-while' musi byt logicka."
        );
    }

    return {};
}

std::any SemanticAnalyzer::visitSwitchStatement(
    JazykParser::SwitchStatementContext* ctx
) {
    const Type selectorType = expressionType(ctx->expression());

    if (!isError(selectorType) && selectorType != Type::Integer) {
        reportError(
            ctx,
            "Vyraz prikazu 'vyber' musi byt celociselny."
        );
    }

    std::unordered_set<long long> caseValues;

    for (auto* caseClause : ctx->caseClause()) {
        const std::string valueText =
            caseClause->INTEGER()->getText();

        long long value = 0;

        try {
            value = std::stoll(valueText);
        } catch (const std::out_of_range&) {
            reportError(
                caseClause,
                "Hodnota pripadu je mimo rozsah celociselneho typu."
            );

            analyzeStatementList(
                caseClause->statementList(),
                ScopeKind::IfBlock
            );

            continue;
        }

        if (!caseValues.insert(value).second) {
            reportError(
                caseClause,
                "Duplicitni hodnota pripadu '" + valueText + "'."
            );
        }

        analyzeStatementList(
            caseClause->statementList(),
            ScopeKind::IfBlock
        );
    }

    if (ctx->statementList()) {
        analyzeStatementList(
            ctx->statementList(),
            ScopeKind::IfBlock
        );
    }

    return {};
}

void SemanticAnalyzer::analyzeStatementList(
    JazykParser::StatementListContext* ctx,
    ScopeKind scopeKind
) {
    symbols_.enterScope(scopeKind);

    scopeIds_[ctx] = symbols_.currentScopeId();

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
    }else if (symbol->kind == SymbolKind::Procedure) {
        reportError(
            ctx,
            "Do procedury '" + name +
            "' nelze nacitat hodnotu."
        );
    }else if (symbol->kind == SymbolKind::Constant) {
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
        return Type::Error;
    }

    const std::any result = visit(ctx);

    if (result.type() == typeid(Type)) {
        return std::any_cast<Type>(result);
    }

    return Type::Error;
}

std::any SemanticAnalyzer::visitExpression(
    JazykParser::ExpressionContext* ctx
) {
    // Výraz bez ternárního operátoru.
    if (!ctx->QUESTION()) {
        return visit(ctx->logicalOr());
    }

    const auto nestedExpressions = ctx->expression();

    // Podmínka před otazníkem musí být logická.
    const Type conditionType = expressionType(ctx->logicalOr());

    if (!isError(conditionType) && !isBoolean(conditionType)) {
        reportError(
            ctx,
            "Podminka ternarniho operatoru musi byt logicka."
        );
    }

    // Vyhodnocení typů obou větví.
    const Type trueType = expressionType(nestedExpressions[0]);
    const Type falseType = expressionType(nestedExpressions[1]);

    if (!isError(trueType) &&
        !isError(falseType) &&
        trueType != falseType) {
        reportError(
            ctx,
            "Obe vetve ternarniho operatoru musi mit stejny typ."
        );

        return Type::Error;
    }

    if (isError(trueType) || isError(falseType)) {
        return Type::Error;
    }

    return trueType;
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
    bool hasError = false;

    for (auto* operand : operands) {
        const Type operandType = expressionType(operand);

        if (isError(operandType)) {
            hasError = true;
            continue;
        }

        if (!isBoolean(operandType)) {
            reportError(
                ctx,
                "Operator 'nebo' vyzaduje logicke operandy."
            );

            hasError = true;
        }
    }

    return hasError ? Type::Error : Type::Boolean;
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
    bool hasError = false;

    for (auto* operand : operands) {
        const Type operandType = expressionType(operand);

        if (isError(operandType)) {
            hasError = true;
            continue;
        }

        if (!isBoolean(operandType)) {
            reportError(
                ctx,
                "Operator 'a' vyzaduje logicke operandy."
            );

            hasError = true;
        }
    }

    return hasError ? Type::Error : Type::Boolean;
}


std::any SemanticAnalyzer::visitComparison(
    JazykParser::ComparisonContext* ctx
) {
    const Type leftType = expressionType(ctx->additive(0));

    if (ctx->additive().size() == 1) {
        return leftType;
    }

    const Type rightType = expressionType(ctx->additive(1));

    // Chyba v některém operandu se propaguje dál.
    if (isError(leftType) || isError(rightType)) {
        return Type::Error;
    }

    if (!isInteger(leftType) || !isInteger(rightType)) {
        reportError(
            ctx,
            "Porovnavani vyzaduje celo-ciselne operandy."
        );

        return Type::Error;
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
    bool hasError = false;

    for (auto* operand : operands) {
        const Type operandType = expressionType(operand);

        if (isError(operandType)) {
            hasError = true;
            continue;
        }

        if (!isInteger(operandType)) {
            reportError(
                ctx,
                "Scitani a odcitani vyzaduje celo-ciselne operandy."
            );

            hasError = true;
        }
    }

    return hasError ? Type::Error : Type::Integer;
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
    bool hasError = false;

    for (auto* operand : operands) {
        const Type operandType = expressionType(operand);

        if (isError(operandType)) {
            hasError = true;
            continue;
        }

        if (!isInteger(operandType)) {
            reportError(
                ctx,
                "Nasobeni a deleni vyzaduje celo-ciselne operandy."
            );

            hasError = true;
        }
    }

    return hasError ? Type::Error : Type::Integer;
}

std::any SemanticAnalyzer::visitUnary(
    JazykParser::UnaryContext* ctx
) {
    if (ctx->primary() != nullptr) {
        return visit(ctx->primary());
    }

    const Type operandType = expressionType(ctx->unary());

    if (isError(operandType)) {
        return Type::Error;
    }

    if (ctx->NE() != nullptr) {
        if (!isBoolean(operandType)) {
            reportError(
                ctx,
                "Operator 'ne' vyzaduje logicky operand."
            );

            return Type::Error;
        }

        return Type::Boolean;
    }

    if (!isInteger(operandType)) {
        reportError(
            ctx,
            "Unarni minus vyzaduje ciselny operand."
        );

        return Type::Error;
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

            return Type::Error;
        }

        return Type::Integer;
    }

    if (ctx->PRAVDA() != nullptr || ctx->NEPRAVDA() != nullptr) {
        return Type::Boolean;
    }

    if (ctx->functionCall() != nullptr) {
        return visit(ctx->functionCall());
    }

    if (ctx->IDENTIFIER() != nullptr) {
        const std::string name = ctx->IDENTIFIER()->getText();

        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr) {
            reportError(
                ctx,
                "Identifikator '" + name + "' nebyl deklarovan."
            );
        
            return Type::Error;
        }
        
        if (symbol->kind == SymbolKind::Procedure) {
            reportError(
                ctx,
                "Proceduru '" + name +
                "' nelze pouzit jako vyraz."
            );
        
            return Type::Error;
        }
        
        return symbol->type;
    }

    if (ctx->expression() != nullptr) {
        return visit(ctx->expression());
    }

    return Type::Error;
}

const SymbolTable& SemanticAnalyzer::symbolTable() const {
    return symbols_;
}


std::size_t SemanticAnalyzer::scopeId(
    antlr4::ParserRuleContext* ctx
) const {
    auto* current = ctx;

    while (current != nullptr) {
        const auto it = scopeIds_.find(current);

        if (it != scopeIds_.end()) {
            return it->second;
        }

        current = dynamic_cast<antlr4::ParserRuleContext*>(
            current->parent
        );
    }

    throw std::out_of_range(
        "Pro parser context nebyl nalezen rozsah."
    );
}

} // namespace semantic


