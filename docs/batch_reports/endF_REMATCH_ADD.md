# endF additions for REMATCH.md / DEFERRED_TO_END.md / LINKCHECK.md (2026-12-02)

No STEERING line, COUNT ANCHOR, kind-2 or kind-3 construct and no invented name was added.  All changes are natural source forms
(labelled `// level-2 1.001:` comments say why).

## REMATCH.md (rework notes, no action needed for VC6)
- **mapgen `_random_range` (endF).** One file-scope `static const double _random_range = 5.0;` (before Spread_Land) replaces the
  function-local statics of Spread_Land and Get_Tile_Patch_Score: retail reads one object 0x790d20 from both (and from
  Place_Tile_Patch through the inlined Get_Tile_Patch_Score).  The Get_Spread_Score / Get_Tiberium_Score / Get_Forest_Score /
  Get_Urban_Score statics are separate retail objects and stay local.
- **GUID reads (endF).** ra2 GetClassID (Super, BulletType, TerrainType, SmudgeType, TriggerType, WarheadType) and
  AbstractClass::QueryInterface read the MIDL `_i.c` identifiers (`CLSID_X`, `IID_IRTTITypeInfo`) through a local `extern "C"`
  declaration; a later header cleanup can move these declarations into one isun.h / irtti.h include (check C1 counts then).

## DEFERRED_TO_END.md
- CONST_COPY rows: 17 -> 0 (endF).  Strike the "never included form for the remaining CONST_COPY rows (17)" item.
- PlayerCountGameOption::Get_Status 0x31d530: ORDER_PLACED (unproven generic body, no RTTI class); keep watching for a name clue.

## LINKCHECK.md / symbol keys
- `?CELL_NONE@@3VCell@@B` 0xb0df08, `?COORD_NONE@@3VCoord@@B` 0xb0df28, `?BRIDGE_LEPTON_HEIGHT@@3HB` 0xb0df50,
  `?SIZE_CELL_DIAGONAL@@3NB` 0xb0df10 = wolstart.cpp's copies (the RA2_GEOCONST_OWNER / --cellfix owner).  The 7 wolstart `_$E`
  are imgcheck `exact` now (were `equivalent_owner_copy`); the imgcheck owner-copy rule stays for the localised module copies.
