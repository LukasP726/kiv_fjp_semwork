#pragma once

#include "IRLoweringContext.h"

namespace ir {

class IRReadIntegerLowering {
public:
    static void lower(
        IRLoweringContext& context,
        const ReadInteger& instruction
    );
};

}