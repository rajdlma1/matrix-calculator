@mainpage README

Maticová kalkulačka
Autor: Martin Rajdl


Maticová kalkulačka

Vytvořte aplikaci implementující maticovou kalkulačku.

Kalkulačka musí implementovat:

práci s maticemi různé velikosti
základní operace: sčítání, odčítání, násobení, transpozice
sloučení (3x3 sloučeno s 3x3 => matice 6x3) a oříznutí (např. pouze levá polovina matice 6x3 => levá 3x3)
pro čtvertcové matice navíc výpočet inverze
efektivní paměťovou reprezentaci (pro řídké matice se nehodí 2D pole, pro husté matice naopak)
funkce pro výpočet determinantu, určení hodnosti, Gaussova eliminační metoda
proměnné (uložení matice do proměnné, načítání matice ze vstupu, využití proměnné ve výpočtu)
uložení matice (v efektivní reprezentaci) do souboru a její načtení ze souboru

Použití polymorfismu (doporučeně)

typ matice: proměnná, řídká (mapa, list) vs. hustá (2D pole)
operace: sčítání, odčítání, násobení, ...
varianta GEMu: klasická, s komentářem



## Podrobný popis aplikace je v přiložených souborech.
## Zadání

Aplikace  bude ovládaná pomocí příkazů jednoduchých příkazů:
	
	"load"	načte stav kalkulačku po posledním uložení 
	"save"	uloží stav kalkulačky
	"exit"	ukončí běh programu 
	"info" 	zobrazí nápovědu ke všem příkazům a způsob, jak zadat proměnou, nebo výraz ke spočítání
	"view"  zobrazí všechny uložené proměnné a jejich hodnoty, nebo vypíše konkrétní hodnotu konkrétní proměnné.

Aplikace bude vždy reagovat po stisknutí enteru.


Značení:

    [matrix]            ->  reprezentuje zápis matice např. ((1,0),(1,1)) 
    [variable]          ->  reprezentuje zápis proměnné např. a
    [variable/matrix]   ->  reprezentuje zápis buď matice nebo proměnné
    [operation]         ->  reprezentuje libovolnou operaci
    [alpha]             ->  reprezentuje libovolné číslo
    [i]                 ->  reprezentuje libovolné celé číslo

popis jednotlivých operací
    zobrazení výsledku bez ukládání:
    
        [operation] [variable/matrix]
    
    přiřazení:
    
        [variable] = [variable/matrix]   
        [variable] = [operation] [variable/matrix] (na pravé straně může být i funkce jejíž výsledkem je matice,        ale např. "detA = det A" je vyhodnocen jako chybný, chceme maticové                                                                                                        proměnné dát výsledek číslo  ) 
         
    maticové sčítaní:
    
        [variable/matrix] + [variable/matrix]
        [variable/matrix] - [variable/matrix]
        
    násobení matice číslem:
    
        [variable/matrix] * [alpha]

    maticové násobení:    
    
        [variable/matrix] x [variable/matrix]

    Gaussova eliminační metoda:   
     
        gem [variable/matrix]
        
    výpčet hodnosti matice:
    
        ran [variable/matrix]
        
    výpočet determinantu matice:  
      
        det [variable/matrix]

    výpočet transponované matice:   
     
        tra [variable/matrix]
        
    výpočet inverzní matice: 
     
        inv [variable/matrix]
        
    výběr matice o              [i] řádcích a [i] sloupcích            [i]     [i]     pozice levého horního prvku nové matice v původní matici:
     
        spl [variable/matrix]   ( RowDimension, ColDimension )    [ RowIndex,ColIndex ]

    spojení dvou matic (o stejném počtu řádků):
    
        mer [variable/matrix] [variable/matrix]
        
Co se týče ukladání a načítání tak je možné vždy načíst pouze poslední uložení a vždy uložení přepíše uložení předchozí.

V metodě ParseExpression() se výraz ze stringu bude pársovat na instance třídy CMatrix a její podtřídy, a rozhodovat se bude podle množství zaplňěných pozic v matici zdali se vytvoří CSparseMat, CDenseMat nebo CVartiableMat, která ale bude CSparseMat a nebo CDenseMat obsahovat

## Kde mám polymorfismus?

Polymorfismus využívám u třídy CMatrix, ze které dědí třídy CSparseMat(řídká matice) a CDenseMat(hustá matice). Tyto třídy mají metody GetIRowJColValue(), GetIRow(), GetICol(), Print() a Write().

Polymorfní volání bude ve třídě Calculator ve všech výpočtových metodách, kdy metoda pracuje pouze s ukazatelem na CMatrix a volá si polymorfní tyto metody. Metoda Print() se používá při vypsání všech proměnných při příkazu View() a metoda Write() se používá při ukládání proměných do souboru. 

V metodě Solve() se bude vyhodnocovat výraz na úrovni ukazatele CMatrix, tudíž metoda samotná polymorfně volá virtuální metody CMatrix na poděděných objektech tříd CDenseMat a CSparseMat.
