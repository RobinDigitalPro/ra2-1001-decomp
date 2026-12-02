# endC entries for REMATCH.md and DEFERRED_TO_END.md (2026-12-02)

## REMATCH.md (kind-2 COUNT ANCHORs, end phase, W54-traced; see result/trace/TRACE.md)
- **sidebar.cpp, after `#include "geoconst1.h"`**: `enum CountAnchorGeoZero` (6 C1 numbers). Natural change: `RA2_GEO_DROP (GEO_ZERO)` and
  `#include "rect.h"` first, so RECT_NONE (0xaa1188, read by the claimed StripClass ctor, Blit_Sidebar, Draw_It) is the module's one
  zero-rectangle initialiser (0x270c40); the GeoZero copy is gone. Trace fe S_drop: -6 for every global from geoconst1.h on; without the
  anchor SelectClass::Action 0x2761a0 and Reposition_Sidebar 0x2770d0 move. 20 sidebar `_$E` claims renamed (-3 from `_$E23`).
- **mapgen.cpp, before the includes**: `enum CountAnchorLevelLeptonH` (6). `RA2_GEO_DROP (GEO_LEVEL_LEPTON_H)` removes `_$E7` (no mapgen
  claim reads LEVEL_LEPTON_H). Trace fe M_drop: -6 from globals.h on (as endA wonline); without it Split_Region 0x16bd10 and
  Create_Urban_Area 0x183940 move. 10 mapgen `_$E` claims renamed (-3).
- **abstract.h, after class INoticeSource**: `enum CountAnchorSetNotice { };` (1). INoticeSource::Unknown_Virtual_0(int) -> Set_Notice
  (claim 0x217f90 -> ?Set_Notice@ProgressScreenClass@@UAEXH@Z). Trace fe N_ren: the rename takes one number LESS (the overload pair with
  INoticeSink's Unknown_Virtual_0(int, int) ends): -1 for every Print_CRCs record; without the anchor queue.cpp Print_CRCs 0x221b90 moves.
  Includes every abstract.h includer: full check 17,884 exact. Any later rename of INoticeSink's virtual must re-trace (it does not
  restore the number, the anchor does).

## Cross-tree move (no anchor)
- progress: claim 0x216690 (ra2 TU_6166B0 `_$E2` ZeroRectA) -> m85 progress.cpp `_$E4` (RECT_NONE 0xa5e500, read by 7 claimed m85
  functions); claim 0x216d00 (ra2 Shape_Size) -> m85 `?Bar_Size@ProgressScreenClass@@QAEXPAH0@Z` (now out of line, byte-identical, as
  ldprg1's Flag_Size); ra2 Shape_Size and ZeroRectA removed (labelled, line count kept); TU_6166B0 `_$E` -3 (12 renames).

## DEFERRED_TO_END.md
- 2026-12-02 (agent endC): RESOLVED sidebar second zero rectangle (anchor 6), mapgen `_$E7` (anchor 6), Set_Notice (abstract.h anchor 1,
  claim 0x217f90 renamed), progress extra initialiser (cross-tree move, 2 claims to m85 progress.cpp). Startup table 3,616 -> 3,613
  (retail 3,582). level2_check no longer crashes on a renumbered `_$E` claim (result/tools/level2_check.py: verdict not_matched /
  symbol_missing with reason "_$E renumbered: ... candidates [...]").
- STILL OPEN (traced): beacon extra initialiser (moving 0x2dd60 onto the ra2 twin leaves a Y/Z register swap, 6 B; four forms tried;
  Place 0x2e340 inlines the body), super 3 (needs the W29 init-block merge: ra2 ctors 0x291d00 / 0x291dd0 or m85 Place 0x292ef0 must
  cross), CCINIClass getters x5 (coopcamp ctor 0x902f0: +17 numbers and a new C2 symbol; no same-place anchor because the change adds
  numbers), GetItem fold 0x4f6220 (ScoutStruct copy constructor makes GetItem exact but adds +2 numbers in _house.h; Reposition_Sidebar
  is fixable with the sidebar anchor 6 -> 4, but Control_Proc 0x1e6550, WinMain 0x283970 and Draw_Player_List 0x334590 also move).
