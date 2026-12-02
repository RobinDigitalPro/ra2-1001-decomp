# tools6 result summary (2026-12-02)

Root of every link: `tools6\linkcheck` (own root, sequential, `--no-keep`); report check_2026-12-02T061703Z (canonical, objects of
W/build/level2, tree P, P/metadata). No image left (images_left [] in every receipt); W/tools, W/build/level2 and P untouched.
Tests: `result\tests\run_all.py` - 8 of 8 test files pass (`receipts\tests_run_all.txt`).

## Link checks (receipts in `receipts\`)

| receipt | LINK rc / diagnostics | exact | equiv_folded_body | reloc_unmapped | mismatch_unexplained | no_retail_address | unproven bytes* | reach claim / unreached | crt |
|---|---|---:|---:|---:|---|---:|---:|---|---|
| `receipt_base_W_tools.json` (installed W tools) | 0 / LNK4037 391 | 17,696 | 16 | 15 | [] | 413 | 41,344 | 68 / 446 | 3582 / 3582 / missing 0 / extra 12 |
| `receipt_final_no_new_options.json` (tools6 tools, no option) | 0 / same | 17,696 | 16 | 15 | [] | 413 | 41,344 | 68 / 446 | same |
| `receipt_final_fold_pickdrop_kept.json` (`--fold --pickfix-drop --reach-comdat kept --expect-exact 17703`) | 0 / same | **17,703** | 10 | 14 | [] | **374** | **31,392** | **35 / 367** | same |

\* linked .text of no_retail_address(+_static), static_name_of_other_claim and retail_named_unclaimed (unclaimed_code sizes).
The no-option run is the old behaviour: `compare.equal == true` and the FINAL image sha256 is identical to the W-tools link
(only the LINK TimeDateStamp of the pre-patch image differs). `receipt_fold_pickdrop_kept_expect17696_rc5.json` shows
`--expect-exact` failing as designed (exit 5, receipt written first).

## Items

1. **Twin folding** - `level2_twinfold.py` (generator) + `finallink/twinfold.py` + finallink `--fold` + build_exe `--fold`. Identity =
   masked bytes + relocation targets incl. addends, names canonical under the rows and link_aliases (greatest fixpoint), re-proved at
   every link; guards: retail address of the twin, one retail RVA per claimed name (lesson 1), claim / alias / label names. Current
   build: 200 candidates -> **44 folded** (49 definitions retired; evidence: 26 vtable slot, 5 symbol address, 4 call site, 9 unique
   body), 156 refused (138 trivial bodies with several identical claims and no evidence, 14 one-body guard, 3 rc_ptr ctors with
   different `??_7` targets, 1 GetItem<ScoutStruct> whose retail slot names a different body), 163 statics listed only. Covers 14 of
   the 15 link-level vtable-slot gap targets (vtgap --map: 10 RLEBlit*::Blit, VectorCursor ++/--, GetItem<MSSfxEntry> -> Fetch,
   DrawTeamDropdown -> Fill_List_Box; not GetItem<ScoutStruct>), plus the slots of discarded copies (3 Is_Valid, GetItem<MSAnim>,
   7 MPCooperative m85 slots); imgcheck equivalent_folded_body 16 -> 10 (6 claims exact,
   + Game_Options_Dialog_Proc reloc_unmapped -> exact). Table: `receipts\link_folds_20261202.json` / `.md`.
2. **level2_reach `--comdat kept`**: 22,749 discarded COMDAT copies ignored; 12 rows REACHED_FROM_CLAIM -> UNREACHED (virt1 expected 7;
   +5 VectorCursor/GetItem), claims reachable from entry 15,300 -> 15,326. Default output unchanged (except the old run-to-run
   tie order of `unresolved_sample`). vtgap.py reviewed and delivered as `level2_link/scripts/vtgap.py` (read-only; `agree_EG`
   replaces 1,684 of 1,736 ??_E/??_G "GAP" rows).
3. **pickfix-localised copies**: not covered by item 1 (they carry claimed names) -> finallink `--pickfix-drop`: **68 of 68** dropped
   (39 with captured_refs 0 + 29 after redirection; only .debug$F referenced them): static_name_of_other_claim 83 -> 15 (-5,472 B).
4. **level2_apply_batch `symbol_updates.json`** step (exact old-state check, refuses keys also added / removed, covered by the batch
   backup / restore) and **datatwin `--stale-keys`**: STALE_KEY 194 (unbound 101, other_name 93); other classes unchanged
   (`receipts\datatwin_stale_keys_20261202.json`).
5. **level2_isd2 `--moves` / `--calldiff` / `build`** (lp14 CX.obj: moves=1 moved=22 isd2 130 net 108, calldiff 22; P.obj: none;
   default line identical to lp11/lp14 isd2.py) and **level2_regiontrace.py** (`who` / `grow` / `shared` / `show`; a live `who` run
   reproduced c2study11's base_rt3.pkl event for event; `show` of rt5 = an5.py output; first pick that empties `wide`: pop 494,
   `__imp__GetWindowLongA@8`).
6. **build_exe `--compare-receipt` / `--expect-exact N`** (receipt `compare` with imgcheck status, linked_code_by_proof,
   no_retail_address, reach, crt, link diagnostics, name_check, library_status deltas; `expect_exact`, exit 5).

Not decided here (rule / owner decisions): making the fold / pickfix-drop / kept-COMDAT steps standard (PROPOSALS 1); claim moves for
the 14 one-body twins (PROPOSALS 2).
