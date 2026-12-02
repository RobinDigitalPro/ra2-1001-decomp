# endE result summary (Claude agent, 2026-12-02): the startup table equals retail; Coord member comparison for all ra2 TUs

Scratch only: base = copy of P src + the 8 level2 metadata files at 2026-12-02T02:17:49Z (start_hashes.txt; base == endD tree,
i.e. P after the endD integration, report check_2026-12-02T020817Z). tree = base + this batch (tree/metadata = base + 12 claim
moves). work/t = gauge tree. Nothing written to P, W/tools or W/analysis/level2/commands (the generator was run in a copy,
work/l2). Compiles sequential; no image run (link check --no-keep, images_left []). List_Proc text untouched and its compiled
bytes unchanged; wonline.cpp, the near-equal functions and the canary TUs' sources untouched. Drift at delivery: the 7 batch
files and all 8 P metadata files equal base; P's newest report is still check_2026-12-02T020817Z (tools/dryrun.py: all edits
apply to current P and equal the agent files, 12/12 claim moves resolve).

## Items
| item | result | how |
|---|---|---|
| 1. inventory | done: result/crt_extras.md | the "27" = 16 LIBCMT `.CRT$X*` roots (markers + CRT initialisers, not game slots) + 12 ownrdraw `.CRT$XCU` extras - 1 retail slot we lacked (planmgr 0x7b613c). All 12 ownrdraw extras are header-constant copies (geoconst1.h 6, globals.h LEVEL_LEPTON_H 1, geoconst2.h 5) that no ownrdraw function reads; no 1.006 global, no duplicate initialiser of another module's object |
| 2a. ownrdraw 12 extras | **resolved** | no `#include "geoconst1.h"` / `"geoconst2.h"` (labelled comment lines), `RA2_GEO_DROP (GEO_ZERO \| GEO_LEVEL_LEPTON_H)`, COUNT ANCHOR `enum CountAnchorLevelLeptonH` (6 C1 numbers) after `#include "globals.h"`, W54-traced (fe.py: LEVEL_LEPTON_H drop = -6 for every later global and named local; without the anchor Control_Proc 0x1e6550 is 2 B off). 11 `_$E` claim renames (-36, level2_ematch). List_Proc: 14,544 compiled bytes identical to base (only internal `$L` label numbers differ), text untouched; no List_Proc change was needed |
| 2b. planmgr missing slot | **resolved** | 0x608340 (claimed as the function Planning_Empty, a 1.006 m85 name) is a return-only startup initialiser: only reference = retail slot 0x7b613c right after planmgr's Array initialiser. `Point2D PlanningMouseDown;` (empty default ctor, TS / m85 point.h) emits it as `_$E206`; the constructor-less PlanningPoint struct and Planning_Empty are removed. Claim 0x208340 -> `_$E206` (new name in claim_moves) |
| 3. Coord member comparison | **resolved, opt-in retired** | COORD.H: member `==` and `!=` (TS / m85 TPoint3D form) unconditional; Beacon.CPP no longer defines RA2_COORD_MEMBER_COMPARE; free operators of Init.CPP (== and !=) and Ion.cpp (==) removed (line counts kept). All 93 ra2 TUs gauged: 3,383 claims exact, no claim moved. Generator: template change in result/generator (sync_tmpl.py in a copy: regenerated == tree Init.CPP) |

## Verification (final tree)
- **Full check** (chk.py, canonical W/tools/level2_check.py, all 500 units, --meta tree/metadata; evidence/check_2026-12-02T023251Z.json,
  full_check.log): **17,884 / 17,884 matched** (every verdict row counted: 17,884 rows, all `matched`, no symbol_missing /
  compile_failed, no unit rc != 0), **symbol_conflicts 0, library_name_failures 0**, name_conflicts 14 (icf_fold 8,
  second_declaration 6, unchanged); data-twin warnings 29 -> **22** (the removed ownrdraw constant copies).
- **Link check** (root endE\linkcheck, --tree/--meta/--report scratch, --no-keep): exit 0, **LINK rc 0, LNK2001 0, LNK2005 0**
  (LNK4037 389 only), check.scratch true, imgcheck exact **17,676** + the usual equivalent classes, byte_mismatch 1 (the explained
  repack fixup 0x983a0), mismatch_unexplained [], name_check_failures [], images_left [], manifest_cache_guard.after_manifest [].
  Receipt: evidence/linkcheck_receipt.json.
- **Startup table**: reach crt_table roots **3,609 -> 3,598** = 3,582 game `.CRT$XCU` entries + 16 LIBCMT roots. retailcrt.py on
  the endE link: every retail slot (3,582) has one of our claimed initialisers, no claimed initialiser lies outside the table,
  0 unclaimed game entries (trace/crt_endE.json).
- **Codetwin audit --compare** (base = P report 020817Z on base): **NEW 0, RECLASS 0, MOVED_PICK 0, NEW_CALLER 0, GONE 0**;
  high 1, EXEC_TWIN 81, EXEC_XTU 377, aliases 28 (stale/redundant/unreferenced 0) unchanged.
- **Datatwin audit**: DATA_TWIN 2, high 0, CONST_COPY 17 unchanged.
- **level2_datacheck**: **value_error 0, reloc_mismatch 0** (exact 15,697 (endD 15,707), padding 7, repack 2, layout 1; initialised
  definitions 29,269 -> 29,248: the ownrdraw constant copies that are no longer emitted).

## Deliverables (endE/result/)
- crt_extras.md; batch_all/ (7 per-file folders: planning.h, ownrdraw.cpp, planmgr.cpp, Beacon.CPP, COORD.H, Init.CPP, Ion.cpp;
  edits.json + full file), files.txt, deleted_files.txt (empty), claim_moves.json (12: 11 ownrdraw `_$E` renames + 0x208340 with
  new_name), symbol_additions.json {}, symbol_removals_proposed.json {}.
- generator/: Init.tmpl.cpp (synced from the tree Init.CPP in a copy) + Init.tmpl.cpp.diff against W/analysis/level2/commands.
- trace/ (TRACE.md, variants.json, vfiles/, fe dumps + fe_deltas.txt, crt_base.json / crt_endE.json, listproc_fncmp.txt),
  evidence/ (full check report + log, link-check receipt + log), audits/, tools/ (crtlist.py, retailcrt.py, refs.py, fncmp.py,
  mkvfile.py, putvar.py, dryrun.py, audits_endE.sh + the endD/endC gauge scripts used), REMATCH_ADD.md, LESSONS_LEARNED.md,
  PROPOSALS.md.

## Integration
1. `python -I W/tools/level2_apply_batch.py apply endE` (7 files, 12 claim moves; no symbol changes).
2. Copy result/generator/Init.tmpl.cpp over W/analysis/level2/commands/Init.tmpl.cpp (members.cpp unchanged), then
   `python -I W/analysis/level2/commands/sync_tmpl.py --check` (expected: regenerated == source). This also brings the canonical
   template's stale line 648 (`Copy_From`) up to P's `Blit_From`.
3. Full check (expected 17,884 exact, conflicts 0, library-name failures 0, data twins 22), standard link check (crt_table 3,598,
   imgcheck exact 17,676), audits.
4. REMATCH_ADD.md into REMATCH.md / DEFERRED_TO_END.md (the endD RA2_COORD_MEMBER_COMPARE entry is superseded); GUIDE line
   for the lesson "count the startup table by `.CRT$XCU` only; an empty initializer can hide as a named empty function".
5. Codex List_Proc: compile Codex's text once in the endE ownrdraw.cpp before integrating it (C1 numbering of the TU moved;
   the current List_Proc text gives the same bytes). If that is a concern, hold the ownrdraw.cpp folder of this batch until
   List_Proc is delivered; the other six files are independent of it.
