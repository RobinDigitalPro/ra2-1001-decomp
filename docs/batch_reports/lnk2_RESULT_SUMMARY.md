# lnk2 result summary (agent, 2026-12-02): the remaining link-level rows of GAME.EXE (rule 22)

Scratch only: lnk2/orig = P src + P/metadata level2_*.json (copied 13:54:53Z; the 22 files P changed at 14:27Z - comment-only
except ownrdraw.cpp - were rebased into orig and base before the final check), lnk2/base = working tree + metadata. Nothing
written to P, W/tools, W/build/level2 or the job station. ownrdraw.cpp, List_Proc and the near-equal functions
untouched. Compiles and links sequential; no image kept or run. Time: about 75 minutes.

## What changed (batch_all: 9 files, 25 claim moves, 5 stale symbol keys)

1. **Header constants, 2 second entities (13 claims).** building.cpp / building.h read `CELL_NONE` instead of the LinkGlobals
   `EmptyCell` (both retail 0x83705c, building's CELL_NONE copy written by `_$E298`); Init.CPP passes `CELL_NONE` instead of
   `Object_A28E20_Instance` (both 0xa28e20, Init's copy written by `_$E32`); both LinkGlobals definitions removed. The other
   55 rows are each module's own copy whose pairing collides with another object's end pointer / `a[i-1]` / padded loop bound
   (proof per row: ROWS.md section 1, evidence/hcproof_*.json): 1.001 per-module copies, not differences.
   `extern Cell EmptyCell;` stays in building.h (labelled): removing it broke the four canaries (count-type).
2. **Unclaimed code.** 10 BLIT_INSTANCES `template class RLEBlitTrans*` lines removed, their Blit claims moved to m85
   convert.cpp (implicit instances, m85 decoration; 300/300 claims of both TUs exact). The dead2 WDTSel hold resolved: the
   unreached ra2 Selection twins (6) and WDTTerr Set_State / Set_Pending removed; Map::Find_Territory and 9 template COMDAT
   claims moved to the TU that emits identical bytes (m85 wdtsel.cpp, msengine.cpp). Kept rows with reasons: ROWS.md section 2.
3. **Folded bodies / static twins.** Claims 0x284d0, 0x13ea60 (named DebugString) and 0x261230 (~BuildType) are the atexit
   stubs `_$E153` / `_$E177` / `_$E162` (retail `push` targets; every retail DebugString call goes to 0x4068f0): renamed. The
   162 fold-table statics need no source change (124 claimed themselves, 38 pick-any COMDAT copies retired by --pickfix).
4. **mapgen 0x179f20.** Direction_Weighted_Cell_Distance returns float; `return 0.0f;` gives retail's pooled
   `fld dword [__real@4@0]`; mapgen.cpp 287/287 exact; claim renamed (`QAEM`).

## Verification

- Full check (level2_check --tree base --meta base/metadata --out chk): check_2026-12-02T143919Z.json: **17,887 / 17,887
  matched, conflicts 0**, library-name failures 0, name_conflicts 6 second_declaration (= P), vtable_class_conflicts 0, data
  twins 14 (P 16: the two removed entities).
- Link check, own root lnk2\linkcheck, `level2_linkstd.py --root .. --tag lnk2 --tree --meta --report --compare-receipt
  <canonical plain receipt> --vote` (run linkstd_20261202T144259Z): exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (LNK4037 389 as P),
  check.scratch true, mismatch_unexplained [], images_left [], after_manifest []. Receipt:
  W\analysis\level2\agents\lnk2\linkcheck\out\receipt.json (copies in evidence/).

| folded link | canonical (13:50Z) | lnk2 |
|---|---:|---:|
| imgcheck exact | 17,718 | **17,734** |
| equivalent_header_constant | 68 | 55 |
| equivalent_end_pointer / same_object / end_member / negative_index | 55 / 23 / 12 / 6 | 56 / 23 / 12 / 6 |
| equivalent_folded_body / reloc_unmapped / byte_mismatch (repack) | 3 / 1 / 1 | 0 / 0 / 1 |
| no_retail_address bodies / bytes | 38 / 3,792 | **13 / 1,616** |
| static_name_of_other_claim / retail_named_unclaimed | 3 / 2 | 0 / 0 |
| folds (table / refused) / pickfix dropped | 28 / 22 / 63 | 14 / 6 / 62 |
| image size (retail 4,387,088) | 4,382,992 | 4,378,896 (plain link: 4,387,088) |
| crt | retail 3582 / present 3582 / missing 0; extra 0 | same |

(Build_Final_Path moves folded_body -> equivalent_end_pointer: its own proven end-pointer edge remains.)
- Audits: datatwin (audits/datatwin_lnk2.json) DATA_TWIN 2 -> 0, CONST_COPY 0, high 0. codetwin (audits/codetwin_lnk2.json,
  vs canonical audit_20261202T134553): EXEC_TWIN 27 -> 13, high 1 unchanged, NEW 0, RECLASS 0,
  MOVED_PICK 0, NEW_CALLER 0.
- Dry run against current P: `python -I result/tools/dryrun.py` -> BAD 0 (9 files, 25 claim moves, 5 symbol removals).

## Integration (orchestrator)
1. `python -I result/tools/dryrun.py` (BAD 0); 2. `python -I W/tools/level2_apply_batch.py apply lnk2`; append
   batch_all/dropped_symbol_names_append.json rows to P/metadata/level2_dropped_symbol_names.json (rule 22);
3. full check (17,887) and `level2_linkstd.py --expect-exact 17734 --vote` (the canonical fold table regenerates: 28 -> 14);
4. copy LESSONS / PROPOSALS / REMATCH_ADD to docs/level2; GUIDE rule proposals in LESSONS 1, 4, 5, 6.
