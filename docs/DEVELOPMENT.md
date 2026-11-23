# Vývojové prostředí

Tento dokument popisuje přípravu prostředí pro vývoj překladače JAZYK.

## 1. Požadavky

Projekt je vyvíjen primárně na Kali Linuxu. Základní postup je použitelný také na Debianu a podobných distribucích.

Potřebné nástroje:

* C++17 kompatibilní překladač, například GCC
* CMake 3.20 nebo novější
* Git
* pthreads
* vývojové soubory UUID
* ANTLR 4.13.2 C++ Runtime
* Java kompatibilní s ANTLR Tool 4.13.2, pokud je potřeba regenerovat parser

Základní systémové balíčky:

```bash
sudo apt update
sudo apt install -y build-essential cmake git uuid-dev
```

Ověření verzí:

```bash
g++ --version
cmake --version
git --version
```

## 2. Získání projektu

Projekt naklonuj ze svého týmového Git repozitáře.

Příklad:

```bash
git clone <URL_REPOZITARE>
cd jazyk
```

`<URL_REPOZITARE>` nahraď skutečnou adresou týmového repozitáře.

Adresář `build/` není součástí repozitáře. Vytvoří ho CMake při sestavení.

## 3. ANTLR

Projekt používá ANTLR 4.13.2.

Oficiální zdroje:

* ANTLR: https://github.com/antlr/antlr4
* Vydání 4.13.2: https://github.com/antlr/antlr4/releases/tag/4.13.2

Pro překladač potřebujeme dvě samostatné komponenty:

1. ANTLR Tool, který z gramatiky vytvoří zdrojové soubory lexeru a parseru.
2. ANTLR C++ Runtime, který je potřebný pro sestavení a běh našeho C++ programu.

Obě komponenty musí používat stejnou verzi: 4.13.2.

### 3.1 ANTLR Tool

Stáhni soubor `antlr-4.13.2-complete.jar` z oficiálních zdrojů ANTLR a ulož ho například do:

```text
~/tools/antlr/antlr-4.13.2-complete.jar
```

Ověř, že je Java dostupná:

```bash
java -version
```

Pokud Java není nainstalována, na Kali Linuxu lze použít:

```bash
sudo apt install -y default-jre
```

### 3.2 ANTLR C++ Runtime

Zdrojové soubory runtime získáš z oficiálního repozitáře ANTLR:

https://github.com/antlr/antlr4

Použij odpovídající vydání 4.13.2.

Runtime sestav podle jeho dokumentace. Pro běžné sestavení našeho projektu potřebujeme:

* hlavičky v `runtime/src`,
* statickou knihovnu `build/runtime/libantlr4-runtime.a`.

Příklad sestavení po získání zdrojů runtime:

```bash
cd <ADRESAR_ANTLR_CPP_RUNTIME>

cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DANTLR_BUILD_CPP_TESTS=OFF

cmake --build build --parallel
```

Přesný adresář `<ADRESAR_ANTLR_CPP_RUNTIME>` nahraď cestou ke kořeni C++ runtime, který obsahuje jeho `CMakeLists.txt`.

Po sestavení ověř:

```bash
test -f runtime/src/antlr4-runtime.h
test -f build/runtime/libantlr4-runtime.a
```

Oba příkazy by měly skončit úspěšně.

## 4. Konfigurace cesty k runtime

CMake potřebuje znát umístění ANTLR C++ Runtime.

Výchozí nastavení očekává adresář `antlr4/runtime/Cpp` vedle projektu `jazyk`. Toto umístění není povinné.

Pokud máš runtime například v `~/tools/antlr4/Cpp`, použij:

```bash
cmake -S . -B build \
    -DANTLR4_RUNTIME_DIR="$HOME/tools/antlr4/Cpp"
```

Následně:

```bash
cmake --build build --parallel
```

Alternativně lze cestu předat skriptu:

```bash
ANTLR4_RUNTIME_DIR="$HOME/tools/antlr4/Cpp" \
    ./scripts/build.sh
```

Zadaná cesta musí obsahovat `runtime/src/antlr4-runtime.h` a `build/runtime/libantlr4-runtime.a`.

Pokud se runtime přesune nebo změní jeho cesta, může být nutné odstranit starou CMake cache a znovu nakonfigurovat projekt:

```bash
rm -rf build
./scripts/build.sh
```

## 5. Sestavení překladače

V kořenovém adresáři projektu spusť:

```bash
./scripts/build.sh
```

Skript provede konfiguraci CMake a sestavení programu.

Výsledný spustitelný soubor:

```text
build/jazyk
```

Alternativní ruční postup:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## 6. Test syntaktické analýzy

Spusť:

```bash
./build/jazyk tests/prvni_program.jazyk
```

Úspěšný výsledek má obsahovat:

```text
Syntakticka analyza probehla uspesne
```

Záměrně chybný program lze otestovat například takto:

```bash
printf 'celočíselná proměnná x je\n' > /tmp/chybny_program.jazyk
./build/jazyk /tmp/chybny_program.jazyk
```

Překladač by měl ohlásit syntaktickou chybu a skončit s nenulovým návratovým kódem.

## 7. Spouštění automatických testů

Projekt používá CTest pro spouštění automatických testů.

Testy jsou rozděleny podle testované komponenty:

- `symbol_table` – ověřuje správnost symbolické tabulky, deklarování identifikátorů, vnořené rozsahy, vyhledávání symbolů a zastínění identifikátorů.
- `semantic_analyzer` – ověřuje sémantickou analýzu programu, typovou kontrolu výrazů, deklarace proměnných a konstant, přiřazování, práci s rozsahy a detekci sémantických chyb.
- `constant_expression_evaluator` – ověřuje vyhodnocování konstantních výrazů, práci s celočíselnými a logickými literály, konstantními identifikátory, unárními a aritmetickými operátory a detekci chyb při vyhodnocování, například dělení nulou nebo celočíselného přetečení.

Testy lze spustit z kořenového adresáře projektu:

```bash
ctest --test-dir build --output-on-failure
```

Parametr `--output-on-failure` zajistí zobrazení podrobností pouze u neúspěšných testů.

Po změně zdrojových souborů je nejprve nutné projekt znovu sestavit:

```bash
./scripts/build.sh
ctest --test-dir build --output-on-failure
```

Úspěšné spuštění všech testů je indikováno výstupem:

```text
100% tests passed, 0 tests failed
```

Testy sémantického analyzátoru kontrolují nejen výslednou validitu programu, ale také očekávaný počet diagnostik. To umožňuje ověřovat například správnou propagaci interního chybového typu `Type::Error` a potlačování následných diagnostik způsobených již zachycenou chybou.

## 8. Regenerování parseru

Zdrojová gramatika je v:

```text
grammar/Jazyk.g4
```

Vygenerované soubory jsou v `generated/`.

Po změně gramatiky je nutné parser znovu vygenerovat a projekt sestavit.

Pokud je JAR uložen v `~/tools/antlr/antlr-4.13.2-complete.jar`:

```bash
ANTLR_JAR="$HOME/tools/antlr/antlr-4.13.2-complete.jar" \
    ./scripts/generate-parser.sh

./scripts/build.sh
```

Pokud JAR chybí, skript skončí chybou a vypíše očekávanou cestu.

Vygenerované soubory patří do Git repozitáře. Po změně gramatiky proto zkontroluj:

```bash
git status --short
```

a zahrň odpovídající aktualizace `grammar/` a `generated/` do commitu.

## 9. Řešení problémů

### CMake nenajde ANTLR hlavičky

Zkontroluj:

```bash
ls "$ANTLR4_RUNTIME_DIR/runtime/src/antlr4-runtime.h"
```

### CMake nenajde statickou knihovnu

Zkontroluj:

```bash
ls "$ANTLR4_RUNTIME_DIR/build/runtime/libantlr4-runtime.a"
```

Pokud soubor neexistuje, runtime nebyl sestaven nebo používá jiné umístění výstupu.

### Chybí vygenerované soubory

Zkontroluj obsah adresáře `generated/`. Pokud chybí soubory lexeru nebo parseru, použij `scripts/generate-parser.sh`.

### Po změně gramatiky se objevují chyby kompilace

Ověř, že všechny vygenerované soubory pocházejí ze stejné verze gramatiky a stejné verze ANTLR. Potom projekt znovu sestav.

## 10. Externí interpret PL/0

Interpret PL/0 není součástí tohoto repozitáře.

Jeho získání, sestavení a použití bude zdokumentováno samostatně, jakmile bude dokončena první verze generování PL/0 kódu.

