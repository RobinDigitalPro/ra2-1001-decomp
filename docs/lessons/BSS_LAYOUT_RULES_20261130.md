# VC6 8168 per-module `.bss` / `.data` order: rules with micro-test evidence (agent bss1, 2026-11-30)

Flags: `-O2 -Ob2 -Gr -GR -DNDEBUG -Gy`, the portable VC6 copy. The rules come from compiled micro TUs only; no compiler code was read or patched.

- The micro sources and objects are in `W/analysis/level2/claude_agents/bss1/micro/`.
- The probe tools are in `bss1/tools/`: `order.py`, `bucket.py`, `sparse.py`, `lay.py` and `aligntab.py`.
- `result/bsslayout.py selftest` re-checks every micro object against the model.
- Status: PROVEN means the model reproduces the complete measured order (0 mismatches). MEASURED means a table of observations without a mechanism.

## U: globals without an initialiser

**U1 Two groups (PROVEN).** A TU's non-COMDAT `.bss` holds the U group first and then the Z group (Z1).
- Evidence: t1, t4, t5 and t11, plus all four real objects below.

**U2 Order inside U: a hash of the name (PROVEN).** The hash:

```
h = 0; for each char c: h = (h << 2) + (h >> 4) + c      (32-bit unsigned)
bucket = (h ^ (h >> 16)) & 1023
```

- Entries are walked by ascending bucket. This is the identifier hash that meastes measured for SEH-frame locals (there with `& 15`). Its source is the front end's symbol table.
- Exact predictions, 0 mismatches:
  - m4: 40 names, including the long names that broke data2's fit;
  - p1: 63 names;
  - `_o`: the 25-name AA..EE grid;
  - `_s`: 503 names;
  - `_b`: 1186 names;
  - `_al`: 528 names.
- The mask stays 1023 with 1186 names. Larger tables are untested.
- Earlier wrong fits (data2's fit.py, and my `4h+c mod 997` fit) worked only for names up to 3 characters. The `h>>4` term is what makes longer names diverge.

**U3 Ties: the later declaration comes first (PROVEN).** Inside one bucket the identifier DECLARED later comes first.
- The FIRST declaration counts, so an `extern` in a header fixes the place, not the definition.
- Evidence:
  - t3: definitions aQw, aRs, aSo give the order aSo, aRs, aQw;
  - t2: externs aSo, aQw, aRs, then definitions in another order, give aRs, aQw, aSo;
  - the `_o` grid: BA/AE, CA/BE, DA/CE and EA/DE ties;
  - `_b`.

**U4 The key depends on the kind of symbol (PROVEN).**
- **Global, file `static`, `extern "C"` variable:** the plain identifier (t1, t11 `_cGlob`).
- **Class static data member:** the FULL decorated name, for example `?cZulu@CS@@2HA`, in the global table (t10: 4 of 4).
- **Function-local static, and its `$S` guard byte:** the full decorated name without the COFF underscore, for example `?timer@?1??Alpha@@YIHXZ@4HA` (t9: 7 of 7).
  - So the same local name lands at a different place in every function.
  - wonline's 13 local statics confirm it.
- **Namespace member:** the namespace itself is one entry of the enclosing table, keyed by its name.
  - Its members are emitted there as a block.
  - Inside the block they follow the namespace's own table: the same hash with `& 255`, ties U3.
  - Nested namespaces recurse. In t11, Outer is at 1012, and its members are oB (4), oY (27), then Inner (110) with iZ, iA, iM.
  - Evidence: t10 (namespaces OD and OE), t11, and ownrdraw's `OwnerDraw::Combo_Owner` / `Dropdown_*` block at bucket(OwnerDraw) = 977.

**U5 What counts as U (PROVEN).** U holds:
- every definition without an initialiser, arrays included;
- class objects with constructors (`Foo objA;`);
- dynamically initialised globals (`int dyn = g();`);
- `const` class objects with a constructor, which are internal (`_kBig`);
- function-local statics without an initialiser or with a dynamic one;
- `$S` guards.

Evidence: t5 and t11.
- Constant-initialised `const` scalars are not emitted at all (t11 `kfold`, `kext`).

## Z: explicitly zero-initialised definitions

**Z1 Definition order (PROVEN).** Definitions with an all-zero initialiser (`= 0`, `= NULL`, `= false`, `= {0}`, `= {0, 0}`) follow U, in DEFINITION order.
- This covers namespace members, class statics and function-local statics.
- An earlier `extern` does not matter, and neither does the hash.
- Evidence: t1, t2 (externs zC, zA, zB; definitions zB, zA, zC; emitted zB, zA, zC), t4 (functions in between do not matter), t5, t11.
- This refines W20 and W21. data3's "alphabetical by type group" in ownrdraw is plain source order: the ownrdraw.cpp extern block that the definitions replaced is itself alphabetical by type group (lines 330-366).

**Z2 U before Z.** In a module's block, everything after the first Z definition is Z. This holds in the retail image too, and bsslayout uses it to mark a retail "Z run".

## .data and placement

**D1 `.data` is in definition order (PROVEN).** Non-zero initialisers go to `.data` in definition order: t1, and t11 (namespace members d2 then d1, class statics t2 then t1).

**A1 Placement inside a group (MEASURED, `_al`, t6-t8).** Each object is placed after the previous one with these alignments:

| object | alignment |
|---|---|
| scalars | natural: 1, 2, 4, 8 (`double`, `__int64`) |
| arrays of elements of 4 bytes or less | 4, even `char x[1]` and `short x[1]` |
| arrays of 8-aligned elements | 8 |
| struct/class objects of size 1, 2 or 4 | natural |
| struct/class objects of size 8 or more | 8, even when all members are chars |
| struct/class objects of size 3, 5, 6 or 7 | the measured table in `bsslayout.ODD_STRUCT` (padding by offset mod 8) |

## Not covered

- COMDAT `.bss`: select-any objects, template statics and the `""` literal. These are separate sections and the linker orders them.
- C files: there, `int x;` is probably COMMON. Untested.
- Tables with more than about 1200 names.

## Validation on the real modules

These are the `bsslayout.py module` results.

| module | object order (model vs our compile) | retail: bound U names in hash order | random expectation |
|---|---|---|---|
| GLOBALS `TU_4D2270` | 92/92 | 73/77 | ~14 |
| wonline | 60/60 (58 U + 2 Z) | 11/45 | ~10 |
| ownrdraw | 36/36 (33 U + 3 Z) | 4/7 (the two link-phase duplicates CELL_NONE / COORD_NONE excluded: 4/5) | ~3 |
| txtlabel2 | 146/146 | 9/40 | ~9 |

What this shows:
- The model predicts every compiled object exactly.
- In 1.001 the same rule orders the retail modules by the ORIGINAL names. GLOBALS uses Westwood names and is in hash order.
- The wonline and txtlabel2 names are at random level. They are not the 1.001 names, so their U regions cannot be reproduced by choosing a definition form.
