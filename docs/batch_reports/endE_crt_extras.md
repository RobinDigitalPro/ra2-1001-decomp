# endE: the startup-table extras (2026-12-02)

Source: link-check build of the endE base (= P after endD, report check_2026-12-02T020817Z; standard root
W/build/level2_linkcheck/build/linkcheck), read with tools/crtlist.py (level2_reach.Link roots of kind crt_table, the
target of each slot, claim = TU + symbol in level2_functions.json) and tools/retailcrt.py (retail GAME.EXE table
0x7b4004..0x7b77f8, every slot paired with the claim at its target rva). Rows: trace/crt_base.json, trace/crt_endE.json.

## What the 3,609 roots are

| part | base | endE | note |
|---|---|---|---|
| `.CRT$XCU` entries of game objects, target claimed and in the retail table | 3,581 | **3,582** | retail table: 3,582 slots, all claimed |
| `.CRT$XCU` entries of game objects, target NOT claimed | 12 | **0** | all in m85 ownrdraw.cpp (below) |
| LIBCMT section markers / CRT initialisers (`.CRT$XCA/XCZ/XIA/XIC x3/XIY/XIZ/XPA/XPX x3/XPZ/XTA/XTB/XTZ`) | 16 | 16 | crt0init `___xc_a` .. `___xt_z` (8 markers, no target), `___initstdio`, `___initmbctable`, `___onexitinit`, `__CxxSetUnhandledExceptionFilter`, `___endstdio`, `__rmtmp`, `___termcon`, `__CxxRestoreUnhandledExceptionFilter`; library code, not part of the 3,582 game slots (retail's `___xc_a` / `___xc_z` are the zero dwords at 0x7b4000 / 0x7b77fc) |
| **total reach crt_table roots** | **3,609** | **3,598** | |

So the brief's "27 extras" (3,609 - 3,582) was 16 library roots + 12 ownrdraw extras - 1 retail slot that our link lacked:

- **Missing retail slot 0x7b613c -> 0x608340** (planmgr). The target was claimed as a function `?Planning_Empty@@YIXXZ`
  (a 1.006 m85 name, "does nothing, first of the planning module"). Retail evidence: 0x608340 is a single `ret`; its only
  reference in GAME.EXE is that startup slot (no call, no other absolute reference); the slot directly follows planmgr's
  `Array` initialiser slot 0x7b6138 and precedes Power.CPP's first slot. It is therefore planmgr's last dynamic initialiser,
  an empty one (the same return-only form as radar.cpp BriefingButtonRect / OptionsButtonRect, _voxel.cpp, voxel.cpp).
  The only class-type global defined after `Array` in planmgr is the mouse-down point at 0xa76728, which m85 had declared as a
  constructor-less `PlanningPoint` "because the module runs no initializer for it". As a `Point2D` (TS / m85 point.h:
  "Default constructor does nothing by design") VC6 emits exactly that return-only `_$E206`.

## The 12 ownrdraw extras (base object o00305 = m85_ownrdraw.obj)

| `_$E` (base) | initialises | from | why it existed |
|---|---|---|---|
| `_$E5` | SIZE_CELL_DIAGONAL | geoconst1.h | header-constant copy (the module included geoconst1.h for "its own copy of the geometry constants") |
| `_$E8` | LeptonsPerPixels | geoconst1.h | header-constant copy |
| `_$E11` | gPixelsPerLepton | geoconst1.h | header-constant copy |
| `_$E14` | Radians45 | geoconst1.h | header-constant copy |
| `_$E17` | RADIANS_60 | geoconst1.h | header-constant copy |
| `_$E20` | ANGLE_90 | geoconst1.h | header-constant copy |
| `_$E38` | LEVEL_LEPTON_H | globals.h | header-constant copy (globals.h defines it unless RA2_GEO_DROP has GEO_LEVEL_LEPTON_H) |
| `_$E74` | CellSlopeAngle | geoconst2.h | header-constant copy |
| `_$E77` | CELL_DIAG_TILT | geoconst2.h | header-constant copy |
| `_$E80` | BRIDGE_LEPTON_HEIGHT | geoconst2.h | header-constant copy |
| `_$E83` | CELL_NONE | geoconst2.h | header-constant copy |
| `_$E86` | COORD_NONE | geoconst2.h | header-constant copy |

None of them is read by any ownrdraw function (tools/refs.py on the base object: the only relocations against the twelve
constants and ISO_TILE_SIZE / ONE_RAD are inside the initialisers themselves). Retail ownrdraw's initialisers are RECT_NONE
(0x1d6ce0, `_$E2`), SurfaceCache (0x1d6ed0 / 0x1d6ef0), Window_Proc_Table, Window_Table, Control_Table, ODTooltip and the
two Control_Proc statics: no geometry constant. None is a 1.006 global or a duplicate initialiser of another module's object.

## Resolution (endE)

- ownrdraw.cpp: no `#include "geoconst1.h"` / `"geoconst2.h"` (labelled comment lines in their place), `RA2_GEO_DROP
  (GEO_ZERO | GEO_LEVEL_LEPTON_H)`, and a traced 6-number COUNT ANCHOR after `#include "globals.h"` (without it Control_Proc
  0x1e6550 moves 2 B). 11 `_$E` claims renamed (-36). List_Proc's compiled bytes are unchanged (tools/fncmp.py: 14,544 bytes
  identical; only internal `$L` label numbers differ from the base object) and its text is untouched.
- planmgr.cpp / planning.h: `Point2D PlanningMouseDown;`, the unused `PlanningPoint` struct and the `Planning_Empty`
  definition / declaration removed; claim 0x208340 -> `_$E206`.
- Result: 3,582 claimed `.CRT$XCU` entries = the retail table slot for slot (tools/retailcrt.py: 0 retail slots without one
  of our claims, 0 claimed targets outside the table); reach crt_table roots 3,598 = 3,582 + 16 library.
