# stub1 result summary (Claude agent, 2026-12-02): the three parked batch-76 member stubs are claimed with no anchor

Scratch only. stub1/base is a copy of P src plus P/metadata level2_*.json taken at 2026-12-02T11:35:18Z. Its full check
(chk_base/check_2026-12-02T113541Z.json) matched 17,884 of 17,884. stub1/tree is base plus this batch; tree/meta is base metadata
plus the three claims. Nothing was written to P, W/tools, W/build/level2 or Codex/AIStation. Compiles ran one at a time, and no
image was kept or run.

## Identity (task 1)
Retail reference scan of GAME.EXE (sha256 7fe00ee3..., tools/refs.py, trace/retail_refs.txt): none of the three RVAs has a call,
jmp, dword or catalogued vtable slot. The names therefore rest on source order (rule 14), and all three are ORDER_PLACED.
- **0x1089d0** `c2 04 00` (thiscall, one argument). It sits between the claimed InfantryClass::Enter_Occupiable 0x108900 and the
  INoticeSink virtual 0x1089e0. That is the same place as YR GAMEMD 0x522A50, which gibbo names `FUN_00522A50(int)` (no name
  anywhere). Named **InfantryClass::Unknown_5089D0(int)**, a neutral address name under rule 22 option 3, in the project's
  Unknown_<VA> style (MapSel Unknown_58CB80). The parked name was FUN_005089D0.
- **0x2f3270 / 0x2f3280** `c3` / `c3`. They sit between Try_To_Deploy 0x2f2c50 and Per_Cell_Process 0x2f3290, in the same order
  as YR GAMEMD Try_To_Deploy 0x7393C0, Deploy 0x739AC0, Undeploy 0x739CD0, Per_Cell_Process 0x739EC0. Named **UnitClass::Deploy** /
  **UnitClass::Undeploy**, as parked. The two bodies are identical, so which is Deploy and which is Undeploy rests on order only.

## Count (task 2) and the natural form
- **fe trace** (queue.cpp Print_CRCs): the plain additions give +6 for all 244 locals (trace/fe_delta_q_A.txt).
- **Variant D, rejected:** removing the existing dummy anchors (unit.h Get_Max_Speed_Anchor, foot.h On_Ground_Anchor, two building.h
  CountAnchorVirt1 enumerators) gave 0 in Print_CRCs. But sidebar.cpp includes building.h without infantry.h or unit.h, so
  Reposition_Sidebar went to -2 and failed by 2 bytes (fe_delta_s_D.txt, chk_D).
- **Final (variant G):** balance each header with declarations that 1.001 lacks.
  - infantry.h: Unknown_5089D0 replaces `Is_Immobilized`.
  - unit.h: Deploy / Undeploy replace `Weed_Load` and `EMPulse_Blast`.
  - All three removed declarations are 1.006 only. Their bodies were already removed as "no 1.001 counterpart", and none has a
    caller.
  - The fe trace gives 0 for every Print_CRCs local and named global (fe_delta_q_E.txt).
  - **No COUNT ANCHOR was added**, and the existing anchors are unchanged. Each removed line is replaced in place by a labelled
    `REMOVED declaration` comment (REMATCH_ADD.md).

## Verification
- **Full check** (`level2_check --tree tree --meta tree/meta --out chk`, report chk/check_2026-12-02T115237Z.json, copied here):
  17,887 of 17,887 matched (17,884 + 3), symbol_conflicts 0, vtable_class_conflicts 0, library-name failures 0, name_conflicts 14
  (same as base). This covers all canaries and wonline.cpp.
- **Link check** (`level2_build_exe build --root stub1\linkcheck --tag stub1 --no-keep`; receipt
  D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\stub1\linkcheck\out\receipt.json, copy linkcheck_stub1_receipt.json):
  - exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (LNK4037 391), check.scratch true.
  - imgcheck exact 17,705, and the three new claims are exact. mismatch_unexplained [], name_check_failures [], images_left [],
    after_manifest [].
  - crt: retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12); extra 12; library roots 16.
- **Dry run against current P** (`python -I result/tools/dryrun.py`): no drift in the 4 files, every edit applies once, the new
  RVAs and symbols are free, BAD 0.

## Integration (orchestrator)
1. Run `python -I D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\stub1\result\tools\dryrun.py`. It must print BAD 0.
2. Run `python -I W/tools/level2_apply_batch.py apply stub1`. It changes 4 files; there are no claim moves and no symbol
   additions or removals.
3. Add the 3 rows of new_claims.json (rva / tu / symbol / name) to P/metadata/level2_functions.json, sorted by rva. Add the same 3
   rows, with status ORDER_PLACED and their evidence, to level2_order_placed.json.
4. Run the full check and the link check. Then close DEFERRED_TO_END "3 member stubs (batch 76)" and add the REMATCH_ADD.md
   entries to REMATCH.md.
