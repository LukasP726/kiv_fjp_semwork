#include <cassert>
#include <iostream>
#include <optional>
#include <string>

#include "../src/semantic/SymbolTable.h"

using namespace semantic;

namespace {

Symbol makeVariable(const std::string& name, Type type) {
    return Symbol{
        name,
        SymbolKind::Variable,
        type,
        0,
        SourceLocation{1, 0},
        std::nullopt
    };
}

void testGlobalDeclaration() {
    SymbolTable table;

    const bool declared = table.declare(
        makeVariable("x", Type::Integer)
    );

    assert(declared);

    const Symbol* symbol = table.lookup("x");

    assert(symbol != nullptr);
    assert(symbol->name == "x");
    assert(symbol->type == Type::Integer);
    assert(symbol->kind == SymbolKind::Variable);

    std::cout << "[OK] Global declaration\n";
}

void testDuplicateDeclaration() {
    SymbolTable table;

    assert(table.declare(
        makeVariable("x", Type::Integer)
    ));

    // Stejné jméno ve stejném rozsahu není povoleno.
    assert(!table.declare(
        makeVariable("x", Type::Boolean)
    ));

    // Původní symbol musí zůstat zachován.
    const Symbol* symbol = table.lookup("x");

    assert(symbol != nullptr);
    assert(symbol->type == Type::Integer);

    std::cout << "[OK] Duplicate declaration\n";
}

void testParentScopeLookup() {
    SymbolTable table;

    assert(table.declare(
        makeVariable("x", Type::Integer)
    ));

    table.enterScope(ScopeKind::IfBlock);

    // Vnitřní rozsah zdědí viditelnost vnějšího x.
    const Symbol* symbol = table.lookup("x");

    assert(symbol != nullptr);
    assert(symbol->type == Type::Integer);

    // x ale není deklarováno přímo ve vnitřním rozsahu.
    assert(table.lookupCurrentScope("x") == nullptr);

    std::cout << "[OK] Parent scope lookup\n";
}

void testShadowing() {
    SymbolTable table;

    assert(table.declare(
        makeVariable("x", Type::Integer)
    ));

    const Symbol* outerSymbol = table.lookup("x");

    table.enterScope(ScopeKind::IfBlock);

    assert(table.declare(
        makeVariable("x", Type::Boolean)
    ));

    // Ve vnitřním rozsahu je vidět nová deklarace.
    const Symbol* innerSymbol = table.lookup("x");

    assert(innerSymbol != nullptr);
    assert(innerSymbol->type == Type::Boolean);

    // Oba symboly existují nezávisle na sobě.
    assert(innerSymbol != outerSymbol);
    assert(outerSymbol->type == Type::Integer);

    std::cout << "[OK] Identifier shadowing\n";
}

void testScopeExit() {
    SymbolTable table;

    assert(table.declare(
        makeVariable("outer", Type::Integer)
    ));

    table.enterScope(ScopeKind::IfBlock);

    assert(table.declare(
        makeVariable("inner", Type::Boolean)
    ));

    assert(table.lookup("inner") != nullptr);

    // Opustíme vnitřní rozsah.
    assert(table.leaveScope());

    // Vnější symbol je opět dostupný.
    assert(table.lookup("outer") != nullptr);

    // Vnitřní symbol už není viditelný.
    assert(table.lookup("inner") == nullptr);

    std::cout << "[OK] Scope exit\n";
}

void testUnknownIdentifier() {
    SymbolTable table;

    assert(table.lookup("nonexistent") == nullptr);

    std::cout << "[OK] Unknown identifier\n";
}

void testCannotLeaveGlobalScope() {
    SymbolTable table;

    // Globální rozsah nelze opustit.
    assert(!table.leaveScope());

    assert(table.currentScopeKind() == ScopeKind::Global);

    std::cout << "[OK] Global scope protection\n";
}

} // namespace

int main() {
    testGlobalDeclaration();
    testDuplicateDeclaration();
    testParentScopeLookup();
    testShadowing();
    testScopeExit();
    testUnknownIdentifier();
    testCannotLeaveGlobalScope();

    std::cout << "\nAll symbol table tests passed.\n";

    return 0;
}
