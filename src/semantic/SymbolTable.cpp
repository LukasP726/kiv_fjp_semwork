#include "SymbolTable.h"

#include <stdexcept>
#include <utility>

namespace semantic {

SymbolTable::SymbolTable() {
    auto globalScope = std::make_unique<Scope>(
        nextScopeId_++,
        ScopeKind::Global
    );

    currentScope_ = globalScope.get();
    scopes_.push_back(std::move(globalScope));
}

void SymbolTable::enterScope(ScopeKind kind) {
    if (kind == ScopeKind::Global) {
        throw std::invalid_argument(
            "Nelze vytvorit dalsi globalni rozsah."
        );
    }

    auto scope = std::make_unique<Scope>(
        nextScopeId_++,
        kind,
        currentScope_
    );

    currentScope_ = scope.get();
    scopes_.push_back(std::move(scope));
}

bool SymbolTable::leaveScope() {
    if (currentScope_ == nullptr ||
        currentScope_->parent == nullptr) {
        return false;
    }

    currentScope_ = currentScope_->parent;
    return true;
}

bool SymbolTable::declare(Symbol symbol) {
    if (currentScope_ == nullptr) {
        throw std::logic_error(
            "SymbolTable nema aktualni rozsah."
        );
    }

    const auto existing =
        currentScope_->symbols.find(symbol.name);

    if (existing != currentScope_->symbols.end()) {
        return false;
    }

    symbol.scopeId = currentScope_->id;

    currentScope_->symbols.emplace(
        symbol.name,
        std::move(symbol)
    );

    return true;
}

const Symbol* SymbolTable::lookup(
    const std::string& name
) const {
    const Scope* scope = currentScope_;

    while (scope != nullptr) {
        const auto it = scope->symbols.find(name);

        if (it != scope->symbols.end()) {
            return &it->second;
        }

        scope = scope->parent;
    }

    return nullptr;
}

const Symbol* SymbolTable::lookupCurrentScope(
    const std::string& name
) const {
    if (currentScope_ == nullptr) {
        return nullptr;
    }

    const auto it = currentScope_->symbols.find(name);

    if (it == currentScope_->symbols.end()) {
        return nullptr;
    }

    return &it->second;
}

std::size_t SymbolTable::currentScopeId() const {
    if (currentScope_ == nullptr) {
        throw std::logic_error(
            "SymbolTable nema aktualni rozsah."
        );
    }

    return currentScope_->id;
}

ScopeKind SymbolTable::currentScopeKind() const {
    if (currentScope_ == nullptr) {
        throw std::logic_error(
            "SymbolTable nema aktualni rozsah."
        );
    }

    return currentScope_->kind;
}

const Symbol* SymbolTable::lookupFromScope(
    const std::string& name,
    std::size_t scopeId
) const {
    const Scope* scope = nullptr;

    for (const auto& candidate : scopes_) {
        if (candidate->id == scopeId) {
            scope = candidate.get();
            break;
        }
    }

    while (scope != nullptr) {
        const auto it = scope->symbols.find(name);

        if (it != scope->symbols.end()) {
            return &it->second;
        }

        scope = scope->parent;
    }

    return nullptr;
}

std::size_t SymbolTable::frameOwnerScopeId(
    std::size_t scopeId
) const {
    const Scope* scope = nullptr;

    for (const auto& candidate : scopes_) {
        if (candidate->id == scopeId) {
            scope = candidate.get();
            break;
        }
    }

    if (scope == nullptr) {
        throw std::out_of_range(
            "Neznamy identifikator rozsahu."
        );
    }

    while (scope->kind != ScopeKind::Global &&
           scope->kind != ScopeKind::Procedure) {
        scope = scope->parent;
    }

    return scope->id;
}

const Symbol* SymbolTable::lookupInScope(
    const std::string& name,
    std::size_t scopeId
) const {
    for (const auto& scope : scopes_) {
        if (scope->id != scopeId) {
            continue;
        }

        const auto it = scope->symbols.find(name);

        if (it == scope->symbols.end()) {
            return nullptr;
        }

        return &it->second;
    }

    return nullptr;
}

} // namespace semantic


