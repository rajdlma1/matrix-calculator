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
	
	`load	načte stav kalkulačku po posledním uložení 
	`save	uloží stav kalkulačky
	`exit	ukončí běh programu 
	`info 	zobrazí nápovědu ke všem příkazům a způsob, jak zadat proměnou, nebo výraz ke spočítání

Aplikace bude vždy reagovat po stisknutí enteru.

Pokud bude uživatel chtít zadat novou proměnou, nebo přepsat již existující:
	x = ((1,0,1,0,1)(1,2,1,2,1)(1,1,2,1,1))
		přičemž toto je matice se 3x5	=> 3 řádky, 5 sloupců
	z = x + y

Pokud bude uživatel chtít zadat výraz k vyhodnocení
	((1,0,1,0,1)(1,2,1,2,1)(1,1,2,1,1)) + x =
	 x + ((1,0,1,0,1)(1,2,1,2,1)(1,1,2,1,1)) =
	 x + y =
	 2 * x =
	 2 * ((1,0,1,0,1)(1,2,1,2,1)(1,1,2,1,1))=

Pokud bude uživatel chtít využít nějakou z funkcí 
	např. 	výpočet determinantu pro matici A
	det[A]=
			výpočet inverzní matice k A a tu uložit od matice z
	z = inv[A]

Co se týče ukladání a načitání historie výrazů a proměných tak je možné vždy načíst pouze poslední uložení a uložení přepíše uložení předchozí.

## Kde mám polymorfismus?

Polymorfismus  využívám u třídy CMatrix, ze které dědí třídy CVariable(proměnná), CSparseMat(řídká matice) a CDenseMat(matice "hojně zaplněná"). Tyto třídy mají metody Tra(pro vypočtení transpozice), Cut(pro oříznutí matice), Inv(pro vypočtení maticové inverze), Rank (pro vypočtení hodnosti), Gem(pro vrácení matice v horním stupňovitém tvaru), Det(pro výpočet Determinantu) a Print(pro vypsání matice).

Polymorfní volání bude ve třídě CExpression v metodě Solve(), kdy já nehledě na konkrétní typ CMatrix polymorfně na tomto ukazateli volat tyto metody (Tra, Cut, Inv, Rank, Gem, Det).
Ve třídě CHandler v metodě Hanle se bude volat na ukazatelem typu CMatrix volat polymorfně Print.

V metodě ParseExpression() se výraz ze stringu bude pársovat na instance třídy CMatrix a její podtřídy, a rozhodovat se bude podle množství zaplňěných pozic v matici zdali se vytvoří CSparseMat, CDenseMat nebo CVartiableMat, která ale bude CSparseMat a nebo CDenseMat obsahovat 

V metodě Solve() se bude vyhodnocovat výraz na úrovni ukazatele CMatrix, tudíž metoda samotná musí poznat s jakou instatncí poděděné třídy pracuje a volat si její metody.
