# endC result summary (Claude agent, 2026-12-02): end-phase count items and the level2_check `_$E` crash

Scratch only: base = copy of P src + the 8 level2 metadata files at 2026-12-02T00:25:21Z; tree = base + this batch; meta (and
tree/metadata) = base metadata + claim moves + 1 symbol removal; work/t = gauge tree. Nothing written to P or W/tools. Compiles were
sequential; no image was run (link check --no-keep, images_left []). List_Proc, the near-equal functions and wonline.cpp untouched.
Drift at delivery: the 8 batch files and all P metadata equal base; P's newest report is still check_2026-12-02T001715Z; W/tools/
level2_check.py equals the copy this fix started from (result/tools/level2_check.upstream.sha256).

## 1. level2_check crash fix (result/tools/level2_check.py + test)
- Cause: verify()'s `_$E` branch called match_function(read(...)) for an address that a renumbered helper's relocation took from
  garbage bytes; read() returned None -> TypeError, the whole check died (endB lesson 5).
- Fix: module helpers match_at() (never raises; (None, reason) for an address outside the image / size mismatch), helper_candidates()
  and renumber_reason(); verify() wraps the old body (_verify) and adds the `_$E` diagnosis to an unverified binding; verify_copy uses
  match_at; the per-claim loop is check_claim() under a guard (an unexpected error is a not_matched verdict with reason, never a crash).
  A renumbered `_$E` claim now reads e.g. `not_matched ... _$E renumbered: claim symbol _$E174 is another helper at 0x670d70;
  candidates ['_$E171']` or `symbol_missing ... claim symbol _$E31 missing from the object; candidates ['_$E28']`. No matched verdict
  changes: the final full check with the fixed checker gives the same 17,884 exact as P.
- Test: result/tools/test_level2_check_e_renumber.py (fixture: the S_drop sidebar object + the 112 pre-rename sidebar claims; no
  compiler). Fixed checker: PASS (112 verdicts, 21 `_$E renumbered` reasons, Action / Reposition_Sidebar stay not_matched).
  `--checker W/tools --expect-crash`: PASS (TypeError reproduced on the canonical copy).

## 2. Items
| item | result | how / trace (result/trace/TRACE.md) |
|---|---|---|
| sidebar second zero rectangle | **resolved** | RA2_GEO_DROP GEO_ZERO + `#include "rect.h"` first (RECT_NONE 0xaa1188 = the one initialiser 0x270c40); COUNT ANCHOR `enum CountAnchorGeoZero` 6 after geoconst1.h. fe S_drop: -6 for every global from geoconst1.h; S_a6_post: parse 0. 20 `_$E` claim renames (-3 from `_$E23`) |
| mapgen `_$E7` (0.5 / LEVEL_LEPTON_H) | **resolved** | RA2_GEO_DROP GEO_LEVEL_LEPTON_H (no mapgen claim reads it); COUNT ANCHOR `enum CountAnchorLevelLeptonH` 6 before the includes. fe M_drop -6 from globals.h; M_final parse 0. 10 renames |
| Set_Notice | **resolved** | INoticeSource::Unknown_Virtual_0 -> Set_Notice (abstract.h/.cpp, progress.h, scenario.cpp, ra2 TU_6166B0); claim 0x217f90 -> ?Set_Notice@ProgressScreenClass@@UAEXH@Z. fe N_ren: the rename takes one number LESS (overload pair ends): -1 for all Print_CRCs records; `enum CountAnchorSetNotice { };` (1) after class INoticeSource restores all to 0 (N_A). W42 one-for-one would not help (same -1). Old symbol key removed (force_unused, gate = final report) |
| progress extra initialiser | **resolved, cross-tree move** | RECT_NONE 0xa5e500: 7 m85 readers vs ra2 Shape_Size + ra2 initialiser. Claim 0x216690 -> m85 `_$E4`, 0x216d00 -> m85 Bar_Size (out of line, byte-identical, as ldprg1 Flag_Size); ra2 Shape_Size / ZeroRectA removed (labelled). 12 TU_6166B0 renames. No anchor |
| beacon extra initialiser | left | move of 0x2dd60 onto the ra2 twin: body 6 B off (Y/Z registers swapped); 4 forms tried; Place 0x2e340 inlines it. Reverted (found by the full check: the gauge script hid symbol_missing rows, now fixed) |
| super 3 extra initialisers | left (analysis) | m85 Place 0x292ef0 and ra2 ctors 0x291d00 / 0x291dd0 read CELL_NONE; ra2 owns the whole initialiser chain; needs the W29 init-block merge |
| CCINIClass getters x5 (coopcamp) | left, traced | fe C_n6 / C_end: +17 for the INIClass vtables, ctor temporaries +27/+14/-45/+49 and a new C2 symbol (VectorClass<char*> vtable): additions, not count-restorable by an anchor |
| GetItem fold 0x4f6220 | left, traced | copy ctor makes GetItem exact (0 B at 0x4f6220) but adds +2 (fe G_add); sidebar anchor 4 fixes Reposition_Sidebar, full check then moved Control_Proc, WinMain (84 conflicts) and Draw_Player_List: reverted. One-for-one replacement of ScoutStruct(HouseClass *) does not compile |

## 3. Verification (final state)
- **Full check** (chk.py with the fixed level2_check, all TUs, --meta meta; evidence/check_2026-12-02T011327Z.json, full_check.log):
  **17,884 / 17,884 matched, symbol_conflicts 0, library_name_failures 0**, name_conflicts 14 (icf_fold 8, second_declaration 6).
- **Whole-object gate** (evidence/gate_*.json, tools/rengate.sh, P objects vs final under the `_$E`/`$S` -3 map): bad 0 everywhere;
  the only differences are the intended ones: the `.CRT$XCU` table labels (one entry fewer), sidebar `_$E2` now initialising RECT_NONE,
  the ProgressScreenClass vtable / Read_Scenario call naming Set_Notice; gone GeoZero, LEVEL_LEPTON_H + its initialiser, ZeroRectA,
  Shape_Size; new Bar_Size (out of line). queue.cpp (Print_CRCs) identical.
- **Link check** (LINKCHECK agent paragraph, root endC\linkcheck): exit 0, **LINK rc 0, LNK2001 0, LNK2005 0** (LNK4037 391 only),
  check.scratch true, imgcheck 17,884 claims: exact 17,668 + the usual equivalent classes, byte_mismatch 1 (the explained repack fixup),
  mismatch_unexplained [], name_check_failures [], images_left [], manifest_cache_guard.after_manifest []. Image 4,432,144 bytes.
  Receipt: evidence/linkcheck_receipt.json.
- **Startup table**: reach crt_table roots **3,616 -> 3,613** (retail 3,582): sidebar, mapgen and progress each lose one initialiser.
- **Codetwin audit --compare**: raw compare vs base shows NEW 1 / GONE 1 / NEW_CALLER 2, all pure renames (the m85 AbstractClass
  ret-4 twin Unknown_Virtual_0 -> Set_Notice, same retail 0x410330; mapgen caller `_$E253` -> `_$E250`). Against the base audit with
  the batch's names applied (audits/codetwin_base_renamed.json): **NEW 0, RECLASS 0, MOVED_PICK 0, NEW_CALLER 0, GONE 0**; high 1,
  EXEC_TWIN 81, EXEC_XTU 377, aliases 28 (stale 0, redundant 0, unreferenced 0) unchanged.
- **Datatwin audit**: DATA_TWIN 2, high 0 unchanged; CONST_COPY 22 -> 20 (two header-constant copies fewer).
- **level2_datacheck**: **value_error 0, reloc_mismatch 0** (exact 15,709, padding 7, repack 2, layout 1).

## 4. Deliverables (endC/result/)
- batch_all/: 8 per-file folders (abstract.h, progress.h, abstract.cpp, mapgen.cpp, progress.cpp, scenario.cpp, sidebar.cpp,
  TU_6166B0.cpp; edits.json + full file), files.txt, deleted_files.txt (empty), claim_moves.json (45: sidebar 20, mapgen 10,
  TU_6166B0 12, 0x217f90 Set_Notice, 0x216690 / 0x216d00 to m85 progress), symbol_additions.json {}, symbol_removals_proposed.json
  (1: ?Unknown_Virtual_0@ProgressScreenClass@@UAEXH@Z, "address" 0x617f90, force_unused + gate_report = final report). Dry-run against
  current P: all 8 files apply and equal the agent files, 45/45 moves resolve.
- tools/level2_check.py (+ upstream sha256), tools/test_level2_check_e_renumber.py, tools/test_fixtures/, tools/scripts/ (fe.py with
  FE_TREE / ra2 flags, fen.py, var.py (counts symbol_missing / compile_failed), renclaims.py, applyvar.py, putedit.py, matchat.py,
  elist.py, erel.py, gate.py, rengate.sh, renpairs.py, mkbatch.py, audits.sh, chk.py).
- trace/ (TRACE.md, fe dumps, fe_deltas.txt, variants.json, vfiles/), evidence/, audits/, REMATCH_ADD.md, LESSONS_LEARNED.md,
  PROPOSALS.md.

## 5. Integration
1. `python -I W/tools/level2_apply_batch.py apply endC`; copy result/tools/level2_check.py over W/tools/level2_check.py and add the
   test + test_fixtures (run it: PASS).
2. Full check (expected 17,884 exact, conflicts 0), standard link check (crt_table 3,613), audits.
3. REMATCH_ADD.md into REMATCH.md / DEFERRED_TO_END.md. Re-gauge note: abstract.h now carries a COUNT ANCHOR; any later INoticeSink
   rename must re-trace Print_CRCs.
