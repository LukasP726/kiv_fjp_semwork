#include "IRGenerator.h"

#include <stdexcept>
#include <string>
#include <limits>

namespace ir {

IRGenerator::IRGenerator(
    const semantic::SemanticAnalyzer& semanticAnalyzer
)
    : semanticAnalyzer_(semanticAnalyzer) {
}

IRProgram IRGenerator::generate(
    JazykParser::ProgramContext* program
) {
    program_ = IRProgram{};
    currentProcedure_ = &program_.mainProcedure();

    visit(program);

    currentProcedure_ = nullptr;

    return std::move(program_);
}

VirtualRegister IRGenerator::allocateRegister() {
    return currentProcedure_->nextRegister++;
}

Label IRGenerator::allocateLabel() {
    return currentProcedure_->nextLabel++;
}

void IRGenerator::emit(IRInstruction instruction) {
    currentProcedure_->instructions.push_back(
        std::move(instruction)
    );
}

std::size_t IRGenerator::scopeIdFor(
    antlr4::ParserRuleContext* ctx
) const {
    return semanticAnalyzer_.scopeId(ctx);
}

std::any IRGenerator::visitExpression(
    JazykParser::ExpressionContext* ctx
) {
    return visit(ctx->logicalOr());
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
            allocateRegister();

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
            allocateRegister();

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

        const VirtualRegister result = allocateRegister();
        emit(LoadConstant{result, value});

        return result;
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

            const VirtualRegister result = allocateRegister();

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
            const VirtualRegister result = allocateRegister();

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
        const VirtualRegister result = allocateRegister();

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

        const VirtualRegister result = allocateRegister();

        emit(LoadConstant{
            result,
            static_cast<long long>(std::numeric_limits<int>::min())
        });

        return result;
    }

    const VirtualRegister operand =
        std::any_cast<VirtualRegister>(visit(ctx->unary()));

    const VirtualRegister result = allocateRegister();

    if (ctx->MINUS()) {
        emit(UnaryOperation{
            UnaryOperator::Negate,
            result,
            operand
        });
    } else if (ctx->NE()) {
        emit(UnaryOperation{
            UnaryOperator::LogicalNot,
            result,
            operand
        });
    }

    return result;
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

    const VirtualRegister result = allocateRegister();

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

    const VirtualRegister result = allocateRegister();

    const Label falseLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    for (auto* operand : operands) {
        const VirtualRegister value =
            std::any_cast<VirtualRegister>(visit(operand));

        emit(JumpIfFalse{
            value,
            falseLabel
        });
    }

    emit(LoadConstant{result, true});
    emit(Jump{endLabel});

    emit(LabelDefinition{falseLabel});
    emit(LoadConstant{result, false});

    emit(LabelDefinition{endLabel});

    return result;
}

std::any IRGenerator::visitLogicalOr(
    JazykParser::LogicalOrContext* ctx
) {
    auto operands = ctx->logicalAnd();

    if (operands.size() == 1) {
        return visit(operands[0]);
    }

    const VirtualRegister result = allocateRegister();

    const Label trueLabel = allocateLabel();
    const Label endLabel = allocateLabel();

    for (auto* operand : operands) {
        const VirtualRegister value =
            std::any_cast<VirtualRegister>(visit(operand));

        const Label nextOperand = allocateLabel();

        emit(JumpIfFalse{value, nextOperand});
        emit(Jump{trueLabel});
        emit(LabelDefinition{nextOperand});
    }

    emit(LoadConstant{result, false});
    emit(Jump{endLabel});

    emit(LabelDefinition{trueLabel});
    emit(LoadConstant{result, true});

    emit(LabelDefinition{endLabel});

    return result;
}

std::any IRGenerator::visitProgram(
    JazykParser::ProgramContext* ctx
) {
    for (auto* procedure : ctx->procedureDeclaration()) {
        visit(procedure);
    }

    currentProcedure_ = &program_.mainProcedure();

    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    return {};
}

std::any IRGenerator::visitVariableDeclaration(
    JazykParser::VariableDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();
    const std::size_t scopeId = scopeIdFor(ctx);

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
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

    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    emit(Return{});

    currentProcedure_ = previousProcedure;

    return {};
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

    emit(Call{name});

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