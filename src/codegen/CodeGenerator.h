#pragma once

#include <any>
#include <vector>
#include <string>
#include <unordered_map>

#include "JazykBaseVisitor.h"
#include "JazykParser.h"
#include "Instruction.h"
#include "SymbolAddress.h"

namespace codegen {

class CodeGenerator final : public JazykBaseVisitor {
public:
    void generate(JazykParser::ProgramContext* program);

    const std::vector<Instruction>& instructions() const;

private:
    std::vector<Instruction> instructions_;

    void emit(OpCode opcode, int level, int argument);

    std::vector<std::unordered_map<std::string, SymbolAddress>> scopes_;
    int nextAddress_ = 3;
    
    void enterScope();
    void leaveScope();
    
    const SymbolAddress* findAddress(const std::string& name) const;

    std::any visitProgram(
        JazykParser::ProgramContext* ctx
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

    std::any visitLogicalOr(
        JazykParser::LogicalOrContext* ctx
    ) override;
    
    std::any visitLogicalAnd(
        JazykParser::LogicalAndContext* ctx
    ) override;
    
    std::any visitComparison(
        JazykParser::ComparisonContext* ctx
    ) override;

    std::any visitVariableDeclaration(
        JazykParser::VariableDeclarationContext* ctx
    ) override;

    std::any visitAssignment(
        JazykParser::AssignmentContext* ctx
    ) override;

    std::any visitIfStatement(
        JazykParser::IfStatementContext* ctx
    ) override;
    
    std::any visitWhileStatement(
        JazykParser::WhileStatementContext* ctx
    ) override;

};

} // namespace codegen