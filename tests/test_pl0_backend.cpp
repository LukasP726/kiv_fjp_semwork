#include <cassert>
#include <iostream>
#include <vector>


#include "backend/PL0Backend.h"
#include "ir/IRValidator.h"


void testProcedureMultipleValueParameters() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 10},
        ir::LoadConstant{1, 20},
        ir::Call{"worker", {0, 1}},
        ir::Return{}
    };

    auto& procedure = program.addProcedure("worker", 1);

    procedure.parameters = {
        {1, "x"},
        {1, "y"}
    };

    procedure.nextRegister = 2;
    procedure.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadVariable{0, {1, "x"}},
        ir::LoadVariable{1, {1, "y"}},
        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());

    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);

    bool foundFirstParameter = false;
    bool foundSecondParameter = false;
    bool foundCleanup = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 0 &&
            instruction.argument == -2) {
            foundFirstParameter = true;
        }

        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 0 &&
            instruction.argument == -1) {
            foundSecondParameter = true;
        }

        if (instruction.opcode == backend::PL0OpCode::INT &&
            instruction.argument == -2) {
            foundCleanup = true;
        }
    }

    assert(foundFirstParameter);
    assert(foundSecondParameter);
    assert(foundCleanup);
}

void testProcedureValueParameter() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 42},
        ir::Call{"worker", {0}},
        ir::Return{}
    };

    auto& procedure = program.addProcedure("worker", 1);

    procedure.parameters.push_back({1, "value"});

    procedure.nextRegister = 1;
    procedure.registerTypes = {
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadVariable{0, {1, "value"}},
        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());

    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);

    bool foundArgumentPush = false;
    bool foundParameterLoad = false;
    bool foundArgumentCleanup = false;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& instruction = instructions[i];

        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 0 &&
            instruction.argument == 3) {
            foundArgumentPush = true;
        }

        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 0 &&
            instruction.argument == -1) {
            foundParameterLoad = true;
        }

        if (instruction.opcode == backend::PL0OpCode::INT &&
            instruction.argument == -1) {
            foundArgumentCleanup = true;
        }
    }

    assert(foundArgumentPush);
    assert(foundParameterLoad);
    assert(foundArgumentCleanup);
}


void testDoWhileCondition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.nextLabel = 1;

    main.instructions = {
        ir::LabelDefinition{0},

        ir::LoadConstant{0, true},

        ir::UnaryOperation{
            ir::UnaryOperator::LogicalNot,
            1,
            0
        },

        ir::JumpIfFalse{1, 0},

        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());

    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);

    bool foundLogicalNot = false;
    bool foundConditionalJump = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == backend::PL0OpCode::OPR &&
            instruction.argument == 8) {
            foundLogicalNot = true;
        }

        if (instruction.opcode == backend::PL0OpCode::JMC) {
            foundConditionalJump = true;

            // Zpětný skok musí mířit na začátek cyklu.
            assert(instruction.argument == 1);
        }
    }

    assert(foundLogicalNot);
    assert(foundConditionalJump);
}



void testMultipleAssignment() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 4;
    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::DeclareVariable{
            {0, "x"},
            semantic::Type::Integer
        },
        ir::DeclareVariable{
            {0, "y"},
            semantic::Type::Integer
        },

        ir::LoadConstant{0, 1LL},
        ir::StoreVariable{{0, "x"}, 0},

        ir::LoadConstant{1, 2LL},
        ir::StoreVariable{{0, "y"}, 1},

        // Nejprve načteme obě původní hodnoty.
        ir::LoadVariable{2, {0, "y"}},
        ir::LoadVariable{3, {0, "x"}},

        // Teprve potom provedeme oba zápisy.
        ir::StoreVariable{{0, "x"}, 2},
        ir::StoreVariable{{0, "y"}, 3},

        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());

    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);

    // Najdeme poslední čtyři dvojice LOD/STO.
    std::vector<backend::PL0Instruction> operations;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        if (instructions[i].opcode == backend::PL0OpCode::LOD ||
            instructions[i].opcode == backend::PL0OpCode::STO) {
            operations.push_back(instructions[i]);
        }
    }

    assert(operations.size() == 12);

    // První dvě dvojice odpovídají inicializaci x a y.
    // Následující čtyři dvojice odpovídají násobnému přiřazení.
    assert(operations[4].opcode == backend::PL0OpCode::LOD);
    assert(operations[5].opcode == backend::PL0OpCode::STO);

    assert(operations[6].opcode == backend::PL0OpCode::LOD);
    assert(operations[7].opcode == backend::PL0OpCode::STO);

    assert(operations[8].opcode == backend::PL0OpCode::LOD);
    assert(operations[9].opcode == backend::PL0OpCode::STO);

    assert(operations[10].opcode == backend::PL0OpCode::LOD);
    assert(operations[11].opcode == backend::PL0OpCode::STO);
}


void testCharacterIO() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::ReadCharacter{0},
        ir::WriteCharacter{0},
        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());

    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);

    assert(instructions.size() == 6);

    assert(instructions[0].opcode == backend::PL0OpCode::INT);

    assert(instructions[1].opcode == backend::PL0OpCode::REA);
    assert(instructions[1].level == 0);
    assert(instructions[1].argument == 0);

    assert(instructions[2].opcode == backend::PL0OpCode::STO);
    assert(instructions[2].level == 0);
    assert(instructions[2].argument == 3);

    assert(instructions[3].opcode == backend::PL0OpCode::LOD);
    assert(instructions[3].level == 0);
    assert(instructions[3].argument == 3);

    assert(instructions[4].opcode == backend::PL0OpCode::WRI);
    assert(instructions[4].level == 0);
    assert(instructions[4].argument == 0);

    assert(instructions[5].opcode == backend::PL0OpCode::RET);
}

int main() {
    testCharacterIO();
    testMultipleAssignment();
    testDoWhileCondition();
    testProcedureValueParameter();
    testProcedureMultipleValueParameters();


    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 5;
    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.nextLabel = 3;

    main.instructions.push_back(
        ir::DeclareVariable{
            {0, "global"},
            semantic::Type::Integer
        }
    );

    main.instructions.push_back(
        ir::Call{"worker"}
    );

    ir::IRProcedure procedure;
    procedure.name = "worker";
    procedure.scopeId = 1;

    procedure.nextRegister = 1;
    procedure.registerTypes = {
        semantic::Type::Integer
    };

    procedure.instructions.push_back(
        ir::LoadVariable{
            0,
            {0, "global"}
        }
    );

    procedure.instructions.push_back(
        ir::StoreVariable{
            {0, "global"},
            0
        }
    );

    procedure.instructions.push_back(
        ir::DeclareVariable{
            {1, "local"},
            semantic::Type::Integer
        }
    );

    procedure.instructions.push_back(
        ir::LoadVariable{
            0,
            {1, "local"}
        }
    );

    procedure.instructions.push_back(
        ir::StoreVariable{
            {1, "local"},
            0
        }
    );

    procedure.instructions.push_back(
        ir::Call{"worker2"}
    );

    procedure.instructions.push_back(
        ir::Return{}
    );

    ir::IRProcedure procedure2;
    procedure2.name = "worker2";
    procedure2.scopeId = 2;

    procedure2.instructions.push_back(
        ir::Return{}
    );

    program.procedures().push_back(procedure);
    program.procedures().push_back(procedure2);;

    main.instructions.push_back(
        ir::LoadConstant{0, true}
    );

    main.instructions.push_back(
        ir::JumpIfFalse{0, 1}
    );

    main.instructions.push_back(
        ir::LoadConstant{1, true}
    );

    main.instructions.push_back(
        ir::JumpIfFalse{1, 1}
    );

    main.instructions.push_back(
        ir::LabelDefinition{0}
    );

    main.instructions.push_back(
        ir::LoadConstant{2, true}
    );

    main.instructions.push_back(
        ir::Jump{2}
    );

    main.instructions.push_back(
        ir::LabelDefinition{1}
    );

    main.instructions.push_back(
        ir::LoadConstant{3, false}
    );

    main.instructions.push_back(
        ir::Jump{2}
    );

    main.instructions.push_back(
        ir::LabelDefinition{2}
    );

    main.instructions.push_back(
        ir::Phi{
            4,
            {
                {0, 2},
                {1, 3}
            }
        }
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);
    
    if (!errors.empty()) {
        for (const auto& error : errors) {
            std::cerr << error << '\n';
        }
    }
    
    assert(errors.empty());
    
    backend::PL0Backend backend;
    const auto instructions = backend.generate(program);


    int callCount = 0;
    bool foundMainCall = false;
    bool foundProcedureCall = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode != backend::PL0OpCode::CAL) {
            continue;
        }

        ++callCount;

        assert(instruction.argument >= 0);
        assert(
            static_cast<std::size_t>(instruction.argument + 1)
            < instructions.size()
        );

        assert(
            instructions[instruction.argument].opcode
            == backend::PL0OpCode::INT
        );

        if (instruction.level == 0) {
            foundMainCall = true;
        } else if (instruction.level == 1) {
            foundProcedureCall = true;
        }
    }

    assert(callCount == 2);
    assert(foundMainCall);
    assert(foundProcedureCall);

    // Ověříme alokaci rámců hlavního programu a procedur.
    assert(instructions[0].opcode == backend::PL0OpCode::INT);
    assert(instructions[0].argument > 3);

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        if (instructions[i].opcode != backend::PL0OpCode::CAL) {
            continue;
        }

        const std::size_t procedureEntry =
            static_cast<std::size_t>(instructions[i].argument);

        assert(procedureEntry + 1 < instructions.size());
        assert(
            instructions[procedureEntry].opcode
            == backend::PL0OpCode::INT
        );

        assert(instructions[procedureEntry].argument >= 3);
    }

    bool foundGlobalLoad = false;
    bool foundGlobalStore = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 1) {
            foundGlobalLoad = true;
        }

        if (instruction.opcode == backend::PL0OpCode::STO &&
            instruction.level == 1) {
            foundGlobalStore = true;
        }
    }

    assert(foundGlobalLoad);
    assert(foundGlobalStore);

    bool foundLocalLoad = false;
    bool foundLocalStore = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == backend::PL0OpCode::LOD &&
            instruction.level == 0 &&
            instruction.argument > 0) {
            foundLocalLoad = true;
        }

        if (instruction.opcode == backend::PL0OpCode::STO &&
            instruction.level == 0 &&
            instruction.argument > 0) {
            foundLocalStore = true;
        }
    }

    assert(foundLocalLoad);
    assert(foundLocalStore);

    // Ověříme, že Phi byla odstraněna a převedena
    // na přesuny hodnot před příslušnými skoky.
    for (const auto& instruction : instructions) {
        assert(instruction.opcode != backend::PL0OpCode::NOP);
    }

    bool foundTrueCopy = false;
    bool foundFalseCopy = false;

    for (std::size_t i = 0; i + 1 < instructions.size(); ++i) {
        if (instructions[i].opcode != backend::PL0OpCode::LOD ||
            instructions[i + 1].opcode != backend::PL0OpCode::STO) {
            continue;
        }

        if (instructions[i].argument == 6 &&
            instructions[i + 1].argument == 3) {
            foundTrueCopy = true;
        }

        if (instructions[i].argument == 6 &&
            instructions[i + 1].argument == 3) {
            foundFalseCopy = true;
        }
    }

    assert(foundTrueCopy);
    assert(foundFalseCopy);

    std::cout << "PL0 backend phi test passed.\n";
    return 0;
}


