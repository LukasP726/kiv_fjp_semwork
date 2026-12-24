#include "ConstantExpressionEvaluator.h"

#include <stdexcept>
#include <utility>

#include <climits>
#include <variant>
#include <limits>
#include <cstdint>


namespace semantic {


    using Integer = long long;

    std::optional<Integer> checkedAdd(Integer lhs, Integer rhs) {
        constexpr Integer min = std::numeric_limits<Integer>::min();
        constexpr Integer max = std::numeric_limits<Integer>::max();
    
        if ((rhs > 0 && lhs > max - rhs) ||
            (rhs < 0 && lhs < min - rhs)) {
            return std::nullopt;
        }
    
        return lhs + rhs;
    }
    
    std::optional<Integer> checkedSubtract(Integer lhs, Integer rhs) {
        constexpr Integer min = std::numeric_limits<Integer>::min();
        constexpr Integer max = std::numeric_limits<Integer>::max();
    
        if ((rhs < 0 && lhs > max + rhs) ||
            (rhs > 0 && lhs < min + rhs)) {
            return std::nullopt;
        }
    
        return lhs - rhs;
    }
    
    std::optional<Integer> checkedMultiply(Integer lhs, Integer rhs) {
        constexpr Integer min = std::numeric_limits<Integer>::min();
        constexpr Integer max = std::numeric_limits<Integer>::max();
    
        if (lhs == 0 || rhs == 0) {
            return 0;
        }
    
        if ((lhs == -1 && rhs == min) ||
            (rhs == -1 && lhs == min)) {
            return std::nullopt;
        }
    
        if (lhs > 0) {
            if ((rhs > 0 && lhs > max / rhs) ||
                (rhs < 0 && rhs < min / lhs)) {
                return std::nullopt;
            }
        } else {
            if ((rhs > 0 && lhs < min / rhs) ||
                (rhs < 0 && lhs < max / rhs)) {
                return std::nullopt;
            }
        }
    
        return lhs * rhs;
    }
    
    std::optional<Integer> checkedDivide(Integer lhs, Integer rhs) {
        constexpr Integer min = std::numeric_limits<Integer>::min();
    
        if (rhs == 0) {
            return std::nullopt;
        }
    
        if (lhs == min && rhs == -1) {
            return std::nullopt;
        }
    
        return lhs / rhs;
    }

ConstantExpressionEvaluator::ConstantExpressionEvaluator(
    const SymbolTable& symbols
)
    : symbols_(symbols) {
}

ConstantEvaluationResult ConstantExpressionEvaluator::evaluate(
    JazykParser::ExpressionContext* expression
) {
    if (expression == nullptr) {
        return {
            ConstantEvaluationStatus::Error,
            std::nullopt,
            std::nullopt
        };
    }

    const std::any result = visit(expression);

    if (result.type() == typeid(ConstantEvaluationResult)) {
        return std::any_cast<ConstantEvaluationResult>(result);
    }

    return {
        ConstantEvaluationStatus::Error,
        std::nullopt,
        std::nullopt
    };
}

std::any ConstantExpressionEvaluator::visitExpression(
    JazykParser::ExpressionContext* ctx
) {
    return visit(ctx->logicalOr());
}

std::any ConstantExpressionEvaluator::visitLogicalOr(
    JazykParser::LogicalOrContext* ctx
) {
    if (ctx->logicalAnd().size() != 1) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::NotConstant,
            std::nullopt,
            std::nullopt
        };
    }

    return visit(ctx->logicalAnd(0));
}

std::any ConstantExpressionEvaluator::visitLogicalAnd(
    JazykParser::LogicalAndContext* ctx
) {
    if (ctx->comparison().size() != 1) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::NotConstant,
            std::nullopt,
            std::nullopt
        };
    }

    return visit(ctx->comparison(0));
}

std::any ConstantExpressionEvaluator::visitComparison(
    JazykParser::ComparisonContext* ctx
) {
    // Bez porovnávacího operátoru pouze vyhodnotíme levý operand.
    if (ctx->additive().size() == 1) {
        return visit(ctx->additive(0));
    }

    auto lhsResult = std::any_cast<ConstantEvaluationResult>(
        visit(ctx->additive(0))
    );

    auto rhsResult = std::any_cast<ConstantEvaluationResult>(
        visit(ctx->additive(1))
    );

    // Chyba v kterémkoliv operandu znamená chybu celého výrazu.
    if (lhsResult.status == ConstantEvaluationStatus::Error ||
        rhsResult.status == ConstantEvaluationStatus::Error) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Error,
            std::nullopt,
            std::nullopt
        };
    }

    // Pokud alespoň jeden operand závisí na runtime hodnotě,
    // nelze výsledek vyhodnotit při překladu.
    if (lhsResult.status == ConstantEvaluationStatus::NotConstant ||
        rhsResult.status == ConstantEvaluationStatus::NotConstant) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::NotConstant,
            std::nullopt,
            std::nullopt
        };
    }

    // Porovnávací operátory přijímají pouze celočíselné operandy.
    if (!std::holds_alternative<long long>(*lhsResult.value) ||
        !std::holds_alternative<long long>(*rhsResult.value)) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Error,
            std::nullopt,
            std::nullopt
        };
    }

    const auto lhs = std::get<long long>(*lhsResult.value);
    const auto rhs = std::get<long long>(*rhsResult.value);

    // Druhý potomek parse tree obsahuje porovnávací token.
    const std::string op = ctx->children[1]->getText();

    bool result;

    if (op == "je rovno") {
        result = lhs == rhs;
    } else if (op == "není rovno") {
        result = lhs != rhs;
    } else if (op == "je větší než") {
        result = lhs > rhs;
    } else if (op == "je menší než") {
        result = lhs < rhs;
    } else if (op == "je větší nebo rovno") {
        result = lhs >= rhs;
    } else if (op == "je menší nebo rovno") {
        result = lhs <= rhs;
    } else {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Error,
            std::nullopt,
            std::nullopt
        };
    }

    return ConstantEvaluationResult{
        ConstantEvaluationStatus::Constant,
        ConstantValue{result},
        std::nullopt
    };
}

std::any ConstantExpressionEvaluator::visitAdditive(
    JazykParser::AdditiveContext* ctx
) {
    ConstantEvaluationResult result =
        std::any_cast<ConstantEvaluationResult>(
            visit(ctx->multiplicative(0))
        );

    for (std::size_t i = 1; i < ctx->multiplicative().size(); ++i) {
        const ConstantEvaluationResult rhs =
            std::any_cast<ConstantEvaluationResult>(
                visit(ctx->multiplicative(i))
            );

        if (result.status == ConstantEvaluationStatus::Error) {
            return result;
        }

        if (rhs.status == ConstantEvaluationStatus::Error) {
            return rhs;
        }

        if (result.status == ConstantEvaluationStatus::NotConstant ||
            rhs.status == ConstantEvaluationStatus::NotConstant) {
            result = {
                ConstantEvaluationStatus::NotConstant,
                std::nullopt,
                std::nullopt
            };

            continue;
        }

        if (!result.value.has_value() || !rhs.value.has_value() ||
            !std::holds_alternative<Integer>(*result.value) ||
            !std::holds_alternative<Integer>(*rhs.value)) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Aritmeticka operace vyzaduje celočíselné operandy."
            };
        }

        const Integer lhsValue = std::get<Integer>(*result.value);
        const Integer rhsValue = std::get<Integer>(*rhs.value);

        std::optional<Integer> value;

        const std::string operation =
            ctx->children[2 * i - 1]->getText();

        if (operation == "plus") {
            value = checkedAdd(lhsValue, rhsValue);
        } else if (operation == "mínus") {
            value = checkedSubtract(lhsValue, rhsValue);
        }

        if (!value.has_value()) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Preteceni pri aritmeticke operaci."
            };
        }

        result = {
            ConstantEvaluationStatus::Constant,
            ConstantValue{*value},
            std::nullopt
        };
    }

    return result;
}  

std::any ConstantExpressionEvaluator::visitMultiplicative(
    JazykParser::MultiplicativeContext* ctx
) {
    ConstantEvaluationResult result =
        std::any_cast<ConstantEvaluationResult>(
            visit(ctx->unary(0))
        );

    for (std::size_t i = 1; i < ctx->unary().size(); ++i) {
        const ConstantEvaluationResult rhs =
            std::any_cast<ConstantEvaluationResult>(
                visit(ctx->unary(i))
            );

        const std::string operation =
            ctx->children[2 * i - 1]->getText();

        if (result.status == ConstantEvaluationStatus::Error) {
            return result;
        }

        if (rhs.status == ConstantEvaluationStatus::Error) {
            return rhs;
        }

        if (operation == "děleno" &&
            rhs.status == ConstantEvaluationStatus::Constant &&
            rhs.value.has_value() &&
            std::holds_alternative<Integer>(*rhs.value) &&
            std::get<Integer>(*rhs.value) == 0) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Deleni nulou."
            };
        }

        if (result.status == ConstantEvaluationStatus::NotConstant ||
            rhs.status == ConstantEvaluationStatus::NotConstant) {
            result = {
                ConstantEvaluationStatus::NotConstant,
                std::nullopt,
                std::nullopt
            };

            continue;
        }

        if (!result.value.has_value() || !rhs.value.has_value() ||
            !std::holds_alternative<Integer>(*result.value) ||
            !std::holds_alternative<Integer>(*rhs.value)) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Aritmeticka operace vyzaduje celočíselné operandy."
            };
        }

        const Integer lhsValue = std::get<Integer>(*result.value);
        const Integer rhsValue = std::get<Integer>(*rhs.value);

        std::optional<Integer> value;

        if (operation == "krát") {
            value = checkedMultiply(lhsValue, rhsValue);
        } else if (operation == "děleno") {
            value = checkedDivide(lhsValue, rhsValue);
        }

        if (!value.has_value()) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Preteceni pri aritmeticke operaci."
            };
        }

        result = {
            ConstantEvaluationStatus::Constant,
            ConstantValue{*value},
            std::nullopt
        };
    }

    return result;
}

std::any ConstantExpressionEvaluator::visitUnary(
    JazykParser::UnaryContext* ctx
) {
    if (ctx->primary() != nullptr) {
        return visit(ctx->primary());
    }

    const ConstantEvaluationResult operand =
        std::any_cast<ConstantEvaluationResult>(
            visit(ctx->unary())
        );

    if (operand.status != ConstantEvaluationStatus::Constant) {
        return operand;
    }

    if (!operand.value.has_value()) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Error,
            std::nullopt,
            std::nullopt
        };
    }

    if (ctx->MINUS() != nullptr) {
        if (!std::holds_alternative<long long>(*operand.value)) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Unarni minus vyzaduje celočíselný operand."
            };
        }

        const long long value =
            std::get<long long>(*operand.value);

            const long long result = -value;

        if (result < std::numeric_limits<std::int32_t>::min() ||
            result > std::numeric_limits<std::int32_t>::max()) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Preteceni pri aplikaci unarniho minusu."
            };
        }
        
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Constant,
            ConstantValue{result},
            std::nullopt
        };
    }

    if (ctx->NE() != nullptr) {
        if (!std::holds_alternative<bool>(*operand.value)) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Logicka negace vyzaduje logicky operand."
            };
        }

        const bool value =
            std::get<bool>(*operand.value);

        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Constant,
            ConstantValue{!value},
            std::nullopt
        };
    }

    return ConstantEvaluationResult{
        ConstantEvaluationStatus::Error,
        std::nullopt,
        std::nullopt
    };
} 


std::any ConstantExpressionEvaluator::visitPrimary(
    JazykParser::PrimaryContext* ctx
) {
    if (ctx->INTEGER() != nullptr) {
        try {
            const long long value = std::stoll(
                ctx->INTEGER()->getText()
            );

            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Constant,
                ConstantValue{value},
                std::nullopt
            };
        } catch (const std::out_of_range&) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                "Ciselny literal je mimo podporovany rozsah."
            };
        }
    }

    if (ctx->PRAVDA() != nullptr) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Constant,
            ConstantValue{true},
            std::nullopt
        };
    }

    if (ctx->NEPRAVDA() != nullptr) {
        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Constant,
            ConstantValue{false},
            std::nullopt
        };
    }

    if (ctx->IDENTIFIER() != nullptr) {
        const std::string name = ctx->IDENTIFIER()->getText();
        const Symbol* symbol = symbols_.lookup(name);

        if (symbol == nullptr) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                std::nullopt
            };
        }

        if (symbol->kind == SymbolKind::Variable) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::NotConstant,
                std::nullopt,
                std::nullopt
            };
        }

        if (!symbol->constantValue.has_value()) {
            return ConstantEvaluationResult{
                ConstantEvaluationStatus::Error,
                std::nullopt,
                std::nullopt
            };
        }

        return ConstantEvaluationResult{
            ConstantEvaluationStatus::Constant,
            symbol->constantValue,
            std::nullopt
        };
    }

    if (ctx->expression() != nullptr) {
        return visit(ctx->expression());
    }

    return ConstantEvaluationResult{
        ConstantEvaluationStatus::Error,
        std::nullopt,
        std::nullopt
    };
}

} // namespace semantic