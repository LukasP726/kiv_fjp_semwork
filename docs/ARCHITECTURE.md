# Architektura překladače JAZYK

Tento dokument popisuje architekturu překladače českého imperativního jazyka JAZYK a vztahy mezi jeho hlavními částmi. Základní návrhovou myšlenkou je oddělit syntaktickou a sémantickou analýzu zdrojového programu od jeho reprezentace v mezikódu a od konkrétního generování instrukcí PL/0.

## Překladová pipeline

Překlad je rozdělen do následujících fází:

```text
Zdrojový program
       |
       v
ANTLR lexer a parser
       |
       v
Syntaktický strom
       |
       v
Sémantická analýza
       |
       v
Generování IR
       |
       v
Validace IR
       |
       v
Lowering IR
       |
       v
PL/0 backend
       |
       v
Program v PL/0
```

Jednotlivé fáze mají odlišnou odpovědnost. Parser ověřuje syntaktickou strukturu programu podle gramatiky. Sémantická analýza řeší význam identifikátorů, jejich rozsahy platnosti a typovou správnost. Generátor IR převádí konstrukce jazyka do mezireprezentace, která již není závislá na konkrétní syntaxi. Validátor ověřuje její vnitřní konzistenci. Lowering převádí vyšší konstrukce IR na jednodušší podobu a backend následně generuje instrukce cílového virtuálního stroje PL/0.

## Lexikální a syntaktická analýza

Zdrojová gramatika je uložena v `grammar/Jazyk.g4` a je určena pro ANTLR. Gramatika definuje parserová pravidla jazyka i lexerová pravidla pro klíčová slova, operátory, literály, identifikátory, komentáře a oddělovače příkazů.

ANTLR generuje C++ lexer, parser a návštěvnická rozhraní. Generované soubory jsou odděleny od ručně psané implementace; při změně gramatiky se mají znovu vytvořit skriptem projektu, nikoli ručně upravovat.

Gramatika rozlišuje příkazy, deklarace, podprogramy a výrazy. Výrazy jsou rozděleny podle precedence operátorů: logické OR, logické AND, porovnání, sčítání a odčítání, násobení a dělení, unární operátory a primární výrazy. Tím parser zachovává obvyklou prioritu operátorů bez nutnosti řešit ji až v sémantické analýze.

## Sémantická analýza

Sémantická analýza pracuje nad syntaktickým stromem prostřednictvím ANTLR visitorů. Jejím úkolem je ověřit, že syntakticky správný program dává smysl z hlediska deklarací a typů.

Tabulka symbolů uchovává informace o deklarovaných identifikátorech a jejich vlastnostech. Rozsahy platnosti jsou reprezentovány hierarchií scope, takže analýza může rozlišovat globální deklarace a deklarace uvnitř bloků nebo podprogramů. Symboly mají druh, například proměnná, konstanta nebo podprogram, a typ. Jazyk používá celočíselný a logický typ; podprogram bez návratové hodnoty má typ `Void`.

Sémantická analýza kontroluje zejména:

- zda je použitý identifikátor deklarován a je dostupný v daném rozsahu platnosti;
- zda se s identifikátorem zachází v souladu s jeho druhem, například zda se nepřiřazuje do konstanty;
- zda mají operandy operací očekávané typy;
- zda jsou přiřazované a předávané hodnoty typově kompatibilní;
- zda volání podprogramu odpovídá jeho deklarovanému počtu a typům parametrů;
- zda příkaz návratu odpovídá návratovému typu aktuálního podprogramu.

Konkrétní rozsah kontrol je dán implementací návštěvníků v `src/semantic`. Sémantická analýza také poskytuje informace, které následné fáze používají při generování IR.

## Mezireprezentace IR

Mezireprezentace je definována v `src/ir`. Její instrukce jsou reprezentovány typy C++ a sjednoceny pomocí `std::variant`, takže jedna instrukce programu může být jedním z definovaných druhů operací. Virtuální registr i návěští jsou reprezentovány typem `std::size_t`.

Mezi základní instrukce patří:

| Instrukce | Význam |
|---|---|
| `DeclareVariable` | deklarace proměnné a jejího typu |
| `LoadConstant` | načtení celočíselné nebo logické konstanty do virtuálního registru |
| `LoadVariable` | načtení hodnoty proměnné |
| `StoreVariable` | zápis hodnoty do proměnné |
| `CopyValue` | kopírování hodnoty mezi virtuálními registry |
| `BinaryOperation` | binární aritmetická nebo relační operace |
| `UnaryOperation` | unární aritmetická negace nebo logická negace |
| `Jump` | nepodmíněný skok na návěští |
| `JumpIfFalse` | podmíněný skok při nepravdivé podmínce |
| `LabelDefinition` | definice cílového návěští |
| `ReadInteger`, `WriteInteger` | celočíselný vstup a výstup |
| `ReadCharacter`, `WriteCharacter` | znakový vstup a výstup |
| `Call` | volání podprogramu s argumenty a volitelným výsledkem |
| `Return` | návrat z podprogramu s volitelnou hodnotou |
| `Phi` | výběr hodnoty podle předcházející hrany řízení toku |

Odkaz na proměnnou v IR je reprezentován dvojicí `scopeId` a jméno symbolu (`SymbolRef`). Tím se identita proměnné neopírá pouze o textový název a lze rozlišit stejně pojmenované symboly v různých rozsazích platnosti.

`LoadConstant` ukládá hodnotu jako `std::variant<long long, bool>`, takže mezireprezentace rozlišuje celočíselné a logické konstanty již na úrovni datové struktury. Operace mají explicitní virtuální registr výsledku a registry operandů.

### Řízení toku a Phi

Podmínky a cykly se v IR vyjadřují pomocí návěští a skokových instrukcí. `Jump` mění tok řízení bez podmínky, zatímco `JumpIfFalse` provádí skok podle logické hodnoty virtuálního registru.

Instrukce `Phi` obsahuje seznam dvojic tvořených návěštím předchůdce a virtuálním registrem. Umožňuje sloučit hodnoty, které vznikly v různých větvích řízení toku, například při vyhodnocení výrazu s podmíněnou volbou. Tato reprezentace vyžaduje, aby validátor kontroloval vztah mezi vstupními hranami bloku a uvedenými předchůdci.

## Generování IR

Generátor IR prochází syntaktický strom a vytváří instrukce mezireprezentace. Výrazy se vyhodnocují do virtuálních registrů; příkazy zapisují výsledky do symbolů nebo mění řízení toku pomocí návěští a skoků.

Oddělení generování IR od PL/0 backendu znamená, že generátor nemusí při každém konstruktu řešit konkrétní adresy na zásobníku nebo číselné operační kódy PL/0. Tyto detaily patří až do pozdějších fází.

U paralelního přiřazení se nejprve vyhodnotí pravé strany a jejich výsledky se uloží do virtuálních registrů; teprve poté se provádějí zápisy do levých stran. Toto pořadí umožňuje korektní výměnu hodnot mezi proměnnými. U řetězeného přiřazení se pravý výraz vyhodnotí jednou a jeho výsledek se použije pro všechny cílové proměnné.

## Validace IR

Validátor IR je samostatná fáze mezi generováním a loweringem. Kontroluje, zda generátor vytvořil vnitřně konzistentní mezireprezentaci. Mezi ověřované vlastnosti patří definice a použití virtuálních registrů, existence a návaznost návěští, konzistence řízení toku a typová správnost operací.

U konstrukcí s `Phi` je nutné zohlednit graf řízení toku: vstupní hodnoty musí odpovídat skutečným předchůdcům příslušného bloku a použití registrů musí být platné vzhledem k jejich definicím. Samostatně se ověřují také signatury volaných podprogramů, argumenty a případná návratová hodnota.

Validace odděluje chyby mezireprezentace od chyb zdrojového programu. Díky tomu lze zachytit také chyby v samotném překladači, které by jinak mohly vést k nesprávnému cílovému kódu.

## Lowering

Lowering převádí IR do jednodušší podoby vhodné pro PL/0 backend. V této fázi se vyšší abstrakce mezireprezentace rozkládají na operace, které lze přímoji mapovat na instrukční sadu cílového stroje.

Lowering zachovává informaci o typech a signaturách podprogramů potřebnou pro následné kontroly a generování kódu. Výsledek loweringu je znovu validován, aby backend dostával pouze strukturálně a typově konzistentní vstup.

## PL/0 backend

Backend převádí lowered IR na instrukce PL/0. Zajišťuje mapování virtuálních registrů a proměnných na zásobníkové adresy, generování aritmetických a relačních operací, skoků, vstupu a výstupu a volání podprogramů.

PL/0 používá zásobníkové rámce. Volání podprogramu proto vyžaduje správné předání argumentů, vytvoření rámce, zachování návratové adresy a obnovení rámce volajícího. Návratová hodnota se předává přes návratový slot v zásobníkovém rámci; volající ji po návratu načte a uloží do svého virtuálního registru. Konkrétní offsety a posloupnost instrukcí jsou implementační detail backendu a musí odpovídat jeho aktuální volací konvenci.

Backend také řeší překlad logických hodnot do celočíselné reprezentace cílového PL/0. V současné implementaci se pravda reprezentuje hodnotou `1` a nepravda hodnotou `0`.

## Testování

Testy jsou rozděleny podle komponent překladače. Samostatné testovací cíle ověřují tabulku symbolů, sémantickou analýzu, vyhodnocování konstantních výrazů, generování IR, validaci IR, lowering a PL/0 backend. Takové rozdělení umožňuje lokalizovat chyby do konkrétní fáze a ověřovat její chování bez nutnosti spouštět celý překladový řetězec.

Vedle jednotkových testů je vhodné ověřovat také integrační příklady: zdrojový program se přeloží do PL/0 a vygenerovaný program se spustí v interpretu cílového jazyka. Tím se ověřuje nejen správnost jednotlivých fází, ale i jejich vzájemná spolupráce.

## Omezení

Logické hodnoty lze používat ve výrazech, podmínkách a návratových hodnotách, avšak přímý výpis logické hodnoty prostřednictvím celočíselné instrukce `WriteInteger` není podporován. Pro výstup je nutné logickou hodnotu nejprve převést řízením toku na celočíselný výsledek.

Sémantická analýza podle dosud ověřeného stavu nekontroluje úplnost návratových cest všech nevoid podprogramů. Je proto možné syntakticky a typově přijmout podprogram, u něhož některá cesta nevede přes příkaz návratu. Toto omezení je vhodné uvést také v uživatelské dokumentaci.

Další omezení vyplývají z cílové instrukční sady PL/0 a z toho, že jazyk používá celočíselné a logické typy. Rozšíření o reálná čísla, dynamickou paměť, ukazatele nebo objekty není součástí aktuálního rozsahu projektu.
