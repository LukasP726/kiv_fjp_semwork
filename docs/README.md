# Architektura překladače JAZYK

## 1. Cíl

Cílem projektu je vytvořit překladač, který převádí zdrojové programy v jazyce JAZYK do instrukčního jazyka PL/0.

Překladač je implementován v C++17. Pro lexikální a syntaktickou analýzu využívá nástroj ANTLR 4.13.2 a jeho C++ runtime.

Architektura je navržena jako posloupnost samostatných fází zpracování. Jednotlivé komponenty mají oddělenou odpovědnost, což umožňuje jejich nezávislý vývoj a pozdější rozšiřování jazyka.

## 2. Fáze zpracování

### 2.1 Načtení zdrojového souboru

Program obdrží cestu ke zdrojovému souboru jako argument příkazové řádky. Obsah souboru je načten a předán lexikálnímu analyzátoru.

Tato část je implementována.

### 2.2 Lexikální analýza

Lexer vytvořený z gramatiky `grammar/Jazyk.g4` převádí vstupní text na posloupnost tokenů.

Tokeny zahrnují zejména:

- klíčová slova,
- identifikátory,
- celočíselné literály,
- operátory,
- oddělovače příkazů.

Lexikální pravidla jsou definována v gramatice ANTLR. Vygenerované zdrojové soubory se nacházejí v adresáři `generated/`.

Tato část je implementována.

### 2.3 Syntaktická analýza

Parser kontroluje, zda posloupnost tokenů odpovídá syntaxi jazyka JAZYK.

Výsledkem je parse tree (syntaktický strom) vytvořený ANTLR. Ten zachycuje strukturu vstupního programu a slouží jako vstup pro následné zpracování.

Syntaktické chyby jsou zachytávány pomocí chybového posluchače a obsahují informaci o místě jejich výskytu, zejména číslo řádku a sloupce.

Tato část je implementována.

### 2.4 Sémantická analýza

Sémantická analýza ověřuje význam programu a kontroluje, zda jsou jednotlivé konstrukce použity v souladu s pravidly jazyka.

Aktuální implementace využívá návrhový vzor Visitor nad parse tree vytvořeným ANTLR. Sémantický analyzátor postupně prochází jednotlivé konstrukce programu a provádí jejich kontrolu.

Součástí této fáze je:

- **Tabulka symbolů** – uchovává informace o deklarovaných identifikátorech, jejich typech, druzích a rozsazích platnosti.
- **Správa rozsahů platnosti** – podporuje vnořené bloky, vyhledávání symbolů v nadřazených rozsazích a zastínění identifikátorů.
- **Kontrola deklarací** – ověřuje, zda jsou identifikátory deklarovány před použitím a zda nedochází k duplicitním deklaracím v rámci jednoho rozsahu.
- **Typová kontrola** – ověřuje kompatibilitu operandů, výrazů, podmínek a přiřazení.
- **Kontrola konstant** – rozlišuje proměnné a konstanty a zakazuje změnu hodnoty konstanty.
- **Diagnostika chyb** – zaznamenává sémantické chyby včetně místa jejich výskytu.

Pro interní zpracování chyb používá analyzátor speciální typ `Type::Error`. Nejde o typ dostupný v jazyce JAZYK, ale o interní stav, který umožňuje propagovat již zachycenou chybu a omezovat vznik následných diagnostik způsobených stejným problémem. Analýza přitom pokračuje, aby bylo možné odhalit i další nezávislé chyby v programu.

Sémantická analýza a tabulka symbolů jsou implementovány a pokryty samostatnými automatickými testy.

### 2.5 Generování PL/0

Po úspěšném dokončení sémantické analýzy bude následovat generování instrukcí cílového jazyka PL/0.

Generátor bude zodpovědný zejména za:

- překlad deklarací proměnných a konstant,
- vyhodnocování výrazů,
- překlad přiřazení,
- překlad podmínek a cyklů,
- zpracování vstupu a výstupu,
- překlad podprogramů.

Konkrétní mapování konstrukcí jazyka JAZYK na instrukce PL/0 bude navrženo s ohledem na možnosti cílového interpretu.

Tato fáze zatím není implementována.

### 2.6 Spuštění cílového programu

Vygenerovaný kód bude možné spustit pomocí externího interpretu PL/0. Interpret není součástí překladače ani tohoto repozitáře.

Tato fáze bude ověřována integračními testy po implementaci generátoru.

## 3. Zásady návrhu

- Zdrojovou definicí syntaxe jazyka je `grammar/Jazyk.g4`.
- Vygenerované soubory v `generated/` se neupravují ručně.
- Sémantická pravidla jsou oddělena od lexikální a syntaktické analýzy.
- Tabulka symbolů je samostatnou komponentou sémantické analýzy.
- Generátor PL/0 bude oddělený od sémantického analyzátoru.
- Chybové diagnostiky mají obsahovat co nejpřesnější informaci o místě a příčině problému.
- Jednotlivé fáze zpracování mají být navrženy tak, aby bylo možné jejich implementaci rozšiřovat bez zásadních zásahů do ostatních částí překladače.
- Automatické testy ověřují chování jednotlivých komponent nezávisle na sobě.

## 4. Aktuální stav projektu

### Implementováno

- načtení zdrojového souboru,
- lexikální analýza pomocí ANTLR,
- syntaktická analýza pomocí ANTLR,
- detekce a diagnostika syntaktických chyb,
- sémantická analýza pomocí ANTLR Visitor,
- tabulka symbolů a správa vnořených rozsahů platnosti,
- kontrola deklarací a zastínění identifikátorů,
- typová kontrola celočíselných a logických výrazů,
- kontrola přiřazení a konstant,
- propagace interního chybového typu `Type::Error`,
- automatické unit testy a jejich spouštění pomocí CTest,
- sestavení projektu pomocí CMake.

### Plánováno

- vyhodnocování konstantních výrazů pomocí samostatného Visitoru,
- případná mezireprezentace programu nezávislá na ANTLR,
- generování instrukčního kódu PL/0,
- podpora dalších jazykových konstrukcí,
- integrační testy s externím interpretem PL/0.