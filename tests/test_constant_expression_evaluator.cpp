#include <iostream>
#include <optional>
#include <string>

#include "antlr4-runtime.h"
#include "JazykLexer.h"
#include "JazykParser.h"
#include "semantic/ConstantExpressionEvaluator.h"
#include <limits>
#include <cstdint>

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
    semantic::ConstantEvaluationResult evaluation;
};

TestResult evaluateExpression(
    const std::string& source,
    const semantic::SymbolTable& symbols
) {
    antlr4::ANTLRInputStream input(source);

    JazykLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    JazykParser parser(&tokens);

    TestErrorListener errors;

    lexer.removeErrorListeners();
    lexer.addErrorListener(&errors);

    parser.removeErrorListeners();
    parser.addErrorListener(&errors);

    auto* tree = parser.expression();

    if (errors.errorCount != 0 ||
        tokens.LA(1) != antlr4::Token::EOF) {
        return {
            false,
            {
                semantic::ConstantEvaluationStatus::Error,
                std::nullopt,
                std::nullopt
            }
        };
    }

    semantic::ConstantExpressionEvaluator evaluator(symbols);

    return {
        true,
        evaluator.evaluate(tree)
    };
}

bool runTest(
    const std::string& name,
    const std::string& source,
    const semantic::SymbolTable& symbols,
    semantic::ConstantEvaluationStatus expectedStatus,
    std::optional<semantic::ConstantValue> expectedValue = std::nullopt
) {
    const TestResult result = evaluateExpression(source, symbols);

    const bool statusMatches =
        result.evaluation.status == expectedStatus;

    const bool valueMatches =
        result.evaluation.value == expectedValue;

    if (!result.syntaxValid || !statusMatches || !valueMatches) {
        std::cerr
            << "[FAIL] " << name
            << " (syntakticky validní: "
            << result.syntaxValid
            << ", očekávaný status: "
            << static_cast<int>(expectedStatus)
            << ", skutečný status: "
            << static_cast<int>(result.evaluation.status)
            << ")\n";

        return false;
    }

    std::cout << "[OK] " << name << '\n';

    return true;
}

int main() {
    std::size_t passed = 0;
    std::size_t failed = 0;

    semantic::SymbolTable symbols;

    symbols.declare({
        "hodnota",
        semantic::SymbolKind::Constant,
        semantic::Type::Integer,
        0,
        {},
        semantic::ConstantValue{42}
    });

    symbols.declare({
        "logicka_konstanta",
        semantic::SymbolKind::Constant,
        semantic::Type::Boolean,
        0,
        {},
        semantic::ConstantValue{true}
    });

    symbols.declare({
        "promenna",
        semantic::SymbolKind::Variable,
        semantic::Type::Integer,
        0,
        {},
        std::nullopt
    });

    symbols.declare({
        "max_hodnota",
        semantic::SymbolKind::Constant,
        semantic::Type::Integer,
        0,
        {},
        semantic::ConstantValue{
            std::numeric_limits<long long>::max()
        }
    });

    symbols.declare({
        "min_hodnota",
        semantic::SymbolKind::Constant,
        semantic::Type::Integer,
        0,
        {},
        semantic::ConstantValue{
            std::numeric_limits<long long>::min()
        }
    });

    auto test = [&](const std::string& name,
                    const std::string& source,
                    semantic::ConstantEvaluationStatus expectedStatus,
                    std::optional<semantic::ConstantValue> expectedValue =
                        std::nullopt) {
        if (runTest(
                name,
                source,
                symbols,
                expectedStatus,
                expectedValue
            )) {
            ++passed;
        } else {
            ++failed;
        }
    };

    using semantic::ConstantEvaluationStatus;

    test(
        "Integer literal",
        "42",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{42}
    );

    test(
        "Boolean true literal",
        "pravda",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Boolean false literal",
        "nepravda",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{false}
    );

    test(
        "Integer constant identifier",
        "hodnota",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{42}
    );

    test(
        "Boolean constant identifier",
        "logicka_konstanta",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Variable identifier",
        "promenna",
        ConstantEvaluationStatus::NotConstant
    );

    test(
        "Undeclared identifier",
        "neznamy",
        ConstantEvaluationStatus::Error
    );

    test(
        "Parenthesized integer literal",
        "(42)",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{42}
    );

    test(
        "Nested parentheses",
        "(((42)))",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{42}
    );

    test(
        "Unary minus",
        "mínus 42",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{-42}
    );
    
    test(
        "Double unary minus",
        "mínus mínus 42",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{42}
    );

    test(
        "Negation of INT32_MIN",
        "mínus 2147483648",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{
            static_cast<long long>(std::numeric_limits<std::int32_t>::min())
        }
    );
    
    test(
        "Double negation of INT32_MIN",
        "mínus mínus 2147483648",
        ConstantEvaluationStatus::Error
    );
    
    test(
        "Negation below INT32_MIN",
        "mínus 2147483649",
        ConstantEvaluationStatus::Error
    );
    
    test(
        "Negation of INT32_MAX",
        "mínus 2147483647",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{-2147483647LL}
    );
    
    test(
        "Boolean negation",
        "ne pravda",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{false}
    );
    
    test(
        "Double boolean negation",
        "ne ne pravda",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );
    
    test(
        "Unary minus with boolean",
        "mínus pravda",
        ConstantEvaluationStatus::Error
    );
    
    test(
        "Boolean negation with integer",
        "ne 42",
        ConstantEvaluationStatus::Error
    );
    
    test(
        "Unary minus with variable",
        "mínus promenna",
        ConstantEvaluationStatus::NotConstant
    );

    // --------------------------------------------------------
    // Aritmetické operace
    // --------------------------------------------------------

    test(
        "Addition",
        "10 plus 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{15}
    );

    test(
        "Subtraction",
        "10 mínus 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{5}
    );

    test(
        "Multiplication",
        "10 krát 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{50}
    );

    test(
        "Division",
        "10 děleno 2",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{5}
    );

    test(
        "Integer division",
        "10 děleno 3",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{3}
    );

    test(
        "Negative integer division",
        "mínus 10 děleno 3",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{-3}
    );

    test(
        "Addition with negative operand",
        "10 plus mínus 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{5}
    );

    test(
        "Subtraction with negative result",
        "10 mínus 20",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{-10}
    );

    // --------------------------------------------------------
    // Priorita a asociativita
    // --------------------------------------------------------

    test(
        "Multiplication precedence",
        "2 plus 3 krát 4",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{14}
    );

    test(
        "Parentheses precedence",
        "(2 plus 3) krát 4",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{20}
    );

    test(
        "Left associativity of division and multiplication",
        "20 děleno 2 krát 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{50}
    );

    test(
        "Parentheses change associativity",
        "20 děleno (2 krát 5)",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{2}
    );

    test(
        "Left associativity of subtraction",
        "20 mínus 5 mínus 3",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{12}
    );

    // --------------------------------------------------------
    // Identifikátory a nekonstantní výrazy
    // --------------------------------------------------------

    test(
        "Arithmetic with constant identifier",
        "hodnota plus 8",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{50}
    );

    test(
        "Arithmetic with variable",
        "promenna plus 10",
        ConstantEvaluationStatus::NotConstant
    );

    // --------------------------------------------------------
    // Chybné aritmetické operace
    // --------------------------------------------------------

    test(
        "Division by zero",
        "10 děleno 0",
        ConstantEvaluationStatus::Error
    );

    test(
        "Addition overflow",
        "max_hodnota plus 1",
        ConstantEvaluationStatus::Error
    );

    test(
        "Subtraction underflow",
        "min_hodnota mínus 1",
        ConstantEvaluationStatus::Error
    );

    test(
        "Multiplication overflow",
        "max_hodnota krát 2",
        ConstantEvaluationStatus::Error
    );

    test(
        "Multiplication overflow with negative operands",
        "min_hodnota krát mínus 1",
        ConstantEvaluationStatus::Error
    );

    test(
        "Division overflow",
        "min_hodnota děleno mínus 1",
        ConstantEvaluationStatus::Error
    );
    
    test(
        "Division by zero with variable",
        "promenna děleno 0",
        ConstantEvaluationStatus::Error
    );

    // --------------------------------------------------------
    // Porovnávání výrazů a konstant
    // --------------------------------------------------------

    test(
        "Comparison with arithmetic expressions",
        "2 plus 3 je rovno 10 děleno 2",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Comparison with constant identifier",
        "hodnota je větší než 10",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Comparison with negative operands",
        "mínus 10 je menší než mínus 5",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Comparison with minimum integer",
        "min_hodnota je menší než max_hodnota",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    test(
        "Comparison with maximum integer",
        "max_hodnota je větší než min_hodnota",
        ConstantEvaluationStatus::Constant,
        semantic::ConstantValue{true}
    );

    std::cout
        << "\nVýsledky: "
        << passed << " úspěšných, "
        << failed << " neúspěšných.\n";

    return failed == 0 ? 0 : 1;
}