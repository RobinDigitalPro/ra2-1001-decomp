# inl1 (2026-12-02): shared inline helpers - true forms, sites unsteered, sites still steered

Scratch only (inl1/base = P src + metadata copied 2026-12-02 ~19:20 UTC; inl1/tree = base + this batch). VC6 8168, project flags.
Measured with level2_check (TU subsets, then full checks), the inl1 copies of level2_inltrace / level2_fesize (tools/inltrace.py,
tools/fesize.py: same code, include paths of inl1/tree), tools/fe.py (cnt1 fe.py, C1 numbers) and tools/qgauge.py (Print_CRCs
gauge). "Front-end units" = the C2 inline-size unit (GUIDE L106/L107, R9/R10): auto-inline limit 174, free inline <= 40.

Status keys: DELIVERED (in batch_all, all claims exact in the full check) / FOUND-BLOCKED (true form compiles every site of the
helper's own callers exact but a count-type canary breaks: not delivered) / OPEN (no form found; reason recorded).

## 1. ::Direction(Coord const &, Coord const &) - inline.h - DELIVERED

- True form: `return DirType(fastmath::atan2(...));` (explicit DirType conversion), the meastes include/inline.h body (their note:
  ra2-decomp's Direction_Between verbatim). Ours returned the double and converted implicitly.
- With it, every inline.h includer stays exact (full check 17,888 / 17,888) when three callers use the community text:
  - building.cpp Do_MISSION_MISSILE 0x480f0: the file-local `Yaw_Direction` copy (STEERING, "one copy tuple fewer", c2study5)
    is removed; the plain `::Direction(fire, ...)` is exact.
  - building.cpp Exit_Object 0x402b0: `Coord const & exitcellcoord = Coord(exitcell, 0)` (STEERING) -> meastes
    `Coord exitcellcoord(exitcell);`. The const-reference temporary no longer advances the TU's `_$E` counter, so the claim
    0x518c0 is renamed `_$E309` -> `_$E308` (claim_moves.json; the same initialiser bytes).
  - building.cpp Exit_Object shipyard: `DirType().Direction(...).As_Facing()` (STEERING) -> meastes `DirType dir;
    ... dir.Direction(...).As_Facing()` (a named DirType).
  - laser.cpp LaserDrawClass::Draw_It 0x131750: meastes body verbatim (the old body loses 140 bytes under the new header).
  - mech.cpp MechLocomotionClass::Movement_AI 0x18e7a0: the two named `Cell cell = Adjacent_Cell(...)` locals -> meastes
    `&Map[Adjacent_Cell(...)]` (853 bytes otherwise).
- Why the earlier verdict ("do NOT change ::Direction: Exit_Object 10 -> 3160", REMATCH line ~165) no longer holds: it was measured
  with the steered callers. The header form and the community caller texts belong together; each alone loses.
- Before (implicit form) the laser / mech losses were register / schedule only (instruction counts equal, OpenTS class (b)).

## 2. Ballistic_Move - new shared header ballistic.h - DELIVERED

- True form: meastes include/ballistic.h `Ballistic_Move(position, velocity, gravity, elasticity, max_velocity)`, verbatim
  (only `Has_Wall_Or_Gate()` uses our default arguments). One body for three 1.001 sites:
  ParticleClass::Gas_Behavior_AI 0x200790, Spark_Behavior_AI 0x201120, BounceClass::AI 0x36f60.
- Replaced: particle.cpp `Ballistic_Step` (our shared step, other parameter order) and the spark-only copy
  `Spark_Ballistic_Step` with its four STEERING lines (stack isolation, obstruction result twice, unit-elasticity scale call,
  caller-owned `blocked`), the STEERING `coord = Coord(coord.X, coord.Y, coord.Z)` reconstruction in Spark_Behavior_AI; and
  bounce.cpp's file copy (identical to meastes except a nested `if (building != NULL)`).
- Spark_Behavior_AI and Gas_Behavior_AI are the meastes text (Gas without the gravity local).
- Placement: `#include "ballistic.h"` stands where each TU had its definition (include at the top of the TU: bounce.cpp does
  not compile there, TacticalMap / Get_Slope_Matrix are declared later). The header includes vector3.h, map.h, cell.h, tactical.h.

## 3. Collapse_White_Space - strtable.cpp - DELIVERED

- True form: the meastes body (EA Generals GameTextManager::stripSpaces text: `last = *str++ = ch;`, `skipall`), with the meastes
  Read_Text_File text verbatim (external linkage kept, Convert_String = their Translate_Copy).
- Removed: the `static __forceinline` copy `Collapse_Text_Line` (STEERING) that forced the second expansion.
- Our old body was textually equivalent; the inline decision followed the caller text (Read_Text_File), not the helper body
  (meastes caller + our helper body: still 309 bytes).
- Still steered: Convert_String's `char first = *text` (meastes carries the same line, from our tree).

## 4. Point3D Length / Distance_YZX - point.h - PARTLY

- The y, z, x sum order is not needed in unit.cpp UnitClass::Should_Crush_It (`Center_Coord().Distance_To(...)`) and ebolt.cpp
  Bolt_Length0: plain Distance_To is exact (DELIVERED, two sites). Still needed: teleport.cpp Process 0x2d6280 (14 bytes off with Distance_To), building.cpp
  Center_Distance_YZX (5), techno.cpp Fire_At's Fire_Flak_Length (6). L58 (sum order by first field reference) explains why one
  body gives different orders per function; the remaining three are count / reference-order residues.
- point.h keeps Length_YZX / Distance_YZX (removing member declarations from point.h is count-bearing in every includer).

## 5. RadBeam pulse step - radbeam.cpp - DELIVERED

- The meastes Compute_Pulse_Step text verbatim (DegreesToRadians = this file's DEGREES_TO_RADIANS object, same retail data):
  removes the `Pulse_Elevation` helper (STEERING) and the `Coord const & origin` reference (STEERING).

## 6. Callees just under the auto-inline limit (PTR sites) - 2 DELIVERED, rest OPEN

A function-pointer / member-pointer local at a call site (L133) keeps a callee out of line where 1.001 calls it. fesize shows
several of these callees sit just under VC6's automatic inline limit, so the 1.001 callee text was most likely a few units larger:

| callee | units (ours) | sites | result |
|---|---|---|---|
| WorldDominationTour::Map::Get_Drawer (wdtmap) | 174 | 2 | DELIVERED: `if (drawer != NULL)` (Westwood style) -> over 174; both callers plain |
| Get_CPU_Type (getcpu) | 166 | 1 | DELIVERED: one result + breaks + single `return(type)` (Westwood style) -> over 174, same out-of-line bytes; caller plain |
| Planning_Hover (planmgr) | 168 | 1 | OPEN: the YR twin's shape (gibbo `if (!dragging) {...}`) is still 168 |
| Get_Slot_Control_Id (netshare) | 127 | 1 | OPEN: budget (earlier callers expand it) |
| Planning_Adjusted_Pixel (planmgr) | 91 | 1 | OPEN: budget |
| HouseClass::Assign_Production_Pending | 138 | 1 | OPEN: budget |
| FlyTurnLimit::Magnitude_At_Least (fly) | <= 40 | 1 | OPEN: a <= 40 body is always inlined by 8168; 1.001 calls 0xbf7a0, so the 1.001 body (or its visibility) differs |
| Find_Or_Make_Type (animtype) | <= 40 | 1 | OPEN |
| DebugPage::Clear (mono, 4 pointer sites) | 48 (+ Blank 101 nested) | 6 | OPEN: 1.001 = 4 earlier sites out of line, 2 last inline (the R10 from-the-end pattern); every plain form inlines all six (1045 bytes). gibbo YR has two functions (Reset out of line, Clear inline in the class) and an extern alias; the in-class Clear is count-type in Print_CRCs (mono1). |
| Point3D::Length (bomb), Spring_Low_Bridge2_* (map), New_Campaign (MPCoop), Process (PhoneEd) | - | 5 | OPEN (not measured further) |

## 7. TubeClass::Get_Exit / Get_Count - tube.h - FOUND-BLOCKED

- True form (meastes include/tube.h): two declared members plus `inline` definitions after the class. With it walk.cpp's
  file-local `Tube_Exit` / `Tube_Count` (STEERING) go and walk.cpp 50/50 stays exact; mech.cpp's `Tube_Height_Step`
  (INFERRED) goes with the meastes height line (33/33).
- Blocker: queue.cpp includes tube.h; the header adds 13 C1 numbers (fe.py) and Print_CRCs 0x221b90 loses 4 bytes. Other forms:
  in-class bodies +9 / +7, out-of-class without `(void)` +9, a 12-number mix: all leave Print_CRCs 4-8 bytes off. A file-scope
  enum probe after `#include "tube.h"` (1..64 numbers) never moves Print_CRCs; dead locals in Extract_Compressed_Events do:
  with the meastes tube.h, Print_CRCs and every queue.cpp claim are exact at K = 35, 37, 38, 51, 52, 53 (work/qgauge_meastes_local.txt).
  No natural balance in tube.h (every TubeClass member is a claimed 1.001 function). Deferred: end-phase Print_CRCs solve.
- Not delivered: walk.cpp keeps its two one-line helpers.

## 8. TVelocity3D (velocity.h) - OPEN

- building.cpp NorthLaunchVelocity (2 STEERING): the plain `TVelocity3D<double>(DirType(DIR_N), DirType(DIR_N), 10)` (meastes
  form) gives identical bytes but binds the first two calls swapped (cos / sin, 0x4ba0f0 / 0x4ba140): the commutative order of
  `sin(yaw) * cos(pitch)` inside the inlined constructor is count-type (L76 / R12); the TS / meastes / gibbo constructor
  bodies are all the same text. End-phase anchor candidate, not a helper-form question.
- missile.cpp Projectile_Motion (4 STEERING): the meastes text needs `TVelocity3D::Magnitude()` and the (planar, z) constructor
  for all TUs; our velocity.h has neither globally (the planar constructor is a per-TU switch because its bare declaration moves
  Print_CRCs by 4 bytes). Not tried further.

## 9. Others measured

- Update_Column_Availability (sidebar): 198 units (auto limit 174); the inline twin stays. Writing the first-used loop as
  `First_Used_Column()` brings it under the limit but changes the out-of-line code (538 bytes: return-in-loop vs break).
- Show_Dialog (ownrdraw): still over 174 with a Point2D local instead of the int pair (not delivered; ownrdraw untouched).
- Drive/Ship Draw_Matrix "angle test": Is_Angled is 92 units; retail inlines it in both Draw_Matrix and Shadow_Matrix (0x9fce0
  has no caller). The plain `if (!Is_Angled())` has the same instruction count as 1.001 (327) and differs in registers /
  order (469 bytes): the STEERING comment's "so VC6 inlines it" reason is stale; the residue is scheduling.
- Cell::Get_Vein_Frame wrappers (cell.cpp): `_Vein_Frame_A` at the Place_Veins site is also exact (no gain; both wrappers stay).
- super.cpp Adjacent_Coordinate (STEERING-COUNT): plain sums leave 2-4 bytes (commutative operand order, count-type).
- egos.cpp EgoClass::Scroll two return paths: Westwood's own text (EA Red Alert CODE/EGOS.CPP); relabelled, not steering.
