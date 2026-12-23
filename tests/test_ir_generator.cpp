#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <variant>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"

#include "semantic/SemanticAnalyzer.h"
#include "ir/IRGenerator.h"
#include "ir/IRProgram.h"
#include "ir/IRInstruction.h"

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

int main() {
    testArithmeticExpression();
    testLogicalAnd();
    testLogicalOr();
    testIfElse();
    testWhile();
    testProcedureDeclarationAndCall();
    testVariableShadowing();
    testReadAndWrite();
    testConstantInlining();
    testUnaryAndArithmeticOperators();
    testLogicalNegation();
    testComparisonOperators();

    std::cout << "All IR generator tests passed.\n";

    return 0;
}