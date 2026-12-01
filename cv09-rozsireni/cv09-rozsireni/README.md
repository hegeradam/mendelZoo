# Cvičení 9 - rozšíření: hlášení incidentů

Tohle rozšíření jsme na cvičení nedělali. Projděte si ho sami: nejdřív si přečtěte zadání a zkuste si rozmyslet, jak byste ho řešili, a pak si projděte řešení a vysvětlení níže. Kód vychází z hotového cvičení 9 (složka `cv09`). Případně si toto řešení projděte doma jako přípravu na test a zkoušky.

V rozšíření se procvičí dva vzory z přednášky: **Singleton** (`IncidentLog`) a **Monostate** (`DiagnosticsSettings`).

## Zadání

**Zadání z dispečinku Halcyon:** *Chyby se vypisují na obrazovku, jak se kdo rozhodne. Chceme je mít na jednom místě, třídit je podle závažnosti, a když se hodí, vidět je hned.*

**Část 1: kniha incidentů**

- **Incident** (`Incident`) má místo, kde vznikl, popis a závažnost (`s_minor`, `s_warning`, `s_critical`).
- **Kniha incidentů** (`IncidentLog`) nahradí v celém projektu **všechny** výpisy chyb na obrazovku (`std::cerr`).
- Kniha má seznam incidentů a umí:
	- **nahlásit incident** (místo, popis, závažnost),
	- **vypsat všechny incidenty**,
	- **vypsat incidenty zvolené závažnosti**.
- V celé stanici je jen jedna kniha incidentů, postavte ji jako **Singleton**.

**Část 2: okamžitý výpis**

Najednou se ukáže, že by bylo dobré incidenty vidět i hned, když vzniknou, ne až na konci. Jak to udělat, aby šel okamžitý výpis jednoduše zapnout a vypnout? A ve které metodě se o výpisu rozhodne?

## Řešení

### Incident

- Jednoduchá třída: místo (`m_place`), popis (`m_description`) a závažnost (`m_severity`).
- Závažnosti jsou statické konstanty `Incident::s_minor` (1), `Incident::s_warning` (2) a `Incident::s_critical` (3), takže se v kódu nepíšou holá čísla.
- Neznámá závažnost se nastaví na `s_critical`, protože neznámý problém je lepší brát vážně.
- `print()` je **jediné místo v celém projektu**, kde zůstalo `std::cerr`.

### IncidentLog (Singleton)

- Konstruktor je soukromý, takže knihu nejde vytvořit přes `new IncidentLog()`.
- Jedinou instanci vrací statická metoda `IncidentLog::instance()`. Při prvním zavolání ji vytvoří, pak vrací pořád stejnou.
- Odkudkoliv v projektu se incident nahlásí jedním řádkem:

```cpp
IncidentLog::instance()->report("SectorMap", "[9, 9] is not inside the map", Incident::s_critical);
```

- `report()` vytvoří nový `Incident` a uloží ho do seznamu `m_incidents`.
- `printAll()` vypíše všechny incidenty, `printWithSeverity(severity)` jen ty se zvolenou závažností.

### Refaktoring celého projektu

Ve všech `.cpp` souborech jsme každé `std::cerr << ...` nahradili voláním `report()` (stačí hledat `std::cerr` v celém projektu). Závažnost jsme volili takto:

| Závažnost | Kdy |
|---|---|
| `Incident::s_minor` | běžné odmítnutí požadavku (k prstenci není volné místo, bedna je příliš těžká) |
| `Incident::s_warning` | špatný vstup nahrazený bezpečnou hodnotou, neexistující loď nebo člen posádky, obsazená pozice na mapě |
| `Incident::s_critical` | chyba, po které je výsledek nepoužitelný, třeba pozice mimo mapu |

Kde je v hlášce číslo, převedeme ho na text přes `std::to_string()`, protože popis incidentu je `std::string`.

### DiagnosticsSettings (Monostate)

- V zadání části 2 byla otázka, **ve které metodě se rozhodne, jestli se incident vypíše hned**. Odpověď je `report()`, protože tou projde **každý** nahlášený incident. Stačí tam po uložení incidentu přidat jednu podmínku:

```cpp
if (m_diagnostics->isReportingImmediately()) {
	incident->print();
}
```

- Přepínač je ve zvláštní třídě `DiagnosticsSettings`, něco jako nastavení pro vývojáře. Může ho pak používat i jiná třída, nejen kniha incidentů.
- Je postavená jako **Monostate**: hodnota je ve **statickém** atributu `s_reportImmediately`, takže ji sdílí všechny objekty `DiagnosticsSettings`.
- Proto stačí v `main` vytvořit vlastní objekt nastavení a zavolat `toggleImmediateReports()`. Kniha incidentů má svůj objekt, ale vidí stejnou hodnotu.

### main.cpp

- Na začátku se okamžitý výpis zapne, takže obsazené místo `[0, 1]` se vypíše hned.
- Před pokusem o místo mimo mapu se výpis vypne, takže incident `[9, 9]` se jen uloží.
- Na konci se vypíšou všechny incidenty a pak jen ty kritické.

## Čeho si všimnout

- **Kdo vlastní incidenty?** Kniha je vytváří (`new Incident(...)` uvnitř `report()`), proto je i vlastní. Kdo hlásí chybu, řekne jen místo, popis a závažnost, nic nevytváří ani nemaže. Singleton se nemaže, takže incidenty zanikají až s koncem programu.
- **Jeden bod, kterým všechno prochází.** O osudu incidentu se rozhoduje jen v `report()`. Kdybychom chtěli hlášky třeba zapisovat do souboru, změníme jedno místo. Bez knihy incidentů bychom museli měnit přes třicet míst, což je přesně to, co jsme dělali při refaktoringu.
- **Singleton vs. Monostate.** Singleton se pozná na první pohled: soukromý konstruktor a `instance()`. Monostate vypadá jako běžná třída, ale všechny její objekty sdílejí totéž. To je jeho síla a zároveň riziko, podobně jako u globální proměnné, takže ho nepoužíváme všude.
- **`Treasury` má dál svůj deník** (`m_log`, `printLog()`) pro vlastní záznamy. Do knihy incidentů se hlásí jen chyby.

## Obrázky

- **diagram.pdf** je diagram tříd celého cvičení 9 včetně tohoto rozšíření (mapa sektorů i kniha incidentů). Nové třídy jsou žlutě, nové členy starších tříd tučně červeně a šedě třídy beze změny. Vazby na `IncidentLog` nejsou nakreslené, protože ji používá skoro každá třída.
- **project.pdf** ukazuje celý projekt po cvičení 9 se všemi třídami a jejich vazbami.
