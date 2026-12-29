#include <cassert>
#include <iostream>

#include "ir/IRValidator.h"


void testAcceptsRegisterDefinedInDominatingBlock() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 3;

    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, 42},
        ir::Jump{1},

        ir::LabelDefinition{1},
        ir::Jump{2},

        ir::LabelDefinition{2},
        ir::WriteInteger{0}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testAcceptsDefinitionAfterUseInInstructionOrder() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 3;

    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::Jump{2},

        // Textově předchází definici, ale CFG vede nejprve do bloku 2.
        ir::LabelDefinition{1},
        ir::WriteInteger{0},
        ir::Return{},

        // Definice registru je v dominujícím bloku.
        ir::LabelDefinition{2},
        ir::LoadConstant{0, 42},
        ir::Jump{1}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testAcceptsUnreachableBlockWithoutInvalidReferences() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::Return{},

        // Nedosažitelný blok.
        ir::LabelDefinition{1},
        ir::LoadConstant{0, 42}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testRejectsRegisterDefinedInUnreachableBlock() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 3;

    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::Jump{2},

        // Nedosažitelný blok obsahující definici.
        ir::LabelDefinition{1},
        ir::LoadConstant{0, 42},
        ir::Jump{2},

        // Dosažitelný blok používající registr.
        ir::LabelDefinition{2},
        ir::WriteInteger{0}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testAcceptsEmptyProcedure() {
    ir::IRProgram program;

    program.addProcedure("empty", 1);

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testAcceptsValidProgram() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes.push_back(semantic::Type::Integer);

    main.instructions.push_back(
        ir::LoadConstant{0, 42}
    );

    main.instructions.push_back(
        ir::WriteInteger{0}
    );

    ir::IRValidator validator;

    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testRejectsDuplicateRegisterDefinition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LoadConstant{0, 10},
        ir::LoadConstant{0, 20}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsRegisterUsedBeforeDefinition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Integer
    };

    main.instructions = {
        ir::WriteInteger{0},
        ir::LoadConstant{0, 42}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidRegister() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.instructions.push_back(
        ir::WriteInteger{999}
    );

    ir::IRValidator validator;

    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testAcceptsValidPhi() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 3;
    main.nextLabel = 3;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    // Větev true.
    main.instructions.push_back(ir::LabelDefinition{0});
    main.instructions.push_back(ir::LoadConstant{1, true});
    main.instructions.push_back(ir::Jump{2});

    // Větev false.
    main.instructions.push_back(ir::LabelDefinition{1});
    main.instructions.push_back(ir::LoadConstant{2, false});
    main.instructions.push_back(ir::Jump{2});

    // Sloučení větví.
    main.instructions.push_back(ir::LabelDefinition{2});
    main.instructions.push_back(
        ir::Phi{
            0,
            {
                {0, 1},
                {1, 2}
            }
        }
    );

    main.instructions.push_back(ir::WriteInteger{0});

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testRejectsUndefinedPhiRegister() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::Jump{1},

        ir::LabelDefinition{1},
        ir::Phi{
            1,
            {
                {0, 1}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidPhiRegister() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Boolean
    };

    main.instructions.push_back(ir::LabelDefinition{0});
    main.instructions.push_back(ir::LabelDefinition{1});

    main.instructions.push_back(
        ir::Phi{
            0,
            {
                {0, 999}
            }
        }
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsUndefinedPhiLabel() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.nextLabel = 1;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.instructions.push_back(
        ir::LabelDefinition{0}
    );

    main.instructions.push_back(
        ir::LoadConstant{1, true}
    );

    main.instructions.push_back(
        ir::Phi{
            0,
            {
                {999, 1}
            }
        }
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiWithMismatchedTypes() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 3;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Boolean, // result
        semantic::Type::Boolean, // first incoming
        semantic::Type::Integer  // second incoming
    };

    main.instructions.push_back(ir::LabelDefinition{0});
    main.instructions.push_back(ir::LoadConstant{1, true});
    main.instructions.push_back(ir::Jump{1});

    main.instructions.push_back(ir::LabelDefinition{1});
    main.instructions.push_back(ir::LoadConstant{2, 42});

    main.instructions.push_back(
        ir::Phi{0, {{0, 1}, {1, 2}}}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsNonBooleanJumpCondition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.nextLabel = 1;
    main.registerTypes = {semantic::Type::Integer};

    main.instructions.push_back(ir::LoadConstant{0, 42});
    main.instructions.push_back(ir::JumpIfFalse{0, 0});
    main.instructions.push_back(ir::LabelDefinition{0});

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsBooleanWriteValue() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {semantic::Type::Boolean};

    main.instructions.push_back(ir::LoadConstant{0, true});
    main.instructions.push_back(ir::WriteInteger{0});

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidArithmeticOperandType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 3;

    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Boolean,
        semantic::Type::Integer
    };

    main.instructions.push_back(ir::LoadConstant{0, 42});
    main.instructions.push_back(ir::LoadConstant{1, true});

    main.instructions.push_back(ir::BinaryOperation{
        ir::BinaryOperator::Add,
        2,
        0,
        1
    });

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidUnaryOperandType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;

    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Boolean
    };

    main.instructions.push_back(ir::LoadConstant{0, 42});

    main.instructions.push_back(ir::UnaryOperation{
        ir::UnaryOperator::LogicalNot,
        1,
        0
    });

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsCopyValueWithMismatchedTypes() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;

    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Boolean
    };

    main.instructions.push_back(ir::LoadConstant{0, 42});
    main.instructions.push_back(ir::CopyValue{1, 0});

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsLoadConstantWithMismatchedType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Boolean
    };

    main.instructions.push_back(ir::LoadConstant{0, 42});

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsCallToUndefinedProcedure() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.instructions.push_back(
        ir::Call{"nonexistent"}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsDuplicateProcedureDefinitions() {
    ir::IRProgram program;

    program.addProcedure("foo", 1);
    program.addProcedure("foo", 2);

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsStoreVariableWithMismatchedType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    const ir::SymbolRef symbol{1, "x"};

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Boolean
    };

    main.instructions.push_back(
        ir::DeclareVariable{symbol, semantic::Type::Integer}
    );

    main.instructions.push_back(
        ir::LoadConstant{0, true}
    );

    main.instructions.push_back(
        ir::StoreVariable{symbol, 0}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsLoadVariableWithMismatchedType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    const ir::SymbolRef symbol{1, "x"};

    main.nextRegister = 1;
    main.registerTypes = {
        semantic::Type::Boolean
    };

    main.instructions.push_back(
        ir::DeclareVariable{symbol, semantic::Type::Integer}
    );

    main.instructions.push_back(
        ir::LoadVariable{0, symbol}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsReadIntegerWithBooleanTarget() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    const ir::SymbolRef symbol{1, "flag"};

    main.instructions.push_back(
        ir::DeclareVariable{symbol, semantic::Type::Boolean}
    );

    main.instructions.push_back(
        ir::ReadInteger{symbol}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsProcedureAccessToMainLocalVariable() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();

    // Proměnná je deklarována v lokálním scope hlavního programu,
    // nikoliv v jeho globálním scope.
    const ir::SymbolRef localVariable{2, "local"};

    main.instructions.push_back(
        ir::DeclareVariable{
            localVariable,
            semantic::Type::Integer
        }
    );

    auto& procedure = program.addProcedure("foo", 1);

    procedure.nextRegister = 1;
    procedure.registerTypes = {
        semantic::Type::Integer
    };

    procedure.instructions.push_back(
        ir::LoadVariable{
            0,
            localVariable
        }
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsDuplicateVariableDeclarations() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    const ir::SymbolRef symbol{1, "x"};

    main.instructions.push_back(
        ir::DeclareVariable{symbol, semantic::Type::Integer}
    );

    main.instructions.push_back(
        ir::DeclareVariable{symbol, semantic::Type::Integer}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsVariableWithInvalidType() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.instructions.push_back(
        ir::DeclareVariable{
            {1, "x"},
            semantic::Type::Void
        }
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiWithNonPredecessorLabel() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 3;
    main.nextLabel = 4;
    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::Jump{2},

        ir::LabelDefinition{1},
        ir::LoadConstant{1, false},
        ir::Jump{2},

        ir::LabelDefinition{3},
        ir::Return{},

        ir::LabelDefinition{2},
        ir::Phi{
            2,
            {
                {0, 0},
                {1, 1},
                {3, 0}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiWithMissingPredecessor() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 3;
    main.nextLabel = 3;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::Jump{2},

        ir::LabelDefinition{1},
        ir::LoadConstant{1, false},
        ir::Jump{2},

        ir::LabelDefinition{2},
        ir::Phi{
            2,
            {
                {0, 0}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiWithDuplicatePredecessor() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::Jump{1},

        ir::LabelDefinition{1},
        ir::Phi{
            1,
            {
                {0, 0},
                {0, 0}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiAfterNonPhiInstruction() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 3;
    main.nextLabel = 2;

    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, 10},
        ir::Jump{1},

        ir::LabelDefinition{1},
        ir::LoadConstant{1, 20},
        ir::Phi{
            2,
            {
                {0, 0}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsRegisterUseWithoutDominatingDefinition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 2;
    main.nextLabel = 4;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::JumpIfFalse{0, 2},

        // První větev: definuje registr 1.
        ir::LabelDefinition{1},
        ir::LoadConstant{1, 42},
        ir::Jump{3},

        // Druhá větev: registr 1 nedefinuje.
        ir::LabelDefinition{2},
        ir::Jump{3},

        // Obě větve se spojí.
        ir::LabelDefinition{3},
        ir::WriteInteger{1}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiInputDefinedInUnreachableBlock() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 4;
    main.nextLabel = 5;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::JumpIfFalse{0, 2},

        // První dosažitelná větev.
        ir::LabelDefinition{1},
        ir::Jump{3},

        // Druhá dosažitelná větev.
        ir::LabelDefinition{2},
        ir::LoadConstant{2, 10},
        ir::Jump{3},

        // Slučovací blok.
        ir::LabelDefinition{3},
        ir::Phi{
            3,
            {
                {1, 1},
                {2, 2}
            }
        },

        // Nedosažitelná definice registru 1.
        ir::LabelDefinition{4},
        ir::LoadConstant{1, 42}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsPhiInputWithoutDominatingDefinition() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 4;
    main.nextLabel = 4;

    main.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, true},
        ir::JumpIfFalse{0, 2},

        // První větev definuje registr 1.
        ir::LabelDefinition{1},
        ir::LoadConstant{1, 42},
        ir::Jump{3},

        // Druhá větev definuje registr 2.
        ir::LabelDefinition{2},
        ir::LoadConstant{2, 10},
        ir::Jump{3},

        // Slučovací blok.
        ir::LabelDefinition{3},
        ir::Phi{
            3,
            {
                {1, 2},
                {2, 1}
            }
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testAcceptsPhiWithLoopBackEdge() {
    ir::IRProgram program;
    auto& main = program.mainProcedure();

    main.nextRegister = 4;
    main.nextLabel = 4;

    main.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Boolean
    };

    main.instructions = {
        ir::LabelDefinition{0},
        ir::LoadConstant{0, 0LL},
        ir::Jump{1},

        ir::LabelDefinition{1},
        ir::Phi{
            1,
            {
                {0, 0},
                {2, 2}
            }
        },
        ir::LoadConstant{3, false},
        ir::JumpIfFalse{3, 3},

        ir::LabelDefinition{2},
        ir::LoadConstant{2, 1LL},
        ir::Jump{1},

        ir::LabelDefinition{3},
        ir::Return{}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testRejectsPhiWithEmptyIncomingFromPredecessors() {
    ir::IRProgram program;
    auto& procedure = program.mainProcedure();

    const auto value = static_cast<ir::VirtualRegister>(0);
    const auto result = static_cast<ir::VirtualRegister>(1);
    
    procedure.nextRegister = 2;
    procedure.registerTypes = {
        semantic::Type::Boolean,
        semantic::Type::Boolean
    };

    const auto entry = static_cast<ir::Label>(0);
    const auto merge = static_cast<ir::Label>(1);

    procedure.nextLabel = 2;

    procedure.instructions = {
        ir::LoadConstant{value, true},
        ir::Jump{merge},
        ir::LabelDefinition{merge},
        ir::Phi{result, {}}
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidBinaryOperator() {
    ir::IRProgram program;
    auto& procedure = program.mainProcedure();

    procedure.nextRegister = 3;
    procedure.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadConstant{0, 10LL},
        ir::LoadConstant{1, 20LL},
        ir::BinaryOperation{
            static_cast<ir::BinaryOperator>(255),
            2,
            0,
            1
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsInvalidUnaryOperator() {
    ir::IRProgram program;
    auto& procedure = program.mainProcedure();

    procedure.nextRegister = 2;
    procedure.registerTypes = {
        semantic::Type::Integer,
        semantic::Type::Integer
    };

    procedure.instructions = {
        ir::LoadConstant{0, 10LL},
        ir::UnaryOperation{
            static_cast<ir::UnaryOperator>(255),
            1,
            0
        }
    };

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejcetsProcedureWithReservedMainName() {
    ir::IRProgram program;

    program.addProcedure("<main>", 1);

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsProcedureWithEmptyName() {
    ir::IRProgram program;

    program.addProcedure("", 1);

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}


void testAcceptsCallWithValidArgument() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();
    main.nextRegister = 1;
    main.registerTypes.push_back(semantic::Type::Integer);

    main.instructions.push_back(
        ir::LoadConstant{0, 42}
    );

    auto& procedure = program.addProcedure("printValue", 1);

    main.instructions.push_back(
        ir::Call{"printValue", {0}}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(errors.empty());
}

void testRejectsCallWithUndefinedArgumentRegister() {
    ir::IRProgram program;

    auto& procedure = program.addProcedure("printValue", 1);

    program.mainProcedure().instructions.push_back(
        ir::Call{"printValue", {0}}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

void testRejectsCallWithOutOfRangeArgumentRegister() {
    ir::IRProgram program;

    auto& main = program.mainProcedure();
    main.nextRegister = 1;
    main.registerTypes.push_back(semantic::Type::Integer);

    auto& procedure = program.addProcedure("printValue", 1);

    main.instructions.push_back(
        ir::LoadConstant{0, 42}
    );

    main.instructions.push_back(
        ir::Call{"printValue", {1}}
    );

    ir::IRValidator validator;
    const auto errors = validator.validate(program);

    assert(!errors.empty());
}

int main() {
    testAcceptsRegisterDefinedInDominatingBlock();
    testAcceptsDefinitionAfterUseInInstructionOrder();
    testAcceptsUnreachableBlockWithoutInvalidReferences();
    testRejectsRegisterDefinedInUnreachableBlock();
    testAcceptsEmptyProcedure();
    testAcceptsValidProgram();
    testAcceptsCallWithValidArgument();
    testRejectsCallWithUndefinedArgumentRegister();
    testRejectsCallWithOutOfRangeArgumentRegister();
    testRejectsDuplicateRegisterDefinition();
    testRejectsRegisterUsedBeforeDefinition();
    testRejectsInvalidRegister();
    testAcceptsValidPhi();
    testRejectsInvalidPhiRegister();
    testRejectsUndefinedPhiRegister();
    testRejectsUndefinedPhiLabel();
    testRejectsPhiWithMismatchedTypes();
    testRejectsNonBooleanJumpCondition();
    testRejectsBooleanWriteValue();
    testRejectsInvalidArithmeticOperandType();
    testRejectsInvalidUnaryOperandType();
    testRejectsInvalidBinaryOperator();
    testRejectsInvalidUnaryOperator();
    testRejectsCopyValueWithMismatchedTypes();
    testRejectsLoadConstantWithMismatchedType();
    testRejectsCallToUndefinedProcedure();
    testRejectsDuplicateProcedureDefinitions();
    testRejectsStoreVariableWithMismatchedType();
    testRejectsLoadVariableWithMismatchedType();
    testRejectsReadIntegerWithBooleanTarget();
    testRejectsProcedureAccessToMainLocalVariable();
    testRejectsDuplicateVariableDeclarations();
    testRejectsVariableWithInvalidType();
    testRejectsPhiWithNonPredecessorLabel();
    testRejectsPhiWithMissingPredecessor();
    testRejectsPhiWithDuplicatePredecessor();
    testRejectsPhiWithEmptyIncomingFromPredecessors();
    testRejectsPhiAfterNonPhiInstruction();
    testRejectsRegisterUseWithoutDominatingDefinition();
    testRejectsPhiInputWithoutDominatingDefinition();
    testRejectsPhiInputDefinedInUnreachableBlock();
    testAcceptsPhiWithLoopBackEdge();
    testRejcetsProcedureWithReservedMainName();
    testRejectsProcedureWithEmptyName();

    std::cout << "All IR validator tests passed.\n";

    return 0;
}