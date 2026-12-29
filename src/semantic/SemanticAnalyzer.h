#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "JazykBaseVisitor.h"
#include "SymbolTable.h"
#include <unordered_map>

namespace semantic {

struct SemanticError {
    std::size_t line;
    std::size_t column;
    std::string message;
};

class SemanticAnalyzer final : public JazykBaseVisitor {
public:
    SemanticAnalyzer();

    std::size_t scopeId(
        antlr4::ParserRuleContext* ctx
    ) const;

    // Spustí sémantickou analýzu celého programu.
    void analyze(JazykParser::ProgramContext* program);

    // Výsledné diagnostiky.
    const std::vector<SemanticError>& errors() const;

    const SymbolTable& symbolTable() const;

    bool hasErrors() const;

    // Návštěvy konstrukcí jazyka.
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

    std::any visitReadStatement(
        JazykParser::ReadStatementContext* ctx
    ) override;

    std::any visitWriteStatement(
        JazykParser::WriteStatementContext* ctx
    ) override;

    std::any visitExpression(
        JazykParser::ExpressionContext* ctx
    ) override;

    std::any visitLogicalOr(
        JazykParser::LogicalOrContext* ctx
    ) override;

    std::any visitLogicalAnd(
        JazykParser::LogicalAndContext* ctx
    ) override;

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


private:
    SymbolTable symbols_;
    std::vector<SemanticError> errors_;
    std::unordered_map<antlr4::ParserRuleContext*,std::size_t> scopeIds_;
    std::vector<Type> procedureReturnTypes_;

    void reportError(
        antlr4::ParserRuleContext* ctx,
        const std::string& message
    );

    Type typeFromContext(
        JazykParser::TypeContext* ctx
    ) const;

    Type expressionType(
        antlr4::ParserRuleContext* ctx
    );

    void analyzeStatementList(
        JazykParser::StatementListContext* ctx,
        ScopeKind scopeKind
    );

    void registerProcedures(
        JazykParser::ProgramContext* ctx
    );

    static bool isInteger(Type type);
    static bool isBoolean(Type type);
    static bool isError(Type type);



};

} // namespace semantic


