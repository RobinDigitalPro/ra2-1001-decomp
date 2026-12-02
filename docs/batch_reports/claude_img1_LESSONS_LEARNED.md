# img1 lessons learned (2026-12-02, link-level references that differ from retail)

1. **Most link-level "differences" are not differences.** Of the 28 rows that imgcheck could not prove (15 reloc_unmapped, 12
   extent, 1 byte), 6 were real entity differences (fixed), 1 is a repack patch, 1 a const copy of equal value, and 20 are
   address coincidences with identical execution: end pointer + member offset (11 cmp loop bounds and one atexit destructor
   start), start pointer minus one element (`a[i - 1]` with i >= 1 compiles to `[reg*4 + a-4]`), and static-order collisions
   inside one module (MPMATH .bss). Prove them by the stride and the dereference pattern in GAME.EXE, not by the neighbour.
2. **A string literal and a `static char const x[] = "..."` are different entities.** Retail's one "coopsave.ini" is in
   .data (VC6 pools literals there); a const array goes to .rdata and stays a second object. The retail section of the target
   tells which form 1.001 used. A `#define` keeps every use's token stream and gives the literal.
3. **Identical bodies under two names are two linked entities** even when every claim is exact: `!timer` (implicit
   `operator int`) and `timer.Value()` compile to the same bytes but emit two COMDATs; retail calls only Value 0xdd890.
   Pairing conflicts with `pair_sources 2` on a .text target are the signature.
4. **A file-local static copy of a claimed helper is a W26 twin** (the m85 half of a split module calling its own Hex_Digit).
   Moving the caller into the owning TU is not free: the inline budget (C2 R10) of the moved caller and of the TU's other
   callers depend on the helper's front-end size; a one-statement window separated Clear_Saved_Campaign from Load.
   `inline` in both halves (one pick-any COMDAT) keeps both texts and gives one entity.
5. **`fld dword [__real@4@0]` in a double-returning function cannot be produced by any literal or local form** (all give
   `fld qword [__real@8@0]`): the 1.001 source loaded a float-typed object whose value the optimiser did not fold. Keep the
   static until the shape is found; the value is equal.
6. Hidden statics are invisible in the VC6 map: data rows need the defining object's COFF symbol table (value, section,
   next symbol) to get extents; `tools/extent_proof.py` does that for every extent hit.
