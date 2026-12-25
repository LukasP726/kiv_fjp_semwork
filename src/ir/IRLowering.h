#pragma once

#include "IRProgram.h"

namespace ir {

class IRLowering {
public:
    IRProgram lower(const IRProgram& program) const;

private:
    void lowerProcedure(IRProcedure& procedure) const;
};

}