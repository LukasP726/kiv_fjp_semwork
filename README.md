# JAZYK – překladač českého programovacího jazyka do PL/0

JAZYK je experimentální imperativní programovací jazyk s českou syntaxí, vytvořený jako semestrální práce z předmětu KIV/FJP. Projekt obsahuje překladač implementovaný v C++17. Zdrojový program se zpracuje pomocí lexeru a parseru generovaných nástrojem ANTLR, následně projde sémantickou analýzou, generováním a validací mezireprezentace (IR), loweringem a generováním instrukcí cílového jazyka PL/0.

## Funkce jazyka

Jazyk podporuje celočíselný a logický datový typ, proměnné a konstanty, aritmetické a logické výrazy, porovnávání, podmíněné příkazy a několik druhů cyklů. K dispozici jsou také podprogramy s parametry předávanými hodnotou a návratovými hodnotami, výběr větve `VYBER`/`PRIPAD`, vstup a výstup a několik forem přiřazení.

Přehled hlavních konstrukcí:

| Oblast | Konstrukce |
|---|---|
| Deklarace | `celočíselná proměnná`, `logická proměnná`, `celočíselná konstanta`, `logická konstanta` |
| Přiřazení | jednoduché, řetězené a paralelní přiřazení |
| Podmínky | `POKUD`/`PAK`, volitelná větev `JINAK`, ternární operátor |
| Cykly | `DOKUD`/`DELEJ`, `PRO`/`OD`/`DO`, `OPAKUJ`/`DOKUD` a `DELEJ`/`DOKUD` |
| Výběr | `VYBER`, `PRIPAD`, volitelná větev `JINAK` |
| Podprogramy | `PROCEDURA`, parametry, volání pomocí `ZAVOLEJ`, návratová hodnota pomocí `VRACI` a `VRAT` |
| Vstup a výstup | `PRECTI` a `VYPIS` |
| Výrazy | `PLUS`, `MINUS`, `KRAT`, `DELENO`, `A`, `NEBO`, `NE`, relační operátory |

Identifikátory mohou obsahovat české znaky včetně diakritiky. Komentáře začínají znakem `#` a pokračují do konce řádku. Příkazy lze oddělovat novým řádkem nebo středníkem.

## Architektura překladače

Překlad probíhá v několika navazujících fázích:

1. **Lexikální a syntaktická analýza** – ANTLR zpracuje zdrojový text podle gramatiky `grammar/Jazyk.g4` a vytvoří syntaktický strom.
2. **Sémantická analýza** – návštěvník stromu kontroluje deklarace, rozsahy platnosti, druhy symbolů a typovou kompatibilitu operací a přiřazení.
3. **Generování IR** – syntaktické konstrukce se převádějí do typované mezireprezentace s virtuálními registry a explicitním řízením toku programu.
4. **Validace IR** – kontroluje se strukturální a typová konzistence mezireprezentace, návaznost řízení toku a použití virtuálních registrů.
5. **Lowering IR** – vyšší instrukce se převádějí na jednodušší instrukce vhodné pro cílový backend.
6. **PL/0 backend** – výsledná mezireprezentace se převádí na instrukce PL/0.

Implementace jednotlivých fází je rozdělena mezi adresáře `src/semantic`, `src/ir` a `src/backend`.

## Požadavky

Projekt používá C++17, CMake 3.20 nebo novější a ANTLR 4.13.2 včetně C++ runtime. Pro regenerování parseru z gramatiky je navíc potřeba Java a ANTLR JAR odpovídající verze.

CMake očekává ANTLR runtime v cestě nastavené proměnnou `ANTLR4_RUNTIME_DIR`. Pokud není nastavena, používá výchozí relativní cestu definovanou v `CMakeLists.txt`.

## Sestavení

V kořenovém adresáři projektu spusť:

```bash
./scripts/build.sh
```

Pokud je ANTLR C++ runtime umístěn jinde, předej jeho cestu:

```bash
ANTLR4_RUNTIME_DIR="$HOME/Documents/school/fjp/semestralka/tools/antlr4/Cpp" \
    ./scripts/build.sh
```

Skript sestaví projekt do adresáře `build/`. Výsledný překladač se nachází v `build/jazyk`.

## Spuštění

Překlad zdrojového souboru lze spustit například takto:

```bash
./build/jazyk examples/first_program.jazyk
```

Překladač po úspěšné analýze a překladu vytvoří výstupní kód PL/0. Konkrétní názvy vstupních příkladů se mohou lišit podle obsahu adresáře `examples`.

## Testování

Projekt používá CTest. Po sestavení lze spustit všechny registrované testy:

```bash
ctest --test-dir build --output-on-failure
```

V konfiguraci CMake jsou registrovány testovací cíle pro tabulku symbolů, sémantickou analýzu, vyhodnocování konstantních výrazů, generování IR, validaci IR, lowering IR a PL/0 backend. Testovací zdrojové soubory jsou v adresáři `tests/`.

## Regenerování parseru

Po změně gramatiky `grammar/Jazyk.g4` je nutné znovu vygenerovat C++ lexer, parser a visitor:

```bash
ANTLR_JAR="$HOME/Documents/school/fjp/semestralka/tools/antlr-4.13.2-complete.jar" \
    ./scripts/generate-parser.sh
```

Poté projekt znovu sestav:

```bash
ANTLR4_RUNTIME_DIR="$HOME/Documents/school/fjp/semestralka/tools/antlr4/Cpp" \
    ./scripts/build.sh
```

Zdrojovou pravdou pro syntaxi jazyka je `grammar/Jazyk.g4`; soubory v `generated/jazyk/grammar` jsou generované výstupy ANTLR a neměly by se ručně upravovat.

## Struktura projektu

```text
.
├── grammar/                  # Zdrojová ANTLR gramatika
├── generated/jazyk/grammar/  # Vygenerovaný lexer, parser a visitor
├── src/
│   ├── semantic/             # Tabulka symbolů a sémantická analýza
│   ├── ir/                   # Generování, validace a lowering IR
│   ├── backend/              # Generování instrukcí PL/0
│   └── main.cpp              # Vstupní bod překladače
├── tests/                    # Automatické testy
├── examples/                 # Ukázkové programy v jazyce JAZYK
├── scripts/                  # Skripty pro sestavení a generování parseru
├── docs/                     # Podrobnější dokumentace
├── CMakeLists.txt
└── README.md
```

## Známá omezení

Logické hodnoty jsou reprezentovány celočíselnými hodnotami `1` a `0`. Přímý výpis logického výrazu příkazem `VYPIS` není v současné podobě backendu podporován; logickou hodnotu lze použít v podmínce a podle její hodnoty vypsat celočíselný výsledek.

Sémantická kontrola úplnosti návratových cest nevrací zatím záruku, že každá cesta nevoid podprogramem skončí příkazem `VRAT`. Při používání funkcí je proto nutné zajistit návratovou hodnotu na všech relevantních cestách.

Podrobnější popis gramatiky, sémantiky a interní architektury bude uveden v dokumentech `docs/` a ve finální technické dokumentaci projektu.
