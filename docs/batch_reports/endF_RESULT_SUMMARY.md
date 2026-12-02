# endF result summary (Claude agent, 2026-12-02): CONST_COPY 17 -> 0, vtable-class diagnostic, two virtual names

Scratch only: base = copy of P src + the 8 level2 metadata files at 2026-12-02T03:35:38Z (start_hashes.txt, start_src_hashes.txt;
= P after tiny1, canonical report check_2026-12-02T032928Z).  tree = base + this batch.  Nothing written to P or W/tools; compiles
sequential; no image run (link check --no-keep, images_left []).  ownrdraw.cpp, wonline.cpp, the near-equal functions and every
header untouched (no canaries / wonline re-gauge needed).  Drift at delivery: tools/dryrun.py (see below).

## Items
| task | result | how |
|---|---|---|
| 1. CONST_COPY (17) | **all 17 resolved, 0 stay** (result/const_copy.md) | 7 GUID rows: ra2 GetClassID x6 and AbstractClass::QueryInterface read the MIDL `_i.c` identifier (`CLSID_X` / `IID_IRTTITypeInfo`, local labelled `extern "C"`) instead of `__uuidof`; mapgen 0x790d20: one file-scope `static const double _random_range` for Spread_Land + Get_Tile_Patch_Score; GameDlg 0x7c34b0 / 0x7c34f4: GameDlg.CPP defines GameSpeedNames / Difficulty_Labels externally, LinkGlobals.cpp lines removed; GDlgSupp 0x7d1178 and ra2 netshare 0x7d1198 / 0x7d119c: `extern` of the m85 netshare definitions; 4 geometry rows were STALE symbol keys (CELL_NONE, COORD_NONE, BRIDGE_LEPTON_HEIGHT, SIZE_CELL_DIAGONAL pointed at aircraft / building TU-static copies): corrected to wolstart's owner copies. No anchor, no claim move, no `_$E` renumbering |
| 2. vtable-class diagnostic | **done**: result/tools/level2_check.py (copy of W/tools, sha256 base 7d76ff4b...; diff level2_check.py.diff, 92 lines) | report field `vtable_class_conflicts` + summary line, status unchanged.  Test result/tools/tests/test_level2_check_vtclass.py: 10 PASS, 0 FAIL (fixture 5 + member_class 1, current claims 0, pre-tiny1 claims exactly 0xd4040 TiberianSunClassFactory slot 4, report field + recount; evidence/test_level2_check_vtclass.txt).  Full run of the copy on the tree: `vtable_class_conflicts (diagnostic) 0`; report identical to the old tool's except utc, the new field and the order_placed hash (evidence/newtool_vs_oldtool.txt: 17,884 function rows equal, 500 units equal) |
| 3. two virtual names | DiskSwap::Request_Disk 0x98530 **kept** (proven virtual slot 1: Force_Available calls `[eax+4]`, CD vtable slot 1 overrides, module order, gibbo YR 0x4A8410 same name); PlayerCountGameOption::Get_Status 0x31d530 **unproven -> ORDER_PLACED** entry (no reference, no RTTI class; meastes has no name for the body) | result/virtual_names.md; metadata/level2_order_placed.json +1 |

## Verification (final tree)
- **Full check** (canonical W/tools/level2_check.py `--tree/--meta/--out chk`; evidence/check_2026-12-02T034441Z.json, full_check.log):
  **17,884 / 17,884 matched** (every verdict row counted: 17,884 rows, all `matched`, no symbol_missing / compile_failed, 500
  units, none rc != 0), **symbol_conflicts 0, library_name_failures 0**, name_conflicts 14 (icf_fold 8, second_declaration 6,
  unchanged), data_twin_warnings 29 -> 16.  Second full check with the proposed tool after the last metadata edit
  (chk_newtool/check_2026-12-02T035512Z): same 17,884 / 17,884, conflicts 0, library-name failures 0.
- **Link check** (root endF\linkcheck, --tree/--meta/--report scratch, --no-keep; evidence/linkcheck_receipt.json, linkcheck.log):
  exit 0, **LINK rc 0, LNK2001 0, LNK2005 0** (LNK4037 391 only), check.scratch true, imgcheck **exact 17,696** (standard P link
  17,676: +13 reloc_unmapped -> exact, +7 equivalent_owner_copy -> exact, nothing else changed; trace/imgcheck_vs_standard.txt),
  byte_mismatch 1 (explained repack fixup 0x983a0), mismatch_unexplained [], name_check_failures [], images_left [],
  manifest_cache_guard.after_manifest [].
  **crt line: `retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12); extra 12; library roots 16`**
  (extra 12 = the held ownrdraw initialisers, as expected).
- **Audits --compare against base** (result/audits): codetwin NEW 0, RECLASS 0, MOVED_PICK 0, **NEW_CALLER 0**, GONE 0 (EXEC_TWIN 80,
  EXEC_XTU 377, high 1 unchanged); datatwin **CONST_COPY 17 -> 0**, DATA_TWIN 2 (high 0), NAME_PAIR 1, OVERLAP_CHECK 57 unchanged,
  OK 6,081 -> 6,098; **level2_datacheck value_error 0, reloc_mismatch 0** (base and endF; exact 15,708 -> 15,693 and definitions
  29,270 -> 29,245 = the removed duplicates; padding 7 -> 5 = Missions / ActionLineDash now exact; no new row).
- Subset checks while working: trace/sub1.log (11 TUs, 352/352), trace/sub2.log (mapgen 287/287).

## Deliverables (endF/result/)
const_copy.md, virtual_names.md; batch_all/ (13 per-file folders incl. metadata_level2_order_placed.json; edits.json + full file;
files.txt, deleted_files.txt (empty), claim_moves.json {}, symbol_additions.json {}, symbol_removals_proposed.json (5:
_GameSpeedNames, _DifficultyNames, _HostIconName, _AcceptIconName, _PlayerColorRGB - each has another key at its address),
**symbol_updates.json** (4 address corrections)); tools/ (level2_check.py + .diff, tests/test_level2_check_vtclass.py,
apply_symbol_updates.py, agent_scripts/); audits/, evidence/, trace/; REMATCH_ADD.md, LESSONS_LEARNED.md, PROPOSALS.md.

## Integration
1. `python -I W/tools/level2_apply_batch.py apply endF` (13 files, 0 claim moves, symbol removals 5 of 5).
2. `python -I W/analysis/level2/claude_agents/endF/result/tools/apply_symbol_updates.py W/analysis/level2/claude_agents/endF/result/batch_all/symbol_updates.json`
   (4 keys; checks the old entries, backup W/analysis/level2/backups/endF_symbol_updates, refuses twice; `--restore` undoes it).
3. Full check (expected 17,884 exact, conflicts 0, library-name failures 0, data twin warnings 16), standard link check (expected
   imgcheck exact 17,696, crt missing 0 / extra 12), datatwin audit (CONST_COPY 0), codetwin (NEW_CALLER 0), datacheck value_error 0.
4. Optional tool install: copy result/tools/level2_check.py over W/tools/level2_check.py (backup first) and the test to
   W/tools/tests; run the test (`--report` on the next full report).
5. REMATCH_ADD.md into REMATCH.md / DEFERRED_TO_END.md / LINKCHECK.md; GUIDE line for LESSONS 1-2 (three causes of CONST_COPY;
   stale data keys).  LinkGlobals.cpp generator (gendefs) note: GameSpeedNames / Difficulty_Labels are now defined in GameDlg.CPP;
   `gendefs.py --check` only flags larger P definitions, so the two removed lines do not fail it, but a regeneration from the old
   link7 dataplan would bring them back (LNK2005) - drop them from the plan when it is next regenerated.
