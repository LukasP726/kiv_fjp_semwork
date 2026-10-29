#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

#include "Symbol.h"
#include "Type.h"

namespace semantic {

struct Scope {
    std::size_t id;
    ScopeKind kind;

    Scope* parent = nullptr;

    std::unordered_map<std::string, Symbol> symbols;

    Scope(
        std::size_t scopeId,
        ScopeKind scopeKind,
        Scope* parentScope = nullptr
    )
        : id(scopeId),
          kind(scopeKind),
          parent(parentScope) {
    }
};

} // namespace semantic



