# endC trace (W54 stage: C1 front-end symbol sequence number, FE record dword +0x28)

Observer: endC/tools/fe.py (endA's fe.py; endC adds FE_TREE=<tree> for header variants and compiles a src/ra2 TU with the
level2_check ra2 flags). `fe.py --delta A B` = per class the histogram of FE +0x28 deltas; tools/fen.py lists every traced global
with its delta in number order. Dumps: fe/fe_<name>.txt; all deltas: fe_deltas.txt; variant edits: variants.json + vfiles/.
Claims of every gauge come from the fixed level2_check (result/tools) with the _$E claim renames applied (tools/renclaims.py).

## 1. sidebar.cpp second zero rectangle (RESOLVED, anchor 6)
- Retail: one zero-rectangle initialiser, 0x270c40, first in the module; it initialises 0xaa1188, which the claimed StripClass ctor,
  Blit_Sidebar and Draw_It read as RECT_NONE. Ours had two: `_$E2` GeoZero (geozero.h) and `_$E23` RECT_NONE (rect.h).
- Natural form: `#define RA2_GEO_DROP (GEO_ZERO)` and `#include "rect.h"` before geoconst1.h (RECT_NONE becomes `_$E2`).
- S_drop vs base (fe_B_side / fe_S_drop): every traced global -6 from geoconst1.h on (cls7 -6 x46), named locals of
  SelectClass::Action / Reposition_Sidebar -6, IL phase -19. Claims (20 _$E renames applied): Action 0x2761a0 (4 B) and
  Reposition_Sidebar 0x2770d0 (2 B) move.
- Anchor `enum CountAnchorGeoZero` = 6 numbers right after `#include "geoconst1.h"` (S_a6_post): parse phase 0 for every traced
  global and local, IL phase -13 (no claim sensitive); 112/112 exact. Before the includes (S_a6_pre) is also exact; the post form
  stands at the dropped declaration's place.
- _$E renames: _$E(n) -> _$E(n-3) for n >= 23 (20 claims; the six byte-identical atexit stubs resolved by the uniform shift and
  then verified binding by binding).

## 2. mapgen.cpp `_$E7` (LEVEL_LEPTON_H, RESOLVED, anchor 6)
- No mapgen claim reads LEVEL_LEPTON_H. `#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H)` removes `_$E7`.
- M_drop vs base (fe_B_map / fe_M_drop): -6 for every traced global (from globals.h on, as endA wonline), locals -6 / IL -13..-18;
  Split_Region 0x16bd10 (4 B) and Create_Urban_Area 0x183940 move; all _$E -3 (10 renames).
- Anchor `enum CountAnchorLevelLeptonH` (6 numbers) before the includes (endA lesson 3): M_final parse phase 0, IL -7 / -9 / -12;
  287/287 exact.

## 3. Set_Notice (RESOLVED, anchor 1)
- Rename INoticeSource::Unknown_Virtual_0(int) -> Set_Notice in abstract.h (2 declarations), abstract.cpp, progress.h,
  scenario.cpp (3 callers) and the ra2 TU_6166B0 local declaration / definition; claim 0x217f90 -> ?Set_Notice@ProgressScreenClass@@UAEXH@Z.
- N_ren vs base (queue.cpp, fe_B_queue / fe_N_ren): -1 for 134 globals and all 244 Print_CRCs locals. The rename takes one number
  LESS (INoticeSink's Unknown_Virtual_0(int, int) is no longer an overload pair with INoticeSource's), not more as twins2 assumed.
- W42 one-for-one (rename INoticeSink's virtual too) cannot help: the -1 comes from ending the overload pair, which also happens then.
- N_A: `enum CountAnchorSetNotice { };` (1 number) right after class INoticeSource in abstract.h: every Print_CRCs record 0
  (cls4 0 x244, cls7 0 x171). N_B (anchor inside TabClass, tab.h) leaves 5 globals at -1: not used.

## 4. Extra initialisers super 3 / beacon 1 / progress 1
- progress (RESOLVED, cross-tree move, no anchor): RECT_NONE 0xa5e500 is read by 7 claimed m85 progress.cpp functions and by the
  claimed ra2 TU_6166B0 Shape_Size (0x216d00) and initialised by the ra2 `_$E2` (ZeroRectA, 0x216690). Move (as ldprg1's Flag_Size):
  m85 Bar_Size(int *, int *) becomes the out-of-line body (byte-identical at 0x216d00, claim moved); ra2 Shape_Size and ZeroRectA
  removed (labelled, line count kept); claim 0x216690 -> m85 progress.cpp `_$E4` (RECT_NONE). TU_6166B0 _$E -3 (12 renames).
  48/48 claims of both TUs exact; m85 progress.obj _$E = {_$E4, _$E48, _$E50}, all claimed.
- beacon (LEFT): COORD_NONE 0x836c98 is read by m85 Set_Coord_And_House 0x2dd60 and the ra2 BeaconClass ctor / Place. Moving 0x2dd60
  onto its ra2 twin (renamed Set_Coord_And_House; decoration ?Set_Coord_And_House@BeaconClass@@QAEXVCoord@@H@Z, ra2 CoordStruct is a
  typedef of Coord) and dropping the m85 COORD_NONE removes `_$E136`, but the ra2 body is 6 bytes off: Y and Z take swapped
  registers (edx/esi, offsets 0xe..0x30). Forms tried: `!(coord == COORD_NONE)` (same 6 B), explicit member compare (same 6 B),
  `!(COORD_NONE == coord)` (9 B + Place 0x2e340 changes), member-wise store (49 B + Place). Place inlines the body, so the body text
  must also keep Place. Reverted. Next: port the m85 text verbatim with an m85-like Coord (TPoint3D member operator==) or move Place
  and the ctor to m85 instead.
- super (LEFT, analysis only): m85 Place 0x292ef0 reads CELL_NONE 0xaa5270 and BRIDGE_LEPTON_HEIGHT 0xaa52e0; the ra2 Super.CPP
  ctors 0x291d00 / 0x291dd0 read CELL_NONE and ra2 owns the whole geometry initialiser chain (_$E2.._$E38; BRIDGE_LEPTON_HEIGHT's
  initialiser reads LEVEL_LEPTON_H, which feeds four more ra2 initialisers). One owner needs the W29 init-block merge: either the
  ra2 ctors (no m85 twin) into m85 super.cpp together with the 13 initialisers, or Place (large, no ra2 twin since link5) into ra2.
  Not attempted in this time box.

## 5. CCINIClass getters x5 (coopcamp) and GetItem fold 0x4f6220 (LEFT, traced)
- Coopcamp (ra2, fe_B_coop / fe_C_n6 / fe_C_end): the const getter declarations do not shift the ctor 0x902f0 uniformly: the INIClass
  and List<INISection*> vtables take +17, the ctor's temporaries +27 / +14 / -45 / +49, and C_n6 adds a new symbol to the ctor's C2
  table (??_7?$VectorClass@PAD@@6B@, 72 rows instead of 69). The change adds numbers (an anchor can only add) and changes the ctor's
  symbol set: no same-place anchor exists. Stays an end-phase item (or a different decoration route).
- GetItem (fe_B_queue2 / fe_G_add): adding `ScoutStruct(ScoutStruct const &)` makes VectorClass<ScoutStruct>::GetItem the retail body
  (house.obj vs 0x4f6220: 0 byte differences, tools/matchat.py). C1: +2 at _house.h (Print_CRCs named locals +2, IL +3). Print_CRCs
  and AI_Build_Defense stay exact; Reposition_Sidebar moves (1 B) but a sidebar anchor of 4 (= 6 - 2) or 5 restores it. The full check
  (full2) then showed three more victims: Control_Proc 0x1e6550 (ownrdraw), WinMain 0x283970 and Draw_Player_List 0x334590
  (wonline), plus 84 symbol conflicts: reverted. Replacing the unused-looking ScoutStruct(HouseClass *) one-for-one (-2 / -3) does
  not compile (house.cpp converts HouseClass * implicitly: ScoutNodes.Add(house)). An addition cannot be taken back by an anchor;
  the fold stays an end-phase item (needs anchors in ownrdraw / init / wonline or another route).
