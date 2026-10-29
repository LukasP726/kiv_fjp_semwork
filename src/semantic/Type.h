#pragma once

namespace semantic {

enum class Type {
    Integer,
    Boolean
};

enum class SymbolKind {
    Variable,
    Constant
};

enum class ScopeKind {
    Global,
    IfBlock,
    WhileBlock
};

} // namespace semantic


