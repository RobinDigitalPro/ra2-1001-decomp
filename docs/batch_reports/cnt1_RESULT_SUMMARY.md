# cnt1 result summary (2026-12-02): last small residues outside ownrdraw + the GetItem fold

Scratch only. cnt1/base = copy of P src + P/metadata level2_*.json, re-copied at 2026-12-02T16:28:14Z after lnk3 changed P
during the run (base/COPIED_UTC.txt; the first copy is kept as base_1542 / tree_1542). cnt1/tree = base + this batch.
Nothing was written to P, W/tools, W/build/level2 or AIStation. Compiles ran one at a time. No image was kept or run.

## Outcome
| item | result | class / deciding stage | trace |
|---|---|---|---|
| GetItem fold 0x4f6220 | **RESOLVED** (claim move, no new claim) | count-type (W54, +2 C1 numbers per house.h includer), balanced by three existing anchors | TRACE/GetItem_fold_0x4f6220.md |
| CachePCX 0x281d00 (9 B) | still near-equal | SPLIT: R27 reload order by R28 piece id (split 0, LIFO free list of 4) | TRACE/CachePCX_0x281d00.md |
| Send_Statistics_Packet 0x28e3f0 (2 B) | still near-equal | operand-width narrowing in C2's IL simplifier (byte-view symbol #940) | TRACE/Send_Statistics_Packet_0x28e3f0.md |

### GetItem fold (batch_all, 4 files + 1 claim move)
- `src/m85/include/_house.h`: 1.001's member-wise ScoutStruct copy constructor (gibbo101 / meastes form), labelled.
- `src/m85/src/sidebar.cpp` CountAnchorGeoZero, `src/m85/src/wonline.cpp` and `src/m85/src/ownrdraw.cpp`
  CountAnchorLevelLeptonH: 6 -> 4 numbers each (labels extended). These anchors stand before house.h, so every symbol from
  _house.h on keeps its number (fe deltas 0). Without them: Control_Proc 0x1e6550, Reposition_Sidebar 0x2770d0 and
  Draw_Player_List 0x334590 move (copy-constructor-only full check: 17,884 / 17,887, 6 conflicts).
- Claim 0xf6220: blight `GetItem<SubzoneConnectionStruct>` -> house `?GetItem@?$VectorClass@UScoutStruct@@@@UBE?AUScoutStruct@@H@Z`
  (the retail body sits between house's ScoutStruct members; blight's body is the folded twin and left the link's
  no_retail_address list).
- **ownrdraw.cpp (agent ow1's file):** the edit is one line at line 33, outside List_Proc. It cannot be left out: apply
  the batch together with or after ow1, re-running the dry run first.
- Rejected: a positive anchor in _house.h (k = 1..16, gauge1.txt); wonline E3a 16 -> 14 (breaks OnChannelJoin).

### CachePCX / Send_Statistics_Packet
No kind-1 form, no count anchor and no kind-2 lever found (CachePCX 14 more forms; stats: temps 16..256, dead locals 8..64,
field-split cap, address exposure all flat). Both stay in level2_near_equal.json (scratch metadata unchanged); new_claims.json
is empty.

## Verification (rebased tree)
- **Full check:** `level2_check --tree tree --meta tree/metadata --out chk2`, report
  `W\analysis\level2\agents\cnt1\chk2\check_2026-12-02T162850Z.json` (copy in result/):
  17,887 / 17,887 matched, conflicts 0, name_conflicts 6 (second_declaration, as before), vtable_class_conflicts 0.
- **Link check:** `level2_build_exe build --root cnt1\linkcheck --tag cnt1 --tree tree --meta tree\metadata --report <chk2>
  --no-keep`; receipt `W\analysis\level2\agents\cnt1\linkcheck\out\receipt.json` (copy
  result/linkcheck_cnt1_receipt.json): exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (only LNK4037 x389), check.scratch true,
  imgcheck exact 17,734, mismatch_unexplained [], name_check_failures [], images_left [], after_manifest [];
  crt "retail 3582 / present 3582 / missing 0; game entries 3582 (claimed 3582, unclaimed 0); extra 0; library roots 16".
- **Dry run:** `python -I result/tools/dryrun.py` -> BAD 0 against current P (no drift in the 4 files, edits apply once,
  results equal, the claim-move row exists once and the new symbol is unclaimed).

## Integration (orchestrator)
1. Coordinate ownrdraw.cpp with ow1; run result/tools/dryrun.py (BAD 0).
2. `python -I W/tools/level2_apply_batch.py apply cnt1`, then the full check and the standard link check.
3. Add REMATCH_ADD.md to REMATCH.md / DEFERRED_TO_END.md; GUIDE line from PROPOSALS.md 2; remove the GetItem entries from
   the final-exe list.
