# lnk3 result summary (agent, 2026-12-02): the last unproven linked bodies and code twins of GAME.EXE (rule 22)

Scratch only: lnk3/orig = P src + P/metadata level2_*.json (copied 2026-12-02 ~15:45Z), lnk3/base = working tree + metadata.
Nothing written to P, W/tools, W/build/level2 or AIStation. ownrdraw.cpp, stats.cpp, srfcache.cpp, house.cpp, _house.h untouched.
Compiles / links sequential; no image kept or run. Time about 110 minutes.

## What changed (batch_all: 8 files, 14 claim moves, no symbol changes, no new claims)

1. **Rotated VectorCursor name chain (10 EXEC_TWIN rows).** The `++` / `--` bodies of VectorCursor<GraphicMenuItem*>,
   <unsigned>, <rc_ptr<Conflict>>, <rc_ptr<GameOption>>, <TRect<int>> were each claimed under the NEXT instance's name
   (rc_ptr<Territory> ended up with two RVAs). Retail vtables and module address ranges agree on the rotation: 10 claim
   moves, no source change.
2. **0x1ae500 GetItem<MSSfxEntry*>.** ra2 WDTSel's file-local VectorClass called slot 6 `Fetch`; renamed `GetItem` (W67),
   claim moved to mschoice.cpp (its retail range).
3. **0x2ed710 Is_Techno.** Claim moved to the ra2 UICmnds out-of-line inline that the claimed Combatant_Select_Command
   calls; m85 uicmnds unreached twins Group_Is_Selection, Select_All_Combatants, Is_Owned_Active (+ two static inline
   helpers) removed.
4. **Explicit-specialization dead bodies.** m85 netshare `Dictionary<WideWstring,bool>::keyHash` and m85 wonline
   `ArrayList<Wstring>::remove(Wstring &, int)` (unreferenced, no retail body) removed; both TUs stay 78/78, 367/367.
5. **Blit instances.** BlitTrans<unsigned char>::BlitForward 0x3612c0 is now defined (Westwood's TibSun inline asm,
   optimize-off pair) in ra2 TU_75F270.cpp, the owner of that class specialization; xsurface's `template class` line goes.
   BlitTransLucent50<unsigned short>::BlitForward 0x86e60: asm specialization moved from BLIT_INSTANCES.cpp to m85
   blitblit.h, so convert.cpp emits it; the last BLIT_INSTANCES `template class` line goes (BLIT_INSTANCES now emits no code).

## Verification

- Full check `level2_check --tree base --meta base/metadata --out chk`: chk/check_2026-12-02T155712Z.json:
  **17,887 / 17,887 matched, conflicts 0**, library-name failures 0, name_conflicts 6 second_declaration (= canonical),
  vtable_class_conflicts 0. Full report: W\analysis\level2\agents\lnk3\chk\check_2026-12-02T155712Z.json
- Link check, own root, `level2_linkstd.py --root lnk3\linkcheck --tag lnk3 --tree --meta --report --compare-receipt
  <canonical plain receipt copy> --vote --expect-exact 17734` (run linkstd_20261202T160320Z): exit 0, LINK rc 0, LNK2001 0,
  LNK2005 0 (LNK4037 389 as canonical), check.scratch true, mismatch_unexplained [], images_left [], after_manifest [],
  expect_exact ok. Receipt: W\analysis\level2\agents\lnk3\linkcheck\out\receipt.json
  (copies in evidence/receipt_lnk3_plain.json / receipt_lnk3_folded.json).

| | canonical | lnk3 |
|---|---:|---:|
| imgcheck exact (folded) | 17,734 | 17,734 |
| equivalent_header_constant / end_pointer / same_object / end_member / negative_index | 55 / 56 / 23 / 12 / 6 | same |
| byte_mismatch (repack) / reloc_unmapped | 1 / 0 | 1 / 0 |
| no_retail_address, folded link | 13 / 1,616 B | **5 / 400 B** |
| no_retail_address, plain link | 25 / 2,608 B | 12 / 1,264 B |
| fold table (folded / refused / retired) | 14 / 0 / 16 | 9 / 0 / 10 (twinfold refused 2: ScoutStruct, rc_ptr ??_G) |
| pickfix dropped | 62 | 61 |
| image size folded / plain | 4,378,896 / 4,387,088 | 4,378,896 / 4,382,992 |
| crt | retail 3582 / present 3582 / missing 0; extra 0 | same |
| codetwin EXEC_TWIN (high) | 13 (1) | **1 (1)** |
| datatwin high | 0 | 0 (DATA_TWIN 0, CONST_COPY 0) |

- Codetwin vs canonical audit_20261202T145135: NEW 0, RECLASS 0, NEW_CALLER 0, GONE 18, MOVED_PICK 4 (identical `??_E`
  rc_ptr copies now picked from init.cpp: wdtcampaign links at its own place once its misnamed 0xdfd50 claim is gone).
- Dry run against current P: `python -I result/tools/dryrun.py` -> BAD 0 (8 files, 14 claim moves, 0 symbol removals).

## Remaining rows (ROWS.md)

no_retail_address 5: GetItem<ScoutStruct> (cnt1), Get_Control_Tip_Text (ow1), ra2 WDTSel `??_G rc_ptr<Territory>` (split
module, never executed), LinkExtras `~GenericNode` / `~GenericList` (link closure, unreached). EXEC_TWIN 1: ScoutStruct (cnt1).
PE level (PE.md): all differences are layout-only; .rdata -7,152 B / .data -8,064 B still deserve an inventory.

## Integration (orchestrator)
1. `python -I result/tools/dryrun.py` (BAD 0); 2. `python -I W/tools/level2_apply_batch.py apply lnk3`;
3. full check (17,887) and `level2_linkstd.py --expect-exact 17734 --vote` (the canonical fold table regenerates 14 -> 9);
4. copy ROWS / PE / LESSONS / PROPOSALS / REMATCH_ADD to docs/level2.
