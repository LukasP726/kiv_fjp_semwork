#include <iostream>
#include <sstream>
#include <string>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"
#include "semantic/SemanticAnalyzer.h"

class TestErrorListener final : public antlr4::BaseErrorListener {
public:
    void syntaxError(
        antlr4::Recognizer*,
        antlr4::Token*,
        std::size_t,
        std::size_t,
        const std::string&,
        std::exception_ptr
    ) override {
        ++errorCount;
    }

    std::size_t errorCount = 0;
};

struct TestResult {
    bool syntaxValid;
    bool semanticValid;
    std::size_t semanticErrorCount;
};

TestResult analyzeSource(const std::string& source) {
    antlr4::ANTLRInputStream input(source);

    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    TestErrorListener errors;

    lexer.removeErrorListeners();
    lexer.addErrorListener(&errors);

    parser.removeErrorListeners();
    parser.addErrorListener(&errors);

    auto* tree = parser.program();

    if (errors.errorCount != 0) {
        return {
            false,
            false,
            0
        };
    }

    semantic::SemanticAnalyzer analyzer;
    analyzer.analyze(tree);

    return {
        true,
        !analyzer.hasErrors(),
        analyzer.errors().size()
    };
}


bool runTest(
    const std::string& name,
    const std::string& source,
    bool expectedValid,
    std::size_t expectedErrors = 0
) {
    const TestResult result = analyzeSource(source);

    const bool actualValid =
        result.syntaxValid && result.semanticValid;

    const bool errorCountMatches =
        result.semanticErrorCount == expectedErrors;

    if (actualValid != expectedValid || !errorCountMatches) {
        std::cerr
            << "[FAIL] " << name
            << " (očekáváno: "
            << (expectedValid ? "validní" : "nevalidní")
            << ", skutečnost: "
            << (actualValid ? "validní" : "nevalidní")
            << ", syntaktické chyby: "
            << (!result.syntaxValid)
            << ", sémantické chyby: "
            << result.semanticErrorCount
            << ", očekávaný počet sémantických chyb: "
            << expectedErrors
            << ")\n";

        return false;
    }

    std::cout << "[OK] " << name << '\n';

    return true;
}


int main() {
    std::size_t passed = 0;
    std::size_t failed = 0;

    auto test = [&](const std::string& name,
                    const std::string& source,
                    bool expectedValid,
                    std::size_t expectedErrors = 0) {
        if (runTest(name, source, expectedValid, expectedErrors)) {
            ++passed;
        } else {
            ++failed;
        }
    };

    test(
        "Integer declaration",
        "celočíselná proměnná x je 10\n",
        true,
        0
    );

    test(
        "Boolean declaration",
        "logická proměnná x je pravda\n",
        true,
        0
    );

    test(
        "Undeclared identifier",
        "celočíselná proměnná x je y\n",
        false,
        1
    );

    test(
        "Duplicate declaration",
        "celočíselná proměnná x je 10\n"
        "celočíselná proměnná x je 20\n",
        false,
        1
    );

    test(
        "Variable assignment",
        "celočíselná proměnná x je 10\n"
        "x je 20\n",
        true,
        0
    );

    test(
        "Assignment type mismatch",
        "celočíselná proměnná x je 10\n"
        "x je pravda\n",
        false,
        1
    );

    test(
        "Constant assignment",
        "celočíselná konstanta x je 10\n"
        "x je 20\n",
        false,
        1
    );

    test(
        "Integer addition",
        "celočíselná proměnná x je 10 plus 20\n",
        true,
        0
    );

    test(
        "Boolean arithmetic",
        "logická proměnná x je pravda plus nepravda\n",
        false,
        2
    );

    test(
        "Boolean logical operators",
        "logická proměnná x je pravda\n"
        "logická proměnná y je nepravda\n"
        "logická proměnná z je x a ne y\n",
        true,
        0
    );

    test(
        "Integer condition",
        "celočíselná proměnná x je 10\n"
        "pokud x pak\n"
        "    vypiš x\n"
        "konec\n",
        false,
        1
    );

    test(
        "Boolean condition",
        "logická proměnná x je pravda\n"
        "pokud x pak\n"
        "    vypiš 1\n"
        "konec\n",
        true,
        0
    );

    test(
        "Integer comparison",
        "celočíselná proměnná x je 10\n"
        "logická proměnná y je x je větší než 5\n",
        true,
        0
    );

    test(
        "Nested scope",
        "celočíselná proměnná x je 10\n"
        "pokud pravda pak\n"
        "    celočíselná proměnná y je 20\n"
        "    vypiš y\n"
        "konec\n",
        true,
        0
    );

    test(
        "Scope leakage",
        "pokud pravda pak\n"
        "    celočíselná proměnná x je 10\n"
        "konec\n"
        "vypiš x\n",
        false,
        1
    );

    test(
        "Variable shadowing",
        "celočíselná proměnná x je 10\n"
        "pokud pravda pak\n"
        "    celočíselná proměnná x je 20\n"
        "    vypiš x\n"
        "konec\n"
        "vypiš x\n",
        true,
        0
    );


    test(
        "Single undeclared identifier",
        "celočíselná proměnná x je neznamy plus 10\n",
        false,
        1
    );

    test(
        "Multiple undeclared identifiers",
        "celočíselná proměnná x je neznamy plus neexistuje\n",
        false,
        2
    );

    test(
        "Error propagation in if condition",
        "pokud neznamy pak\n"
        "    vypiš 10\n"
        "konec\n",
        false,
        1
    );

    test(
        "Error propagation in arithmetic expression",
        "logická proměnná stav je pravda\n"
        "celočíselná proměnná x je 10 plus stav\n",
        false,
        1
    );

    test(
        "Error propagation in complex expression",
        "logická proměnná stav je "
        "neznamy plus 10 je rovno 20 a pravda\n",
        false,
        1
    );


    std::cout
        << "\nVýsledky: "
        << passed << " úspěšných, "
        << failed << " neúspěšných.\n";

    return failed == 0 ? 0 : 1;
}
