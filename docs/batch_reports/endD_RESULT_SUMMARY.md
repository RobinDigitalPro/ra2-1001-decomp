# endD result summary (Claude agent, 2026-12-02): beacon and super initialisers, two unreferenced symbol keys

Scratch only: base = copy of P src + the 8 level2 metadata files at 2026-12-02T01:35:46Z (start_hashes.txt); tree = base + this batch
(tree/metadata = base metadata + 16 claim moves + 2 symbol removals); work/t = gauge tree. Nothing written to P or W/tools. Compiles
sequential; no image run (link check --no-keep, images_left []). List_Proc, wonline.cpp, the near-equal functions and every m85
header untouched (no canary / wonline re-gauge needed: the only header change is the ra2 COORD.H opt-in block, preprocessor-skipped
in every other TU). No kind-2 anchor, no kind-3. Drift at delivery: the 5 batch files and all 8 P metadata files equal base; P's
newest report is still check_2026-12-02T012810Z.

## Items
| item | result | how (trace/TRACE.md) |
|---|---|---|
| beacon extra initialiser | **resolved** | the Y/Z register tie of 0x2dd60 is decided by the member comparison: six free-operator forms all 6 B, member forms 0 B (flat or TPoint3D-derived Coord). COORD.H: opt-in `RA2_COORD_MEMBER_COMPARE` gives Coord the TS/m85 member `operator ==` (per-TU header form, kind 1, labelled); Beacon.CPP defines it, drops its free operators, renames Set -> Set_Coord_And_House with the m85 text `!(coord == COORD_NONE)`; claim 0x2dd60 -> src/ra2/Beacon.CPP (same decoration). m85 beacon.cpp drops the body and its COORD_NONE copy (GEO_COORD_NONE): m85 beacon.obj has no `_$E` left. Place 0x2e340 stays exact; no `_$E` renames |
| super 3 extra initialisers | **resolved (W29 merge)** | layout agrees (super.h annotations vs ra2 declaration; proven by byte identity). m85 super.cpp gains the two SuperClass ctors (meastes @5c9abd3 / mischa85 @8f715e2 text, this super.h's names, `UIName = NullWString`) - both 0 B - and the module's whole GAMECONST block (geoconst1.h, RA2_GEO_DROP (GEO_ZERO \| GEO_RECT_NONE)). ra2 Super.CPP: RA2_GAMECONST_NONE + RA2_GAMECONST_NO_CELL_NONE, ctors removed (labelled, line count kept). Claims: 12 initialisers 0x291a70..0x291c20 and both ctors -> m85 super.cpp (`_$E2.._$E20`, `_$E172.._$E184`, mapping by bytes + targets with tools/ematch.py), 0x291c40 `_$E160` -> `_$E187`. Module: 14 initialisers = ra2 1 + m85 13, all claimed |
| Key_Message_Hook 0x5228e0 | **unreferenced, removal proposed** | address = claim ?Set_Key_State@@YIXI_N@Z (m85 audfile.cpp); 0 of the 500 report objects contain the name (only the stale try_TU_5301B0.obj of 2026-11-18, no report unit) |
| Flag_A25FB9 0xa25fb9 | **unreferenced, removal proposed** | = Session (0xa255c8) + 0x9f1; its four retail references (BeaconClass::Draw x2, Message_Handler, Message_Input) are claimed and bind ?Session@@3VSessionClass@@A; 0 objects contain the name |

## Verification (final tree, after the last comment-only edit)
- **Full check** (chk.py with the canonical W/tools/level2_check.py, all 500 units, --meta tree/metadata, both keys removed;
  evidence/check_2026-12-02T020217Z.json, full_check.log): **17,884 / 17,884 matched** (every verdict row counted: 17,884 rows,
  all `matched`, no symbol_missing / compile_failed, no unit rc != 0), **symbol_conflicts 0, library_name_failures 0**,
  name_conflicts 14 (icf_fold 8, second_declaration 6, unchanged); data-twin warnings 32 -> **29** (three fewer
  addresses bound by two linked entities, from the beacon / super header-constant copies).
- **Link check** (root endD\linkcheck, --tree/--meta/--report scratch, --no-keep): exit 0, **LINK rc 0, LNK2001 0, LNK2005 0**
  (LNK4037 391 only), check.scratch true, imgcheck exact **17,676** (endC 17,668) + equivalent classes, byte_mismatch 1 (the repack
  fixup, explained), mismatch_unexplained [], name_check_failures [], images_left [], manifest_cache_guard.after_manifest [].
  Image 4,432,144 bytes. Receipt: evidence/linkcheck_receipt.json.
- **Startup table**: reach crt_table roots **3,613 -> 3,609** (retail 3,582): beacon -1, super -3.
- **Codetwin audit --compare** (base = P report 012810Z on base): **NEW 0**, RECLASS 0, MOVED_PICK 0, GONE 0, NEW_CALLER 4 = relabels
  of the same m85 super.obj SuperClass vtable references (representative caller Load -> the moved ctor; same TU, target, def TU,
  class, risk: audits/new_caller_explained.md); high 1, EXEC_TWIN 81, EXEC_XTU 377, aliases 28 (stale/redundant/unreferenced 0)
  unchanged.
- **Datatwin audit**: DATA_TWIN 2, high 0 unchanged; CONST_COPY 20 -> 17.
- **level2_datacheck**: **value_error 0, reloc_mismatch 0** (exact 15,707, padding 7, repack 2, layout 1).
- (The audits ran on the tree before the final comment-only edits of super.cpp / COORD.H / Beacon.CPP; the full and link checks
  above ran after them.)

## Deliverables (endD/result/)
- batch_all/: 5 per-file folders (src_ra2_COORD.H, src_ra2_Beacon.CPP, src_m85_src_beacon.cpp, src_ra2_Super.CPP,
  src_m85_src_super.cpp; edits.json + full file), files.txt, deleted_files.txt (empty), claim_moves.json (16),
  symbol_additions.json {}, symbol_removals_proposed.json (2, each with "address", force_unused, gate_report = final full check).
  Dry run against current P: all 5 files apply and equal the agent files; 16/16 moves resolve; both removals qualify.
- trace/ (TRACE.md, variants_beacon.json, variants_super.json, vfiles/, variant_results.txt), evidence/ (full check report + log,
  link-check receipt + log), audits/, tools/ (chk.py, var.py, matchat.py, ematch.py (new), mkvar_beacon.py, audits.sh, mkbatch.py),
  REMATCH_ADD.md, LESSONS_LEARNED.md, PROPOSALS.md.

## Integration
1. `python -I W/tools/level2_apply_batch.py apply endD`.
2. Full check (expected 17,884 exact, conflicts 0, library-name failures 0, data twins 29), standard link check (crt_table 3,609,
   imgcheck exact 17,676), audits.
3. REMATCH_ADD.md into REMATCH.md / DEFERRED_TO_END.md; credit the SuperClass ctor text (meastes 5c9abd3, mischa85 8f715e2) in
   SOURCES_CREDITS.md; GUIDE line for the member-vs-free comparison lesson.
