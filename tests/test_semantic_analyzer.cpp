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

    // --------------------------------------------------------
    // Porovnávací operace
    // --------------------------------------------------------

    test(
        "Equality comparison",
        "logická proměnná x je 10 je rovno 10\n",
        true,
        0
    );

    test(
        "Inequality comparison",
        "logická proměnná x je 10 není rovno 5\n",
        true,
        0
    );

    test(
        "Greater than comparison",
        "logická proměnná x je 10 je větší než 5\n",
        true,
        0
    );

    test(
        "Less than comparison",
        "logická proměnná x je 5 je menší než 10\n",
        true,
        0
    );

    test(
        "Greater than or equal comparison",
        "logická proměnná x je 10 je větší nebo rovno 10\n",
        true,
        0
    );

    test(
        "Less than or equal comparison",
        "logická proměnná x je 10 je menší nebo rovno 10\n",
        true,
        0
    );

    test(
        "Comparison with boolean operands",
        "logická proměnná x je pravda je rovno nepravda\n",
        false,
        1
    );

    test(
        "Comparison with mixed operand types",
        "logická proměnná x je pravda je větší než 10\n",
        false,
        1
    );

    test(
        "Comparison result assigned to integer",
        "celočíselná proměnná x je 10 je větší než 5\n",
        false,
        1
    );

    test(
        "Comparison used as condition",
        "pokud 10 je větší než 5 pak\n"
        "    vypiš 10\n"
        "konec\n",
        true,
        0
    );

    // --------------------------------------------------------
    // Logické operátory – priorita a typová kontrola
    // --------------------------------------------------------

    test(
        "Logical AND precedence over OR",
        "logická proměnná x je pravda nebo nepravda a pravda\n",
        true,
        0
    );

    test(
        "Logical OR with integer operand",
        "logická proměnná x je pravda nebo 10\n",
        false,
        1
    );

    test(
        "Logical AND with integer operand",
        "logická proměnná x je pravda a 10\n",
        false,
        1
    );

    test(
        "Logical operators with comparison",
        "logická proměnná x je 10 je větší než 5 a 20 je menší než 30\n",
        true,
        0
    );

    test(
        "Mixed logical operators and comparison",
        "logická proměnná x je "
        "10 je větší než 5 nebo 20 je menší než 30 a ne nepravda\n",
        true,
        0
    );

    // --------------------------------------------------------
    // Procedury
    // --------------------------------------------------------

    test(
        "Simple procedure declaration and call",
        "procedura pozdrav\n"
        "    vypiš 42\n"
        "konec\n"
        "zavolej pozdrav\n",
        true,
        0
    );

    test(
        "Call procedure declared later",
        "procedura prvni\n"
        "    zavolej druha\n"
        "konec\n"
        "procedura druha\n"
        "    vypiš 42\n"
        "konec\n"
        "zavolej prvni\n",
        true,
        0
    );

    test(
        "Recursive procedure call",
        "procedura rekurze\n"
        "    zavolej rekurze\n"
        "konec\n"
        "zavolej rekurze\n",
        true,
        0
    );

    test(
        "Mutual recursive procedure calls",
        "procedura prvni\n"
        "    zavolej druha\n"
        "konec\n"
        "procedura druha\n"
        "    zavolej prvni\n"
        "konec\n"
        "zavolej prvni\n",
        true,
        0
    );

    test(
        "Undeclared procedure",
        "zavolej neexistujici\n",
        false,
        1
    );

    test(
        "Duplicate procedure declaration",
        "procedura test\n"
        "    vypiš 1\n"
        "konec\n"
        "procedura test\n"
        "    vypiš 2\n"
        "konec\n",
        false,
        1
    );

    test(
        "Call variable as procedure",
        "celočíselná proměnná test je 10\n"
        "zavolej test\n",
        false,
        1
    );

    test(
        "Procedure accesses global variable",
        "procedura vypis\n"
        "    vypiš pocet\n"
        "konec\n"
        "celočíselná proměnná pocet je 42\n"
        "zavolej vypis\n",
        true,
        0
    );

    test(
        "Procedure local variable",
        "procedura test\n"
        "    celočíselná proměnná x je 10\n"
        "    vypiš x\n"
        "konec\n"
        "zavolej test\n",
        true,
        0
    );

    test(
        "Procedure local variable scope leakage",
        "procedura test\n"
        "    celočíselná proměnná x je 10\n"
        "konec\n"
        "vypiš x\n",
        false,
        1
    );

    test(
        "Procedure local variable shadowing",
        "procedura test\n"
        "    celočíselná proměnná x je 20\n"
        "    vypiš x\n"
        "konec\n"
        "celočíselná proměnná x je 10\n"
        "zavolej test\n"
        "vypiš x\n",
        true,
        0
    );

    test(
        "Procedure used as expression",
        "procedura test\n"
        "    vypiš 1\n"
        "konec\n"
        "celočíselná proměnná x je test\n",
        false,
        1
    );

    test(
        "Procedure used as assignment target",
        "procedura test\n"
        "    vypiš 1\n"
        "konec\n"
        "test je 10\n",
        false,
        1
    );

        // --------------------------------------------------------
    // Procedury s parametry
    // --------------------------------------------------------

    test(
        "Procedure with integer parameters",
        "procedura secti(celočíselná x, celočíselná y)\n"
        "    celočíselná proměnná vysledek je x plus y\n"
        "    vypiš vysledek\n"
        "konec\n"
        "zavolej secti(10, 20)\n",
        true,
        0
    );

    test(
        "Procedure with boolean parameter",
        "procedura over(logická stav)\n"
        "    vypiš stav\n"
        "konec\n"
        "zavolej over(pravda)\n",
        true,
        0
    );

    test(
        "Procedure parameter assignment",
        "procedura zmen(celočíselná x)\n"
        "    x je 42\n"
        "    vypiš x\n"
        "konec\n"
        "zavolej zmen(10)\n",
        true,
        0
    );

    test(
        "Procedure parameter count too small",
        "procedura secti(celočíselná x, celočíselná y)\n"
        "    vypiš x\n"
        "konec\n"
        "zavolej secti(10)\n",
        false,
        1
    );

    test(
        "Procedure parameter count too large",
        "procedura secti(celočíselná x)\n"
        "    vypiš x\n"
        "konec\n"
        "zavolej secti(10, 20)\n",
        false,
        1
    );

    test(
        "Procedure parameter type mismatch",
        "procedura over(celočíselná x)\n"
        "    vypiš x\n"
        "konec\n"
        "zavolej over(pravda)\n",
        false,
        1
    );

    test(
        "Procedure parameter undeclared in body",
        "procedura test(celočíselná x)\n"
        "    vypiš y\n"
        "konec\n",
        false,
        1
    );

    test(
        "Duplicate procedure parameter",
        "procedura test(celočíselná x, logická x)\n"
        "    vypiš x\n"
        "konec\n",
        false,
        1
    );

    test(
        "Procedure parameter count zero",
        "procedura test()\n"
        "    vypiš 42\n"
        "konec\n"
        "zavolej test()\n",
        true,
        0
    );

    test(
        "Procedure with parameters declared later",
        "procedura prvni(celočíselná x)\n"
        "    zavolej druha(x)\n"
        "konec\n"
        "procedura druha(celočíselná y)\n"
        "    vypiš y\n"
        "konec\n"
        "zavolej prvni(42)\n",
        true,
        0
    );

    // Ternary operator – valid cases

    test(
        "ternary_integer",
        "celočíselná proměnná x je pravda ? 10 : 20\n",
        true
    );

    test(
        "ternary_boolean",
        "logická proměnná x je pravda ? pravda : nepravda\n",
        true
    );

    test(
        "ternary_nested",
        "celočíselná proměnná x je "
        "pravda ? 1 : nepravda ? 2 : 3\n",
        true
    );

    // Ternary operator – invalid cases

    test(
        "ternary_non_boolean_condition",
        "celočíselná proměnná x je 1 ? 10 : 20\n",
        false,
        1
    );

    test(
        "ternary_different_branch_types",
        "celočíselná proměnná x je pravda ? 10 : nepravda\n",
        false,
        1
    );

    test(
        "ternary_boolean_condition_mismatch",
        "logická proměnná x je pravda ? 10 : 20\n",
        false,
        1
    );


    // Multiple assignment – valid cases

    test(
        "multiple_assignment_integer",
        "celočíselná proměnná x je 0\n"
        "celočíselná proměnná y je 0\n"
        "x, y je 10, 20\n",
        true
    );

    test(
        "multiple_assignment_swap",
        "celočíselná proměnná x je 1\n"
        "celočíselná proměnná y je 2\n"
        "x, y je y, x\n",
        true
    );

    test(
        "multiple_assignment_boolean",
        "logická proměnná x je pravda\n"
        "logická proměnná y je nepravda\n"
        "x, y je nepravda, pravda\n",
        true
    );

    // Multiple assignment – invalid cases

    test(
        "multiple_assignment_undeclared",
        "celočíselná proměnná x je 0\n"
        "x, y je 1, 2\n",
        false,
        1
    );

    test(
        "multiple_assignment_constant",
        "celočíselná konstanta x je 1\n"
        "celočíselná proměnná y je 0\n"
        "x, y je 2, 3\n",
        false,
        1
    );

    test(
        "multiple_assignment_duplicate_target",
        "celočíselná proměnná x je 0\n"
        "x, x je 1, 2\n",
        false,
        1
    );

    test(
        "multiple_assignment_type_mismatch",
        "celočíselná proměnná x je 0\n"
        "logická proměnná y je pravda\n"
        "x, y je 1, 2\n",
        false,
        1
    );

        // Chained assignment – valid cases

        test(
            "chained_assignment_integer",
            "celočíselná proměnná x je 0\n"
            "celočíselná proměnná y je 0\n"
            "celočíselná proměnná z je 0\n"
            "x je y je z je 42\n",
            true
        );
    
        test(
            "chained_assignment_boolean",
            "logická proměnná x je nepravda\n"
            "logická proměnná y je nepravda\n"
            "x je y je pravda\n",
            true
        );
    
        // Chained assignment – invalid cases
    
        test(
            "chained_assignment_undeclared",
            "celočíselná proměnná x je 0\n"
            "x je y je 1\n",
            false,
            1
        );
    
        test(
            "chained_assignment_constant",
            "celočíselná konstanta x je 1\n"
            "celočíselná proměnná y je 0\n"
            "x je y je 2\n",
            false,
            1
        );
    
        test(
            "chained_assignment_type_mismatch",
            "celočíselná proměnná x je 0\n"
            "logická proměnná y je nepravda\n"
            "x je y je 1\n",
            false,
            1
        );


    std::cout
        << "\nVýsledky: "
        << passed << " úspěšných, "
        << failed << " neúspěšných.\n";

    return failed == 0 ? 0 : 1;
}
