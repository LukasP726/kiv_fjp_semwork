#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <variant>
#include <unordered_set>
#include <unordered_map>
#include <type_traits>
#include <cstdint>
#include <limits>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"

#include "semantic/SemanticAnalyzer.h"
#include "ir/IRGenerator.h"
#include "ir/IRProgram.h"
#include "ir/IRInstruction.h"
#include "ir/IRValidator.h"

struct CompilationResult {
    std::unique_ptr<antlr4::ANTLRInputStream> input;
    std::unique_ptr<JazykLexer> lexer;
    std::unique_ptr<antlr4::CommonTokenStream> tokens;
    std::unique_ptr<JazykParser> parser;
    std::unique_ptr<semantic::SemanticAnalyzer> analyzer;

    ir::IRProgram irProgram;

    const std::vector<ir::IRInstruction>& instructions() const {
        return irProgram.mainProcedure().instructions;
    }
};

CompilationResult compile(const std::string& source) {
    CompilationResult result;

    result.input = std::make_unique<antlr4::ANTLRInputStream>(source);
    result.lexer = std::make_unique<JazykLexer>(result.input.get());
    result.tokens = std::make_unique<antlr4::CommonTokenStream>(
        result.lexer.get()
    );
    result.parser = std::make_unique<JazykParser>(result.tokens.get());

    JazykParser::ProgramContext* tree = result.parser->program();

    if (result.parser->getNumberOfSyntaxErrors() > 0) {
        throw std::runtime_error("Syntakticka chyba.");
    }

    result.analyzer =
        std::make_unique<semantic::SemanticAnalyzer>();

    result.analyzer->analyze(tree);

    if (result.analyzer->hasErrors()) {
        throw std::runtime_error("Sémanticka chyba.");
    }

    ir::IRGenerator generator(*result.analyzer);
    result.irProgram = generator.generate(tree);
    
    ir::IRValidator validator;
    const auto errors = validator.validate(result.irProgram);
    
    if (!errors.empty()) {
        std::string message = "Generated IR is invalid:";
    
        for (const auto& error : errors) {
            message += "\n- " + error;
        }
    
        throw std::runtime_error(message);
    }
    
    return result;
}

void testArithmeticExpression() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "x je x plus 5\n"
    );

    const auto& instructions = result.instructions();

    assert(instructions.size() == 7);

    // DeclareVariable(x, Integer)
    const auto* declaration =
        std::get_if<ir::DeclareVariable>(&instructions[0]);

    assert(declaration != nullptr);
    assert(declaration->symbol.name == "x");

    // LoadConstant(r0, 10)
    const auto* initialValue =
        std::get_if<ir::LoadConstant>(&instructions[1]);

    assert(initialValue != nullptr);
    assert(std::get<long long>(initialValue->value) == 10);

    // StoreVariable(x, r0)
    const auto* initialStore =
        std::get_if<ir::StoreVariable>(&instructions[2]);

    assert(initialStore != nullptr);
    assert(initialStore->symbol.name == "x");
    assert(initialStore->value == initialValue->result);

    // LoadVariable(r1, x)
    const auto* loadVariable =
        std::get_if<ir::LoadVariable>(&instructions[3]);

    assert(loadVariable != nullptr);
    assert(loadVariable->symbol.name == "x");

    // LoadConstant(r2, 5)
    const auto* secondValue =
        std::get_if<ir::LoadConstant>(&instructions[4]);

    assert(secondValue != nullptr);
    assert(std::get<long long>(secondValue->value) == 5);

    // BinaryOperation(Add, r3, r1, r2)
    const auto* addition =
        std::get_if<ir::BinaryOperation>(&instructions[5]);

    assert(addition != nullptr);
    assert(addition->op == ir::BinaryOperator::Add);
    assert(addition->left == loadVariable->result);
    assert(addition->right == secondValue->result);

    // StoreVariable(x, r3)
    const auto* finalStore =
        std::get_if<ir::StoreVariable>(&instructions[6]);

    assert(finalStore != nullptr);
    assert(finalStore->symbol.name == "x");
    assert(finalStore->value == addition->result);
}

bool containsInstruction(
    const std::vector<ir::IRInstruction>& instructions,
    ir::Label label
) {
    for (const auto& instruction : instructions) {
        const auto* definition =
            std::get_if<ir::LabelDefinition>(&instruction);

        if (definition && definition->label == label) {
            return true;
        }
    }

    return false;
}

void testLogicalAnd() {
    auto result = compile(
        "logická proměnná x je pravda\n"
        "logická proměnná y je nepravda\n"
        "logická proměnná z je x a y\n"
    );

    const auto& instructions = result.instructions();

    bool foundConditionalJump = false;
    bool foundTrueConstant = false;
    bool foundFalseConstant = false;

    for (const auto& instruction : instructions) {
        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            foundConditionalJump = true;
            assert(containsInstruction(instructions, jump->target));
        }

        if (const auto* constant =
                std::get_if<ir::LoadConstant>(&instruction)) {
            if (const auto* value =
                    std::get_if<bool>(&constant->value)) {
                if (*value) {
                    foundTrueConstant = true;
                } else {
                    foundFalseConstant = true;
                }
            }
        }
    }

    assert(foundConditionalJump);
    assert(foundTrueConstant);
    assert(foundFalseConstant);
}

void testLogicalOr() {
    auto result = compile(
        "logická proměnná x je pravda\n"
        "logická proměnná y je nepravda\n"
        "logická proměnná z je x nebo y\n"
    );

    const auto& instructions = result.instructions();

    bool foundConditionalJump = false;
    bool foundUnconditionalJump = false;
    bool foundTrueConstant = false;
    bool foundFalseConstant = false;

    for (const auto& instruction : instructions) {
        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            foundConditionalJump = true;
            assert(containsInstruction(instructions, jump->target));
        }

        if (std::holds_alternative<ir::Jump>(instruction)) {
            foundUnconditionalJump = true;
        }

        if (const auto* constant =
                std::get_if<ir::LoadConstant>(&instruction)) {
            if (const auto* value =
                    std::get_if<bool>(&constant->value)) {
                if (*value) {
                    foundTrueConstant = true;
                } else {
                    foundFalseConstant = true;
                }
            }
        }
    }

    assert(foundConditionalJump);
    assert(foundUnconditionalJump);
    assert(foundTrueConstant);
    assert(foundFalseConstant);
}

std::size_t findLabelDefinition(
    const std::vector<ir::IRInstruction>& instructions,
    ir::Label label
) {
    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto* definition =
            std::get_if<ir::LabelDefinition>(&instructions[i]);

        if (definition && definition->label == label) {
            return i;
        }
    }

    throw std::runtime_error("Label nebyl definovan.");
}

void testIfElse() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "pokud x je větší než 5 pak\n"
        "    x je 20\n"
        "jinak\n"
        "    x je 30\n"
        "konec\n"
    );

    const auto& instructions = result.instructions();

    const ir::JumpIfFalse* conditionalJump = nullptr;
    const ir::Jump* unconditionalJump = nullptr;

    for (const auto& instruction : instructions) {
        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            conditionalJump = jump;
        }

        if (const auto* jump =
                std::get_if<ir::Jump>(&instruction)) {
            unconditionalJump = jump;
        }
    }

    assert(conditionalJump != nullptr);
    assert(unconditionalJump != nullptr);

    const std::size_t elseIndex =
        findLabelDefinition(instructions, conditionalJump->target);

    const std::size_t endIndex =
        findLabelDefinition(instructions, unconditionalJump->target);

    assert(elseIndex < endIndex);

    assert(std::holds_alternative<ir::StoreVariable>(
        instructions[elseIndex + 1]
    ));

    assert(std::holds_alternative<ir::StoreVariable>(
        instructions[endIndex - 1]
    ));
}

void testWhile() {
    auto result = compile(
        "celočíselná proměnná x je 0\n"
        "dokud x je menší než 10 dělej\n"
        "    x je x plus 1\n"
        "konec\n"
    );

    const auto& instructions = result.instructions();

    const ir::Jump* backJump = nullptr;
    const ir::JumpIfFalse* exitJump = nullptr;

    for (const auto& instruction : instructions) {
        if (const auto* jump =
                std::get_if<ir::Jump>(&instruction)) {
            backJump = jump;
        }

        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            exitJump = jump;
        }
    }

    assert(backJump != nullptr);
    assert(exitJump != nullptr);

    const std::size_t loopStart =
        findLabelDefinition(instructions, backJump->target);

    const std::size_t loopEnd =
        findLabelDefinition(instructions, exitJump->target);

    assert(loopStart < loopEnd);
}

void testFor() {
    auto result = compile(
        "celočíselná proměnná i je 0\n"
        "pro i od 1 do 3 dělej\n"
        "    vypiš i\n"
        "konec\n"
    );

    const auto& instructions = result.instructions();

    const ir::JumpIfFalse* exitJump = nullptr;
    const ir::Jump* backJump = nullptr;

    std::size_t exitJumpIndex = 0;
    std::size_t backJumpIndex = 0;
    std::size_t bodyIndex = 0;

    bool foundInitialization = false;
    bool foundComparison = false;
    bool foundIncrement = false;
    bool foundBody = false;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& instruction = instructions[i];

        if (const auto* store =
                std::get_if<ir::StoreVariable>(&instruction)) {
            if (store->symbol.name == "i") {
                foundInitialization = true;
            }
        }

        if (const auto* operation =
                std::get_if<ir::BinaryOperation>(&instruction)) {
            if (operation->op == ir::BinaryOperator::LessEqual) {
                foundComparison = true;
            }

            if (operation->op == ir::BinaryOperator::Add) {
                foundIncrement = true;
            }
        }

        if (std::holds_alternative<ir::WriteInteger>(instruction)) {
            foundBody = true;
            bodyIndex = i;
        }

        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            exitJump = jump;
            exitJumpIndex = i;
        }

        if (const auto* jump =
                std::get_if<ir::Jump>(&instruction)) {
            backJump = jump;
            backJumpIndex = i;
        }
    }

    assert(foundInitialization);
    assert(foundComparison);
    assert(foundIncrement);
    assert(foundBody);

    assert(exitJump != nullptr);
    assert(backJump != nullptr);

    const std::size_t loopStart =
        findLabelDefinition(instructions, backJump->target);

    const std::size_t loopEnd =
        findLabelDefinition(instructions, exitJump->target);

    // Zpětný skok musí směřovat na začátek cyklu.
    assert(loopStart < backJumpIndex);

    // Podmínka ukončení musí být vyhodnocena před tělem.
    assert(loopStart < exitJumpIndex);
    assert(exitJumpIndex < bodyIndex);

    // Tělo musí být vykonáno před zpětným skokem.
    assert(bodyIndex < backJumpIndex);

    // Konec cyklu musí následovat za zpětným skokem.
    assert(backJumpIndex < loopEnd);
}

void testRepeatUntil() {
    auto result = compile(
        "celočíselná proměnná x je 0\n"
        "opakuj\n"
        "    x je x plus 1\n"
        "dokud x je rovno 10\n"
    );

    const auto& instructions = result.instructions();

    const ir::JumpIfFalse* repeatJump = nullptr;
    std::size_t repeatJumpIndex = 0;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instructions[i])) {
            repeatJump = jump;
            repeatJumpIndex = i;
        }
    }

    assert(repeatJump != nullptr);

    const std::size_t loopStart =
        findLabelDefinition(instructions, repeatJump->target);

    // Zpětný skok musí mířit před vyhodnocení podmínky.
    assert(loopStart < repeatJumpIndex);

    // Tělo cyklu musí obsahovat přiřazení.
    bool foundAssignment = false;

    for (std::size_t i = loopStart + 1; i < repeatJumpIndex; ++i) {
        if (std::holds_alternative<ir::StoreVariable>(
                instructions[i])) {
            foundAssignment = true;
            break;
        }
    }

    assert(foundAssignment);
}


void testDoWhile() {
    auto result = compile(
        "celočíselná proměnná x je 0\n"
        "dělej\n"
        "    x je x plus 1\n"
        "dokud x je menší než 10\n"
    );

    const auto& instructions = result.instructions();

    const ir::JumpIfFalse* doWhileJump = nullptr;
    std::size_t doWhileJumpIndex = 0;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instructions[i])) {
            doWhileJump = jump;
            doWhileJumpIndex = i;
        }
    }

    assert(doWhileJump != nullptr);

    const std::size_t loopStart =
        findLabelDefinition(instructions, doWhileJump->target);

    // Zpětný skok musí mířit před vyhodnocení podmínky.
    assert(loopStart < doWhileJumpIndex);

    // Tělo cyklu musí obsahovat přiřazení.
    bool foundAssignment = false;

    for (std::size_t i = loopStart + 1; i < doWhileJumpIndex; ++i) {
        if (std::holds_alternative<ir::StoreVariable>(
                instructions[i])) {
            foundAssignment = true;
            break;
        }
    }

    assert(foundAssignment);

    // Podmínka musí být před skokem negována.
    bool foundLogicalNot = false;

    for (std::size_t i = loopStart + 1; i < doWhileJumpIndex; ++i) {
        if (const auto* unary =
                std::get_if<ir::UnaryOperation>(&instructions[i])) {
            if (unary->op == ir::UnaryOperator::LogicalNot) {
                foundLogicalNot = true;
            }
        }
    }

    assert(foundLogicalNot);
}

void testSwitch() {
    auto result = compile(
        "celočíselná proměnná x je 2\n"
        "celočíselná proměnná y je 0\n"
        "vyber x\n"
        "    pripad 1:\n"
        "        y je 10\n"
        "    pripad 2:\n"
        "        y je 20\n"
        "    jinak:\n"
        "        y je 30\n"
        "konec\n"
    );

    const auto& instructions = result.instructions();

    std::size_t comparisons = 0;
    std::size_t conditionalJumps = 0;
    std::size_t unconditionalJumps = 0;
    std::size_t assignments = 0;

    for (const auto& instruction : instructions) {
        if (const auto* operation =
                std::get_if<ir::BinaryOperation>(&instruction)) {
            if (operation->op == ir::BinaryOperator::Equal) {
                ++comparisons;
            }
        }

        if (std::holds_alternative<ir::JumpIfFalse>(instruction)) {
            ++conditionalJumps;
        }

        if (std::holds_alternative<ir::Jump>(instruction)) {
            ++unconditionalJumps;
        }

        if (std::holds_alternative<ir::StoreVariable>(instruction)) {
            ++assignments;
        }
    }

    // Dva případy znamenají dvě porovnání a dva podmíněné skoky.
    assert(comparisons == 2);
    assert(conditionalJumps == 2);

    // Každá větev musí přeskočit zbytek výběru.
    assert(unconditionalJumps >= 2);

    // Inicializace y a přiřazení ve třech větvích.
    assert(assignments >= 4);
}

void testTernary() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "celočíselná proměnná y je pravda ? 1 : 2\n"
        "logická proměnná z je nepravda ? pravda : nepravda\n"
    );

    const auto& instructions = result.instructions();

    std::size_t conditionalJumps = 0;
    std::size_t unconditionalJumps = 0;
    std::size_t phiInstructions = 0;

    for (const auto& instruction : instructions) {
        if (std::holds_alternative<ir::JumpIfFalse>(instruction)) {
            ++conditionalJumps;
        }

        if (std::holds_alternative<ir::Jump>(instruction)) {
            ++unconditionalJumps;
        }

        if (const auto* phi =
                std::get_if<ir::Phi>(&instruction)) {
            ++phiInstructions;

            assert(phi->incoming.size() == 2);
        }
    }

    assert(conditionalJumps == 2);
    assert(unconditionalJumps == 2);
    assert(phiInstructions == 2);
}

void testNestedTernary() {
    auto result = compile(
        "celočíselná proměnná x je "
        "pravda ? 1 : nepravda ? 2 : 3\n"
    );

    const auto& instructions = result.instructions();

    std::size_t conditionalJumps = 0;
    std::size_t phiInstructions = 0;

    for (const auto& instruction : instructions) {
        if (std::holds_alternative<ir::JumpIfFalse>(instruction)) {
            ++conditionalJumps;
        }

        if (const auto* phi =
                std::get_if<ir::Phi>(&instruction)) {
            ++phiInstructions;

            assert(phi->incoming.size() == 2);
        }
    }

    assert(conditionalJumps == 2);
    assert(phiInstructions == 2);
}

void testProcedureDeclarationAndCall() {
    auto result = compile(
        "procedura moje_procedura\n"
        "konec\n"
        "zavolej moje_procedura\n"
    );

    const auto& procedures = result.irProgram.procedures();
    const auto& mainInstructions = result.instructions();

    // Existuje právě jedna procedura.
    assert(procedures.size() == 1);

    const auto& procedure = procedures[0];

    assert(procedure.name == "moje_procedura");

    // Tělo procedury končí instrukcí Return.
    assert(!procedure.instructions.empty());
    assert(std::holds_alternative<ir::Return>(
        procedure.instructions.back()
    ));

    // Hlavní program obsahuje volání procedury.
    assert(mainInstructions.size() == 1);

    const auto* call =
        std::get_if<ir::Call>(&mainInstructions[0]);

    assert(call != nullptr);
    assert(call->procedure == "moje_procedura");
}

void testVariableShadowing() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "pokud pravda pak\n"
        "    celočíselná proměnná x je 20\n"
        "    x je 30\n"
        "konec\n"
        "x je 40\n"
    );

    const auto& instructions = result.instructions();

    std::vector<ir::SymbolRef> declarations;
    std::vector<ir::SymbolRef> stores;

    for (const auto& instruction : instructions) {
        if (const auto* declaration =
                std::get_if<ir::DeclareVariable>(&instruction)) {
            if (declaration->symbol.name == "x") {
                declarations.push_back(declaration->symbol);
            }
        }

        if (const auto* store =
                std::get_if<ir::StoreVariable>(&instruction)) {
            if (store->symbol.name == "x") {
                stores.push_back(store->symbol);
            }
        }
    }

    // Musí existovat dvě různé deklarace proměnné x.
    assert(declarations.size() == 2);

    // Obě deklarace musí mít odlišné scope.
    assert(declarations[0].scopeId != declarations[1].scopeId);

    // Očekáváme čtyři zápisy: inicializace globální,
    // inicializace lokální, přiřazení lokální, přiřazení globální.
    assert(stores.size() == 4);

    // První dva zápisy inicializují příslušné proměnné.
    assert(stores[0].scopeId == declarations[0].scopeId);
    assert(stores[1].scopeId == declarations[1].scopeId);

    // Třetí zápis musí cílit na lokální proměnnou.
    assert(stores[2].scopeId == declarations[1].scopeId);

    // Poslední zápis musí cílit na globální proměnnou.
    assert(stores[3].scopeId == declarations[0].scopeId);
}

void testReadAndWrite() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "přečti x\n"
        "vypiš x\n"
    );

    const auto& instructions = result.instructions();

    assert(instructions.size() == 4);

    assert(std::holds_alternative<ir::DeclareVariable>(
        instructions[0]
    ));

    assert(std::holds_alternative<ir::StoreVariable>(
        instructions[1]
    ));

    const auto* read =
        std::get_if<ir::ReadInteger>(&instructions[2]);

    assert(read != nullptr);
    assert(read->target.name == "x");

    const auto* write =
        std::get_if<ir::WriteInteger>(&instructions[3]);

    assert(write != nullptr);
}

void testConstantInlining() {
    auto result = compile(
        "celočíselná konstanta limit je 100\n"
        "celočíselná proměnná x je limit\n"
        "x je limit plus 50\n"
    );

    const auto& instructions = result.instructions();

    // Konstanty se nemají deklarovat jako proměnné.
    for (const auto& instruction : instructions) {
        assert(!std::holds_alternative<ir::DeclareVariable>(
            instruction
        ) || std::get<ir::DeclareVariable>(instruction).symbol.name != "limit");
    }

    // Hodnota konstanty se musí objevit přímo v IR.
    bool found100 = false;
    bool found50 = false;

    for (const auto& instruction : instructions) {
        const auto* constant =
            std::get_if<ir::LoadConstant>(&instruction);

        if (constant == nullptr) {
            continue;
        }

        if (const auto* value =
                std::get_if<long long>(&constant->value)) {
            found100 |= *value == 100;
            found50 |= *value == 50;
        }
    }

    assert(found100);
    assert(found50);
}


void testUnaryAndArithmeticOperators() {
    auto result = compile(
        "celočíselná proměnná x je mínus 5 plus 2 krát 3\n"
    );

    bool foundNegate = false;
    bool foundMultiply = false;
    bool foundAdd = false;

    for (const auto& instruction : result.instructions()) {
        if (const auto* unary =
                std::get_if<ir::UnaryOperation>(&instruction)) {
            foundNegate |= unary->op == ir::UnaryOperator::Negate;
        }

        if (const auto* binary =
                std::get_if<ir::BinaryOperation>(&instruction)) {
            foundMultiply |= binary->op == ir::BinaryOperator::Multiply;
            foundAdd |= binary->op == ir::BinaryOperator::Add;
        }
    }

    assert(foundNegate);
    assert(foundMultiply);
    assert(foundAdd);
}

void testLogicalNegation() {
    auto result = compile(
        "logická proměnná x je ne pravda\n"
        "x je ne nepravda\n"
    );

    int negationCount = 0;
    int booleanConstantCount = 0;

    for (const auto& instruction : result.instructions()) {
        if (const auto* unary =
                std::get_if<ir::UnaryOperation>(&instruction)) {
            if (unary->op == ir::UnaryOperator::LogicalNot) {
                ++negationCount;
            }
        }

        if (const auto* constant =
                std::get_if<ir::LoadConstant>(&instruction)) {
            if (std::holds_alternative<bool>(constant->value)) {
                ++booleanConstantCount;
            }
        }
    }

    assert(negationCount == 2);
    assert(booleanConstantCount == 2);
}

void testComparisonOperators() {
    auto result = compile(
        "logická proměnná p je 1 je rovno 2\n"
        "logická proměnná q je 1 není rovno 2\n"
        "logická proměnná r je 1 je menší než 2\n"
        "logická proměnná s je 1 je menší nebo rovno 2\n"
        "logická proměnná t je 1 je větší než 2\n"
        "logická proměnná u je 1 je větší nebo rovno 2\n"
    );

    bool foundEqual = false;
    bool foundNotEqual = false;
    bool foundLessThan = false;
    bool foundLessEqual = false;
    bool foundGreaterThan = false;
    bool foundGreaterEqual = false;

    for (const auto& instruction : result.instructions()) {
        const auto* binary =
            std::get_if<ir::BinaryOperation>(&instruction);

        if (binary == nullptr) {
            continue;
        }

        switch (binary->op) {
            case ir::BinaryOperator::Equal:
                foundEqual = true;
                break;
            case ir::BinaryOperator::NotEqual:
                foundNotEqual = true;
                break;
            case ir::BinaryOperator::LessThan:
                foundLessThan = true;
                break;
            case ir::BinaryOperator::LessEqual:
                foundLessEqual = true;
                break;
            case ir::BinaryOperator::GreaterThan:
                foundGreaterThan = true;
                break;
            case ir::BinaryOperator::GreaterEqual:
                foundGreaterEqual = true;
                break;
            default:
                break;
        }
    }

    assert(foundEqual);
    assert(foundNotEqual);
    assert(foundLessThan);
    assert(foundLessEqual);
    assert(foundGreaterThan);
    assert(foundGreaterEqual);
}

void assertValidControlFlow(const ir::IRProcedure& procedure) {
    std::vector<ir::Label> definitions;
    std::vector<ir::Label> targets;

    for (const auto& instruction : procedure.instructions) {
        if (const auto* label =
                std::get_if<ir::LabelDefinition>(&instruction)) {
            definitions.push_back(label->label);
        }

        if (const auto* jump =
                std::get_if<ir::Jump>(&instruction)) {
            targets.push_back(jump->target);
        }

        if (const auto* jump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {
            targets.push_back(jump->target);
        }
    }

    // Každý label musí být definován právě jednou.
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        for (std::size_t j = i + 1; j < definitions.size(); ++j) {
            assert(definitions[i] != definitions[j]);
        }
    }

    // Každý skok musí odkazovat na existující label.
    for (const ir::Label target : targets) {
        std::size_t count = 0;

        for (const ir::Label definition : definitions) {
            if (definition == target) {
                ++count;
            }
        }

        assert(count == 1);
    }
}

void testControlFlowIntegrity() {
    auto result = compile(
        "logická proměnná x je pravda\n"
        "logická proměnná y je nepravda\n"
        "pokud x a (y nebo ne x) pak\n"
        "    x je ne x\n"
        "jinak\n"
        "    x je y\n"
        "konec\n"
        "dokud x nebo y dělej\n"
        "    x je ne x\n"
        "konec\n"
    );

    assertValidControlFlow(result.irProgram.mainProcedure());

    for (const auto& procedure : result.irProgram.procedures()) {
        assertValidControlFlow(procedure);
    }
}

void testProcedureIsolation() {
    auto result = compile(
        "procedura prvni\n"
        "    celočíselná proměnná x je 10\n"
        "    pokud pravda pak\n"
        "        x je 20\n"
        "    konec\n"
        "konec\n"
        "procedura druha\n"
        "    celočíselná proměnná y je 30\n"
        "    dokud nepravda dělej\n"
        "        y je 40\n"
        "    konec\n"
        "konec\n"
        "celočíselná proměnná z je 50\n"
        "zavolej prvni\n"
        "zavolej druha\n"
    );

    const auto& procedures = result.irProgram.procedures();
    const auto& main = result.irProgram.mainProcedure();

    assert(procedures.size() == 2);

    assert(procedures[0].name == "prvni");
    assert(procedures[1].name == "druha");

    // Každá procedura má vlastní číslování registrů a labelů.
    assert(procedures[0].nextRegister > 0);
    assert(procedures[1].nextRegister > 0);
    assert(procedures[0].nextLabel > 0);
    assert(procedures[1].nextLabel > 0);

    // Generování procedur nesmí způsobit ztrátu hlavního programu.
    assert(main.nextRegister > 0);

    // Každá procedura musí končit návratem.
    for (const auto& procedure : procedures) {
        assert(std::holds_alternative<ir::Return>(
            procedure.instructions.back()
        ));
    }

    // Volání procedur musí být v hlavním programu.
    int callCount = 0;

    for (const auto& instruction : main.instructions) {
        if (std::holds_alternative<ir::Call>(instruction)) {
            ++callCount;
        }
    }

    assert(callCount == 2);

    // Řízení toku musí být validní v každé proceduře samostatně.
    for (const auto& procedure : procedures) {
        assertValidControlFlow(procedure);
    }

    assertValidControlFlow(main);
}

void testForwardAndRecursiveProcedureCalls() {
    auto result = compile(
        "procedura prvni\n"
        "    zavolej druha\n"
        "konec\n"
        "procedura druha\n"
        "    zavolej druha\n"
        "konec\n"
        "zavolej prvni\n"
    );

    const auto& procedures = result.irProgram.procedures();
    const auto& main = result.irProgram.mainProcedure();

    assert(procedures.size() == 2);

    // První procedura volá později definovanou druhou proceduru.
    assert(procedures[0].name == "prvni");

    const auto* forwardCall =
        std::get_if<ir::Call>(&procedures[0].instructions[0]);

    assert(forwardCall != nullptr);
    assert(forwardCall->procedure == "druha");

    // Druhá procedura volá sama sebe.
    assert(procedures[1].name == "druha");

    const auto* recursiveCall =
        std::get_if<ir::Call>(&procedures[1].instructions[0]);

    assert(recursiveCall != nullptr);
    assert(recursiveCall->procedure == "druha");

    // Hlavní program volá první proceduru.
    assert(main.instructions.size() == 1);

    const auto* mainCall =
        std::get_if<ir::Call>(&main.instructions[0]);

    assert(mainCall != nullptr);
    assert(mainCall->procedure == "prvni");
}

void testProcedureVariableScopes() {
    auto result = compile(
        "procedura moje_procedura\n"
        "    celočíselná proměnná lokalni je 20\n"
        "    lokalni je globalni plus 1\n"
        "    globalni je lokalni\n"
        "konec\n"
        "celočíselná proměnná globalni je 10\n"
        "zavolej moje_procedura\n"
    );

    const auto& main = result.irProgram.mainProcedure();
    const auto& procedure = result.irProgram.procedures().at(0);

    assert(procedure.name == "moje_procedura");

    std::size_t globalScope = 0;
    std::size_t localScope = 0;
    bool foundGlobalDeclaration = false;
    bool foundLocalDeclaration = false;

    for (const auto& instruction : main.instructions) {
        if (const auto* declaration =
                std::get_if<ir::DeclareVariable>(&instruction)) {
            if (declaration->symbol.name == "globalni") {
                globalScope = declaration->symbol.scopeId;
                foundGlobalDeclaration = true;
            }
        }
    }

    for (const auto& instruction : procedure.instructions) {
        if (const auto* declaration =
                std::get_if<ir::DeclareVariable>(&instruction)) {
            if (declaration->symbol.name == "lokalni") {
                localScope = declaration->symbol.scopeId;
                foundLocalDeclaration = true;
            }
        }
    }

    assert(foundGlobalDeclaration);
    assert(foundLocalDeclaration);
    assert(globalScope != localScope);

    bool loadedGlobal = false;
    bool loadedLocal = false;
    bool storedGlobal = false;
    bool storedLocal = false;

    for (const auto& instruction : procedure.instructions) {
        if (const auto* load =
                std::get_if<ir::LoadVariable>(&instruction)) {
            if (load->symbol.name == "globalni") {
                assert(load->symbol.scopeId == globalScope);
                loadedGlobal = true;
            }

            if (load->symbol.name == "lokalni") {
                assert(load->symbol.scopeId == localScope);
                loadedLocal = true;
            }
        }

        if (const auto* store =
                std::get_if<ir::StoreVariable>(&instruction)) {
            if (store->symbol.name == "globalni") {
                assert(store->symbol.scopeId == globalScope);
                storedGlobal = true;
            }

            if (store->symbol.name == "lokalni") {
                assert(store->symbol.scopeId == localScope);
                storedLocal = true;
            }
        }
    }

    assert(loadedGlobal);
    assert(loadedLocal);
    assert(storedGlobal);
    assert(storedLocal);
}

void testMutualProcedureRecursion() {
    auto result = compile(
        "procedura prvni\n"
        "    zavolej druha\n"
        "konec\n"
        "procedura druha\n"
        "    zavolej prvni\n"
        "konec\n"
    );

    const auto& procedures = result.irProgram.procedures();

    assert(procedures.size() == 2);

    assert(procedures[0].name == "prvni");
    assert(procedures[1].name == "druha");

    const auto* firstCall =
        std::get_if<ir::Call>(&procedures[0].instructions[0]);

    const auto* secondCall =
        std::get_if<ir::Call>(&procedures[1].instructions[0]);

    assert(firstCall != nullptr);
    assert(firstCall->procedure == "druha");

    assert(secondCall != nullptr);
    assert(secondCall->procedure == "prvni");

    assert(std::holds_alternative<ir::Return>(
        procedures[0].instructions.back()
    ));

    assert(std::holds_alternative<ir::Return>(
        procedures[1].instructions.back()
    ));
}

void assertValidRegisters(const ir::IRProcedure& procedure) {
    std::unordered_set<ir::VirtualRegister> defined;

    auto requireDefined = [&](ir::VirtualRegister reg) {
        assert(defined.count(reg) == 1);
    };

    for (const auto& instruction : procedure.instructions) {
        std::visit([&](const auto& op) {
            using T = std::decay_t<decltype(op)>;

            if constexpr (std::is_same_v<T, ir::LoadConstant> ||
                          std::is_same_v<T, ir::LoadVariable>) {
                assert(defined.insert(op.result).second);
            } else if constexpr (std::is_same_v<T, ir::StoreVariable>) {
                requireDefined(op.value);
            } else if constexpr (std::is_same_v<T, ir::CopyValue>) {
                requireDefined(op.source);
                assert(defined.insert(op.destination).second);
            } else if constexpr (std::is_same_v<T, ir::BinaryOperation>) {
                requireDefined(op.left);
                requireDefined(op.right);
                assert(defined.insert(op.result).second);
            } else if constexpr (std::is_same_v<T, ir::UnaryOperation>) {
                requireDefined(op.operand);
                assert(defined.insert(op.result).second);
            } else if constexpr (std::is_same_v<T, ir::JumpIfFalse>) {
                requireDefined(op.condition);
            } else if constexpr (std::is_same_v<T, ir::WriteInteger>) {
                requireDefined(op.value);
            }
        }, instruction);
    }
}

void testVirtualRegisterIntegrity() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "celočíselná proměnná y je 20\n"
        "x je x plus y krát 2\n"
        "pokud x je větší než y pak\n"
        "    y je x mínus 1\n"
        "jinak\n"
        "    y je 0\n"
        "konec\n"
        "dokud y je větší než 0 dělej\n"
        "    y je y mínus 1\n"
        "konec\n"
        "vypiš y\n"
    );

    assertValidRegisters(result.irProgram.mainProcedure());

    for (const auto& procedure : result.irProgram.procedures()) {
        assertValidRegisters(procedure);
    }
}

void assertSequentialRegisters(const ir::IRProcedure& procedure) {
    std::unordered_set<ir::VirtualRegister> registers;

    for (const auto& instruction : procedure.instructions) {
        std::visit([&](const auto& op) {
            using T = std::decay_t<decltype(op)>;

            if constexpr (
                std::is_same_v<T, ir::LoadConstant> ||
                std::is_same_v<T, ir::LoadVariable> ||
                std::is_same_v<T, ir::BinaryOperation> ||
                std::is_same_v<T, ir::UnaryOperation>
            ) {
                registers.insert(op.result);
            } else if constexpr (std::is_same_v<T, ir::CopyValue>) {
                registers.insert(op.destination);
            }
        }, instruction);
    }

    assert(registers.size() == procedure.nextRegister);

    for (ir::VirtualRegister i = 0; i < procedure.nextRegister; ++i) {
        assert(registers.count(i) == 1);
    }
}

void testSequentialRegisterAllocation() {
    auto result = compile(
        "procedura prvni\n"
        "    celočíselná proměnná x je 10\n"
        "    x je x plus 1\n"
        "konec\n"
        "procedura druha\n"
        "    celočíselná proměnná y je 20\n"
        "    y je y krát 2\n"
        "konec\n"
        "celočíselná proměnná z je 30\n"
        "z je z plus 5\n"
    );

    const auto& main = result.irProgram.mainProcedure();
    const auto& procedures = result.irProgram.procedures();

    assert(procedures.size() == 2);

    assertSequentialRegisters(main);
    assertSequentialRegisters(procedures[0]);
    assertSequentialRegisters(procedures[1]);

    // Každá procedura má vlastní číslování registrů od nuly.
    assert(procedures[0].nextRegister > 0);
    assert(procedures[1].nextRegister > 0);
    assert(main.nextRegister > 0);
}

void testVariableDeclarationIntegrity() {
    auto result = compile(
        "procedura prvni\n"
        "    celočíselná proměnná lokalni je 20\n"
        "    lokalni je lokalni plus 1\n"
        "konec\n"
        "celočíselná proměnná globalni je 10\n"
    );

    auto checkProcedure = [](const ir::IRProcedure& procedure) {
        std::unordered_map<
            std::size_t,
            std::unordered_set<std::string>
        > declarations;

        std::unordered_map<std::string, std::size_t> initializationCounts;

        for (const auto& instruction : procedure.instructions) {
            if (const auto* declaration =
                    std::get_if<ir::DeclareVariable>(&instruction)) {
                const auto& symbol = declaration->symbol;

                assert(
                    declarations[symbol.scopeId].insert(symbol.name).second
                );
            }

            if (const auto* store =
                    std::get_if<ir::StoreVariable>(&instruction)) {
                ++initializationCounts[
                    std::to_string(store->symbol.scopeId) + ":" +
                    store->symbol.name
                ];
            }
        }

        for (const auto& scope : declarations) {
            for (const auto& name : scope.second) {
                const std::string key =
                    std::to_string(scope.first) + ":" + name;

                assert(initializationCounts[key] >= 1);
            }
        }
    };

    checkProcedure(result.irProgram.mainProcedure());

    for (const auto& procedure : result.irProgram.procedures()) {
        checkProcedure(procedure);
    }
}

void assertValidRegisterTypes(const ir::IRProcedure& procedure) {
    assert(procedure.registerTypes.size() == procedure.nextRegister);

    for (const auto type : procedure.registerTypes) {
        assert(
            type == semantic::Type::Integer ||
            type == semantic::Type::Boolean
        );
    }
}

void testRegisterTypes() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "logická proměnná podminka je pravda\n"
        "x je x plus 5\n"
        "podminka je ne podminka\n"
        "pokud x je větší než 0 a podminka pak\n"
        "    x je x mínus 1\n"
        "konec\n"
    );

    const auto& main = result.irProgram.mainProcedure();

    assertValidRegisterTypes(main);

    bool foundInteger = false;
    bool foundBoolean = false;

    for (const auto type : main.registerTypes) {
        foundInteger |= type == semantic::Type::Integer;
        foundBoolean |= type == semantic::Type::Boolean;
    }

    assert(foundInteger);
    assert(foundBoolean);
}

void testOperationRegisterTypes() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "celočíselná proměnná y je 5\n"
        "logická proměnná podminka je pravda\n"
        "x je x plus y\n"
        "podminka je x je větší než y\n"
        "podminka je ne podminka\n"
        "vypiš x\n"
    );

    const auto& procedure = result.irProgram.mainProcedure();
    const auto& types = procedure.registerTypes;

    for (const auto& instruction : procedure.instructions) {
        std::visit([&](const auto& op) {
            using T = std::decay_t<decltype(op)>;

            if constexpr (std::is_same_v<T, ir::BinaryOperation>) {
                const bool comparison =
                    op.op == ir::BinaryOperator::Equal ||
                    op.op == ir::BinaryOperator::NotEqual ||
                    op.op == ir::BinaryOperator::LessThan ||
                    op.op == ir::BinaryOperator::LessEqual ||
                    op.op == ir::BinaryOperator::GreaterThan ||
                    op.op == ir::BinaryOperator::GreaterEqual;

                const auto expected = comparison
                    ? semantic::Type::Boolean
                    : semantic::Type::Integer;

                assert(types.at(op.result) == expected);
            } else if constexpr (std::is_same_v<T, ir::UnaryOperation>) {
                const auto expected =
                    op.op == ir::UnaryOperator::Negate
                        ? semantic::Type::Integer
                        : semantic::Type::Boolean;

                assert(types.at(op.result) == expected);
            } else if constexpr (std::is_same_v<T, ir::JumpIfFalse>) {
                assert(types.at(op.condition) == semantic::Type::Boolean);
            } else if constexpr (std::is_same_v<T, ir::WriteInteger>) {
                assert(types.at(op.value) == semantic::Type::Integer);
            }
        }, instruction);
    }
}

void testOperationOperandTypes() {
    auto result = compile(
        "celočíselná proměnná x je 10\n"
        "celočíselná proměnná y je 5\n"
        "logická proměnná podminka je pravda\n"
        "x je x plus y\n"
        "x je x krát 2\n"
        "podminka je x je větší než y\n"
        "podminka je ne podminka\n"
    );

    const auto& procedure = result.irProgram.mainProcedure();
    const auto& types = procedure.registerTypes;

    for (const auto& instruction : procedure.instructions) {
        std::visit([&](const auto& op) {
            using T = std::decay_t<decltype(op)>;

            if constexpr (std::is_same_v<T, ir::BinaryOperation>) {
                const bool comparison =
                    op.op == ir::BinaryOperator::Equal ||
                    op.op == ir::BinaryOperator::NotEqual ||
                    op.op == ir::BinaryOperator::LessThan ||
                    op.op == ir::BinaryOperator::LessEqual ||
                    op.op == ir::BinaryOperator::GreaterThan ||
                    op.op == ir::BinaryOperator::GreaterEqual;

                assert(
                    types.at(op.left) == semantic::Type::Integer
                );

                assert(
                    types.at(op.right) == semantic::Type::Integer
                );

                assert(
                    types.at(op.result) ==
                    (comparison
                        ? semantic::Type::Boolean
                        : semantic::Type::Integer)
                );
            } else if constexpr (
                std::is_same_v<T, ir::UnaryOperation>
            ) {
                const auto expectedOperand =
                    op.op == ir::UnaryOperator::Negate
                        ? semantic::Type::Integer
                        : semantic::Type::Boolean;

                assert(types.at(op.operand) == expectedOperand);
            } else if constexpr (std::is_same_v<T, ir::CopyValue>) {
                assert(
                    types.at(op.destination) == types.at(op.source)
                );
            }
        }, instruction);
    }
}

void testConstantRegisterTypes() {
    auto result = compile(
        "celočíselná proměnná x je 42\n"
        "logická proměnná podminka je pravda\n"
        "x je 100\n"
        "podminka je nepravda\n"
    );

    const auto& procedure = result.irProgram.mainProcedure();

    for (const auto& instruction : procedure.instructions) {
        const auto* constant =
            std::get_if<ir::LoadConstant>(&instruction);

        if (constant == nullptr) {
            continue;
        }

        const auto registerType =
            procedure.registerTypes.at(constant->result);

        if (std::holds_alternative<long long>(constant->value)) {
            assert(registerType == semantic::Type::Integer);
        } else if (std::holds_alternative<bool>(constant->value)) {
            assert(registerType == semantic::Type::Boolean);
        } else {
            assert(false && "Unexpected constant type");
        }
    }
}


void testIntegerLiteralBoundaries() {
    // INT32_MIN musí být platná hodnota.
    auto minimum = compile(
        "celočíselná proměnná x je mínus 2147483648\n"
    );

    bool foundMinimum = false;

    for (const auto& instruction : minimum.instructions()) {
        const auto* constant =
            std::get_if<ir::LoadConstant>(&instruction);

        if (constant == nullptr) {
            continue;
        }

        const auto* value =
            std::get_if<long long>(&constant->value);

        if (value != nullptr &&
            *value == std::numeric_limits<std::int32_t>::min()) {
            foundMinimum = true;
        }
    }

    assert(foundMinimum);

    // Kladná hodnota 2147483648 musí být odmítnuta.
    bool rejectedPositiveOverflow = false;

    try {
        compile(
            "celočíselná proměnná x je 2147483648\n"
        );
    } catch (const std::runtime_error&) {
        rejectedPositiveOverflow = true;
    }

    assert(rejectedPositiveOverflow);

    // Hodnota -2147483649 musí být odmítnuta.
    bool rejectedNegativeOverflow = false;

    try {
        compile(
            "celočíselná proměnná x je mínus 2147483649\n"
        );
    } catch (const std::runtime_error&) {
        rejectedNegativeOverflow = true;
    }

    assert(rejectedNegativeOverflow);
}


void testMultipleAssignment() {
    auto result = compile(
        "celočíselná proměnná x je 1\n"
        "celočíselná proměnná y je 2\n"
        "x, y je y, x\n"
    );

    const auto& instructions = result.instructions();

    assert(instructions.size() == 10);

    // LoadVariable(r4, y)
    const auto* loadY =
        std::get_if<ir::LoadVariable>(&instructions[6]);

    assert(loadY != nullptr);
    assert(loadY->symbol.name == "y");

    // LoadVariable(r5, x)
    const auto* loadX =
        std::get_if<ir::LoadVariable>(&instructions[7]);

    assert(loadX != nullptr);
    assert(loadX->symbol.name == "x");

    // StoreVariable(x, r4)
    const auto* storeX =
        std::get_if<ir::StoreVariable>(&instructions[8]);

    assert(storeX != nullptr);
    assert(storeX->symbol.name == "x");
    assert(storeX->value == loadY->result);

    // StoreVariable(y, r5)
    const auto* storeY =
        std::get_if<ir::StoreVariable>(&instructions[9]);

    assert(storeY != nullptr);
    assert(storeY->symbol.name == "y");
    assert(storeY->value == loadX->result);
}


int main() {
    testArithmeticExpression();
    testLogicalAnd();
    testLogicalOr();
    testIfElse();
    testFor();
    testWhile();
    testRepeatUntil();
    testDoWhile();
    testSwitch();
    testTernary();
    testNestedTernary();
    testProcedureDeclarationAndCall();
    testVariableShadowing();
    testReadAndWrite();
    testConstantInlining();
    testUnaryAndArithmeticOperators();
    testLogicalNegation();
    testComparisonOperators();
    testControlFlowIntegrity();
    testProcedureIsolation();
    testForwardAndRecursiveProcedureCalls();
    testProcedureVariableScopes();
    testMutualProcedureRecursion();
    testVirtualRegisterIntegrity();
    testSequentialRegisterAllocation();
    testVariableDeclarationIntegrity();
    testRegisterTypes();
    testOperationRegisterTypes();
    testOperationOperandTypes();
    testConstantRegisterTypes();
    testIntegerLiteralBoundaries();
    testMultipleAssignment();


    std::cout << "All IR generator tests passed.\n";

    return 0;
}