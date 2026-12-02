# inl1 additions for REMATCH.md / DEFERRED_TO_END.md (2026-12-02)

## REMATCH.md

- SUPERSEDED: "building.cpp: file-local `Yaw_Direction(Coord,Coord)` copy of ::Direction ... Do NOT change the shared ::Direction:
  Exit_Object goes 10 -> 3160. Rework: use ::Direction." inl1 changed inline.h's ::Direction(Coord,Coord) to the explicit
  `return DirType(...)` (meastes inline.h form) and removed Yaw_Direction; Do_MISSION_MISSILE 0x480f0 and Exit_Object 0x402b0
  stay exact with the community caller texts. Removed STEERING in building.cpp: Yaw_Direction (2 comment lines + body),
  `Coord const & exitcellcoord` (now `Coord exitcellcoord(exitcell);`, claim 0x518c0 renamed `_$E309` -> `_$E308`), the shipyard
  `DirType().Direction(...)` (now a named `DirType dir;`).
- Ported community texts (no STEERING): laser.cpp LaserDrawClass::Draw_It 0x131750 (meastes verbatim); mech.cpp Movement_AI
  0x18e7a0 tube block and two `&Map[Adjacent_Cell(...)]` sites (3 STEERING lines removed); radbeam.cpp Compute_Pulse_Step 0x22d1d0
  (meastes verbatim; Pulse_Elevation + `Coord const &origin` STEERING removed); strtable.cpp Read_Text_File 0x2ee430 and
  Collapse_White_Space (meastes / Generals stripSpaces; `__forceinline` Collapse_Text_Line STEERING removed); particle.cpp
  Gas_Behavior_AI 0x200790 / Spark_Behavior_AI 0x201120 and bounce.cpp BounceClass::AI 0x36f60 through the new
  src/m85/include/ballistic.h (meastes verbatim; Ballistic_Step, Spark_Ballistic_Step and 5 STEERING lines removed).
- Callee forms replacing pointer locals (no STEERING): wdtmap.cpp Map::Get_Drawer `if (drawer != NULL)` (both member-pointer
  locals removed); getcpu.cpp Get_CPU_Type single exit with a result variable (function-pointer local removed). Both callees are
  now over the 174-unit auto-inline limit (fesize); their own claims stay exact.
- unit.cpp UnitClass::Should_Crush_It and ebolt.cpp Bolt_Length0 use the plain Distance_To (no Distance_YZX).
- egos.cpp Scroll_Credits_Line: the "two return paths" label was not steering; it is Westwood's EgoClass::Scroll text (EA Red
  Alert CODE/EGOS.CPP). Relabelled.
- Kept, with reasons (HELPERS.md): mono.cpp DebugPage::Clear pointer locals (budget pattern; every plain form expands all six,
  Debug_Window_Proc 1045 B); planmgr Planning_Hover (168 units, YR-twin shape also 168); Planning_Adjusted_Pixel (91),
  netshare Get_Slot_Control_Id (127), house Assign_Production_Pending (138): budget; fly Magnitude_At_Least (<= 40 always inlined
  by 8168); drive/ship Draw_Matrix angle test (the plain `if (!Is_Angled())` has 1.001's instruction count, residue = scheduling;
  the label's "so VC6 inlines" reason is stale); sidebar Update_Column_Availability twin (198 units); super.cpp Adjacent_Coordinate
  (count-type commutative order); building.cpp NorthLaunchVelocity (plain constructor = identical bytes, sin / cos call bindings
  swapped: count-type operand order).

## DEFERRED_TO_END.md (end phase, with the final header set)

- tube.h TubeClass::Get_Exit / Get_Count (meastes form: declared members + inline definitions after the class). With it walk.cpp
  drops Tube_Exit / Tube_Count (STEERING) and mech.cpp drops Tube_Height_Step (meastes height line): both TUs exact. Blocker:
  queue.cpp Print_CRCs 0x221b90, +13 C1 numbers (inl1 fe trace q_base / q_tube) -> 4 bytes; in-class bodies +9 / +7 and mixed
  `(void)` forms -> 8 bytes. File-scope enum probes after `#include "tube.h"` never move Print_CRCs; with the meastes tube.h,
  K dead locals at the top of Extract_Compressed_Events make Print_CRCs and every queue.cpp claim exact at K = 35, 37, 38, 51, 52,
  53 (inl1 work/qgauge_meastes_local.txt). Solve Print_CRCs once under the final header set, then apply.
- velocity.h: the planar TVelocity3D constructor for every TU (removes the bullet.cpp RA2_VELOCITY_PLANAR switch) and a
  Magnitude() member (meastes Projectile_Motion text) are blocked by the same Print_CRCs window (bare declaration: 4 bytes).
- building.cpp NorthLaunchVelocity: count-type sin / cos operand order inside the inlined TVelocity3D(yaw, pitch, magnitude)
  constructor; end-phase anchor candidate (the plain constructor gives identical bytes).
