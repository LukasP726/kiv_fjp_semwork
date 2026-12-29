#pragma once

#include <any>
#include <cstddef>

#include "IRInstruction.h"
#include "IRProgram.h"

#include "JazykBaseVisitor.h"
#include "JazykParser.h"

#include "../semantic/SemanticAnalyzer.h"

namespace ir {

class IRGenerator final : public JazykBaseVisitor {
public:
    explicit IRGenerator(
        const semantic::SemanticAnalyzer& semanticAnalyzer
    );

    IRProgram generate(
        JazykParser::ProgramContext* program
    );

private:
    const semantic::SemanticAnalyzer& semanticAnalyzer_;

    IRProgram program_;
    IRProcedure* currentProcedure_ = nullptr;

    VirtualRegister allocateRegister(semantic::Type type);
    Label allocateLabel();

    void emit(IRInstruction instruction);

    std::size_t scopeIdFor(
        antlr4::ParserRuleContext* ctx
    ) const;

    // Expressions

    std::any visitComparison(
        JazykParser::ComparisonContext* ctx
    ) override;

    std::any visitAdditive(
        JazykParser::AdditiveContext* ctx
    ) override;

    std::any visitMultiplicative(
        JazykParser::MultiplicativeContext* ctx
    ) override;

    std::any visitUnary(
        JazykParser::UnaryContext* ctx
    ) override;

    std::any visitPrimary(
        JazykParser::PrimaryContext* ctx
    ) override;

    std::any visitExpression(
        JazykParser::ExpressionContext* ctx
    ) override;


    std::any visitLogicalAnd(
        JazykParser::LogicalAndContext* ctx
    ) override;

    std::any visitLogicalOr(
        JazykParser::LogicalOrContext* ctx
    ) override;

    std::any visitProgram(
        JazykParser::ProgramContext* ctx
    ) override;

    std::any visitVariableDeclaration(
        JazykParser::VariableDeclarationContext* ctx
    ) override;

    std::any visitConstantDeclaration(
        JazykParser::ConstantDeclarationContext* ctx
    ) override;

    std::any visitAssignment(
        JazykParser::AssignmentContext* ctx
    ) override;

    std::any visitMultipleAssignment(
        JazykParser::MultipleAssignmentContext* ctx
    ) override;

    std::any visitChainedAssignment(
        JazykParser::ChainedAssignmentContext* ctx
    ) override;

    std::any visitIfStatement(
        JazykParser::IfStatementContext* ctx
    ) override;

    std::any visitWhileStatement(
        JazykParser::WhileStatementContext* ctx
    ) override;

    std::any visitForStatement(
        JazykParser::ForStatementContext* ctx
    ) override;

    std::any visitRepeatUntilStatement(
        JazykParser::RepeatUntilStatementContext* ctx
    ) override;

    std::any visitDoWhileStatement(
        JazykParser::DoWhileStatementContext* ctx
    ) override;

    std::any visitSwitchStatement(
        JazykParser::SwitchStatementContext* ctx
    ) override;

    std::any visitProcedureDeclaration(
        JazykParser::ProcedureDeclarationContext* ctx
    ) override;

    std::any visitReturnStatement(
        JazykParser::ReturnStatementContext* ctx
    ) override;

    std::any visitFunctionCall(
        JazykParser::FunctionCallContext* ctx
    ) override;

    std::any visitProcedureCall(
        JazykParser::ProcedureCallContext* ctx
    ) override;

    std::any visitReadStatement(
        JazykParser::ReadStatementContext* ctx
    ) override;

    std::any visitWriteStatement(
        JazykParser::WriteStatementContext* ctx
    ) override;



    };



} // namespace ir