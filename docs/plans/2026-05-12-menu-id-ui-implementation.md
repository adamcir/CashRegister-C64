# CashRegister-C64 Menu/ID/UI Implementation Plan

> **For Claude:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Přidat čitelnější menu, černé pozadí s bílým textem a explicitní práci s `ID` položek v programu CashRegister-C64.

**Architecture:** Implementace zůstane v `main.c`, ale přidá malé pomocné funkce pro vykreslení UI, validaci `ID` a formuláře položek. Datový formát v `ITEMS` zůstane textový a kompatibilní s aktuálním modelem `id,name,price,stock`.

**Tech Stack:** C, cc65/cl65, C64 `conio.h`, CBM file I/O, Make

---

### Task 1: UI Foundation

**Files:**
- Modify: `main.c`
- Test: ruční build `make`

**Step 1: Write the failing test**

Ruční reprodukce:
- spusť aktuální program
- ověř, že menu nemá jednotný layout a barvy nejsou centralizované

**Step 2: Run test to verify it fails**

Run: `make`
Expected: PASS build, ale runtime chybí nové UI vlastnosti

**Step 3: Write minimal implementation**

Přidat:
- inicializaci barev obrazovky na černé pozadí a bílý text
- helper pro vyčištění a vykreslení hlavičky
- helper pro vykreslení menu s nápovědou

**Step 4: Run test to verify it passes**

Run: `make`
Expected: PASS

**Step 5: Commit**

```bash
git add main.c
git commit -m "feat: improve c64 menu layout and colors"
```

### Task 2: Explicit Item ID Workflow

**Files:**
- Modify: `main.c`
- Test: ruční build `make`

**Step 1: Write the failing test**

Ruční reprodukce:
- při přidání položky dnes uživatel nezadává `ID`
- `ID` není validováno jako vstup

**Step 2: Run test to verify it fails**

Run: `make`
Expected: PASS build, ale runtime chybí vstup `ID`

**Step 3: Write minimal implementation**

Přidat:
- helper pro hledání dalšího volného ID
- helper pro kontrolu, zda `ID` už existuje
- formulář přidání položky rozšířit o vstup `ID`
- pravidlo `ID == 0` => auto ID
- kolizi `ID` hlásit a neukládat

**Step 4: Run test to verify it passes**

Run: `make`
Expected: PASS

**Step 5: Commit**

```bash
git add main.c
git commit -m "feat: add explicit item id workflow"
```

### Task 3: Item Presentation and Menu Integration

**Files:**
- Modify: `main.c`
- Test: ruční build `make`

**Step 1: Write the failing test**

Ruční reprodukce:
- výpis položek není orientovaný kolem `ID`
- menu a pracovní obrazovky nepoužívají společný styl

**Step 2: Run test to verify it fails**

Run: `make`
Expected: PASS build, ale runtime bez nové prezentace dat

**Step 3: Write minimal implementation**

Přidat:
- výpis položek ve formátu s `ID` na prvním místě
- sjednotit obrazovky přidání, výpisu a mazání pod společný styl
- zachovat průběžné ukládání po změně dat

**Step 4: Run test to verify it passes**

Run: `make`
Expected: PASS

**Step 5: Commit**

```bash
git add main.c
git commit -m "feat: unify item screens and id display"
```

### Task 4: Manual Verification

**Files:**
- Modify: `main.c` only if verification reveals issues

**Step 1: Write the failing test**

Ruční scénář:
- start bez `ITEMS`
- přidat položku s `ID=0`
- přidat položku s ručním `ID`
- zkusit duplicitní `ID`
- restartovat program
- vypsat seznam

**Step 2: Run test to verify it fails**

Run: `make`
Expected: build PASS; runtime scénář slouží pro validaci chování

**Step 3: Write minimal implementation**

Jen pokud scénář odhalí konkrétní problém:
- upravit validaci nebo vykreslení

**Step 4: Run test to verify it passes**

Run: `make`
Expected: PASS

**Step 5: Commit**

```bash
git add main.c
git commit -m "fix: finalize menu and id workflow"
```
