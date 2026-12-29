#include "IRGenerator.h"

#include <stdexcept>
#include <string>
#include <limits>
#include <cstdint>
#include <utility>
#include <stdexcept>
#include <variant>

namespace ir {

IRGenerator::IRGenerator(
    const semantic::SemanticAnalyzer& semanticAnalyzer
)
    : semanticAnalyzer_(semanticAnalyzer) {
}

IRProgram IRGenerator::generate(
    JazykParser::ProgramContext* program
) {
    if (program == nullptr) {
        throw std::invalid_argument(
            "IR generator dostal prazdny program"
        );
    }

    program_ = IRProgram{};
    currentProcedure_ = &program_.mainProcedure();

    try {
        visit(program);
    } catch (...) {
        currentProcedure_ = nullptr;
        throw;
    }

    currentProcedure_ = nullptr;

    return std::move(program_);
}

VirtualRegister IRGenerator::allocateRegister(semantic::Type type) {
    const VirtualRegister reg = currentProcedure_->nextRegister++;

    currentProcedure_->registerTypes.push_back(type);

    return reg;
}

Label IRGenerator::allocateLabel() {
    return currentProcedure_->nextLabel++;
}

void IRGenerator::emit(IRInstruction instruction) {
    if (currentProcedure_ == nullptr) {
        throw std::logic_error(
            "IR instruction emitted without an active procedure"
        );
    }

    currentProcedure_->instructions.push_back(
        std::move(instruction)
    );
}

std::size_t IRGenerator::scopeIdFor(
    antlr4::ParserRuleContext* ctx
) const {
    return semanticAnalyzer_.scopeId(ctx);
}

std::any IRGenerator::visitProgram(
    JazykParser::ProgramContext* ctx
) {
    // Nejprve vygenerujeme všechny procedury.
    for (auto* procedure : ctx->procedureDeclaration()) {
        visit(procedure);
    }

    // Poté vygenerujeme hlavní program.
    currentProcedure_ = &program_.mainProcedure();

    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    return {};
}

std::any IRGenerator::visitExpression(
    JazykParser::ExpressionContext* ctx
) {
    if (!ctx->QUESTION()) {
        return visit(ctx->logicalOr());
    }

    const auto nestedExpressions = ctx->expression();

    // Vyhodnocení podmínky.
    const VirtualRegister condition =
        std::any_cast<VirtualRegister>(visit(ctx->logicalOr()));

    const Label trueLabel = allocateLabel();
    const Label falseLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    emit(JumpIfFalse{
        condition,
        falseLabel
    });

    // Pravá větev.
    emit(LabelDefinition{trueLabel});

    const VirtualRegister trueValue =
        std::any_cast<VirtualRegister>(visit(nestedExpressions[0]));

    // Poslední základní blok pravé větve.
    const auto findCurrentBlock = [this]() -> Label {
        const auto& instructions = currentProcedure_->instructions;

        for (auto it = instructions.rbegin();
             it != instructions.rend();
             ++it) {
            if (const auto* label =
                    std::get_if<LabelDefinition>(&*it)) {
                return label->label;
            }
        }

        throw std::runtime_error(
            "IR generator: nepodarilo se najit aktualni blok."
        );
    };

    const Label truePredecessor = findCurrentBlock();

    emit(Jump{endLabel});

    // Levá větev.
    emit(LabelDefinition{falseLabel});

    const VirtualRegister falseValue =
        std::any_cast<VirtualRegister>(visit(nestedExpressions[1]));

    const Label falsePredecessor = findCurrentBlock();

    emit(LabelDefinition{endLabel});

    // Výsledek ternárního výrazu.
    const VirtualRegister result =
        allocateRegister(
            currentProcedure_->registerTypes.at(trueValue)
        );

    emit(Phi{
        result,
        {
            {truePredecessor, trueValue},
            {falsePredecessor, falseValue}
        }
    });

    return result;
}

std::any IRGenerator::visitAdditive(
    JazykParser::AdditiveContext* ctx
) {
    auto operands = ctx->multiplicative();

    VirtualRegister result =
        std::any_cast<VirtualRegister>(visit(operands[0]));

    for (std::size_t i = 1; i < operands.size(); ++i) {
        VirtualRegister right =
            std::any_cast<VirtualRegister>(visit(operands[i]));

            const auto* terminal =
            dynamic_cast<antlr4::tree::TerminalNode*>(
                ctx->children[2 * i - 1]
            );
        
        if (terminal == nullptr) {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neplatny aritmeticky operator"
            );
        }
        
        const int tokenType = terminal->getSymbol()->getType();
        
        BinaryOperator operation;
        
        if (tokenType == JazykParser::PLUS) {
            operation = BinaryOperator::Add;
        } else if (tokenType == JazykParser::MINUS) {
            operation = BinaryOperator::Subtract;
        } else {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neznamy aritmeticky operator"
            );
        }

        const VirtualRegister destination =
        allocateRegister(semantic::Type::Integer);

        emit(BinaryOperation{
            operation,
            destination,
            result,
            right
        });

        result = destination;
    }

    return result;
}

std::any IRGenerator::visitMultiplicative(
    JazykParser::MultiplicativeContext* ctx
) {
    auto operands = ctx->unary();

    VirtualRegister result =
        std::any_cast<VirtualRegister>(visit(operands[0]));

    for (std::size_t i = 1; i < operands.size(); ++i) {
        VirtualRegister right =
            std::any_cast<VirtualRegister>(visit(operands[i]));

            const auto* terminal =
            dynamic_cast<antlr4::tree::TerminalNode*>(
                ctx->children[2 * i - 1]
            );
        
        if (terminal == nullptr) {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neplatny nasobici operator"
            );
        }
        
        const int tokenType = terminal->getSymbol()->getType();
        
        BinaryOperator operation;
        
        if (tokenType == JazykParser::KRAT) {
            operation = BinaryOperator::Multiply;
        } else if (tokenType == JazykParser::DELENO) {
            operation = BinaryOperator::Divide;
        } else {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neznamy nasobici operator"
            );
        }

        const VirtualRegister destination =
        allocateRegister(semantic::Type::Integer);

        emit(BinaryOperation{
            operation,
            destination,
            result,
            right
        });

        result = destination;
    }

    return result;
}

std::any IRGenerator::visitPrimary(
    JazykParser::PrimaryContext* ctx
) {
    if (ctx->INTEGER()) {
        const long long value = std::stoll(ctx->INTEGER()->getText());

        const VirtualRegister result = allocateRegister(semantic::Type::Integer);
        emit(LoadConstant{result, value});

        return result;
    }

    if (ctx->functionCall()) {
        return visit(ctx->functionCall());
    }

    if (ctx->IDENTIFIER()) {
        const std::string name = ctx->IDENTIFIER()->getText();

        const semantic::Symbol* symbol =
            semanticAnalyzer_.symbolTable().lookupFromScope(
                name,
                scopeIdFor(ctx)
            );

        if (!symbol) {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neznamy symbol " + name
            );
        }

        if (symbol->kind == semantic::SymbolKind::Constant) {
            if (!symbol->constantValue) {
                throw std::runtime_error(
                    "Interni chyba IR generatoru: konstanta nema hodnotu " + name
                );
            }

            const VirtualRegister result = allocateRegister(symbol->type);

            if (const auto* integer =
                std::get_if<long long>(&*symbol->constantValue)) {
                emit(LoadConstant{result, *integer});
            } else if (const auto* boolean =
                        std::get_if<bool>(&*symbol->constantValue)) {
                emit(LoadConstant{result, *boolean});
            } else {
                throw std::runtime_error(
                    "Interni chyba IR generatoru: nepodporovany typ konstanty " + name
                );
            }

            return result;
        }

        if (symbol->kind == semantic::SymbolKind::Variable) {
            const VirtualRegister result = allocateRegister(symbol->type);

            emit(LoadVariable{
                result,
                SymbolRef{symbol->scopeId, symbol->name}
            });

            return result;
        }

        throw std::runtime_error(
            "Interni chyba IR generatoru: neocekavany typ symbolu " + name
        );
    }

    if (ctx->PRAVDA() || ctx->NEPRAVDA()) {
        const VirtualRegister result =
        allocateRegister(semantic::Type::Boolean);

        emit(LoadConstant{
            result,
            ctx->PRAVDA() != nullptr
        });

        return result;
    }

    if (ctx->expression()) {
        return visit(ctx->expression());
    }

    throw std::runtime_error(
        "Interni chyba IR generatoru: neznamy typ primarniho vyrazu"
    );
}

std::any IRGenerator::visitUnary(
    JazykParser::UnaryContext* ctx
) {
    if (ctx->primary()) {
        return visit(ctx->primary());
    }

    // -2147483648 je platna hodnota typu int32.
    // Samotna kladna literalni hodnota 2147483648 se ale do int32 nevejde.
    if (ctx->MINUS() &&
        ctx->unary()->primary() &&
        ctx->unary()->primary()->INTEGER() &&
        ctx->unary()->primary()->INTEGER()->getText() == "2147483648") {

        const VirtualRegister result =
        allocateRegister(semantic::Type::Integer);

        emit(LoadConstant{
            result,
            static_cast<long long>(std::numeric_limits<std::int32_t>::min())
        });

        return result;
    }

    const VirtualRegister operand =
        std::any_cast<VirtualRegister>(visit(ctx->unary()));

        if (ctx->MINUS()) {
            const VirtualRegister result =
            allocateRegister(semantic::Type::Integer);
        
            emit(UnaryOperation{
                UnaryOperator::Negate,
                result,
                operand
            });
        
            return result;
        }
        
        if (ctx->NE()) {
            const VirtualRegister result =
            allocateRegister(semantic::Type::Boolean);
        
            emit(UnaryOperation{
                UnaryOperator::LogicalNot,
                result,
                operand
            });
        
            return result;
        }
        
        throw std::runtime_error(
            "Interni chyba IR generatoru: neznamy unarni operator"
        );
}

std::any IRGenerator::visitComparison(
    JazykParser::ComparisonContext* ctx
) {
    auto operands = ctx->additive();

    VirtualRegister left =
        std::any_cast<VirtualRegister>(visit(operands[0]));

    // Bez relačního operátoru jde pouze o předání výsledku.
    if (operands.size() == 1) {
        return left;
    }

    VirtualRegister right =
        std::any_cast<VirtualRegister>(visit(operands[1]));

    BinaryOperator operation;

    if (ctx->JE_ROVNO()) {
        operation = BinaryOperator::Equal;
    } else if (ctx->NENI_ROVNO()) {
        operation = BinaryOperator::NotEqual;
    } else if (ctx->JE_MENSI_NEZ()) {
        operation = BinaryOperator::LessThan;
    } else if (ctx->JE_MENSI_NEBO_ROVNO()) {
        operation = BinaryOperator::LessEqual;
    } else if (ctx->JE_VETSI_NEZ()) {
        operation = BinaryOperator::GreaterThan;
    } else if (ctx->JE_VETSI_NEBO_ROVNO()) {
        operation = BinaryOperator::GreaterEqual;
    } else {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neznamy porovnavaci operator"
        );
    }

    const VirtualRegister result =
    allocateRegister(semantic::Type::Boolean);

    emit(BinaryOperation{
        operation,
        result,
        left,
        right
    });

    return result;
}


std::any IRGenerator::visitLogicalAnd(
    JazykParser::LogicalAndContext* ctx
) {
    auto operands = ctx->comparison();

    if (operands.size() == 1) {
        return visit(operands[0]);
    }

    const VirtualRegister result =
        allocateRegister(semantic::Type::Boolean);

    const VirtualRegister trueValue =
        allocateRegister(semantic::Type::Boolean);

    const VirtualRegister falseValue =
        allocateRegister(semantic::Type::Boolean);

    const Label trueLabel = allocateLabel();
    const Label falseLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    for (auto* operand : operands) {
        const VirtualRegister value =
            std::any_cast<VirtualRegister>(visit(operand));

        emit(JumpIfFalse{value, falseLabel});
    }

    emit(LabelDefinition{trueLabel});
    emit(LoadConstant{trueValue, true});
    emit(Jump{endLabel});

    emit(LabelDefinition{falseLabel});
    emit(LoadConstant{falseValue, false});
    emit(Jump{endLabel});

    emit(LabelDefinition{endLabel});

    emit(Phi{
        result,
        {
            {trueLabel, trueValue},
            {falseLabel, falseValue}
        }
    });

    return result;
}

std::any IRGenerator::visitLogicalOr(
    JazykParser::LogicalOrContext* ctx
) {
    auto operands = ctx->logicalAnd();

    if (operands.size() == 1) {
        return visit(operands[0]);
    }

    const VirtualRegister result =
        allocateRegister(semantic::Type::Boolean);

    const VirtualRegister trueValue =
        allocateRegister(semantic::Type::Boolean);

    const VirtualRegister falseValue =
        allocateRegister(semantic::Type::Boolean);

    const Label trueLabel = allocateLabel();
    const Label falseLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    for (auto* operand : operands) {
        const VirtualRegister value =
            std::any_cast<VirtualRegister>(visit(operand));

        const Label nextOperand = allocateLabel();

        emit(JumpIfFalse{value, nextOperand});
        emit(Jump{trueLabel});
        emit(LabelDefinition{nextOperand});
    }

    emit(LabelDefinition{falseLabel});
    emit(LoadConstant{falseValue, false});
    emit(Jump{endLabel});

    emit(LabelDefinition{trueLabel});
    emit(LoadConstant{trueValue, true});
    emit(Jump{endLabel});

    emit(LabelDefinition{endLabel});

    emit(Phi{
        result,
        {
            {falseLabel, falseValue},
            {trueLabel, trueValue}
        }
    });

    return result;
}

std::any IRGenerator::visitVariableDeclaration(
    JazykParser::VariableDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();
    const std::size_t scopeId = scopeIdFor(ctx);

    const semantic::Symbol* symbol =
    semanticAnalyzer_.symbolTable().lookupInScope(
        name,
        scopeId
    );

    if (!symbol || symbol->kind != semantic::SymbolKind::Variable) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: nenalezena deklarovana promenna " + name
        );
    }

    const SymbolRef symbolRef{
        symbol->scopeId,
        symbol->name
    };

    emit(DeclareVariable{
        symbolRef,
        symbol->type
    });

    const VirtualRegister initialValue =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    emit(StoreVariable{
        symbolRef,
        initialValue
    });

    return {};
}

std::any IRGenerator::visitConstantDeclaration(
    JazykParser::ConstantDeclarationContext* ctx
) {
    return {};
}

std::any IRGenerator::visitAssignment(
    JazykParser::AssignmentContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol || symbol->kind != semantic::SymbolKind::Variable) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neplatny cil prirazeni " + name
        );
    }

    const VirtualRegister value =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    emit(StoreVariable{
        SymbolRef{
            symbol->scopeId,
            symbol->name
        },
        value
    });

    return {};
}

std::any IRGenerator::visitMultipleAssignment(
    JazykParser::MultipleAssignmentContext* ctx
) {
    const auto identifiers = ctx->IDENTIFIER();
    const auto expressions = ctx->expression();

    // 1. Nejprve vyhodnotíme všechny pravé výrazy.
    // Žádná cílová proměnná se zatím nemění.
    std::vector<VirtualRegister> values;
    values.reserve(expressions.size());

    for (auto* expression : expressions) {
        values.push_back(
            std::any_cast<VirtualRegister>(visit(expression))
        );
    }

    // 2. Teprve nyní uložíme vypočítané hodnoty
    // do jednotlivých cílových proměnných.
    for (std::size_t i = 0; i < identifiers.size(); ++i) {
        const std::string name = identifiers[i]->getText();

        const semantic::Symbol* symbol =
            semanticAnalyzer_.symbolTable().lookupFromScope(
                name,
                scopeIdFor(ctx)
            );

        if (symbol == nullptr) {
            continue;
        }

        emit(StoreVariable{
            SymbolRef{symbol->scopeId, symbol->name},
            values[i]
        });
    }

    return {};
}

std::any IRGenerator::visitChainedAssignment(
    JazykParser::ChainedAssignmentContext* ctx
) {
    // Pravý výraz vyhodnotíme pouze jednou.
    const VirtualRegister value =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    // Výsledek přiřadíme postupně všem cílovým proměnným.
    for (auto* identifier : ctx->IDENTIFIER()) {
        const std::string name = identifier->getText();

        const semantic::Symbol* symbol =
            semanticAnalyzer_.symbolTable().lookupFromScope(
                name,
                scopeIdFor(ctx)
            );

        if (!symbol ||
            symbol->kind != semantic::SymbolKind::Variable) {
            throw std::runtime_error(
                "Interni chyba IR generatoru: neplatny cil prirazeni " +
                name
            );
        }

        emit(StoreVariable{
            SymbolRef{
                symbol->scopeId,
                symbol->name
            },
            value
        });
    }

    return {};
}

std::any IRGenerator::visitIfStatement(
    JazykParser::IfStatementContext* ctx
) {
    const VirtualRegister condition =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    auto statementLists = ctx->statementList();

    const Label elseLabel = allocateLabel();

    emit(JumpIfFalse{
        condition,
        elseLabel
    });

    // Větev PAK.
    for (auto* statement : statementLists[0]->statement()) {
        visit(statement);
    }

    if (statementLists.size() > 1) {
        const Label endLabel = allocateLabel();

        emit(Jump{endLabel});
        emit(LabelDefinition{elseLabel});

        // Větev JINAK.
        for (auto* statement : statementLists[1]->statement()) {
            visit(statement);
        }

        emit(LabelDefinition{endLabel});
    } else {
        emit(LabelDefinition{elseLabel});
    }

    return {};
}

std::any IRGenerator::visitWhileStatement(
    JazykParser::WhileStatementContext* ctx
) {
    const Label startLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    emit(LabelDefinition{startLabel});

    const VirtualRegister condition =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    emit(JumpIfFalse{
        condition,
        endLabel
    });

    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    emit(Jump{startLabel});

    emit(LabelDefinition{endLabel});

    return {};
}

std::any IRGenerator::visitForStatement(
    JazykParser::ForStatementContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol || symbol->kind != semantic::SymbolKind::Variable) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neplatna ridici promenna cyklu FOR: " +
            name
        );
    }

    const SymbolRef controlVariable{
        symbol->scopeId,
        symbol->name
    };

    // Vyhodnocení počáteční hodnoty a inicializace proměnné.
    const VirtualRegister initialValue =
        std::any_cast<VirtualRegister>(visit(ctx->expression(0)));

    emit(StoreVariable{
        controlVariable,
        initialValue
    });

    // Koncovou hodnotu vyhodnotíme pouze jednou.
    const VirtualRegister endValue =
        std::any_cast<VirtualRegister>(visit(ctx->expression(1)));

    const Label startLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    emit(LabelDefinition{startLabel});

    // Podmínka: řídicí proměnná <= koncová hodnota.
    const VirtualRegister currentValue =
        allocateRegister(semantic::Type::Integer);

    emit(LoadVariable{
        currentValue,
        controlVariable
    });

    const VirtualRegister condition =
        allocateRegister(semantic::Type::Boolean);

    emit(BinaryOperation{
        BinaryOperator::LessEqual,
        condition,
        currentValue,
        endValue
    });

    emit(JumpIfFalse{
        condition,
        endLabel
    });

    // Tělo cyklu.
    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    // Inkrementace řídicí proměnné.
    const VirtualRegister incrementValue =
        allocateRegister(semantic::Type::Integer);

    emit(LoadConstant{
        incrementValue,
        1LL
    });

    const VirtualRegister updatedValue =
        allocateRegister(semantic::Type::Integer);

    const VirtualRegister valueAfterIncrement =
        allocateRegister(semantic::Type::Integer);

    emit(LoadVariable{
        valueAfterIncrement,
        controlVariable
    });

    emit(BinaryOperation{
        BinaryOperator::Add,
        updatedValue,
        valueAfterIncrement,
        incrementValue
    });

    emit(StoreVariable{
        controlVariable,
        updatedValue
    });

    emit(Jump{startLabel});

    emit(LabelDefinition{endLabel});

    return {};
}

std::any IRGenerator::visitRepeatUntilStatement(
    JazykParser::RepeatUntilStatementContext* ctx
) {
    const Label startLabel = allocateLabel();

    emit(LabelDefinition{startLabel});

    // Tělo cyklu se provede ještě před prvním vyhodnocením podmínky.
    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    const VirtualRegister condition =
        std::any_cast<VirtualRegister>(
            visit(ctx->expression())
        );

    // Cyklus pokračuje, dokud podmínka není pravdivá.
    emit(JumpIfFalse{
        condition,
        startLabel
    });

    return {};
}

std::any IRGenerator::visitDoWhileStatement(
    JazykParser::DoWhileStatementContext* ctx
) {
    const Label startLabel = allocateLabel();

    emit(LabelDefinition{startLabel});

    // Tělo cyklu se provede ještě před prvním vyhodnocením podmínky.
    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    const VirtualRegister condition =
        std::any_cast<VirtualRegister>(
            visit(ctx->expression())
        );

    // Negace podmínky umožní využít existující JumpIfFalse.
    const VirtualRegister negatedCondition =
    allocateRegister(semantic::Type::Boolean);

    emit(UnaryOperation{
        UnaryOperator::LogicalNot,
        negatedCondition,
        condition
    });

    emit(JumpIfFalse{
        negatedCondition,
        startLabel
    });

    return {};
}

std::any IRGenerator::visitSwitchStatement(
    JazykParser::SwitchStatementContext* ctx
) {
    // Výraz výběru vyhodnotíme pouze jednou.
    const VirtualRegister selector =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    const Label endLabel = allocateLabel();

    for (auto* caseClause : ctx->caseClause()) {
        const Label nextCaseLabel = allocateLabel();

        const long long caseValue =
            std::stoll(caseClause->INTEGER()->getText());

        const VirtualRegister caseRegister =
            allocateRegister(semantic::Type::Integer);

        emit(LoadConstant{
            caseRegister,
            caseValue
        });

        const VirtualRegister comparison =
            allocateRegister(semantic::Type::Boolean);

        emit(BinaryOperation{
            BinaryOperator::Equal,
            comparison,
            selector,
            caseRegister
        });

        emit(JumpIfFalse{
            comparison,
            nextCaseLabel
        });

        for (auto* statement :
             caseClause->statementList()->statement()) {
            visit(statement);
        }

        // Po provedení větve přeskočíme ostatní případy.
        emit(Jump{endLabel});

        emit(LabelDefinition{nextCaseLabel});
    }

    // Výchozí větev, pokud je uvedena.
    if (ctx->statementList()) {
        for (auto* statement : ctx->statementList()->statement()) {
            visit(statement);
        }
    }

    emit(LabelDefinition{endLabel});

    return {};
}


std::any IRGenerator::visitProcedureDeclaration(
    JazykParser::ProcedureDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();
    const std::size_t scopeId = scopeIdFor(ctx);

    IRProcedure* previousProcedure = currentProcedure_;

    IRProcedure& procedure = program_.addProcedure(
        name,
        scopeId
    );

    currentProcedure_ = &procedure;

    procedure.returnType =
    ctx->type() != nullptr
        ? semanticAnalyzer_.symbolTable()
              .lookupFromScope(name, scopeId)->type
        : semantic::Type::Void;

    if (ctx->parameterList() != nullptr) {
        for (auto* parameter :
             ctx->parameterList()->parameterDeclaration()) {
    
            const std::string parameterName =
                parameter->IDENTIFIER()->getText();
    
            const std::size_t parameterScopeId =
                scopeIdFor(parameter);
    
            const semantic::Symbol* symbol =
                semanticAnalyzer_.symbolTable().lookupFromScope(
                    parameterName,
                    parameterScopeId
                );
    
            if (symbol == nullptr) {
                throw std::runtime_error(
                    "Interni chyba IR generatoru: nenalezen parametr "
                    + parameterName
                );
            }
    
            procedure.parameters.push_back(
                SymbolRef{
                    parameterScopeId,
                    parameterName
                }
            );
    
            procedure.parameterTypes.push_back(symbol->type);
        }
    }

    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    if (procedure.returnType == semantic::Type::Void) {
        emit(Return{});
    }

    currentProcedure_ = previousProcedure;

    return {};
}

std::any IRGenerator::visitReturnStatement(
    JazykParser::ReturnStatementContext* ctx
) {
    const VirtualRegister value =
        std::any_cast<VirtualRegister>(
            visit(ctx->expression())
        );

    emit(Return{value});

    return {};
}


std::any IRGenerator::visitFunctionCall(
    JazykParser::FunctionCallContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol || symbol->kind != semantic::SymbolKind::Procedure) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neznama funkce " + name
        );
    }

    if (symbol->type == semantic::Type::Void) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: funkce nema navratovy typ " + name
        );
    }

    std::vector<VirtualRegister> arguments;

    if (ctx->argumentList() != nullptr) {
        for (auto* expression :
             ctx->argumentList()->expression()) {

            arguments.push_back(
                std::any_cast<VirtualRegister>(visit(expression))
            );
        }
    }

    const VirtualRegister result = allocateRegister(symbol->type);

    emit(Call{
        name,
        std::move(arguments),
        result
    });

    return result;
}

std::any IRGenerator::visitProcedureCall(
    JazykParser::ProcedureCallContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol || symbol->kind != semantic::SymbolKind::Procedure) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neznama procedura " + name
        );
    }

    std::vector<VirtualRegister> arguments;

    if (ctx->argumentList() != nullptr) {
        for (auto* expression :
             ctx->argumentList()->expression()) {

            arguments.push_back(
                std::any_cast<VirtualRegister>(visit(expression))
            );
        }
    }

    emit(Call{
        name,
        std::move(arguments),
        std::nullopt
    });

    return {};
}

std::any IRGenerator::visitReadStatement(
    JazykParser::ReadStatementContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol || symbol->kind != semantic::SymbolKind::Variable) {
        throw std::runtime_error(
            "Interni chyba IR generatoru: neplatny cil vstupu " + name
        );
    }

    emit(ReadInteger{
        SymbolRef{
            symbol->scopeId,
            symbol->name
        }
    });

    return {};
}

std::any IRGenerator::visitWriteStatement(
    JazykParser::WriteStatementContext* ctx
) {
    const VirtualRegister value =
        std::any_cast<VirtualRegister>(visit(ctx->expression()));

    emit(WriteInteger{value});

    return {};
}

} // namespace ir