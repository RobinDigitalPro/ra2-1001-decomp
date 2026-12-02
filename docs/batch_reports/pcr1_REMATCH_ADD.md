# pcr1 additions for REMATCH.md / DEFERRED_TO_END.md (2026-12-02)

## REMATCH.md

- **COUNT ANCHOR (end phase, traced, pcr1): queue.cpp `enum CountAnchorPrintCRCs` (46 C1 symbol numbers)**, after the
  Print_CRCs prototype, in place of the redundant Debug_Window_Get_Page redeclaration. Deciding stage: Print_CRCs 0x221b90 and
  Spread_Units_Around_Cell 0x220ac0 latch reloads follow the TU-wide C1 symbol sequence number (FE +0x28, W54), period 64
  (pcr1 dead-local gauge K 0..70: exact at 0-2, 48, 51, 64-66). It replaces five STEERING-COUNT forms with natural / archive
  texts: SyncState `(void)` lists, no redeclaration, `((char *)buf) + pos` (meastes ECE text, no packet view),
  `Session.MaxMaxAhead` (no snapshot), `HousesType house;` with the other locals (TibSun). It also absorbs tube.h Get_Exit /
  Get_Count / Shift, velocity.h Magnitude and the removed foot.h / unit.h anchors. Re-gauge rule: after a declaration change before
  Print_CRCs, resize this one anchor (pcr1 tools/agauge.py or var.py ANCHOR_<n>; all queue.cpp claims must stay exact).
  Supersedes: REMATCH "queue.cpp Extract_Compressed_Events ... `char *packet` view ... COUNT-FRAGILE" (the view is gone; the
  2-D-array rework note stands, our flat array now has the meastes spelling), "queue.cpp SyncState ... `()` instead of `(void)`",
  the table row "queue.cpp line 510 Debug_Window_Get_Page redeclaration", and the Print_CRCs `ahead` / `house` STEERING-COUNT
  lines (REMATCH 212 window note).
- **COUNT ANCHOR (end phase, pcr1): house.cpp `enum CountAnchorAIBuildDefense` (5 numbers)** replaces the unused
  `extern int MuteSWLaunches` anchor (link8 / endB) and the foot.h `On_Ground_Anchor` / unit.h `Get_Max_Speed_Anchor` member
  declarations (trace1). The shared headers no longer carry fake members; full check: no includer moved. Supersedes the trace1
  entries "m85 foot.h `bool On_Ground_Anchor(void) const;`" and "m85 unit.h `int Get_Max_Speed_Anchor(void) const;`" (their trace
  stays the evidence for the count) and the endB MuteSWLaunches note.
- tube.h: TubeClass::Get_Exit / Get_Count / Shift are declared members with inline definitions after the class (meastes @2280483
  and gibbo101 @e2e29f9 include/tube.h). walk.cpp Tube_Exit / Tube_Count (STEERING), mech.cpp Tube_Height_Step (INFERRED) and
  map.cpp Shift_Tube (INFERRED; it was TubeClass::Shift's 1.001 expansion) are gone; hover.cpp reads `tube->Get_Exit()`.
  Kept: mech.cpp `Cell exit = tubeptr->Exit;` (Get_Exit there: 853 B), hover.cpp Tube_Height_Step INFERRED (meastes line: 2712 B).
- velocity.h: the (planar, z) constructor for every TU IN PLACE OF the unused `TVelocity3D(double angle, T magnitude)` (meastes'
  own note; count-neutral: FE delta 0, all 18 includers exact): bullet.cpp's RA2_VELOCITY_PLANAR per-TU switch (STEERING) is gone.
  `T Magnitude(void) const` added (meastes / gibbo text): missile.cpp's MotionVector and MotionMagnitude STEERING structs are gone.
  Kept: missile.cpp Motion_Turn and the copy-constructor assignment (each natural form: 113 B, DirType::operator+ COMDAT lost).
- event.h: MegaMission byte +6 is `char Slot` (meastes include/event.h); the five `(char)...Unused_6` casts in
  Extract_Compressed_Events are gone (85 includers exact).
- queue.cpp new-run split field copy: relabelled community form (meastes has the same text); not steering.
- Kept with evidence: queue.cpp SUAC `closest` (STEERING-COUNT; first-use form 4 B at every anchor size that fixes Print_CRCs);
  techno.cpp Fire_At dead Z store (meastes Set / Nonzero_Check / scale form: 3084 B); abstract.h CountAnchorSetNotice, super.h
  CurrentSuperWeaponType, connect.h PacketRouterConnection (their removal moves Control_Proc, Reposition_Sidebar, WinMain,
  SelectClass::Action, Draw_Player_List, OnChannelJoin); mono.cpp Clear pointer locals (gibbo101 needs an extern alias too).

## DEFERRED_TO_END.md

- DONE (pcr1): the inl1 items "tube.h Get_Exit / Get_Count" and "velocity.h planar constructor and Magnitude" (Print_CRCs solved
  by the queue.cpp anchor; see above). Also the end-phase note "TVelocity3D(BASECLASS const & planar, T z) ... deferred because
  of V10".
- CORRECTION: inl1's "file-scope enum probes after `#include \"tube.h\"` never move Print_CRCs" was a probe artefact: the enum
  was written on the #include line, where the preprocessor ignores it. On its own line an enum moves the counter (+10 for 9
  enumerators).
- Open: mono.h true form (four out-of-line Clear calls and two inline expansions in Debug_Window_Proc) - no community form
  without an alias; the Print_CRCs part is now only a re-gauge of the queue.cpp anchor.
- Open: building.cpp NorthLaunchVelocity (count-type commutative order) unchanged.
