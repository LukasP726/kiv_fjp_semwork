#include <cassert>
#include <iostream>
#include <string>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"

#include "semantic/SemanticAnalyzer.h"
#include "codegen/CodeGenerator.h"

void testShadowing() {
    const std::string source = R"(
celočíselná proměnná x je 10

pokud pravda pak
    celočíselná proměnná x je 20
    vypiš x
konec

vypiš x
)";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    assert(instructions[0].opcode == codegen::OpCode::INT);

    // Globální proměnná x.
    assert(instructions[1].opcode == codegen::OpCode::LIT);
    assert(instructions[1].argument == 10);
    assert(instructions[2].opcode == codegen::OpCode::STO);
    assert(instructions[2].argument == 3);

    // Podmínka.
    assert(instructions[3].opcode == codegen::OpCode::LIT);
    assert(instructions[3].argument == 1);
    assert(instructions[4].opcode == codegen::OpCode::JMC);

    // Lokální proměnná x.
    assert(instructions[5].opcode == codegen::OpCode::LIT);
    assert(instructions[5].argument == 20);
    assert(instructions[6].opcode == codegen::OpCode::STO);
    assert(instructions[6].argument == 4);

    // Vnořený scope používá lokální x.
    assert(instructions[7].opcode == codegen::OpCode::LOD);
    assert(instructions[7].argument == 4);

    // Globální scope používá globální x.
    assert(instructions[8].opcode == codegen::OpCode::LOD);
    assert(instructions[8].argument == 3);

    std::cout << "Code generator shadowing test passed.\n";
}

void testConstants() {
    const std::string source = R"(
celočíselná konstanta LIMIT je 100
logická konstanta AKTIVNI je pravda

celočíselná proměnná x je LIMIT

pokud AKTIVNI pak
    x je LIMIT plus 50
konec
)";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (const auto& instruction : instructions) {
        std::cout << codegen::toString(instruction) << '\n';
    }

    // Konstanty nesmí zabírat paměťové adresy.
    // První proměnná x proto dostane adresu 3.
    assert(instructions[0].opcode == codegen::OpCode::INT);
    assert(instructions[0].argument == 4);

    // Inicializace x konstantou LIMIT.
    assert(instructions[1].opcode == codegen::OpCode::LIT);
    assert(instructions[1].argument == 100);
    assert(instructions[2].opcode == codegen::OpCode::STO);
    assert(instructions[2].argument == 3);

    // Podmínka používá logickou konstantu AKTIVNI.
    assert(instructions[3].opcode == codegen::OpCode::LIT);
    assert(instructions[3].argument == 1);

    // Přiřazení používá LIMIT jako LIT, nikoliv LOD.
    assert(instructions[5].opcode == codegen::OpCode::LIT);
    assert(instructions[5].argument == 100);

    assert(instructions[6].opcode == codegen::OpCode::LIT);
    assert(instructions[6].argument == 50);

    assert(instructions[7].opcode == codegen::OpCode::OPR);
    assert(instructions[7].argument == 2);

    assert(instructions[8].opcode == codegen::OpCode::STO);
    assert(instructions[8].argument == 3);

    std::cout << "Code generator constants test passed.\n";
}


void testIfElse() {
    const std::string source = R"(
celočíselná proměnná x je 10

pokud x je větší než 5 pak
    x je 20
jinak
    x je 30
konec
)";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }

    // x = 10
    assert(instructions[1].opcode == codegen::OpCode::LIT);
    assert(instructions[1].argument == 10);
    assert(instructions[2].opcode == codegen::OpCode::STO);

    // Podmínka: x > 5
    assert(instructions[3].opcode == codegen::OpCode::LOD);
    assert(instructions[4].opcode == codegen::OpCode::LIT);
    assert(instructions[4].argument == 5);
    assert(instructions[5].opcode == codegen::OpCode::OPR);
    assert(instructions[5].argument == 12);

    // JMC přeskočí větev THEN.
    assert(instructions[6].opcode == codegen::OpCode::JMC);

    // Větev THEN: x = 20.
    assert(instructions[7].opcode == codegen::OpCode::LIT);
    assert(instructions[7].argument == 20);
    assert(instructions[8].opcode == codegen::OpCode::STO);

    // JMP přeskočí větev ELSE.
    assert(instructions[9].opcode == codegen::OpCode::JMP);

    // Větev ELSE: x = 30.
    assert(instructions[10].opcode == codegen::OpCode::LIT);
    assert(instructions[10].argument == 30);
    assert(instructions[11].opcode == codegen::OpCode::STO);

    // Kontrola cílových adres skoků.
    assert(instructions[6].argument == 12);
    assert(instructions[9].argument == 14);

    std::cout << "Code generator if/else test passed.\n";
}


void testWhile() {
    const std::string source = R"(
celočíselná proměnná x je 0

dokud x je menší než 5 dělej
    x je x plus 1
konec
)";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }

    // Inicializace x.
    assert(instructions[1].opcode == codegen::OpCode::LIT);
    assert(instructions[1].argument == 0);
    assert(instructions[2].opcode == codegen::OpCode::STO);

    // Začátek podmínky cyklu.
    assert(instructions[3].opcode == codegen::OpCode::LOD);
    assert(instructions[4].opcode == codegen::OpCode::LIT);
    assert(instructions[4].argument == 5);
    assert(instructions[5].opcode == codegen::OpCode::OPR);
    assert(instructions[5].argument == 10);

    // Výstupní podmíněný skok.
    assert(instructions[6].opcode == codegen::OpCode::JMC);

    // Tělo cyklu: x = x + 1.
    assert(instructions[7].opcode == codegen::OpCode::LOD);
    assert(instructions[8].opcode == codegen::OpCode::LIT);
    assert(instructions[8].argument == 1);
    assert(instructions[9].opcode == codegen::OpCode::OPR);
    assert(instructions[9].argument == 2);
    assert(instructions[10].opcode == codegen::OpCode::STO);

    // Návrat na začátek podmínky.
    assert(instructions[11].opcode == codegen::OpCode::JMP);
    assert(instructions[11].argument == 3);

    // Výstup z cyklu.
    assert(instructions[6].argument == 12);

    std::cout << "Code generator while test passed.\n";
}

void testLogicalAnd() {
    const std::string source = R"(
        logická proměnná prvni je pravda
        logická proměnná druha je nepravda
        logická proměnná vysledek je prvni a druha
    )";
    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }
    
    bool foundConditionalJump = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::JMC) {
            foundConditionalJump = true;
            break;
        }
    }

    assert(foundConditionalJump);
}


void testLogicalOr() {
    const std::string source = R"(
        logická proměnná prvni je pravda
        logická proměnná druha je nepravda
        logická proměnná vysledek je prvni nebo druha
    )";
    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }
    
    bool foundConditionalJump = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::JMC) {
            foundConditionalJump = true;
            break;
        }
    }

    assert(foundConditionalJump);
}

void testLogicalNot() {
    const std::string source = R"(
        logická proměnná aktivni je pravda
        logická proměnná vysledek je ne aktivni
    )";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    assert(!analyzer.hasErrors());

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    bool foundEqual = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::OPR &&
            instruction.argument == 8) {
            foundEqual = true;
            break;
        }
    }

    assert(foundEqual);
}

void testProcedureCall() {
    const std::string source = R"(
        procedura pozdrav
            vypiš 65
        konec

        zavolej pozdrav
    )";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }

    bool foundCall = false;
    bool foundProcedureReturn = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::CAL) {
            foundCall = true;
        }

        if (instruction.opcode == codegen::OpCode::RET) {
            foundProcedureReturn = true;
        }
    }

    assert(foundCall);
    assert(foundProcedureReturn);
}

void testProcedureVariables() {
    const std::string source = R"(
        procedura zpracuj
            celočíselná proměnná lokalni je 20
            lokalni je lokalni plus globalni
        konec
    
        celočíselná proměnná globalni je 10
    
        zavolej zpracuj
    )";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    if (analyzer.hasErrors()) {
        for (const auto& error : analyzer.errors()) {
            std::cerr << error.message << '\n';
        }
        assert(false);
    }

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        std::cout << i << ": "
                  << codegen::toString(instructions[i]) << '\n';
    }
}

void testProcedureGlobalAssignment() {
    const std::string source = R"(
        procedura zpracuj
            globalni je 50
        konec

        celočíselná proměnná globalni je 10

        zavolej zpracuj
    )";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    assert(!analyzer.hasErrors());

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    bool foundGlobalStore = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::STO &&
            instruction.level == 1 &&
            instruction.argument == 3) {
            foundGlobalStore = true;
        }

        std::cout << codegen::toString(instruction) << '\n';
    }

    assert(foundGlobalStore);

    std::cout << "Code generator procedure global assignment test passed.\n";
}

void testProcedureVariableInNestedBlock() {
    const std::string source = R"(
    procedura zpracuj
        celočíselná proměnná lokalni je 20

        pokud pravda pak
            lokalni je lokalni plus 1
        konec
    konec

    zavolej zpracuj
    )";
    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();

    assert(parser.getNumberOfSyntaxErrors() == 0);

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    assert(analyzer.errors().empty());

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    bool foundLoad = false;
    bool foundStore = false;

    for (const auto& instruction : instructions) {
        if (instruction.opcode == codegen::OpCode::LOD &&
            instruction.argument == 3) {
            assert(instruction.level == 0);
            foundLoad = true;
        }

        if (instruction.opcode == codegen::OpCode::STO &&
            instruction.argument == 3) {
            assert(instruction.level == 0);
            foundStore = true;
        }
    }

    assert(foundLoad);
    assert(foundStore);

    std::cout
        << "Code generator procedure nested block test passed.\n";
}

void testWriteStatement() {
    const std::string source = R"(
    vypiš 65
    )";

    antlr4::ANTLRInputStream input(source);
    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    auto* tree = parser.program();
    assert(parser.getNumberOfSyntaxErrors() == 0);


    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    assert(analyzer.errors().empty());

    codegen::CodeGenerator generator(analyzer);
    generator.generate(tree);

    const auto& instructions = generator.instructions();

    assert(instructions.size() == 3);

    assert(instructions[0].opcode == codegen::OpCode::INT);
    assert(instructions[1].opcode == codegen::OpCode::LIT);
    assert(instructions[1].argument == 65);
    assert(instructions[2].opcode == codegen::OpCode::WRI);

    std::cout << "Code generator write statement test passed.\n";
}

int main() {
    testShadowing();
    testConstants();
    testIfElse();
    testWhile();
    testLogicalAnd();
    testLogicalOr();
    testLogicalNot();
    testProcedureCall();
    testProcedureVariables();
    testProcedureGlobalAssignment();
    testProcedureVariableInNestedBlock();
    testWriteStatement();

    std::cout << "All code generator tests passed.\n";

    return 0;
}