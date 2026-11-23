#pragma once

#include <optional>
#include <string>

#include "JazykBaseVisitor.h"
#include "SymbolTable.h"

namespace semantic {

enum class ConstantEvaluationStatus {
    Constant,
    NotConstant,
    Error
};

struct ConstantEvaluationResult {
    ConstantEvaluationStatus status;
    std::optional<ConstantValue> value;
    std::optional<std::string> errorMessage;
};

class ConstantExpressionEvaluator final : public JazykBaseVisitor {
public:
    explicit ConstantExpressionEvaluator(const SymbolTable& symbols);

    ConstantEvaluationResult evaluate(
        JazykParser::ExpressionContext* expression
    );

private:
    const SymbolTable& symbols_;

    std::any visitExpression(
        JazykParser::ExpressionContext* ctx
    ) override;

    std::any visitLogicalOr(
        JazykParser::LogicalOrContext* ctx
    ) override;

    std::any visitLogicalAnd(
        JazykParser::LogicalAndContext* ctx
    ) override;

    std::any visitComparison(
        JazykParser::ComparisonContext* ctx
    ) override;

    std::any visitAdditive(
        JazykParser::AdditiveContext* ctx
    ) override;

    std::any visitMultiplicative(
        JazykParser::MultiplicativeContext* ctx
    ) override;

    std::any visitUnary(
        JazykParser::UnaryContext* ctx
    ) override;

    std::any visitPrimary(
        JazykParser::PrimaryContext* ctx
    ) override;
};

} // namespace semantic