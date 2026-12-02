# pcr1 (2026-12-02): queue.cpp Print_CRCs 0x221b90 as the common count blocker - trace and resolution

Scratch only (pcr1/base = P src + metadata copied 2026-12-02T20:40Z; pcr1/tree = base + this batch). VC6 8168, project flags.
Tools (pcr1/tools, read-only observers and scratch-tree editors): fe.py / fev.py (C1 symbol sequence numbers, the trace1 FE +0x28
observer), qgauge.py --local (dead-local gauge), agauge.py (anchor-size gauge), var.py / variants*.py (named edits, exp.py restore).

## 1. Deciding stage (trace)

Print_CRCs 0x221b90 and its neighbour Spread_Units_Around_Cell 0x220ac0 (SUAC) are count-type through the C1 front end's TU-wide
symbol sequence number (FE record dword +0x28; W54 / trace1): C2 numbers the named register webs from it, split-piece ids follow
(R28) and the latch reloads are inserted in ascending piece id (R27). fe.py dumps of Print_CRCs (244 named locals) under each edit,
delta against the pcr1 base (all deltas are uniform over the locals unless noted):

| edit | FE +0x28 delta of Print_CRCs' locals |
|---|---|
| tube.h inl1 form (Get_Exit / Get_Count) | +13 |
| tube.h full community form (Get_Exit / Get_Count / Shift, meastes and gibbo101 include/tube.h) | +22 (205 locals), +19 (38) |
| velocity.h planar constructor added (bare, beside the angle constructor) | +11 |
| velocity.h planar constructor IN PLACE OF the unused TVelocity3D(double angle, T magnitude) (meastes note) | **0** |
| SyncState `(void)` on the four ctor/dtor spellings | +4 |
| drop the redundant Debug_Window_Get_Page redeclaration | -2 |
| drop the named `packet` view (9 `((char *)buf)` casts instead) | +7 |
| MegaMission byte +6 as `char Slot` (meastes event.h), the five `(char)` casts gone | -5 |
| Spread_Units_Around_Cell `closest` declared at first use; meastes SavedUnitCounts spelling | 0 / 0 |
| `enum` with 9 enumerators, after `#include "tube.h"` or before Extract_Compressed_Events | +10 |
| Print_CRCs without the `ahead` snapshot | non-uniform (0 / +9 / -1 / +2) |

Window (qgauge --local, K dead locals at the top of Extract_Compressed_Events, base tree, K = 0..70; work/gauge_base_local.txt):
all queue.cpp claims exact at K = 0, 1, 2, 48, 51, 64, 65, 66; Print_CRCs alone also at 31, 32, 42, 45 (SUAC is off at 30-37 and
42-46). K = 64..66 repeats K = 0..2 and 67..70 repeat 3..6: **period 64** confirmed for this TU.

Correction of an earlier reading: inl1's enum probe ("a file-scope enum after `#include \"tube.h\"` never moves Print_CRCs") put
the enum on the SAME line as the `#include`; the preprocessor ignores tokens after an include file name, so the probe was never
compiled. On its own line the enum moves the counter like any declaration (+10 for 9 enumerators).

## 2. No natural balance

- The full community tube.h (+22/+19) with every subset of the five natural queue.cpp forms above (32 subsets, work/combo_thf.txt)
  leaves Print_CRCs 4-16 bytes off or breaks SUAC; the closest-at-first-use form always breaks SUAC.
- tube.h has no 1.006-only declaration to trade (W73): every TubeClass member is a claimed 1.001 function, and Shift turned out
  to be a 1.001 member too (map.cpp's INFERRED Shift_Tube helper is its expansion).
- So Print_CRCs needs one count anchor in queue.cpp. Its benefit: it replaces FIVE STEERING-COUNT forms (the SyncState `()` lists,
  the Debug_Window_Get_Page redeclaration, the named packet view, the MaxMaxAhead snapshot, the house iterator at first traversal)
  with their natural / archive texts, and it is the one place to re-gauge when a header before Print_CRCs changes.

## 3. Anchor gauge (agauge.py; enum CountAnchorPrintCRCs with N C1 numbers after the Print_CRCs prototype)

| state on top of the full tube.h | exact N (1..64) |
|---|---|
| A: `(void)` lists, no redeclaration, no packet view, Slot | 25 (sampled 22, 25, 38-40) |
| B: A + no ahead snapshot + meastes SavedUnitCounts spelling | 25, 26, 33, 38, 57 |
| C: B + house iterator declared with the other locals (TibSun text) | **45, 46, 57** |
| D: C + closest at first use | none of 45 / 46 / 57 (SUAC 4 bytes) |

State C was first applied with N = 45. Two later steps of this batch moved the window and the anchor was re-gauged each time:
velocity.h `TVelocity3D::Magnitude` (+4 for Print_CRCs' locals; exact at N = 42, not 41 / 43-47) and the removal of the foot.h /
unit.h anchor declarations (-4; exact at N = 46, not 47). Delivered: **N = 46** (`enum CountAnchorPrintCRCs {
CountAnchorPrintCRCs_1, ..., CountAnchorPrintCRCs_45 };`, labelled COUNT ANCHOR, in place of the redundant redeclaration).
All 71 queue.cpp claims exact; full check of the tree rebased on P at 21:50Z: 17,891 / 17,891, conflicts 0.

## 4. What it unblocks (delivered in batch_all)

- tube.h: Get_Exit / Get_Count / Shift as declared members with inline definitions after the class (meastes / gibbo101 text).
  walk.cpp loses its STEERING Tube_Exit / Tube_Count readers; mech.cpp loses the INFERRED Tube_Height_Step (meastes height line);
  map.cpp loses the INFERRED Shift_Tube (meastes `tube->Shift(offset)`). All 19 tube.h includers exact.
- velocity.h: the planar constructor for every TU, in place of the unused angle constructor (count-neutral, no anchor needed);
  bullet.cpp's per-TU RA2_VELOCITY_PLANAR switch (STEERING) is gone. All 18 velocity.h includers exact.
- velocity.h: `T Magnitude(void) const` (meastes / gibbo101 text); missile.cpp loses the STEERING MotionMagnitude struct
  (`return(velocity.Magnitude());`) and the STEERING MotionVector struct (the planar constructor). All 18 includers exact.
- event.h: MegaMission +6 is `char Slot` (meastes); all 85 event.h includers exact.
- Anchor consolidation: foot.h `On_Ground_Anchor` and unit.h `Get_Max_Speed_Anchor` (fake member declarations kept for Print_CRCs
  and AI_Build_Defense, trace1) are removed from the shared headers; queue.cpp's anchor absorbs them and house.cpp's unused
  `extern int MuteSWLaunches` anchor becomes one labelled `enum CountAnchorAIBuildDefense` of 5 numbers. Full check: no other
  includer moved. Tried and NOT delivered: removing abstract.h CountAnchorSetNotice (Control_Proc 3396 B, Reposition_Sidebar 2,
  WinMain 486) and super.h CurrentSuperWeaponType + connect.h PacketRouterConnection (Control_Proc, SelectClass::Action,
  Reposition_Sidebar, Draw_Player_List, OnChannelJoin): those header anchors serve victims in several TUs and stay.
- mono.h: NOT delivered. The 1.001 shape (four out-of-line calls of 0x19b080, two inline expansions in Debug_Window_Proc) is
  reproduced by gibbo101 only with an extern fastcall alias of the out-of-line body (FUN_005BCC90) next to an inline Clear: the
  same class of workaround as our member-pointer locals, so there is no community true form to land. The Print_CRCs side of it
  is now a re-gauge of this one anchor.

## 5. Re-gauge rule

Any declaration change before Print_CRCs in queue.cpp's include closure: run `python -I agauge.py "<state>" 1..64` (or a fe.py
delta and the window table above), pick an N where every queue.cpp claim is exact, and keep the anchor in place.
