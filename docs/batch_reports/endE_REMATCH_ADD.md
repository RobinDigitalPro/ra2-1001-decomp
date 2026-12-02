# endE additions for REMATCH.md / DEFERRED_TO_END.md (2026-12-02)

## REMATCH.md

- **ownrdraw.cpp COUNT ANCHOR (end phase, endE)**: `enum CountAnchorLevelLeptonH` (6 C1 symbol numbers) right after
  `#include "globals.h"`. It stands for the LEVEL_LEPTON_H definition that `RA2_GEO_DROP (GEO_ZERO | GEO_LEVEL_LEPTON_H)` removes.
  Trace (W54, tools/fe.py on Control_Proc, trace/fe_deltas.txt): D_noinc (no geoconst1.h / geoconst2.h) -> D_n2 (+ LEVEL_LEPTON_H
  dropped): every global after globals.h and the 56 named locals of Control_Proc -6, Control_Proc 0x1e6550 2 B off
  (GetWindowLongA / GetParent operand order); D_A6 (anchor): globals and named locals 0 vs D_noinc, IL-phase locals -10 (not
  claim-sensitive); all 243 ownrdraw claims exact. Retire or replace one-for-one at the final build like the mapgen / sidebar
  anchors of the same form.
- **COORD.H member comparison (kind 1, endE)**: Coord::operator == and operator != are unconditional members (TS / m85
  TPoint3D<int> form) in every ra2 TU; the endD opt-in RA2_COORD_MEMBER_COMPARE is retired (Beacon.CPP no longer defines it)
  and the free operators of Init.CPP (== and !=) and Ion.cpp (==) are removed. Full check: 17,884 exact (ra2 gauge C1: 3,383
  claims exact). Replaces the endD REMATCH entry "per-TU header form RA2_COORD_MEMBER_COMPARE".
- **planmgr PlanningMouseDown (endE)**: `Point2D PlanningMouseDown;` (was the constructor-less `PlanningPoint`); its empty
  initializer `_$E206` is retail 0x608340, the last planmgr startup slot 0x7b613c. The 1.006 m85 name `Planning_Empty` for
  0x608340 is dropped (no caller anywhere; the address is an initializer). Not steering: the type is the natural TS / m85 one.

## DEFERRED_TO_END.md

- 2026-12-02 (agent endE): RESOLVED the startup-table extras. The "27" (3,609 - 3,582) were 16 LIBCMT CRT section roots (not
  game slots), 12 ownrdraw header-constant copies and -1 for the planmgr slot 0x7b613c that our link lacked (Planning_Empty
  was its return-only initializer). ownrdraw: no geoconst1.h / geoconst2.h, GEO_LEVEL_LEPTON_H dropped, COUNT ANCHOR 6 after
  globals.h (traced), 11 `_$E` renames (-36), List_Proc bytes unchanged. Our `.CRT$XCU` table is now the retail 3,582 slot for
  slot (reach crt_table 3,598 = 3,582 + 16 library). COORD.H member == / != for all ra2 TUs (opt-in retired).
  Re-gauge notes: any later ownrdraw edit before List_Proc changes its C1 numbering (compare List_Proc with tools/fncmp.py);
  the Codex List_Proc text should be compiled once in the endE ownrdraw.cpp before it is integrated (its C1 numbering moves:
  -76 for the module's own globals, -46..-91 for header globals; the current List_Proc text compiles to the same bytes).
