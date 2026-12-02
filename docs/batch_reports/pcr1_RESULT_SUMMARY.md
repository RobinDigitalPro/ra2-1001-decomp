# pcr1 result summary (2026-12-02): Print_CRCs solved once, true tube.h / velocity.h forms landed, steering re-judged

Scratch only: pcr1/base = P src + metadata (copied 20:40Z, rebased on P at 21:40Z and 21:50Z for every non-batch file: the
Init_Control_Animation / Send_Statistics_Packet integrations and dat1's LinkGlobals / LinkExtras moves); pcr1/tree = base +
this batch. Nothing written to P, W/tools, W/build/level2 or AIStation. Compiles sequential. ownrdraw.cpp, stats.cpp,
LinkGlobals / LinkExtras untouched. No kind 3; kind 2 only as two traced, labelled TU-local COUNT ANCHORs.

## Verification

- Full check (`level2_check.py --tree pcr1\tree --meta pcr1\tree\metadata --out pcr1\chk`): **17,891 / 17,891 matched,
  conflicts 0** (result/check_2026-12-02T215043Z.json).
- Link check, tools6 steps (`level2_build_exe.py build --root pcr1\linkcheck --tag pcr1 --tree --meta --report <that report>
  --no-keep --fold W/tools/level2_link/link_folds.json --pickfix-drop --reach-comdat kept`): exit 0, LINK rc 0, LNK2001 0,
  LNK2005 0 (LNK4037 x388), check.scratch true, **imgcheck exact 17,740** (canonical receipt 21:31Z: 17,739), byte_mismatch 1 (as
  canonical), mismatch_unexplained [], name_check_failures [], images_left [], manifest_cache_guard.after_manifest [], folds 9 /
  refused 0; crt "retail 3582 / present 3582 / missing 0; game entries 3582 (claimed 3582, unclaimed 0); extra 0; library roots
  16". Receipt: result/linkcheck_pcr1_receipt.json.
- Dry run: `python -I result/tools/dryrun.py` -> **BAD 0** against current P (13 files, no drift, results equal; no claim moves).

## Part A: Print_CRCs (PRINT_CRCS.md)

- Trace: Print_CRCs 0x221b90 and Spread_Units_Around_Cell 0x220ac0 follow the C1 symbol sequence number (W54); the window is
  periodic, **period 64** (dead-local gauge 0..70). FE deltas measured for every candidate edit.
- No natural combination exists (32 subsets of five natural queue.cpp forms under the true tube.h). Resolution: ONE labelled
  `enum CountAnchorPrintCRCs` (46 numbers) in queue.cpp, in place of the redundant redeclaration. It replaces five STEERING-COUNT
  forms with natural / archive texts and is the single re-gauge point for future header changes.
- Landed true forms: tube.h Get_Exit / Get_Count / Shift (community header); velocity.h planar constructor in place of the unused
  angle constructor (count-neutral) plus Magnitude(); event.h `char Slot`. mono.h not landed (no community form without an alias).

## Part B (STEERING_REVIEW.md)

- STEERING (strict) **129 -> 120**; COUNT ANCHOR lines 45 -> 44 (foot.h / unit.h fake members and house.cpp's MuteSWLaunches extern
  replaced by one house.cpp enum; queue.cpp gains one); INFERRED helpers 123 -> 121 (mech Tube_Height_Step, map Shift_Tube).
- Removed: queue x5, walk x1, bullet HDRSEL x1, missile x2 (MotionVector, MotionMagnitude). Relabelled: queue split copy
  (community form). Kept with measured evidence: queue SUAC closest, missile Motion_Turn / copy assignment, techno Fire_At dead
  Z store, mech `->Exit`, hover Tube_Height_Step, abstract.h / super.h / connect.h header anchors, mono pointer locals.

## Batch (result/batch_all, level2_apply_batch format)

13 changed files (files.txt): include/event.h, foot.h, tube.h, unit.h, velocity.h; src/bullet.cpp, house.cpp, hover.cpp, map.cpp,
mech.cpp, missile.cpp, queue.cpp, walk.cpp. new_files / deleted_files empty; claim_moves {}; symbol files empty; no new claims
(new_claims.json not needed).

## Integration (orchestrator)

1. `python -I result/tools/dryrun.py` (BAD 0), `python -I W/tools/level2_apply_batch.py apply pcr1`, full check (expect every
   claim exact), standard link check (expect imgcheck exact >= 17,740).
2. REMATCH_ADD.md into REMATCH.md / DEFERRED_TO_END.md; GUIDE lines from PROPOSALS 1-2; SOURCES_CREDITS: meastes tube.h /
   velocity.h / event.h / queue.cpp ECE / map.cpp / hover.cpp texts, gibbo101 tube.h / velocity.h, TibSun queue.cpp Print_CRCs.
3. If P changes before integration in queue.cpp's or house.cpp's include closure, re-gauge the two anchors (tools/agauge.py,
   var.py ANCHOR_<n> / HOUSE5_TO_<n>) before applying.
