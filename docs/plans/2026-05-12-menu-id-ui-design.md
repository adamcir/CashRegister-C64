# CashRegister-C64 Menu, ID, and UI Design

**Goal:** Zmodernizovat textové UI programu pro C64 tak, aby menu bylo čitelnější, obrazovka měla černé pozadí a bílý text, a položky pracovaly explicitně s `ID`.

**Scope:**
- Vylepšit hlavní menu i submenu pro mazání bez změny základního textového stylu aplikace.
- Přidat práci s `ID` jako se skutečným údajem položky při vytváření, výpisu a validaci.
- Zachovat stávající ukládání do `ITEMS` jako sekvenční textový soubor.

**Non-Goals:**
- Nepřidávat nové obrazovky mimo nezbytné formuláře a výpisy.
- Nepřepisovat ukládací formát na binární.
- Nedělat velký refaktor mimo menu, vzhled a správu `ID`.

---

## Architecture

Program zůstane v jednom souboru `main.c`, ale UI a práce s položkami budou odděleny do menších pomocných funkcí. Vizuální konzistence se vyřeší centralizovanou inicializací barev a jednoduchými funkcemi pro kreslení hlavičky, menu a formulářů.

Datový model `Item` zůstane zachovaný, ale `id` se stane uživatelsky viditelným a validovaným vstupem. Při zadání `ID = 0` program automaticky najde další volné ID; při ručním zadání zkontroluje kolizi.

## Menu

Hlavní menu zůstane kurzorové, ale bude mít pevné rozložení:
- hlavičku
- oddělovací linku
- viditelný blok položek
- stručný řádek s nápovědou ke klávesám

Aktivní položka bude zvýrazněna výrazněji než dnes, ale bez složitých grafických efektů. Záměr je čistota a čitelnost v mezích standardního C64 textového režimu.

Submenu pro mazání zůstane samostatné, ale použije stejné vykreslování jako hlavní menu, aby UI bylo konzistentní.

## Item Model and ID Rules

Položka bude mít:
- `ID`
- `Nazev`
- `Cena`
- `Mnozstvi`

Pravidla pro `ID`:
- `0` znamená automatické přidělení dalšího volného ID.
- ručně zadané `ID` se použije jen pokud není duplicitní.
- při kolizi se položka neuloží a uživatel dostane chybovou hlášku.

Mazání podle ID zůstane zachované. Mazání podle názvu může zůstat jako doplňková volba, ale `ID` bude primární identifikátor.

## Visual Style

Program při startu nastaví:
- černé pozadí
- bílý text
- jednotný vzhled obrazovek

To se bude aplikovat na menu i pracovní obrazovky. Hlášky o ukládání zůstanou textové, ale nebudou rozbíjet hlavičku nebo překrývat menu při běžné navigaci.

## Data Flow

Načtení:
- při startu se načte `ITEMS`
- pokud neexistuje, běží prázdný seznam

Vytvoření položky:
- uživatel zadá `ID`, `Nazev`, `Cena`, `Mnozstvi`
- validace `ID`
- uložení do RAM
- okamžité uložení na disk

Výpis:
- položky se zobrazí vždy s `ID`

Mazání:
- po smazání se data znovu uloží

## Error Handling

Chyby vstupu:
- duplicitní `ID`
- neplatný rozsah nebo plný seznam

Chyby I/O:
- stávající hlášky zůstanou, ale budou použité v čistším toku obrazovek

## Testing

Ověření bude ruční přes build a běh ve VICE:
- start bez `ITEMS`
- vytvoření položky s `ID=0`
- vytvoření položky s ručním `ID`
- pokus o duplicitní `ID`
- restart a kontrola persistence
- výpis seznamu s viditelnými ID
- kontrola černého pozadí a bílého textu
