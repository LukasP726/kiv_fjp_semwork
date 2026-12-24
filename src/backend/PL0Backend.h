#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include "../ir/IRProgram.h"
#include "../codegen/Instruction.h"
#include "../codegen/SymbolAddress.h"

namespace backend {

class PL0Backend {
public:
    std::vector<codegen::Instruction> generate(
        const ir::IRProgram& program
    );

private:
    using Instruction = codegen::Instruction;
    using OpCode = codegen::OpCode;

    struct PendingCall {
        std::size_t instructionIndex;
        std::string procedure;
        int level;
    };

    struct PendingJump {
        std::size_t instructionIndex;
        ir::Label target;
    };

    void emit(OpCode opcode, int level, int argument);

    void prepareProcedure(const ir::IRProcedure& procedure);

    void generateProcedure(const ir::IRProcedure& procedure);

    void patchJumps();

    void patchCalls();
    
    int allocateFrameSlot();

    int registerAddress(ir::VirtualRegister reg) const;

    int variableAddress(const ir::SymbolRef& symbol) const;

    int variableLevel(const ir::SymbolRef& symbol) const;

    std::vector<Instruction> instructions_;

    std::unordered_map<
        ir::VirtualRegister,
        int
    > registerAddresses_;

    std::unordered_map<
        std::size_t,
        std::unordered_map<std::string, codegen::SymbolAddress>
    > variableAddresses_;

    std::unordered_map<std::string, int> procedureAddresses_;

    std::vector<PendingCall> pendingCalls_;

    std::unordered_map<ir::Label, int> labelAddresses_;
    std::vector<PendingJump> pendingJumps_;

    std::size_t currentScopeId_ = 0;
    int currentFrameAddress_ = 3;
};

}