#pragma once

#include <any>
#include <vector>
#include <string>
#include <unordered_map>
#include <cstddef>

#include "JazykBaseVisitor.h"
#include "JazykParser.h"
#include "Instruction.h"
#include "SymbolAddress.h"
#include "../semantic/SemanticAnalyzer.h"

namespace codegen {

class CodeGenerator final : public JazykBaseVisitor {
public:
    explicit CodeGenerator(
        const semantic::SemanticAnalyzer& semanticAnalyzer
    );

    void generate(JazykParser::ProgramContext* program);

    const std::vector<Instruction>& instructions() const;

private:
    struct ProcedureInfo {
        int address;
        int frameSize;
    };
    const semantic::SemanticAnalyzer& semanticAnalyzer_;

    int nextAddress_ = 3;
    int currentFrameAddress_ = 3;
    int writeIntegerArgumentAddress_ = -1;
    int writeIntegerProcedureAddress_ = -1;
    int readIntegerResultAddress_ = -1;
    int readIntegerProcedureAddress_ = -1;


    std::size_t currentProcedureScope_ = 0;

    std::vector<Instruction> instructions_;
    std::vector<std::pair<std::size_t, std::string>> pendingCalls_;
    std::vector<std::size_t> pendingWriteCalls_;
    std::vector<std::size_t> pendingReadCalls_;

    // Adresy proměnných podle jejich scope a názvu.
    std::unordered_map<
        std::size_t,
        std::unordered_map<std::string, SymbolAddress>
    > addresses_;

    std::unordered_map<std::string, ProcedureInfo> procedures_;
    std::unordered_map<std::string, std::size_t> procedureScopes_;
    







    void emit(OpCode opcode, int level, int argument);

    const SymbolAddress* findAddress(
        const std::string& name,
        std::size_t scopeId
    ) const;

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

    std::size_t scopeIdFor(
        antlr4::ParserRuleContext* ctx
    ) const;

    std::any visitConstantDeclaration(
        JazykParser::ConstantDeclarationContext* ctx
    ) override;

    std::any visitProcedureDeclaration(
        JazykParser::ProcedureDeclarationContext* ctx
    ) override;
    
    std::any visitProcedureCall(
        JazykParser::ProcedureCallContext* ctx
    ) override;

    std::any visitWriteStatement(
        JazykParser::WriteStatementContext* ctx
    ) override;

    std::any visitReadStatement(
        JazykParser::ReadStatementContext* ctx
    ) override;

    int allocateFrameSlot();

    void generateIntegerOutput(int valueAddress);

    void generateWriteIntegerProcedure();

    void generateReadIntegerProcedure();
    
};

} // namespace codegen