#pragma once

namespace semantic {

enum class Type {
    Integer,
    Boolean,
    Void,
    Error
};

enum class SymbolKind {
    Variable,
    Constant,
    Procedure
};

enum class ScopeKind {
    Global,
    IfBlock,
    WhileBlock,
    Procedure
};

} // namespace semantic