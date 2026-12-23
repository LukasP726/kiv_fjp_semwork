#pragma once

#include <cstddef>
#include <string>
#include <variant>

#include "../semantic/Type.h"

namespace ir {

using VirtualRegister = std::size_t;
using Label = std::size_t;

struct SymbolRef {
    std::size_t scopeId;
    std::string name;
};

struct LoadConstant {
    VirtualRegister result;
    std::variant<long long, bool> value;
};

struct LoadVariable {
    VirtualRegister result;
    SymbolRef symbol;
};

struct StoreVariable {
    SymbolRef symbol;
    VirtualRegister value;
};

enum class BinaryOperator {
    Add,
    Subtract,
    Multiply,
    Divide,

    Equal,
    NotEqual,
    LessThan,
    LessEqual,
    GreaterThan,
    GreaterEqual

};

struct BinaryOperation {
    BinaryOperator op;
    VirtualRegister result;
    VirtualRegister left;
    VirtualRegister right;
};

enum class UnaryOperator {
    Negate,
    LogicalNot
};

struct UnaryOperation {
    UnaryOperator op;
    VirtualRegister result;
    VirtualRegister operand;
};

struct Jump {
    Label target;
};

struct JumpIfFalse {
    VirtualRegister condition;
    Label target;
};

struct ReadInteger {
    SymbolRef target;
};

struct WriteInteger {
    VirtualRegister value;
};

struct Call {
    std::string procedure;
};

struct LabelDefinition {
    Label label;
};

struct DeclareVariable {
    SymbolRef symbol;
    semantic::Type type;
};

struct CopyValue {
    VirtualRegister destination;
    VirtualRegister source;
};

struct Return {};

using IRInstruction = std::variant<
    DeclareVariable,
    LoadConstant,
    LoadVariable,
    StoreVariable,
    CopyValue,
    BinaryOperation,
    UnaryOperation,
    Jump,
    JumpIfFalse,
    LabelDefinition,
    ReadInteger,
    WriteInteger,
    Call,
    Return
>;

} // namespace ir