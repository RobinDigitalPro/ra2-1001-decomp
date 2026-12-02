# lnk2 REMATCH / DEFERRED additions (2026-12-02)

- REMOVED second entities (source references now read the module's own CELL_NONE copy; no rematch, every claim exact):
  - building.cpp Do_MISSION_MISSILE `House->EMPDest != EmptyCell` -> `CELL_NONE`; building.h
    `TechnoClass::GetLastFlightMapCoords` returns `CELL_NONE` (retail 0x83705c, written by building.cpp `_$E298` 0x38520).
  - Init.CPP three `Map.Set_Cursor_Pos((Cell const &)Object_A28E20_Instance)` -> `Map.Set_Cursor_Pos(CELL_NONE)` (retail
    0xa28e20, written by Init.CPP `_$E32` 0x110a10); the forward class / extern lines are gone.
  - LinkGlobals.cpp: `Cell EmptyCell`, `Object_A28E20 Object_A28E20_Instance` and their storage-only stub classes removed.
  - level2_symbols: the five stale keys of batch_all/symbol_removals_proposed.json; keep their entries in
    level2_dropped_symbol_names.json (batch_all/dropped_symbol_names_append.json).
- KEPT with a label, end-phase reserve (W73): building.h `extern Cell EmptyCell;` - no 1.001 code reads it any more, but
  removing the declaration takes C1 numbers from every includer (AI_Build_Defense, Print_CRCs, Reposition_Sidebar, WinMain
  not matched in the first lnk2 check). Replace one-for-one when a missing 1.001 declaration of building.h turns up.
- SIGNATURE: mapgen.h / mapgen.cpp `MapGeneratorClass::Direction_Weighted_Cell_Distance` returns `float` (was double);
  `static const float zero` replaced by `return 0.0f;` (pooled `__real@4@0`, retail 0x785738). Claim 0x179f20 renamed to the
  `QAEM` decoration. Rework note: a non-VC6 build gets the same float rounding only if it, too, keeps the result unrounded;
  callers store it into float fields, so execution is unchanged.
- CLAIM RENAMES (identical `ret` bodies, W64): 0x284d0 astar `DebugString` -> `_$E153`, 0x13ea60 mainloop `DebugString` ->
  `_$E177`, 0x261230 scroll `~BuildType` -> `_$E162` (atexit destructor stubs of function-local statics).
- REMOVED explicit instantiations: BLIT_INSTANCES.cpp the ten `template class RLEBlitTrans*<...>;` lines (markers
  `// level-2 1.001: REMOVED ... - lnk2`, line count kept); their ten Blit claims moved to m85 convert.cpp under the m85
  decoration. KEPT: `template class BlitTransLucent50<unsigned short>;` (only emitter of the claimed optimize-off
  BlitForward 0x86e60; PROPOSALS 2).
- REMOVED unreached ra2 WDTSel.cpp / WDTTerr.cpp merge-leftover twins (dead2 DEFERRED item resolved without the final-exe
  gauge): Selection::Choose_Territory, Select_At, Show_State, Enter_Back, Leave_Back, Show_Description; Territory::Set_State,
  Set_Pending (definitions only; class declarations unchanged; line counts kept). Claims moved to the TU that emits the same
  bytes: Map::Find_Territory 0x324e70 and 8 template COMDATs -> m85 wdtsel.cpp (two renamed to the m85 decoration), Fetch
  0x1b0490 -> m85 msengine.cpp as GetItem<MSAnim*>.
- KEPT (re-gauge needed): ra2 WDTSel.cpp Selection::Play_Sound (folded twin of Play_SFX 0x324a50); renaming to Play_SFX
  and removing the definition changes Enter_Map / Leave_Map (PROPOSALS 5).
