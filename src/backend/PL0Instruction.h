#pragma once

#include <string>

namespace backend {

enum class PL0OpCode {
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

struct PL0Instruction {
    PL0OpCode opcode;
    int level;
    int argument;
};

std::string toString(const PL0Instruction& instruction);

}