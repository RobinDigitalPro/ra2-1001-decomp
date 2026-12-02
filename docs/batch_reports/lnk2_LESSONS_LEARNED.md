# lnk2 lessons learned (2026-12-02)

1. **equivalent_header_constant is mostly a classification artefact, not a copy.** 55 of the 68 rows are each module's own
   copy (the relocation symbol is defined in the claim's own object; 1-4 distinct retail copies per name) whose pairing is
   ambiguous only because ANOTHER object's past-the-end reference lands on the constant in one image and not in the other
   (`Layer+0x88`, `SineTable+0x3e8`, `PlayerColors+0x68`, `Theaters+0x138` loop bounds; `SlopeZShapes-4`,
   `CliffVariantOffsets-4` `a[i-1]` loads; `_offsets+36` = 9 dwords padded to 8 for the following double). imgcheck tests the
   HEADER_CONSTS name before the end-pointer rules, so these claims never reach the end-pointer classes. Prove the cause from
   the claim object (inline DIR32 addend vs the COFF extent of the colliding symbol): `tools/hcproof.py`.
2. **A real second entity looks like a collision partner of ANOTHER NAME at offset 0 inside its extent.** Both cases were
   LinkGlobals.cpp storage stubs created to satisfy references: `EmptyCell` (0x83705c) and `Object_A28E20_Instance`
   (0xa28e20) are the building.cpp and Init.CPP CELL_NONE copies (each module's `_$E` initialiser writes them). The data-twin
   warning count of the check drops by one per merged pair (16 -> 14).
3. **A header declaration that no code uses can still be load-bearing.** Removing `extern Cell EmptyCell;` from building.h
   broke exactly the four canaries (AI_Build_Defense, Print_CRCs, Reposition_Sidebar, WinMain); changing the identifier inside
   the header inline body (EmptyCell -> CELL_NONE) was count-neutral. Change references first, keep the declaration, measure.
4. **`push offset <stub>` targets are atexit destructor stubs, not functions.** Three claims named DebugString /
   ~BuildType were the `_$E` atexit stubs of function-local statics (Build_Final_Path, Sync_Delay, Scroll_Edge): identical
   `ret` bodies (W64). Decode the retail operand of every reference: all retail DebugString calls go to 0x4068f0; only the
   `68 imm32` pushes go to the stub addresses (`tools/rtrefs.py <build> <rva>...`).
5. **The return type is binary evidence.** VC6 /O2 leaves a double result in ST0 unrounded when the function returns float,
   so `double` -> `float` changes nothing on the computed paths but turns `return 0.0f` into `fld dword [__real@4@0]` (pooled)
   instead of `fld qword [__real@8@0]`. Direction_Weighted_Cell_Distance closed this way after img1's eight literal / local
   forms; a lone `fld dword` of a pooled float constant in a double-returning function is the signature.
6. **A dead-cluster hold is often only a claim in the wrong half of a split module.** The ra2 WDTSel removal made the claimed
   Map::Find_Territory COMDAT vanish (dead2); its retail callers are all m85 wdtsel.cpp claims and m85 wdtsel.obj emits the
   same 32 bytes, so the claim moves there. The same removal dropped 9 more template COMDATs from WDTSel.obj; each has a
   relocation-masked identical copy in m85 wdtsel.obj / msengine.obj (`tools/whodefines.py <obj dir> <symbols>`). Check
   symbol_missing rows after every body removal and move them by identical copies, not by deleting less.
7. **Explicit `template class` lines that hold a claimed member under one header view can go when another TU emits the same
   body under its own decoration.** Parameter types of a template member are not retail evidence; the claim takes the emitting
   TU's decoration (10 RLE Blit claims -> convert.cpp, 300/300 claims of both TUs exact).
8. **A rename that removes an in-TU definition is not neutral for the callers.** Play_Sound -> Play_SFX (definition removed,
   calls bind to the m85 claim) changed Enter_Map / Leave_Map from byte 0 on; reverted. Keep such twins until a re-gauge.
