#include "Instruction.h"

#include <string>

namespace codegen {

std::string toString(const Instruction& instruction) {
    std::string opcode;

    switch (instruction.opcode) {
        case OpCode::LIT: opcode = "LIT"; break;
        case OpCode::INT: opcode = "INT"; break;
        case OpCode::OPR: opcode = "OPR"; break;
        case OpCode::JMP: opcode = "JMP"; break;
        case OpCode::JMC: opcode = "JMC"; break;
        case OpCode::LOD: opcode = "LOD"; break;
        case OpCode::STO: opcode = "STO"; break;
        case OpCode::CAL: opcode = "CAL"; break;
        case OpCode::RET: opcode = "RET"; break;
        case OpCode::REA: opcode = "REA"; break;
        case OpCode::WRI: opcode = "WRI"; break;
    }

    return opcode + " "
        + std::to_string(instruction.level) + " "
        + std::to_string(instruction.argument);
}

} // namespace codegen
