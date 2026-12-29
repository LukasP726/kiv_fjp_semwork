#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "IRInstruction.h"

namespace ir {

struct IRProcedure {
    std::string name;
    std::size_t scopeId;
    std::vector<SymbolRef> parameters;
    std::vector<semantic::Type> parameterTypes;

    std::vector<IRInstruction> instructions;
    std::vector<semantic::Type> registerTypes;

    VirtualRegister nextRegister = 0;
    Label nextLabel = 0;
    semantic::Type returnType = semantic::Type::Void;
};

class IRProgram {
public:
    IRProcedure& mainProcedure() {
        return mainProcedure_;
    }

    const IRProcedure& mainProcedure() const {
        return mainProcedure_;
    }

    std::vector<IRProcedure>& procedures() {
        return procedures_;
    }

    const std::vector<IRProcedure>& procedures() const {
        return procedures_;
    }

    IRProcedure& addProcedure(
        const std::string& name,
        std::size_t scopeId
    ) {
        procedures_.push_back(IRProcedure{
            name,
            scopeId,
            {},
            {},
            {},
            {},
            0,
            0
        });

        return procedures_.back();
    }

private:
    IRProcedure mainProcedure_{
        "<main>",
        0,
        {},
        {},
        {},
        {},
        0,
        0
    };

    std::vector<IRProcedure> procedures_;
};

} // namespace ir