# Architektura překladače JAZYK

## 1. Cíl

Cílem projektu je převádět zdrojové programy v jazyce JAZYK do instrukčního jazyka PL/0.

Překladač je implementován v C++17. ANTLR zajišťuje lexikální a syntaktickou analýzu.

## 2. Plánované fáze zpracování

### 2.1 Načtení zdrojového souboru

Program obdrží cestu ke zdrojovému souboru jako argument příkazové řádky. Obsah souboru se předá lexeru ANTLR.

Tato část je implementována.

### 2.2 Lexikální analýza

Lexer vytvořený z `grammar/Jazyk.g4` převádí vstupní text na posloupnost tokenů.

Tokeny zahrnují například:

* klíčová slova,
* identifikátory,
* celočíselné literály,
* operátory,
* oddělovače příkazů.

### 2.3 Syntaktická analýza

Parser kontroluje, zda posloupnost tokenů odpovídá gramatice jazyka.

Výsledkem je syntaktický strom. Aktuální implementace kontroluje syntaxi a hlásí chyby s číslem řádku a sloupce.

### 2.4 Sémantická analýza

Plánovaná fáze bude ověřovat význam programu, zejména:

* zda jsou proměnné a konstanty deklarovány před použitím,
* zda nedochází k duplicitním deklaracím v nepovoleném rozsahu platnosti,
* zda jsou operandy kompatibilních typů,
* zda mají podmínky logický typ,
* zda přiřazení respektují typ proměnné,
* zda program neodkazuje na neexistující symboly.

Součástí bude tabulka symbolů a správa rozsahů platnosti.

### 2.5 Generování PL/0

Po úspěšné sémantické analýze bude překladač generovat instrukce PL/0.

Generátor bude řešit zejména:

* deklarace proměnných,
* vyhodnocování výrazů,
* přiřazení,
* podmínky,
* cykly,
* vstup a výstup.

Konkrétní mapování konstrukcí na instrukce bude navrženo podle možností cílového interpretu.

Tato fáze zatím není implementována.

### 2.6 Spuštění cílového programu

Vygenerovaný kód bude spuštěn externím interpretem PL/0. Interpret není součástí překladače ani tohoto repozitáře.

## 3. Zásady návrhu

* Zdrojovou definicí syntaxe je `grammar/Jazyk.g4`.
* Vygenerované soubory v `generated/` se neupravují ručně.
* Sémantická pravidla mají být oddělena od samotného parsování.
* Generátor PL/0 bude oddělený od sémantické analýzy.
* Chyby mají obsahovat co nejpřesnější informaci o místě a příčině problému.
* Návrh má umožnit pozdější rozšíření jazyka bez nutnosti zásadního přepisování celého překladače.

## 4. Aktuální stav

Implementováno:

* načtení zdrojového souboru,
* lexer a parser ANTLR,
* detekce syntaktických chyb,
* sestavení pomocí CMake.

Plánováno:

* abstraktní sémantická vrstva,
* tabulka symbolů,
* typová kontrola,
* generování PL/0,
* integrační testy s interpretem.

