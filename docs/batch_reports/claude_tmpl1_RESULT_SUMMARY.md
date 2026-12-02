# tmpl1 result summary (Claude agent, 2026-12-02): linked template bodies that retail does not have

Scratch only: tmpl1/orig = pristine copy of P src + P/metadata level2_*.json at 2026-12-02T12:44:52Z, tmpl1/base = working
tree + metadata. Nothing written to P, W/tools, W/build/level2 or anything Codex / AIStation. ownrdraw.cpp and the multiplayer
family untouched. No header changed (no canaries / wonline re-gauge needed). Compiles sequential; no image kept or run.
Time: about 95 minutes.

## Classification (task 1): result/CLASSES.md (every row), evidence/classes.json

The 369 unproven linked bodies of the P link (366 no_retail_address / 27,568 B, 2 retail_named_unclaimed, 1 static) have, in 362
cases, no referrer at all: retail is /OPT:NOREF, so they are linked because an object EMITS them. Root per row:
- (b) 349 rows: explicit `template class X<T>;` lines (ctor / dtor / operators / unused members 1.001 never instantiated),
  plus 14 non-template unreached bodies (uicmnds, WDTSel cluster, LinkExtras, wonline, ownrdraw, netshare, progress).
- (a) 20 rows: vtable-referenced: 18 BLIT.H-signature `RLEBlitTrans*Alpha*::Blit` (retail slot = convert.cpp's m85-signature
  Blit claim), GetItem<ScoutStruct> (retail slot 0xf6220, needs ScoutStruct copy ctor), ??_G rc_ptr<Territory> (retail ??_E).
- (c) 4 claims held under an identical twin name (twinfold rows) and (d) 1 real 1.001 function removed earlier
  (VocClass::Has_Event 0x309620): renamed / restored (CLASSES.md last section).

## Changes (task 2): result/batch_all (11 files, 149 claim moves, no symbol changes)
- Explicit instantiations removed: movies 4, vqa 1, savever 1, ra2 WDTSel 6, blight 1, missile 1, wdtconflict 1, xsurface 3 of 4,
  BLIT_INSTANCES 70 of 81. Claims re-homed to the TU that emits the member implicitly (137 -> m85 convert.cpp; UICmnds, wdtsel,
  bullet, planmgr, techno) or renamed to the name the claimed callers use (reinf, savever, tactical, wdtmap, voc).
- voc.cpp: VocClass::Has_Event restored (dead1 removal reverted) as claim 0x309620.
- progress.cpp: `inline` on Get_Current_Progress(int) (no 1.001 out-of-line copy).
- Kept, with reason: xsurface BlitTrans<uchar>, BLIT_INSTANCES 11 lines (PROPOSALS 1-2); holds listed in PROPOSALS 6.

## Verification
- Full check (level2_check --tree base --meta base/metadata --out chk; check_2026-12-02T125754Z): 17,887 / 17,887 matched,
  conflicts 0, library-name failures 0, vtable_class_conflicts 0, data twins 16 (= P), name_conflicts 8 -> 6 (two icf_fold
  pairs gone, 6 second_declaration = P).
- Whole-object gate (orig vs base objects, 11 TUs; tools/objgate.py, evidence/objgate_tmpl1.json): claims 445, bad 0,
  changed 0, onlyA 1027 (removed instances, their vtables / RTTI), onlyB 1 (Has_Event).
- Link check, own root tmpl1\linkcheck, tools6 steps (plain link -> vtgap -> twinfold -> link `--fold --pickfix-drop
  --reach-comdat kept --compare-receipt`): exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (LNK4037 391 as P), check.scratch true,
  mismatch_unexplained [], images_left [], after_manifest []. Receipts: evidence/receipt_tmpl1_plain.json,
  evidence/receipt_tmpl1_fold.json (live: tmpl1\linkcheck\out\receipt.json).

| | P (13:07, folded) | tmpl1 folded |
|---|---:|---:|
| imgcheck exact | 17,718 | 17,718 |
| equivalent_folded_body / reloc_unmapped / byte_mismatch | 3 / 9 / 1 | 3 / 9 / 1 |
| no_retail_address bodies / bytes | 366 / 27,568 | **38 / 3,792** |
| retail_named_unclaimed / static_name_of_other_claim | 2 / 14 | 2 / 14 |
| library_or_import bodies | 1,142 | 1,140 (CLSIDFromProgID, OLEAUT32 #35 thunks gone) |
| imports vs retail | +CLSIDFromProgID, +#35 | **equal sets** |
| folds / pickfix dropped | 34 (W/tools table) / 68 | 37 (own table) / 63 |
| final image size (retail 4,387,088) | 4,407,568 | 4,382,992 |
| claims reachable from entry | 15,355 | 15,355 |
| crt | retail 3582 / present 3582 / missing 0; extra 12 | same |

- Fold tables: my regenerated table (evidence/link_folds_tmpl1.json) lacks 6 rows of W/tools/level2_link/link_folds.json
  (the 4 renamed claims and the 2 savever _QueryInterface<IStream> twins, whose emitter is gone) and has 9 MPCooperative /
  MultiplayerGameMode slot rows the W/tools table does not have. Cause: P/metadata changed at 2026-12-02T12:57Z, after my copy
  (12:44Z): an integration renamed 12 MPCoop / mpfreeforall / Multiplayer claims (Slot01 -> vt_entry_04, ...) and removed 8
  level2_symbols keys. Those renames make the 9 rows unnecessary; they do not overlap this batch (no common file, claim or
  symbol; dryrun BAD 0 against the new P state; the 11 touched P sources are byte-equal to orig). Regenerate the canonical
  table after integration.
- Audits: codetwin (--compare audit_20261202T120009): high 1 unchanged (GetItem<ScoutStruct>), NEW 0, MOVED_PICK 0,
  NEW_CALLER 0, RECLASS 1 (IPiggyback _AddRef EXEC_TWIN -> EXEC_XTU low/same: the rename), GONE 160; EXEC_TWIN 32 -> 28,
  EXEC_XTU 385 -> 230. datatwin (audits/datatwin_tmpl1.json): DATA_TWIN 2, SPLIT_STATIC 0, CONST_COPY 0, high 0 (OK 6,097; dead2 run 6,098).
- Dry run against current P: tools/dryrun.py (also result/tools/dryrun.py) -> BAD 0 (11 files, 149 claim moves).
- Not re-verified on the post-12:57Z P state: my full check / link ran on the 12:44Z copy. Because the integrated renames sit
  in other TUs, the expected numbers after both batches are the ones above minus the 9 MPCoop fold rows; the orchestrator's
  full check after apply is the proof.

## Integration (orchestrator)
1. `python -I tools/dryrun.py` (BAD 0) as drift check; 2. `python -I W/tools/level2_apply_batch.py apply tmpl1`;
3. full check (17,887 exact) and the standard link check; regenerate the fold table (6 rows drop: the renamed claims);
expect no_retail_address 38 / 3,792 B, exact 17,718, equal import sets; 4. copy LESSONS / PROPOSALS / REMATCH_ADD to
docs/level2; GUIDE rule proposal: "an explicit `template class` line is never 1.001 evidence: move its claimed members to the TU
that emits them implicitly, rename those whose callers use another (identical) name".
