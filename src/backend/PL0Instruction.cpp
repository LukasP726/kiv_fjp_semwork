#include "PL0Instruction.h"

#include <string>

namespace backend {

std::string toString(const PL0Instruction& instruction) {
    std::string opcode;

    switch (instruction.opcode) {
        case PL0OpCode::LIT: opcode = "LIT"; break;
        case PL0OpCode::INT: opcode = "INT"; break;
        case PL0OpCode::OPR: opcode = "OPR"; break;
        case PL0OpCode::JMP: opcode = "JMP"; break;
        case PL0OpCode::JMC: opcode = "JMC"; break;
        case PL0OpCode::LOD: opcode = "LOD"; break;
        case PL0OpCode::STO: opcode = "STO"; break;
        case PL0OpCode::CAL: opcode = "CAL"; break;
        case PL0OpCode::RET: opcode = "RET"; break;
        case PL0OpCode::REA: opcode = "REA"; break;
        case PL0OpCode::WRI: opcode = "WRI"; break;
    }

    return opcode + " "
        + std::to_string(instruction.level) + " "
        + std::to_string(instruction.argument);
}

}