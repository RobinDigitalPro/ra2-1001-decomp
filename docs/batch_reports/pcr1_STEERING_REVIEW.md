# pcr1 STEERING / COUNT ANCHOR review (AGENTS rule 21, 2026-12-02)

Counted with tools/sdelta.py: lines containing `level-2 1.001: STEERING` (strict, the inl1 rule), any `STEERING` in a level-2
comment (wide), `COUNT ANCHOR`, `INFERRED`. base = P at the rebase (2026-12-02T21:40Z, after Init_Control_Animation,
Send_Statistics_Packet and dat1); tree = base + this batch.

| | base (P) | after batch |
|---|---|---|
| STEERING (strict) | 129 | **120** (-9) |
| STEERING (wide) | 158 | 150 |
| lines with COUNT ANCHOR | 45 | **44** (3 removed, 2 added, net -1; header anchors 2 fewer) |
| INFERRED helpers (level-2 labels) | 123 | 121 |

## Per file (files that changed)

| file | STEERING (strict) | STEERING (wide) | COUNT ANCHOR | INFERRED |
|---|---|---|---|---|
| src/m85/include/foot.h | 0 -> 0 | 0 -> 0 | 1 -> 0 | 0 -> 0 |
| src/m85/include/unit.h | 0 -> 0 | 0 -> 0 | 1 -> 0 | 0 -> 0 |
| src/m85/src/bullet.cpp | 2 -> 1 | 2 -> 1 | 0 -> 0 | 0 -> 0 |
| src/m85/src/map.cpp | 10 -> 10 | 12 -> 12 | 0 -> 0 | 3 -> 2 |
| src/m85/src/mech.cpp | 0 -> 0 | 1 -> 1 | 0 -> 0 | 1 -> 0 |
| src/m85/src/missile.cpp | 4 -> 2 | 4 -> 3 | 0 -> 0 | 0 -> 0 |
| src/m85/src/queue.cpp | 6 -> 1 | 7 -> 2 | 0 -> 1 | 1 -> 1 |
| src/m85/src/walk.cpp | 1 -> 0 | 1 -> 0 | 0 -> 0 | 0 -> 0 |
| src/m85/src/house.cpp | 2 -> 2 | 2 -> 2 | 1 -> 1 (MuteSWLaunches extern -> enum, now also absorbs foot/unit) | 0 -> 0 |

(Wide counts that stay: the new labels name what they replaced, e.g. "replaces the MotionVector STEERING struct".)

## Decisions, by lines removed

| item | decision | evidence |
|---|---|---|
| queue.cpp 433 SyncState `()` lists (STEERING-COUNT, 4 spellings) | REMOVED: `(void)` | absorbed by the Print_CRCs anchor (PRINT_CRCS.md 3) |
| queue.cpp 510 Debug_Window_Get_Page redeclaration (STEERING-COUNT) | REMOVED; the anchor stands in its place | as above |
| queue.cpp 3030 named `packet` view (STEERING-COUNT) | REMOVED: meastes `((char *)buf) + pos` text | as above |
| queue.cpp 3841 MaxMaxAhead snapshot (STEERING-COUNT) | REMOVED: `Session.MaxMaxAhead` (TS / meastes text) | anchor state B/C |
| queue.cpp 3882 house iterator at first traversal (STEERING-COUNT) | REMOVED: declared with the other locals (TibSun text) | anchor state C |
| queue.cpp 3154 split field copy | RELABELLED community form: meastes @2280483 has the same split copy | text compare |
| queue.cpp 3658 SUAC `closest` declared early (STEERING-COUNT) | KEPT | at every Print_CRCs-exact anchor size (45/46/57) the first-use form leaves SUAC 4 B; SUAC's own window (gauge: off at S 30-37, 42-46) is the deciding stage |
| queue.cpp `(char)` Unused_6 casts, flat `[8 * 8]` | community spellings (event.h `char Slot`, meastes ARRAY_SIZE) | 85 event.h includers exact |
| walk.cpp 224 Tube_Exit / Tube_Count readers (STEERING) | REMOVED: tube.h members | 19 tube.h includers exact |
| mech.cpp Tube_Height_Step (INFERRED) | REMOVED: meastes height line | mech 33/33 |
| mech.cpp 257 `tubeptr->Exit` | KEPT plain read: `Get_Exit()` there costs 853 B | var MECH_GETEXIT |
| map.cpp Shift_Tube (INFERRED) | REMOVED: `tube->Shift(offset)` (meastes / gibbo text) | map 324/324 |
| hover.cpp `tube->Exit` | community `Get_Exit()` (labelled); Tube_Height_Step (INFERRED) KEPT: the meastes height line costs 2712 B | var TUBE_HOVER |
| bullet.cpp 50 RA2_VELOCITY_PLANAR (HDRSEL) | REMOVED: planar ctor for every TU, in place of the unused angle ctor (count-neutral) | 18 velocity.h includers exact |
| missile.cpp 28 MotionVector (STEERING) | REMOVED: `TVelocity3D<double> frame_velocity(velocity, velocity.Z)` | missile 20/20 |
| missile.cpp 37 MotionMagnitude (STEERING) | REMOVED: `velocity.Magnitude()` (velocity.h member, meastes / gibbo) | 18 includers exact (queue anchor re-gauged) |
| missile.cpp 50 Motion_Turn, 108 copy-ctor assignment (STEERING) | KEPT: `desired_yaw.Turn(...)` (either site) or `target_direction = dir` each give 113 B and drop the DirType::operator+ COMDAT 0x190eb0 | var MIS_TURN1/2, MIS_COPY |
| techno.cpp 5057 dead Z store (STEERING-COUNT) | KEPT: meastes `Set(0,0,0); Nonzero_Check(); *= speed / Speed()` and two other natural forms give Fire_At 3084-3090 B | var TEC_SETA/B/C |
| foot.h On_Ground_Anchor, unit.h Get_Max_Speed_Anchor (COUNT ANCHOR, fake members) | REMOVED from the shared headers; queue.cpp anchor (re-gauged) and house.cpp's single enum anchor (5) absorb them | full check: no other includer moved |
| house.cpp `extern int MuteSWLaunches` (COUNT ANCHOR) | REPLACED by `enum CountAnchorAIBuildDefense` (5 numbers), one anchor for AI_Build_Defense | full check |
| abstract.h CountAnchorSetNotice | KEPT: removal moves Control_Proc (3396 B), Reposition_Sidebar, WinMain | var NO_SETNOTICE full check |
| super.h CurrentSuperWeaponType, connect.h PacketRouterConnection | KEPT: removal (with the SetNotice one) moves Control_Proc, SelectClass::Action, Reposition_Sidebar, Draw_Player_List, OnChannelJoin | grp2 full check |
| mono.cpp 4 member-pointer locals + Blank twin, mono.h | KEPT (OPEN): gibbo101 reaches the same 1.001 shape only with an extern fastcall alias of the out-of-line body (FUN_005BCC90) next to an in-class Clear: no community true form to land | gibbo motlib.cpp / debugpage.h |
| building.cpp NorthLaunchVelocity (2 CONV) | NOT re-tested: inl1 showed the plain constructor binds sin / cos swapped (commutative order, count-type) | inl1 HELPERS 8 |
| ownrdraw.cpp (all) | NOT touched (orchestrator: separate job owns the file) | - |

Not reviewed in this batch (time / scope): the remaining 120 lines outside these files (map.cpp own loop counters, sidebar, netshare,
wonline, isotype, tactical, HDRSEL vector.h / matrix3d.h). The STEERING lists of REMATCH.md stay valid for them.
