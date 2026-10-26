# JAZYK — překladač do PL/0

## 1. O projektu

JAZYK je experimentální programovací jazyk vytvořený v rámci semestrální práce z předmětu KIV/FJP.

Cílem projektu je navrhnout jednoduchý programovací jazyk s českou syntaxí a implementovat překladač do instrukčního jazyka PL/0.

Překladač je implementován v C++ a pro lexikální a syntaktickou analýzu používá ANTLR 4.

Projekt je aktuálně ve fázi implementace základní infrastruktury překladače. Funkční je načtení zdrojového souboru a kontrola jeho syntaxe. Sémantická analýza a generování kódu PL/0 budou následovat.

## 2. Použité technologie

* C++17
* CMake
* ANTLR 4.13.2
* ANTLR C++ Runtime 4.13.2
* PL/0 jako cílový jazyk

Pro sestavení jsou potřeba C++ překladač, CMake, systémové vývojové knihovny a sestavený ANTLR C++ Runtime.

Java je potřeba při regenerování parseru z gramatiky. Pro běžné sestavení lze využít již vygenerované zdrojové soubory uložené v repozitáři.

## 3. Struktura projektu

```text
jazyk/
├── grammar/       # Zdrojová gramatika ANTLR
├── generated/     # Vygenerovaný lexer, parser a visitor
├── src/           # Implementace překladače v C++
├── tests/         # Testovací programy v jazyce JAZYK
├── scripts/       # Pomocné skripty
├── docs/          # Podrobnější dokumentace
├── CMakeLists.txt
└── README.md
```

## 4. Rychlý start

### Požadavky

Na Kali Linuxu nebo Debianu lze základní nástroje nainstalovat příkazy:

```bash
sudo apt update
sudo apt install -y build-essential cmake git uuid-dev
```

Před sestavením musí být k dispozici ANTLR C++ Runtime 4.13.2 včetně sestavené statické knihovny.

Postup instalace a konfigurace závislostí popisuje [dokumentace vývojového prostředí](docs/DEVELOPMENT.md).

### Sestavení

V kořenovém adresáři projektu spusť:

```bash
./scripts/build.sh
```

Pokud je ANTLR runtime umístěn mimo výchozí adresář, nastav proměnnou `ANTLR4_RUNTIME_DIR`:

```bash
ANTLR4_RUNTIME_DIR="/cesta/k/antlr4/Cpp" ./scripts/build.sh
```

Výsledný spustitelný soubor bude v `build/jazyk`.

### Spuštění

```bash
./build/jazyk tests/prvni_program.jazyk
```

Při úspěšné syntaktické analýze program vypíše potvrzení o zpracování souboru.

**Aktuální omezení:** Program zatím pouze kontroluje syntaxi. Negeneruje instrukce PL/0 ani nespouští výsledný program.

## 5. Regenerování parseru

Pokud se změní `grammar/Jazyk.g4`, je potřeba vygenerovat nové zdrojové soubory ANTLR.

Při dostupném JAR souboru:

```bash
ANTLR_JAR="$HOME/tools/antlr/antlr-4.13.2-complete.jar" \
    ./scripts/generate-parser.sh
```

Potom projekt znovu sestav:

```bash
./scripts/build.sh
```

Přesný postup včetně požadavků na verzi ANTLR je uveden v [dokumentaci vývojového prostředí](docs/DEVELOPMENT.md).

## 6. Dokumentace

* [Vývojové prostředí a sestavení](docs/DEVELOPMENT.md)
* [Architektura překladače](docs/ARCHITECTURE.md)
* [Specifikace jazyka JAZYK](docs/LANGUAGE.md)

## 7. Aktuální stav

* [x] Základní gramatika ANTLR
* [x] Generování C++ lexeru a parseru
* [x] Sestavení ANTLR C++ Runtime
* [x] Sestavení projektu pomocí CMake
* [x] Načítání zdrojového souboru
* [x] Základní hlášení syntaktických chyb
* [x] Úspěšná syntaktická analýza ukázkového programu
* [ ] Sémantická analýza
* [ ] Kontrola deklarací a typů
* [ ] Generování kódu PL/0
* [ ] Spuštění přeložených programů v interpretu PL/0
* [ ] Rozšířená sada automatických testů

## 8. Spolupráce

Před změnou gramatiky je vhodné ověřit, jak se změna projeví na existujících testech. Po každé změně gramatiky je nutné aktualizovat vygenerované soubory a znovu sestavit projekt.

Základním pravidlem je udržovat zdrojovou gramatiku v `grammar/Jazyk.g4` a nepovažovat ručně upravené soubory v `generated/` za zdroj pravdy.

