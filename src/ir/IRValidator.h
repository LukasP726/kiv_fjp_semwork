#pragma once

#include <string>
#include <vector>

#include "IRProgram.h"

namespace ir {

class IRValidator {
public:
    std::vector<std::string> validate(
        const IRProgram& program
    ) const;

private:
void validateProcedure(
    const IRProcedure& procedure,
    const IRProcedure& mainProcedure,
    std::vector<std::string>& errors
) const;
};

} // namespace ir