
// Generated from jazyk/grammar/Jazyk.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "JazykVisitor.h"


/**
 * This class provides an empty implementation of JazykVisitor, which can be
 * extended to create a visitor which only needs to handle a subset of the available methods.
 */
class  JazykBaseVisitor : public JazykVisitor {
public:

  virtual std::any visitProgram(JazykParser::ProgramContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStatement(JazykParser::StatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVariableDeclaration(JazykParser::VariableDeclarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstantDeclaration(JazykParser::ConstantDeclarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitType(JazykParser::TypeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAssignment(JazykParser::AssignmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitChainedAssignment(JazykParser::ChainedAssignmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultipleAssignment(JazykParser::MultipleAssignmentContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIfStatement(JazykParser::IfStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitWhileStatement(JazykParser::WhileStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitForStatement(JazykParser::ForStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRepeatUntilStatement(JazykParser::RepeatUntilStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDoWhileStatement(JazykParser::DoWhileStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSwitchStatement(JazykParser::SwitchStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCaseClause(JazykParser::CaseClauseContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitStatementList(JazykParser::StatementListContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReadStatement(JazykParser::ReadStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitWriteStatement(JazykParser::WriteStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitProcedureDeclaration(JazykParser::ProcedureDeclarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitReturnStatement(JazykParser::ReturnStatementContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParameterList(JazykParser::ParameterListContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParameterDeclaration(JazykParser::ParameterDeclarationContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitProcedureCall(JazykParser::ProcedureCallContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitFunctionCall(JazykParser::FunctionCallContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitArgumentList(JazykParser::ArgumentListContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpression(JazykParser::ExpressionContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLogicalOr(JazykParser::LogicalOrContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitLogicalAnd(JazykParser::LogicalAndContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComparison(JazykParser::ComparisonContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAdditive(JazykParser::AdditiveContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicative(JazykParser::MultiplicativeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnary(JazykParser::UnaryContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrimary(JazykParser::PrimaryContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSeparators(JazykParser::SeparatorsContext *ctx) override {
    return visitChildren(ctx);
  }


};

