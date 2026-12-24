#pragma once

#include "IRProgram.h"

namespace ir {

class IRLowering {
public:
    IRProgram lower(const IRProgram& program) const;

private:
    void lowerProcedure(IRProcedure& procedure) const;

    VirtualRegister allocateRegister(
        IRProcedure& procedure,
        semantic::Type type
    ) const;

    Label allocateLabel(IRProcedure& procedure) const;

    void emit(
        IRProcedure& procedure,
        IRInstruction instruction
    ) const;
};

}