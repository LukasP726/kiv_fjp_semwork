#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "Type.h"

namespace semantic {

struct SourceLocation {
    std::size_t line = 0;
    std::size_t column = 0;
};

using ConstantValue = std::variant<long long, bool>;

struct Symbol {
    std::string name;
    SymbolKind kind;
    Type type;

    std::size_t scopeId;
    SourceLocation declarationLocation;

    // Vyplněno pouze pro konstanty.
    std::optional<ConstantValue> constantValue;
    // Typy parametrů procedury v pořadí deklarace.
    std::vector<Type> parameterTypes;
};

} // namespace seman

