# endD trace (2026-12-02)

Gauge: tools/var.py (endC form; prints symbol_missing / compile_failed rows too, now with x.get('tu') and the reason) applies one
variant of trace/variants_*.json to work/t, compiles the named TUs with chk.py (canonical W/tools/level2_check.py, endC fix
integrated) and lists every non-matched claim. Results of every variant: variant_results.txt. Byte comparison of single object
functions: tools/matchat.py; `_$E` helpers against retail initialiser addresses: tools/ematch.py (new).

## 1. Beacon extra initialiser (RESOLVED, no anchor)

Retail 0x42dd60 (m85 text `if (!(coord == COORD_NONE))`, TPoint3D<int> member operator ==):
`cmp eax,edx; mov edx,[esp+0Ch] (Y); ... mov esi,[esp+10h] (Z)`. The ra2 twin with a free `operator == (CoordStruct const &,
CoordStruct const &)` loads Y into esi and Z into edx (6 bytes at +0xe, +0x14, +0x19, +0x21, +0x2d, +0x30; endC).

| variant | change (ra2 Beacon.CPP unless noted) | 0x2dd60 | other Beacon claims (39 + Place) |
|---|---|---|---|
| B0 | endC move: Set -> Set_Coord_And_House, Place calls it | 6 B | exact |
| B_tmpl | free operators as function templates (instantiated at the use) | 6 B | exact |
| B_tmpl_eq | template operator ==, body `!(coord == COORD_NONE)` | 6 B | exact |
| B_ne3 | operator != written as three `!=` / `\|\|` | 6 B | exact |
| B_byval | free operators take CoordStruct by value | 6 B | exact |
| B_late | free operators declared first, defined right before the function | 6 B | exact |
| D_base2 | (diagnostic, COORD.H) Coord : TPoint2D<int> + Z, free operators | 6 B | exact |
| D_c3d | (diagnostic, COORD.H) Coord : TPoint3D<int> with MEMBER operator ==, `!(coord == COORD_NONE)` | **0** | exact |
| D_flatmem | (diagnostic, COORD.H) flat Coord with a MEMBER operator ==, `!(coord == COORD_NONE)` | **0** | exact |

Finding: the deciding factor is the member form of the comparison (inlined `this` + one reference parameter), not the base-class
shape of Coord and not the textual operator form: every free-operator form gives the same 6 B, every member form gives 0 B, and
BeaconManagerClass::Place 0x2e340 (which inlines the body) stays exact in all of them.

Applied form: COORD.H gives class Coord the TS / m85 member `bool operator == (Coord const & rvalue) const` under the opt-in macro
RA2_COORD_MEMBER_COMPARE (Init.CPP and Ion.cpp keep their own free operators; the macro keeps their token stream unchanged).
Beacon.CPP defines the macro before its first include, drops its two free operators (only Set_Coord_And_House used them) and
writes the m85 text. The m85 beacon.cpp drops its Set_Coord_And_House body and its COORD_NONE copy (RA2_GEO_DROP GEO_COORD_NONE);
claim 0x2dd60 moves to src/ra2/Beacon.CPP (same decoration ?Set_Coord_And_House@BeaconClass@@QAEXVCoord@@H@Z). m85 beacon.obj
then has no `_$E` at all (was `_$E136`, the extra COORD_NONE initialiser); ra2 Beacon.obj keeps its 15 claimed `_$E` (no renames).
Gauge G4: 41/41 Beacon claims exact (40 ra2 + Draw_On_Radar).

## 2. Super 3 extra initialisers (RESOLVED, W29 init-block merge, no anchor)

Layout probe: the m85 super.h annotations (+0x38 UIName, +0x3C BlinkInfo, +0x4A ChronoMapCoords, +0x50 Animation, +0x54
AnimationGotInvalid, 0x68 bytes) and the ra2 Super.CPP declaration (+0x38 UIName, +0x3c State, +0x48 Flag48, +0x4a Cell, +0x50
Animation, +0x54 AnimationGotInvalid) agree; the decisive proof is byte identity: the m85 ctor bodies compile to the retail bytes
(below), with every relocation bound to the retail target (AbstractClass ctor 0x40ff10, the four SuperClass vtables 0x7970b8 /
0x79709c / 0x797094 / 0x79708c, CELL_NONE 0xaa5270, NullWString 0x82208c, Supers 0xa1e058, the trackers 0xaa87b8 / 0xaa8810,
Create_ID 0x40ffd0).

Steps (variants_super.json, vfiles/):
- S_ct: the two SuperClass ctors (meastes / mischa85 super.cpp text with this super.h's names) added to m85 super.cpp:
  0x291d00 and 0x291dd0 both 0 byte differences (matchat), all 15 m85 super claims stay exact.
- S_ct2: `UIName = NullWString` (extern wchar_t NullWString[], the retail .bss 0x82208c that the ra2 body named) instead of L""
  (a string literal would be a second name at that data address): 15/15.
- S_m: + m85 module copies of the whole GAMECONST block: RA2_GEO_DROP (GEO_ZERO | GEO_RECT_NONE) and geoconst1.h after always.h
  (geoconst2.h already there). 14/15: only `_$E160` (CellAndNeighbors) renumbered -> `_$E187` (candidate from the check).
  tools/ematch.py: every retail initialiser has exactly one byte-identical m85 helper on the order of the constants:
  0x291a70 `_$E2` SIZE_CELL_DIAGONAL, 0x291aa0 `_$E5` LeptonsPerPixels, 0x291ac0 `_$E8` gPixelsPerLepton, 0x291ae0 `_$E11`
  Radians45, 0x291b00 `_$E14` RADIANS_60, 0x291b20 `_$E17` ANGLE_90, 0x291b40 `_$E20` LEVEL_LEPTON_H, 0x291b80 `_$E172`
  CellSlopeAngle, 0x291bb0 `_$E175` CELL_DIAG_TILT, 0x291be0 `_$E178` BRIDGE_LEPTON_HEIGHT, 0x291c10 `_$E181` CELL_NONE,
  0x291c20 `_$E184` COORD_NONE, 0x291c40 `_$E187` CellAndNeighbors (the three byte-identical angle helpers differ only in their
  constant/target relocations; the check verifies every binding).
- ra2 Super.CPP: RA2_GAMECONST_NONE + RA2_GAMECONST_NO_CELL_NONE (Event.CPP / Ion.cpp precedent, merge5); the two ctor bodies
  removed (labelled, line count kept: the #line-pinned __LINE__ users are unaffected). ra2 Super.obj keeps one `_$E2` (RECT_NONE,
  claim 0x291a50, no rename).
- G4 (both beacon and both super TUs, claim moves applied): 90/90 exact, conflicts 0.

Result: 14 retail initialisers of the module = 1 ra2 + 13 m85, all claimed; the m85 extras `_$E2` (LEVEL_LEPTON_H), `_$E154`
(BRIDGE_LEPTON_HEIGHT), `_$E157` (CELL_NONE) are gone; the CELL_NONE / BRIDGE_LEPTON_HEIGHT / LEVEL_LEPTON_H data twins are gone
(full check data-twin warnings 32 -> 29 together with the beacon change).

## 3. Unreferenced symbol keys (kb2)

- ?Key_Message_Hook@@YIXH_N@Z 0x5228e0: the address (rva 0x1228e0) is the claim ?Set_Key_State@@YIXI_N@Z (src/m85/src/audfile.cpp).
- ?Flag_A25FB9@@3_NA 0xa25fb9: inside ?Session@@3VSessionClass@@A (0xa255c8 + 0x9f1); GAME.EXE has four absolute references
  (BeaconClass::Draw 0x2daf2 / 0x2db40, WWKeyboardClass::Message_Handler 0x130d8d, Message_Input 0x13eade), all claimed; the
  m85_keyboard.obj relocation at Message_Handler +0xcd targets ?Session@@3VSessionClass@@A.
- Search: the 500 objects named by the units of report check_2026-12-02T012810Z (byte search for both names): 0 hits; the endD
  full check (same 500 units) binds neither; only the stale W/build/level2/try_TU_5301B0.obj (2026-11-18, no report unit) holds
  Key_Message_Hook. No metadata file other than level2_symbols.json names them. The endD full check ran with both keys removed.
