#pragma once

#include <string>

namespace codegen {

enum class OpCode {
    LIT,
    INT,
    OPR,
    JMP,
    JMC,
    LOD,
    STO,
    CAL,
    RET,
    REA,
    WRI
};

struct Instruction {
    OpCode opcode;
    int level;
    int argument;
};

std::string toString(const Instruction& instruction);

} // namespace codegen
