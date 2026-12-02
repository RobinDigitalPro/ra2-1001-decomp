# endF: the 17 CONST_COPY rows of the datatwin audit (2026-12-02)

Base: P copy of 2026-12-02T03:35:38Z (= P after tiny1, canonical report check_2026-12-02T032928Z); base audit
result/audits/datatwin_base.json: CONST_COPY **17** (= audit_20261202T025151 rows).  After the batch (tree, report
chk/check_2026-12-02T034441Z): CONST_COPY **0** (result/audits/datatwin_endF.json; OK 6,081 -> 6,098, DATA_TWIN 2, NAME_PAIR 1,
OVERLAP_CHECK 57 unchanged).  No row stays.  No anchor was needed: every changed TU kept all its claims exact without one
(subset checks trace/sub1.log, sub2.log, then the full check).

A CONST_COPY row is one retail data address that claim bindings reach through two LINKED entities.  Three different causes:

| # | retail | copies (before) | cause | resolution | claims |
|---|---|---|---|---|---|
| 1-6 | 0x78caf0 / 0x78cb40 / 0x78cb50 / 0x78cb80 / 0x78cd60 / 0x78cdb0 | isun_i.c `_CLSID_SuperWeaponClass` / `_CLSID_BulletTypeClass` / `_CLSID_TerrainTypeClass` / `_CLSID_SmudgeTypeClass` / `_CLSID_TriggerTypeClass` / `_CLSID_WarheadTypeClass` (read by startup.cpp WinMain) + a `__GUID_...` COMDAT of `__uuidof(X)` in ra2 Super.CPP, TU_463F40, TU_6D9E50, TU_67D300, TU_6E2F80, TU_714AB0 (GetClassID) | the ra2 GetClassID bodies used `__uuidof`, the m85 ones read the isun_i.c identifier (`*retval = CLSID_AircraftClass;`); retail has one object (the isun_i.c table) | the six ra2 GetClassID read `CLSID_X` (local `extern "C" const CLSID CLSID_X;` above the function, labelled) | 6 GetClassID unchanged, now bound to the isun_i.c keys |
| 7 | 0x78d020 | irtti_i.c `_IID_IRTTITypeInfo` (houstype QueryInterface) + `__GUID_170dac82...` (ra2 Abstract.cpp QueryInterface `__uuidof(IRTTITypeInfo)`) | same | Abstract.cpp reads `IID_IRTTITypeInfo` (local `extern "C"` declaration, as m85 irtti.h) | AbstractClass::QueryInterface 0x10000 |
| 8 | 0x790d20 | mapgen function-local statics `_random_range` of Spread_Land and of Get_Tile_Patch_Score (also read by Place_Tile_Patch, inlined) | retail Spread_Land and Get_Tile_Patch_Score read ONE object | one file-scope `static const double _random_range = 5.0;` before Spread_Land, both local statics removed (labelled).  The other `_random_range` statics (Get_Spread_Score float, Tiberium, Forest, Urban) are separate retail objects and stay local | mapgen 287/287 (Spread_Land 0x17a1a0, Place_Tile_Patch 0x183140, Get_Tile_Patch_Score 0x183580 bind `__random_range` 0x790d20) |
| 9 | 0x7c34b0 | LinkGlobals.cpp `?GameSpeedNames@@3PAPBDA` (goptions.cpp) + GameDlg.CPP TU-static `_GameSpeedNames` | two definitions of GameDlg's table | GameDlg.CPP defines it externally (`static` dropped); the LinkGlobals.cpp line is replaced by a comment | Game_Controls_Dialog_Proc 0xcf7e0, Game_Options_Dialog_Proc 0xdcf50 |
| 10 | 0x7c34f4 | LinkGlobals.cpp `?Difficulty_Labels@@3QBQBDB` (init.cpp, gamedlg.cpp) + GameDlg.CPP `_DifficultyNames` | same | GameDlg.CPP defines `extern char const * const Difficulty_Labels[3]` (the declaration init.cpp / m85 gamedlg.cpp use) in place of the static DifficultyNames; LinkGlobals line removed | 0xcf7e0, Campaign_Choice_Dialog_Proc 0x113fb0 |
| 11 | 0x7d1178 | m85 netshare.cpp `?PlayerColorTable@@3PAKA` + ra2 GDlgSupp.cpp TU-static `_PlayerColorRGB` | GDlgSupp's Init_Player_Colors reads the netshare module's table (0x7d1178 lies in netshare's .data, before LobbyHostImage 0x7d1198) | GDlgSupp.cpp: `extern COLORREF PlayerColorTable[MAX_COLORS];` | Init_Player_Colors 0xd1700 |
| 12-13 | 0x7d1198 / 0x7d119c | m85 netshare.cpp `LobbyHostImage` / `LobbyAcceptImage` + ra2 netshare.cpp TU-statics `HostIconName` / `AcceptIconName` | one module split over two TUs, two definitions | ra2 netshare.cpp declares the m85 externals (`extern char const * LobbyHostImage;` ...) | Update_Slot_Icons 0x1c3740 |
| 14-17 | 0x8247b8 / 0x8247d8 / 0x824800 / 0x837060 | external keys `?CELL_NONE@@3VCell@@B`, `?COORD_NONE@@3VCoord@@B`, `?BRIDGE_LEPTON_HEIGHT@@3HB`, `?SIZE_CELL_DIAGONAL@@3NB` in level2_symbols.json pointed at aircraft.cpp's / building.cpp's TU-static copies | NOT two linked copies: STALE KEYS (old autobind addresses from before those modules kept their own copies).  The audit adds the key's external entity at the key address.  Every claim binds its own module copy by content; the external definitions the link keeps are wolstart.cpp's (RA2_GEOCONST_OWNER, finallink --cellfix owner), bound by wolstart's own `_$E29/32/47/53/56/59/62` at 0xb0df10 / 0xb0df50 / 0xb0df08 / 0xb0df28 | the four keys corrected to wolstart's addresses (notes say why; rule 8 "no wrong results").  Needs `result/tools/apply_symbol_updates.py` (level2_apply_batch cannot change an existing key's address) | wolstart 7 `_$E` |

## Effect on the link (link check, imgcheck vs the standard link of P, trace/imgcheck_vs_standard.txt)
- exact 17,676 -> **17,696** (+20): the 13 claims of rows 1-13 were `reloc_unmapped` (their second copy has no retail address) and
  the 7 wolstart `_$E` were `equivalent_owner_copy` (the stale keys); all 20 are now exact.  No other claim changed status.
- datacheck (base vs endF): value_error 0 / reloc_mismatch 0 both; exact definitions 15,708 -> 15,693 and definitions 29,270 ->
  29,245: the removed duplicate definitions (7 `__GUID_`, 1 mapgen static, 5 TU-statics, LinkGlobals' 2 definitions, GameDlg
  defines 2; the remaining difference is not itemised per definition, the tool keeps only counts); padding 7 -> 5: LinkGlobals.cpp
  `Missions` and `ActionLineDash` became exact (their spacing no longer includes the removed neighbours).  Row diff: no new
  row, the only rows gone are those two padding rows.
- level2_check data_twin_warnings 29 -> 16 (checker diagnostic).

## What stays
Nothing of the 17.  Related items NOT changed here: CELL_NONE / COORD_NONE are still external definitions in ~70 modules that
finallink --cellfix localises (link-step item, unchanged); `extern const CLSID CLSID_TeleportLocomotionClass` (C++ linkage) in
ra2 Super.CPP is a declaration without a CONST_COPY row (not touched).  ownrdraw.cpp, wonline.cpp and the near-equal
functions were not touched; no header was changed (canaries / wonline re-gauge not required).
