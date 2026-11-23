# JAZYK – překladač do PL/0

## 1. O projektu

JAZYK je experimentální programovací jazyk vytvořený v rámci semestrální práce z předmětu KIV/FJP.

Cílem projektu je navrhnout jednoduchý programovací jazyk s českou syntaxí a implementovat překladač do instrukčního jazyka PL/0.

Překladač je implementován v C++17. Pro lexikální a syntaktickou analýzu využívá ANTLR 4.13.2 a jeho C++ runtime. Sémantická analýza je implementována pomocí ANTLR Visitoru.

Projekt aktuálně obsahuje funkční lexikální, syntaktickou a sémantickou analýzu. Kontroluje deklarace identifikátorů, rozsahy platnosti, typovou kompatibilitu výrazů a další sémantická pravidla jazyka.

Generování instrukčního kódu PL/0 zatím není implementováno.

## 2. Použité technologie

- C++17
- CMake
- ANTLR 4.13.2
- ANTLR C++ Runtime 4.13.2
- PL/0 jako cílový jazyk

Pro sestavení jsou potřeba C++ překladač, CMake, systémové vývojové knihovny a sestavený ANTLR C++ Runtime.

Java je potřeba při regenerování parseru z gramatiky. Pro běžné sestavení lze využít již vygenerované zdrojové soubory uložené v repozitáři.

## 3. Struktura projektu

```text
jazyk/
├── grammar/       # Zdrojová gramatika ANTLR
├── generated/     # Vygenerovaný lexer, parser a visitor
├── src/           # Implementace překladače v C++
├── tests/         # Automatické testy a testovací programy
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

Program načte zdrojový soubor, provede syntaktickou a sémantickou analýzu a vypíše případné diagnostiky.

Při úspěšném dokončení analýzy potvrdí zpracování programu.

**Aktuální omezení:** Překladač zatím negeneruje instrukce PL/0 ani nespouští výsledný program.

## 5. Automatické testy

Projekt používá CTest pro spouštění automatických testů.

Testy aktuálně pokrývají zejména:

- správnost tabulky symbolů a práci s vnořenými rozsahy,
- deklarace proměnných a konstant,
- vyhledávání identifikátorů a jejich zastínění,
- typovou kontrolu výrazů a přiřazení,
- detekci sémantických chyb,
- propagaci interního chybového typu a potlačování následných diagnostik.

Testy lze spustit z kořenového adresáře projektu:

```bash
ctest --test-dir build --output-on-failure
```

Po změně zdrojových souborů je nejprve nutné projekt znovu sestavit:

```bash
./scripts/build.sh
ctest --test-dir build --output-on-failure
```

## 6. Regenerování parseru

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

## 7. Dokumentace

- [Vývojové prostředí a sestavení](docs/DEVELOPMENT.md)
- [Architektura překladače](docs/ARCHITECTURE.md)
- [Specifikace jazyka JAZYK](docs/LANGUAGE.md)

## 8. Aktuální stav

### Implementováno

- [x] Základní gramatika ANTLR
- [x] Generování C++ lexeru a parseru
- [x] Sestavení ANTLR C++ Runtime
- [x] Sestavení projektu pomocí CMake
- [x] Načítání zdrojového souboru
- [x] Detekce a diagnostika syntaktických chyb
- [x] Sémantická analýza pomocí ANTLR Visitor
- [x] Tabulka symbolů a správa rozsahů platnosti
- [x] Kontrola deklarací a zastínění identifikátorů
- [x] Typová kontrola celočíselných a logických výrazů
- [x] Kontrola přiřazení a konstant
- [x] Propagace interního chybového typu `Type::Error`
- [x] Automatické unit testy a jejich spouštění pomocí CTest

### Plánováno

- [ ] Vyhodnocování konstantních výrazů
- [ ] Generování instrukčního kódu PL/0
- [ ] Integrační testy s externím interpretem PL/0
- [ ] Další jazyková rozšíření

## 9. Spolupráce

Před změnou gramatiky je vhodné ověřit, jak se změna projeví na existujících testech. Po každé změně gramatiky je nutné aktualizovat vygenerované soubory a znovu sestavit projekt.

Základním pravidlem je udržovat zdrojovou gramatiku v `grammar/Jazyk.g4` a nepovažovat ručně upravené soubory v `generated/` za zdroj pravdy.