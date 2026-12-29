
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "JazykParser.h"



/**
 * This class defines an abstract visitor for a parse tree
 * produced by JazykParser.
 */
class  JazykVisitor : public antlr4::tree::AbstractParseTreeVisitor {
public:

  /**
   * Visit parse trees produced by JazykParser.
   */
    virtual std::any visitProgram(JazykParser::ProgramContext *context) = 0;

    virtual std::any visitStatement(JazykParser::StatementContext *context) = 0;

    virtual std::any visitVariableDeclaration(JazykParser::VariableDeclarationContext *context) = 0;

    virtual std::any visitConstantDeclaration(JazykParser::ConstantDeclarationContext *context) = 0;

    virtual std::any visitType(JazykParser::TypeContext *context) = 0;

    virtual std::any visitAssignment(JazykParser::AssignmentContext *context) = 0;

    virtual std::any visitChainedAssignment(JazykParser::ChainedAssignmentContext *context) = 0;

    virtual std::any visitMultipleAssignment(JazykParser::MultipleAssignmentContext *context) = 0;

    virtual std::any visitIfStatement(JazykParser::IfStatementContext *context) = 0;

    virtual std::any visitWhileStatement(JazykParser::WhileStatementContext *context) = 0;

    virtual std::any visitForStatement(JazykParser::ForStatementContext *context) = 0;

    virtual std::any visitRepeatUntilStatement(JazykParser::RepeatUntilStatementContext *context) = 0;

    virtual std::any visitDoWhileStatement(JazykParser::DoWhileStatementContext *context) = 0;

    virtual std::any visitSwitchStatement(JazykParser::SwitchStatementContext *context) = 0;

    virtual std::any visitCaseClause(JazykParser::CaseClauseContext *context) = 0;

    virtual std::any visitStatementList(JazykParser::StatementListContext *context) = 0;

    virtual std::any visitReadStatement(JazykParser::ReadStatementContext *context) = 0;

    virtual std::any visitWriteStatement(JazykParser::WriteStatementContext *context) = 0;

    virtual std::any visitProcedureDeclaration(JazykParser::ProcedureDeclarationContext *context) = 0;

    virtual std::any visitReturnStatement(JazykParser::ReturnStatementContext *context) = 0;

    virtual std::any visitParameterList(JazykParser::ParameterListContext *context) = 0;

    virtual std::any visitParameterDeclaration(JazykParser::ParameterDeclarationContext *context) = 0;

    virtual std::any visitProcedureCall(JazykParser::ProcedureCallContext *context) = 0;

    virtual std::any visitFunctionCall(JazykParser::FunctionCallContext *context) = 0;

    virtual std::any visitArgumentList(JazykParser::ArgumentListContext *context) = 0;

    virtual std::any visitExpression(JazykParser::ExpressionContext *context) = 0;

    virtual std::any visitLogicalOr(JazykParser::LogicalOrContext *context) = 0;

    virtual std::any visitLogicalAnd(JazykParser::LogicalAndContext *context) = 0;

    virtual std::any visitComparison(JazykParser::ComparisonContext *context) = 0;

    virtual std::any visitAdditive(JazykParser::AdditiveContext *context) = 0;

    virtual std::any visitMultiplicative(JazykParser::MultiplicativeContext *context) = 0;

    virtual std::any visitUnary(JazykParser::UnaryContext *context) = 0;

    virtual std::any visitPrimary(JazykParser::PrimaryContext *context) = 0;

    virtual std::any visitSeparators(JazykParser::SeparatorsContext *context) = 0;


};

