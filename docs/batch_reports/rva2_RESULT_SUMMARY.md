# rva2 result summary (2026-12-02, 11:31-11:54 UTC)

Scratch tree `rva2\base` = P src + metadata copied 11:31Z (5,616 src files hashed in start_src_hashes.txt). No source file changed
(files.txt is empty): Part A needed only claim moves, Part B only metadata. Nothing written to P, W/tools, W/build/level2 or the job station.

## Part A: 14 one-body-guard twins -> 14 claim moves (no new claim count)
For every pair, the retail RVA whose rel32 call sites lie in exact claims that relocate (same offset in the compiled object) to the
twin is the twin's body; votes were unanimous for all 14 (result/tools/twin_evidence.py, evidence in work/evidence_canon.json,
table in ROWS.md). The claim of that RVA moves to the twin name in the only TU that emits it; the other RVA keeps the old name.
`batch_all/claim_moves.json` (14) and `new_claims.json` (the 14 moved rows with evidence; they replace existing claims, so the
claim total stays 17,884). Moves: 0x110130 / 0x110150 / 0x110620 -> ini.cpp (IndexClass<INIEntry> ctor, Add_Index,
Increase_Table_Size<INISection>); 0x2b5f80 / 0x2b5ee0 -> teamtype.cpp; 0xbf800 / 0xbf830 -> fly.cpp (IFlyControl ==, _Release);
0x2260d0 -> queue.cpp; 0x353d70 / 0x353c50 / 0x354430 / 0x353e10 / 0x353bc0 -> wonline.cpp; 0x1f98e0 -> ownrdraw.cpp (HWND keyHash;
metadata only, List_Proc untouched). DistributionObject<CellClass> ??_E 0xce6d0 has no retail reference; it keeps the old name.

## Part B: 194 STALE_KEY rows -> 149 removed, 45 kept
- REMOVE 85 other_name (83 nobody names + `_$S58` / `_$S64` stale guard numbers) and 64 unbound field-twin keys (60 inside
  Session 0xa255c8, 2 in VisibleRect, 2 in Houses); no compiled object (full-check objects + canonical link objects) defines or
  references any of them. `symbol_removals_proposed.json` (each: full entry, reason, force_unused, gate_report = chkB report).
- Dropped names kept in metadata: new file `metadata/level2_dropped_symbol_names.json` (new_files, 149 rows with old entry) and,
  for 40 survivor keys, a note via `symbol_updates.json` (exact old state). `symbol_additions.json` = {}.
- KEEP 45: still defined / referenced by a tree object (link6 retail-order definitions in TU_4D2270, _script.cpp, *_i.c GUIDs,
  ??_R0 CommBufferClass, VisceroidsAsSnoBees used by init.cpp, 8 ra2 split-module TU statics = W26 twins for a later dedupe).

## Verification
- Full check Part A only (`chkA\check_2026-12-02T113536Z.json`): 17,884 / 17,884 matched, conflicts 0, library-name failures 0,
  name_conflicts 14 -> 8 (6 icf_fold entries of these pairs gone).
- Final full check (`chkB\check_2026-12-02T114521Z.json`): 17,884 / 17,884 matched, conflicts 0, library-name failures 0,
  unverified bindings 0, no binding uses a removed key; data twin warnings 16 (unchanged).
- Plain link (`result\receipts\receipt_plain.json`): LINK rc 0, LNK4037 391 only (no LNK2001 / LNK2005), imgcheck exact 17,709,
  mismatch_unexplained [], images_left [], after_manifest [], no_retail_address 404, crt "retail 3582 / present 3582 / missing 0;
  extra 12".
- Fold table from my plain link (`result\receipts\link_folds_rva2.json/.md`): 185 candidates, 43 folded, 142 refused (138 trivial
  multi-claim, 3 rc_ptr, 1 GetItem<ScoutStruct>), **one-body guard 14 -> 0**.
- Link `--fold --pickfix-drop --reach-comdat kept` (`result\receipts\receipt_fold_pickdrop_kept.json`; also at
  `rva2\linkcheck\out\receipt.json`): rc 0, imgcheck exact **17,715** (canonical P same steps 17,708), equivalent_folded_body 3
  (P 10), byte_mismatch 1 / reloc_unmapped 9 unchanged, mismatch_unexplained [], fold folded 43 refused 0, pickfix dropped 68,
  no_retail_address 366 (P 374), retail_named_unclaimed 2 (P 8), claim bodies linked 17,875 (P 17,861), reachable 15,355 (P 15,342),
  crt unchanged (missing 0, extra 12), images_left [].
- datatwin audit `--stale-keys`: before STALE_KEY 194 (unbound 101, other_name 93) -> after 45 (unbound 37, other_name 8); DATA_TWIN 2,
  NAME_PAIR 1, OVERLAP_CHECK 57, OK 6,097 unchanged (`result\audits\datatwin_before.json` / `datatwin_after.json`).
- Dry run against current P: `python -I result\tools\dryrun.py` -> BAD 0, DRYRUN OK (`result\dryrun_receipt.txt`): moves resolve,
  149/149 removals pass the apply_batch rule, 40/40 updates in old state, new file absent in P, 0 src drift.

Apply: `python -I W/tools/level2_apply_batch.py apply rva2`, then the full check and the standard link check (regenerate
W/tools/level2_link/link_folds.json: the 14 refused rows disappear).
