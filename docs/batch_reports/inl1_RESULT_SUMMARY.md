# inl1 result summary (2026-12-02): true inline forms, per-site steering removed

Scratch only. inl1/base = copy of P src + P/metadata level2_*.json (base/COPIED_UTC.txt); inl1/tree = base + this batch. Nothing
was written to P, W/tools, W/build/level2 or AIStation. Compiles ran one at a time. No image was kept or run. Init_Control_Animation,
ownrdraw.cpp, stats.cpp and srfcache.cpp were not touched.

## Outcome

- STEERING / STEERING-COUNT lines: **149 -> 131** (18 removed, none added; no new COUNT ANCHOR, no kind 2, no kind 3).
  Per file and line: STEERING_DELTA.md; classification of all 149: INVENTORY.md; per helper: HELPERS.md.
- Every claim exact: full check **17,888 / 17,888, conflicts 0**, name_conflicts 6 (second_declaration, as before),
  vtable_class_conflicts 0. Report: `W\analysis\level2\agents\inl1\chk\check_2026-12-02T202352Z.json`
  (copy in result/).
- Link check (LINKCHECK agent paragraph, root inl1\linkcheck, cold, 59 s): exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (LNK4037 x388),
  check.scratch true, **imgcheck exact 17,735**, mismatch_unexplained [], name_check_failures [], images_left [],
  manifest_cache_guard.after_manifest []; crt "retail 3582 / present 3582 / missing 0; game entries 3582 (claimed 3582,
  unclaimed 0); extra 0; library roots 16". Receipt: `...\inl1\linkcheck\out\receipt.json` (copy result/linkcheck_inl1_receipt.json).
- After both checks only a comment in ballistic.h changed (VA 0x436f60 -> RVA 0x36f60 for BounceClass::AI); particle.cpp /
  bounce.cpp re-checked 62 / 62 exact. A stray fesize probe (ownrdraw_fes.cpp) was removed from the tree before the link check.
- Dry run: `python -I result/tools/dryrun.py` -> **BAD 0** against current P (13 files no drift, results equal; ballistic.h absent
  in P; the claim-move row exists once).

## The true forms (DELIVERED)

| helper | true form (source) | removed per-site workarounds |
|---|---|---|
| `::Direction(Coord,Coord)` (inline.h) | explicit `return DirType(...)` (meastes inline.h) | building Yaw_Direction copy + 2 STEERING (exitcellcoord ref, shipyard temporary); needs the community caller texts of laser Draw_It and mech Movement_AI |
| `Ballistic_Move` (new src/m85/include/ballistic.h) | meastes include/ballistic.h verbatim | particle Ballistic_Step + Spark_Ballistic_Step and 5 STEERING lines, bounce.cpp copy |
| `Collapse_White_Space` (strtable) | Generals stripSpaces text + meastes Read_Text_File | `__forceinline` Collapse_Text_Line copy (STEERING) |
| `Get_Drawer` (wdtmap) | `if (drawer != NULL)`: 175+ units, over the 174 auto-inline limit | 2 member-pointer STEERING locals |
| `Get_CPU_Type` (getcpu) | single exit with a result variable: over 174 | 1 function-pointer STEERING local |
| RadBeam pulse step | meastes Compute_Pulse_Step verbatim | Pulse_Elevation helper + reference STEERING |
| mech tube block | meastes text (`Cell exit = tubeptr->Exit; exit.As_Coord()`, `Coord enter = (Cell)...`, `PositionCoord + offset`) | 3 STEERING lines |
| Point3D distance | plain Distance_To at 2 of 5 Distance_YZX sites | (unlabelled helper variant use) |
| EgoClass::Scroll | Westwood's text (EA Red Alert EGOS.CPP) | STEERING label was wrong: relabelled |

## Batch (result/batch_all, level2_apply_batch format)

- 13 changed files (files.txt), 1 new file (new_files.txt: src/m85/include/ballistic.h), deleted_files empty.
- claim_moves.json: 0x518c0 building.cpp `_$E309` -> `_$E308` (same TU; the initialiser renumbers once the const-reference
  temporary in Exit_Object is gone; bytes and bindings verified by the full check).
- symbol_additions / symbol_removals_proposed: empty.

## Found but not delivered

- tube.h Get_Exit / Get_Count (walk.cpp 2-line STEERING helpers, mech Tube_Height_Step): blocked only by queue.cpp Print_CRCs
  (+13 C1 numbers; 4 bytes). Recorded with the gauge in HELPERS.md 7 and REMATCH_ADD.md (end-phase Print_CRCs solve).
- TVelocity3D launch velocity (count-type sin/cos operand order), DebugPage::Clear (budget), Planning_Hover (168 units),
  Update_Column_Availability (198 units), Is_Angled (scheduling, stale label reason): HELPERS.md 6-9.

## Integration (orchestrator)

1. `python -I result/tools/dryrun.py` (BAD 0), then `python -I W/tools/level2_apply_batch.py apply inl1`; full check (expect
   17,888 exact, conflicts 0) and the standard link check (expect imgcheck exact >= 17,735).
2. REMATCH_ADD.md into REMATCH.md (supersedes the "Do NOT change the shared ::Direction" note) and DEFERRED_TO_END.md;
   GUIDE lines from PROPOSALS.md; SOURCES_CREDITS: meastes ballistic.h / inline.h / laser / radbeam / strtable / mech texts.
3. COMMUNITY_NOTES.md: posting is the user's decision.
