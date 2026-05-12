# CashRegister-C64 Cleanup Implementation Plan

> **For Claude:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Opravit nalezené chyby v programu a přidat funkční `Makefile` pro build C64 binárky.

**Architecture:** Nejprve reprodukuji chyby překladu nebo běhu, potom opravím jen kořenové příčiny v `main.c`, a nakonec přidám jednoduchý `Makefile` pro `cl65`. Ověření proběhne překladem přes nový build cíl.

**Tech Stack:** C, cc65/cl65, Make

---

### Task 1: Reprodukce problémů

**Files:**
- Inspect: `main.c`
- Create: `docs/plans/2026-05-12-cashregister-cleanup.md`

**Step 1: Spustit build ručně**
Run: `cl65 -t c64 -o Pokladna_C64.prg main.c`
Expected: buď úspěch, nebo konkrétní compile/link chyby.

**Step 2: Zapsat konkrétní zjištěné chyby**
Expected: seznam potvrzených root-cause problémů.

### Task 2: Oprava root cause v programu

**Files:**
- Modify: `main.c`

**Step 1: Přidat nebo upravit minimální změny pro potvrzené chyby**
Expected: žádné spekulativní refaktory, jen opravy chyb.

**Step 2: Znovu spustit build**
Run: `cl65 -t c64 -o Pokladna_C64.prg main.c`
Expected: PASS.

### Task 3: Přidání build automation

**Files:**
- Create: `Makefile`

**Step 1: Přidat cíle `all`, `build`, `clean`, případně `run` jen pokud dává smysl bez extra závislostí**
Expected: `make` vytvoří `.prg`.

**Step 2: Ověřit build přes make**
Run: `make clean && make`
Expected: PASS.
