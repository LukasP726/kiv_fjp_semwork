#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "Scope.h"
#include "Symbol.h"
#include "Type.h"

namespace semantic {

class SymbolTable {
public:
    SymbolTable();

    // Vytvoří nový vnořený rozsah.
    void enterScope(ScopeKind kind);

    // Opustí aktuální rozsah.
    // Globální rozsah nelze opustit.
    bool leaveScope();

    // Deklaruje symbol v aktuálním rozsahu.
    // Vrací false, pokud jméno již v tomto rozsahu existuje.
    bool declare(Symbol symbol);

    // Hledá symbol v aktuálním rozsahu a jeho předcích.
    const Symbol* lookup(const std::string& name) const;

    // Hledá symbol pouze v aktuálním rozsahu.
    const Symbol* lookupCurrentScope(
        const std::string& name
    ) const;

    // Vrátí ID aktuálního rozsahu.
    std::size_t currentScopeId() const;

    // Vrátí aktuální druh rozsahu.
    ScopeKind currentScopeKind() const;

    const Symbol* lookupFromScope(
        const std::string& name,
        std::size_t scopeId
    ) const;

    const Symbol* lookupInScope(
        const std::string& name,
        std::size_t scopeId
    ) const;

    std::size_t frameOwnerScopeId(std::size_t scopeId) const;

private:
    std::vector<std::unique_ptr<Scope>> scopes_;
    Scope* currentScope_ = nullptr;
    std::size_t nextScopeId_ = 0;
};

   

} // namespace seman

