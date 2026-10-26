# Specifikace jazyka JAZYK

Tento dokument popisuje aktuální návrh syntaxe jazyka JAZYK. Některá pravidla ještě nejsou ověřena sémantickou analýzou ani generováním kódu.

## 1. Základní principy

* Klíčová slova jsou v češtině.
* Identifikátory mohou obsahovat české znaky a podtržítko.
* Příkazy lze oddělovat novým řádkem nebo středníkem.
* Komentáře začínají znakem `#` a pokračují do konce řádku.
* Proměnné se deklarují s počáteční hodnotou.
* Jazyk je navržen jako striktně typovaný.

## 2. Datové typy

### Celočíselný typ

Deklarace:

```text
celočíselná proměnná počet je 10
```

### Logický typ

Deklarace:

```text
logická proměnná aktivní je pravda
```

Logické literály:

```text
pravda
nepravda
```

## 3. Proměnné a konstanty

Proměnná se deklaruje pomocí typu, slova `proměnná`, identifikátoru a počáteční hodnoty.

```text
celočíselná proměnná x je 5
logická proměnná hotovo je nepravda
```

Konstanty používají klíčové slovo `konstanta`:

```text
celočíselná konstanta limit je 100
```

Přiřazení:

```text
x je 20
```

Pravidla platnosti symbolů a neměnnosti konstant budou ověřována při sémantické analýze.

## 4. Aritmetické výrazy

Podporované operátory:

| Operátor | Význam                     |
| -------- | -------------------------- |
| `plus`   | sčítání                    |
| `mínus`  | odčítání nebo unární minus |
| `krát`   | násobení                   |
| `děleno` | celočíselné dělení         |

Příklad:

```text
celočíselná proměnná a1 je 5
celočíselná proměnná b1 je 8
celočíselná proměnná výsledek je a1 plus b1 krát 2
```

Výrazy lze uzavírat do závorek.

Dělení nulou bude řešeno jako běhová chyba. Přesné chování celočíselného dělení bude stanoveno při implementaci generátoru.

## 5. Logické výrazy

Operátory:

| Operátor | Význam         |
| -------- | -------------- |
| `a`      | logické AND    |
| `nebo`   | logické OR     |
| `ne`     | logická negace |

Příklad:

```text
logická proměnná první je pravda
logická proměnná druhá je nepravda
logická proměnná výsledek je první a druhá
```

Slova používaná jako klíčové operátory jsou rezervovaná. Například samostatné `a` nelze v současné gramatice použít jako identifikátor.

## 6. Porovnávání

Aktuální gramatika obsahuje tyto porovnávací operátory:

* `je rovno`
* `není rovno`
* `je větší než`
* `je menší než`
* `je větší nebo rovno`
* `je menší nebo rovno`

Příklad:

```text
pokud hodnota je větší než 10 pak
    vypiš hodnota
konec
```

Přesná pravidla kompatibility typů budou součástí sémantické analýzy.

## 7. Podmínky

Podmínka používá konstrukci `pokud`, `pak`, volitelně `jinak` a ukončovací slovo `konec`.

```text
pokud podmínka pak
    vypiš 1
jinak
    vypiš 0
konec
```

## 8. Cyklus

Cyklus `dokud` opakuje blok příkazů, dokud je podmínka pravdivá.

```text
celočíselná proměnná počitadlo je 0

dokud počitadlo je menší než 5 dělej
    vypiš počitadlo
    počitadlo je počitadlo plus 1
konec
```

## 9. Vstup a výstup

Načtení hodnoty:

```text
přečti hodnota
```

Výpis výrazu:

```text
vypiš hodnota
vypiš 42
```

Konkrétní implementace vstupu a výstupu závisí na možnostech cílového interpretu PL/0.

## 10. Ukázkový program

```text
celočíselná proměnná první je 5
celočíselná proměnná druhá je 8
celočíselná proměnná součet je první plus druhá

pokud součet je větší než 10 pak
    vypiš součet
jinak
    vypiš 0
konec
```

Tento program aktuálně slouží k ověření syntaktické analýzy. Zatím není možné očekávat jeho překlad do PL/0 ani skutečné vypsání výsledku.

