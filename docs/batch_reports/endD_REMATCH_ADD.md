# endD additions for REMATCH.md / DEFERRED_TO_END.md (2026-12-02)

## REMATCH.md
- **src/ra2/COORD.H `RA2_COORD_MEMBER_COMPARE` (per-TU header form, kind 1; endD).** Class Coord gets the TS / m85 member
  `operator == (Coord const &) const` only in a TU that defines the macro (Beacon.CPP). The member form is what 1.001 compiles in
  BeaconClass::Set_Coord_And_House 0x42dd60 (Y/Z register assignment; a free operator gives 6 B); Init.CPP and Ion.cpp keep their own
  free operators, so the macro leaves their token stream unchanged. Rework: give COORD.H the member operator for every TU once the
  Init.CPP / Ion.cpp comparisons are re-gauged with it (remove their free operators then). Same precedent as
  RA2_SIDEBAR_INLINE_COLUMN_AVAILABILITY (per-TU header switch).
- **Beacon module, one owner of COORD_NONE (endD, W29 / W61).** Claim 0x2dd60 moved from m85 beacon.cpp to src/ra2/Beacon.CPP (the
  former ra2 `Set`, renamed to the m85 name Set_Coord_And_House, same decoration); m85 beacon.cpp drops its body and its COORD_NONE
  copy (RA2_GEO_DROP GEO_COORD_NONE). No anchor.
- **Super module, W29 init-block merge (endD).** m85 super.cpp holds the module's GAMECONST copies (geoconst1.h + geoconst2.h,
  RA2_GEO_DROP (GEO_ZERO | GEO_RECT_NONE)) and the two SuperClass constructors 0x291d00 / 0x291dd0 (meastes / mischa85 text, this
  super.h's names, NullWString); the 12 GAMECONST initialiser claims 0x291a70..0x291c20 and both ctor claims moved there, the
  CellAndNeighbors claim 0x291c40 renamed `_$E160` -> `_$E187`. src/ra2/Super.CPP keeps only RECT_NONE (`_$E2`, 0x291a50) and
  defines RA2_GAMECONST_NONE + RA2_GAMECONST_NO_CELL_NONE (merge5 precedent: Event.CPP, Ion.cpp). No anchor.

## DEFERRED_TO_END.md
- 2026-12-02 (agent endD): RESOLVED beacon extra initialiser (member Coord::operator == per-TU header form, claim 0x2dd60 to ra2
  Beacon.CPP) and super 3 extra initialisers (W29 merge into m85 super.cpp: 12 GAMECONST initialisers + 2 ctors, 1 `_$E` rename).
  Startup table 3,613 -> 3,609 (retail 3,582). Symbol keys ?Key_Message_Hook@@YIXH_N@Z (0x5228e0 = claim Set_Key_State) and
  ?Flag_A25FB9@@3_NA (0xa25fb9 = Session+0x9f1) removed as unreferenced (force_unused, gate = endD full check). Re-gauge note:
  any later edit of m85 super.cpp's geometry includes renumbers its 13 `_$E` claims.
