# Jazyk JAZYK – referenční příručka

Tento dokument popisuje syntaxi a základní sémantiku jazyka JAZYK podle gramatiky ANTLR použité v projektu. JAZYK je imperativní programovací jazyk s českými klíčovými slovy. Jeho překladač převádí zdrojový program do instrukcí cílového jazyka PL/0.

## 1. Základní pravidla zápisu

Program se skládá z deklarací podprogramů a posloupnosti příkazů. Podle gramatiky jsou deklarace podprogramů umístěny před hlavní posloupnost příkazů.

Jednotlivé příkazy lze oddělit jedním nebo více znaky nového řádku, případně středníkem. Komentář začíná znakem `#` a pokračuje až do konce řádku. Mezery a tabulátory se ignorují.

Identifikátory mohou obsahovat písmena anglické a české abecedy, podtržítko a číslice. První znak nesmí být číslice.

Klíčová slova a operátory jsou definovány jako samostatné tokeny, a proto je nelze použít jako identifikátory. Například samotné písmeno `a` je rezervováno pro logický operátor AND.

## 2. Datové typy

Jazyk definuje dva základní datové typy:

| Typ | Klíčové slovo | Význam |
|---|---|---|
| Celočíselný | `celočíselná` | Celočíselná hodnota |
| Logický | `logická` | Pravdivostní hodnota |

Logické hodnoty jsou reprezentovány literály `pravda` a `nepravda`. V cílovém kódu jsou reprezentovány celočíselnými hodnotami `1` a `0`.

## 3. Proměnné a konstanty

Proměnná se deklaruje uvedením typu, klíčového slova `proměnná`, identifikátoru, operátoru `je` a inicializačního výrazu.

Příklad:

```text
celočíselná proměnná pocet je 10
logická proměnná aktivni je pravda
```

Konstanty mají obdobnou syntaxi, ale používají klíčové slovo `konstanta`.

```text
celočíselná konstanta limit je 100
logická konstanta povoleno je nepravda
```

Konstantu nelze následně použít jako cíl přiřazení.

## 4. Přiřazení

### 4.1 Jednoduché přiřazení

Jednoduché přiřazení přiřadí hodnotu výrazu jedné proměnné.

```text
pocet je 25
```

### 4.2 Řetězené přiřazení

Řetězené přiřazení umožňuje přiřadit výsledek jednoho výrazu více proměnným.

```text
x je y je z je 42
```

Pravý výraz se vyhodnotí jednou a jeho hodnota se přiřadí všem uvedeným proměnným.

### 4.3 Paralelní přiřazení

Paralelní přiřazení umožňuje přiřadit více výrazů více proměnným.

```text
x, y je 10, 20
```

Lze jej využít například pro výměnu hodnot dvou proměnných:

```text
x, y je y, x
```

Při paralelním přiřazení se nejprve vyhodnotí všechny výrazy na pravé straně a teprve poté se provedou zápisy do cílových proměnných. Počet cílových proměnných a výrazů musí odpovídat.

## 5. Podmíněný příkaz

Podmíněný příkaz začíná klíčovým slovem `pokud`, po podmínce následuje `pak` a tělo příkazu. Volitelná větev `jinak` určuje alternativní posloupnost příkazů. Konstrukci uzavírá `konec`.

```text
pokud pocet je větší než 0 pak
    vypiš pocet
jinak
    vypiš 0
konec
```

### 5.1 Ternární operátor

Podmíněný výraz lze zapsat pomocí ternárního operátoru `? :`.

```text
celočíselná proměnná vysledek je
    (pocet je větší než 0) ? 1 : 0
```

Výraz před otazníkem určuje, zda se vybere výraz za `?`, nebo výraz za `:`.

## 6. Cykly

### 6.1 Cyklus DOKUD

Cyklus `dokud` vyhodnocuje podmínku před každým průchodem tělem.

```text
dokud pocet je menší než 10 dělej
    pocet je pocet plus 1
konec
```

Pokud podmínka při prvním vyhodnocení není pravdivá, tělo cyklu se neprovede.

### 6.2 Cyklus FOR

Cyklus `pro` používá řídicí proměnnou a dolní a horní mez.

```text
pro i od 1 do 10 dělej
    vypiš i
konec
```

### 6.3 Cyklus OPAKUJ–DOKUD

Konstrukce `opakuj` provede tělo a následně vyhodnotí podmínku `dokud`.

```text
opakuj
    pocet je pocet plus 1
dokud pocet je rovno 10
```

Tělo cyklu se provede alespoň jednou.

### 6.4 Cyklus DĚLEJ–DOKUD

Konstrukce `dělej` rovněž provede tělo před vyhodnocením podmínky.

```text
dělej
    pocet je pocet plus 1
dokud pocet je menší než 10
```

Cyklus pokračuje, dokud je podmínka pravdivá, a tělo se tedy provede alespoň jednou.

## 7. Výběr z více možností

Příkaz `vyber` vyhodnotí řídicí výraz a porovná jej s celočíselnými hodnotami jednotlivých větví `pripad`. Volitelná větev `jinak` se použije, pokud žádná větev neodpovídá.

```text
vyber hodnota
    pripad 1:
        vypiš 100
    pripad 2:
        vypiš 200
    jinak:
        vypiš 0
konec
```

Každá větev `pripad` je označena celočíselným literálem.

## 8. Podprogramy

Podprogram se deklaruje klíčovým slovem `procedura`, názvem a volitelným seznamem parametrů. Parametr tvoří datový typ a identifikátor.

```text
procedura vypisHodnotu(celočíselná hodnota)
    vypiš hodnota
konec
```

Parametry jsou předávány hodnotou, takže podprogram pracuje s hodnotami předanými při volání.

### 8.1 Volání procedury

Podprogram bez návratové hodnoty se volá pomocí klíčového slova `zavolej`.

```text
zavolej vypisHodnotu(42)
```

### 8.2 Návratové hodnoty

Podprogram může deklarovat návratový typ pomocí klíčového slova `vrací`. Návratová hodnota se předává příkazem `vrať`.

```text
procedura secti(celočíselná x, celočíselná y) vrací celočíselná
    vrať x plus y
konec
```

Volání podprogramu s návratovou hodnotou je výraz a lze jej použít například při inicializaci proměnné nebo v jiném výrazu.

```text
celočíselná proměnná vysledek je secti(10, 20)
vypiš vysledek
```

Podporován je také logický návratový typ.

```text
procedura jeKladne(celočíselná hodnota) vrací logická
    vrať hodnota je větší než 0
konec
```

Sémantická analýza kontroluje, zda typ návratové hodnoty odpovídá deklarovanému typu podprogramu.

## 9. Vstup a výstup

Příkaz `přečti` načte vstup do proměnné.

```text
celočíselná proměnná vstup je 0
přečti vstup
```

Příkaz `vypiš` vyhodnotí výraz a vypíše jeho hodnotu.

```text
vypiš vstup
vypiš vstup plus 1
```

V aktuální implementaci je výstupní instrukce `WriteInteger` určena pro celočíselné hodnoty. Přímý výpis logické hodnoty proto není podporován. Logickou hodnotu lze nejprve zpracovat podmínkou a podle výsledku vypsat celočíselnou hodnotu.

## 10. Výrazy a operátory

Výrazy mohou obsahovat celočíselné literály, logické literály, identifikátory, volání funkcí a závorky.

### 10.1 Literály

```text
0
42
pravda
nepravda
```

### 10.2 Aritmetické operátory

| Zápis | Význam |
|---|---|
| `plus` | Sčítání |
| `mínus` nebo `-` | Odčítání a unární negace |
| `krát` | Násobení |
| `děleno` | Dělení |

### 10.3 Relační operátory

| Zápis | Význam |
|---|---|
| `je rovno` | Rovnost |
| `není rovno` | Nerovnost |
| `je větší než` | Větší než |
| `je menší než` | Menší než |
| `je větší nebo rovno` | Větší nebo rovno |
| `je menší nebo rovno` | Menší nebo rovno |

### 10.4 Logické operátory

| Zápis | Význam |
|---|---|
| `a` | Logické AND |
| `nebo` | Logické OR |
| `ne` | Logická negace |

### 10.5 Priorita operátorů

Gramatika definuje následující pořadí od nejnižší priority k nejvyšší:

1. Ternární operátor `? :`.
2. Logické OR (`nebo`).
3. Logické AND (`a`).
4. Relační operátory.
5. Sčítání a odčítání.
6. Násobení a dělení.
7. Unární `ne` a unární mínus.
8. Primární výrazy – literály, identifikátory, volání funkcí a výrazy v závorkách.

Závorky lze použít ke změně obvyklého pořadí vyhodnocení.

## 11. Kompletní příklad

Následující program ukazuje deklaraci funkce s návratovou hodnotou, proměnné, cyklus, podmínku a výstup.

```text
procedura secti(celočíselná x, celočíselná y) vrací celočíselná
    vrať x plus y
konec

celočíselná proměnná soucet je secti(10, 20)
celočíselná proměnná i je 0

dokud i je menší než 3 dělej
    vypiš soucet plus i
    i je i plus 1
konec

pokud soucet je rovno 30 pak
    vypiš 1
jinak
    vypiš 0
konec
```

## 12. Omezení a poznámky

Tato příručka popisuje syntaxi podle gramatiky dodané pro projekt a doplňuje ji o známé sémantické vlastnosti implementace.

Logické hodnoty lze používat ve výrazech, podmínkách a návratových hodnotách, avšak přímý výpis logické hodnoty pomocí celočíselné instrukce `WriteInteger` není podporován.

Sémantická analýza podle dosud ověřeného stavu nekontroluje úplnost návratových cest všech podprogramů s návratovým typem. Je proto nutné zajistit, aby každá relevantní cesta vykonávání obsahovala příkaz `vrať`.

Před odevzdáním je nutné ověřit, že publikovaný soubor `grammar/Jazyk.g4` odpovídá verzi, podle které byla tato příručka vytvořena, zejména pravidla `procedureDeclaration`, `returnStatement`, `functionCall` a lexerové tokeny `VRACI` a `VRAT`.
