#include <cassert>
#include <iostream>
#include <variant>

#include "ir/IRLowering.h"
#include "ir/IRValidator.h"

bool containsWriteInteger(const ir::IRProcedure& procedure) {
    for (const auto& instruction : procedure.instructions) {
        if (std::holds_alternative<ir::WriteInteger>(instruction)) {
            return true;
        }
    }

    return false;
}

std::size_t countWriteCharacter(const ir::IRProcedure& procedure) {
    std::size_t count = 0;

    for (const auto& instruction : procedure.instructions) {
        if (std::holds_alternative<ir::WriteCharacter>(instruction)) {
            ++count;
        }
    }

    return count;
}

void testLowersWriteInteger() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 123},
        ir::WriteInteger{0}
    };

    ir::IRLowering lowering;
    const auto lowered = lowering.lower(program);

    const auto& loweredMain = lowered.mainProcedure();

    assert(!containsWriteInteger(loweredMain));
    assert(countWriteCharacter(loweredMain) > 0);
}

void testPreservesOriginalRegisters() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 123},
        ir::LoadConstant{1, 456},
        ir::WriteInteger{0},
        ir::WriteInteger{1}
    };

    ir::IRLowering lowering;
    const auto lowered = lowering.lower(program);

    const auto& loweredMain = lowered.mainProcedure();

    assert(loweredMain.nextRegister > main.nextRegister);
    assert(loweredMain.registerTypes.size() > main.registerTypes.size());

    assert(loweredMain.registerTypes[0] == semantic::Type::Integer);
    assert(loweredMain.registerTypes[1] == semantic::Type::Integer);

    assert(!containsWriteInteger(loweredMain));
    assert(countWriteCharacter(loweredMain) > 1);
}

void testLowersWriteIntegerInProcedures() {
    ir::IRProgram program;

    auto& procedure = program.addProcedure("printValue", 1);

    procedure.nextRegister = 1;
    procedure.registerTypes = {
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadConstant{0, 42},
        ir::WriteInteger{0},
        ir::Return{}
    };

    ir::IRLowering lowering;
    const auto lowered = lowering.lower(program);

    assert(lowered.procedures().size() == 1);

    const auto& loweredProcedure = lowered.procedures()[0];

    assert(loweredProcedure.name == "printValue");
    assert(loweredProcedure.scopeId == 1);
    assert(!containsWriteInteger(loweredProcedure));
    assert(countWriteCharacter(loweredProcedure) > 0);
}

void testLoweredProgramPassesValidation() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 12345},
        ir::WriteInteger{0},
        ir::Return{}
    };

    ir::IRLowering lowering;
    const auto lowered = lowering.lower(program);

    ir::IRValidator validator;
    const auto errors = validator.validate(lowered);

    assert(errors.empty());
}

void testLoweredProgramWithProcedurePassesValidation() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.instructions = {
        ir::Call{"printValue"},
        ir::Return{}
    };

    auto& procedure = program.addProcedure("printValue", 1);

    procedure.nextRegister = 1;
    procedure.registerTypes = {
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadConstant{0, 42},
        ir::WriteInteger{0},
        ir::Return{}
    };

    ir::IRLowering lowering;
    const auto lowered = lowering.lower(program);

    ir::IRValidator validator;
    const auto errors = validator.validate(lowered);

    assert(errors.empty());
}

int main() {
    testLowersWriteInteger();
    testPreservesOriginalRegisters();
    testLowersWriteIntegerInProcedures();
    testLoweredProgramPassesValidation();
    testLoweredProgramWithProcedurePassesValidation();

    std::cout << "All IR lowering tests passed.\n";

    return 0;
}