# img1 result summary (2026-12-02): link-level references that differ from retail

Scratch: claude_agents/img1/base (pristine copy of P src + metadata at 10:4x UTC) and img1/tree (edited). P untouched.

## Outcome
- imgcheck (link of the scratch tree) before -> after: exact 17,696 -> **17,702**; reloc_unmapped 15 -> **9**; reloc_extent_bound
  11 -> 11; reloc_extent 1 -> 1; byte_mismatch 1 -> 1 (repack patch); equivalent_header_constant 68, equivalent_end_pointer 55,
  equivalent_end_pointer_same_object 21, equivalent_folded_body 16 unchanged. Every row with cause and fix: ROWS.md.
- 6 real differences fixed (one linked entity per retail object, no claim byte changed, no metadata change):
  1. ra2 coopcamp.cpp `SaveFileName`: a .rdata `static char const[]` beside the pooled .data literal; retail has ONE
     "coopsave.ini" (0x7c007c, 7 xrefs across both halves) -> literal (#define). Rows 0x8e910 Load, 0x8ee20 Save, 0x8f9d0
     Is_Saved, 0x8fc50 Is_Finished.
  2. Hex_Digit: the m85 half of the split coopcamp module called a file-local static twin (W26); retail calls 0x8dc40 ->
     `inline` in both halves (one pick-any COMDAT; map shows one ?Hex_Digit@@YIDH@Z). Row 0x8e650 Clear_Saved_Campaign.
  3. goptions `!LatencyTimer` / `!SpeedTimer` called the implicit CDTimerClass::operator int (second identical body ??B);
     retail calls Value 0xdd890 -> `.Value()`. Row 0xdcf50 Game_Options_Dialog_Proc.
- 20 rows proven equal execution (no source change): 12 extent rows are end pointer + member offset (overshoot < stride; cmp
  bounds never dereferenced; _$E244 reads only [esi-0x33c]) - evidence/extent_proof_base.json; Place_Cliff and
  Normalize_Delay are start-minus-one-element displacements with guarded indices >= 1; 5 MPMATH rows are .bss order (VC6 hash
  order vs retail declaration order; layout only); wonline _$E352 is an end pointer whose retail neighbour g_NewLangFilter lives
  in LinkGlobals.cpp (wonline held for the MP batch).
- Open: Direction_Weighted_Cell_Distance 0x179f20 `static const float zero` (const copy of 0.0f; 8 natural forms all give
  `fld qword [__real@8@0]`, evidence/variant_trials.md). Recorded in REMATCH_ADD.md for the end phase.
- Rejected route: moving Clear_Saved_Campaign into src/ra2/coopcamp.cpp (one owner) hits a one-statement inline-budget window
  between Clear_Saved_Campaign and Load (variant table in evidence/variant_trials.md).
- Equivalent rows (144): header constant 68 (CELL_NONE 15, BRIDGE_LEPTON_HEIGHT 10, RECT_NONE 9, ANGLE_90 8, COORD_NONE 6, ...),
  end pointer 55 + same object 21 (cmp / mov loop bounds), folded body 16 (tools6 scope). None found not equivalent.

## Verification
- Full check of img1/tree (chk/check_2026-12-02T105707Z.json): 17,884 matched, symbol_conflicts 0, library_name_failures 0,
  compile_failed 0 (base chk_base/check_2026-12-02T104546Z.json: same counts). All edits are in .cpp files (no header change, so
  no fe.py measurement needed); canaries are inside the full check.
- Link check: `level2_build_exe.py build --root img1\linkcheck --tag img1 ... --no-keep`: exit 0, LINK rc 0, LNK2001 0,
  LNK2005 0, check.scratch true, imgcheck mismatch_unexplained [], images_left [], manifest_cache_guard.after_manifest [],
  crt retail_present 3582 / missing 0 / extra 12. Receipt: D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\img1\linkcheck\out\receipt.json
- Audits (result/audits, base vs img1): codetwin high 1 -> 1 (the pre-existing house.cpp VectorClass<ScoutStruct>::GetItem row),
  EXEC_TWIN 42 -> 41, --compare NEW 0, RECLASS 0, GONE 1 (the goptions ??B twin), NEW_CALLER 1 (Hex_Digit is now one pick-any body
  EXEC_XTU low/same bytes for the ra2 callers Save / Is_Saved / Is_Finished); datatwin high 0 -> 0 (DATA_TWIN 2 medium unchanged,
  OK 6098 -> 6097: the SaveFileName static is gone); datacheck value_error 0 (identical counts).
- Dry run against current P: `python -I result/tools/dryrun.py` -> BAD 0 (3 files apply, no P drift in 5,639 hashed files).

## Batch
batch_all/: src/m85/src/coopcamp.cpp (1 edit), src/m85/src/goptions.cpp (2), src/ra2/coopcamp.cpp (2); claim_moves {},
symbol_additions / symbol_removals_proposed / symbol_updates {}; deleted_files empty.
