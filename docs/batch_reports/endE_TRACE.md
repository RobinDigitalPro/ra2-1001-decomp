# endE trace (2026-12-02)

Gauge: tools/var.py (work/t = tree + one variant, chk.py with the canonical W/tools/level2_check.py, every verdict row counted,
including symbol_missing / compile_failed). Variants: variants.json; materialised sources: vfiles/. C1 trace: tools/fe.py (endA /
endC hwtrace FE dump of Control_Proc), deltas in fe_deltas.txt, raw dumps fe_*.txt. List_Proc guard: tools/fncmp.py
(bytes + relocation target names of ?List_Proc@OwnerDraw@@YGJPAUHWND__@@IIJ@Z), listproc_fncmp.txt.

## 1. Startup-table inventory
- crtlist.py on the base link (W/build/level2_linkcheck, report 020817Z): 3,609 roots = 3,581 claimed `.CRT$XCU` + 12
  unclaimed ownrdraw `.CRT$XCU` + 16 LIBCMT roots (crt_base.json).
- retailcrt.py: retail 0x7b4004..0x7b77f8 = 3,582 nonzero slots; 3,581 hit one of our claimed crt targets; slot 0x7b613c ->
  0x608340 (claim ?Planning_Empty@@YIXXZ) had none. 0x608340 = `c3` + padding; GAME.EXE has no rel32 call / jmp to it and no
  other absolute dword 0x00608340 than that slot. Retail return-only initialisers of the same kind: radar.cpp 0x6263d0 /
  0x626420, _voxel.cpp 0x40f040.., voxdrsys.cpp, voxel.cpp, tactical.cpp 0x6979d0.

## 2. ownrdraw.cpp (12 extras)
| variant | change | ownrdraw claims (243) | List_Proc vs base |
|---|---|---|---|
| D_all | RA2_GEO_DROP with all 12 bits (includes kept) | Control_Proc 3,396 B off + 11 `_$E` renames, many symbol conflicts (Control_Proc operands) | bytes same, 46 `$L` names differ |
| D_noinc | no geoconst1.h / geoconst2.h | exact except 11 `_$E` renames; but LEVEL_LEPTON_H `_$E20` (globals.h) stays | bytes same |
| D_n2 | D_noinc + GEO_LEVEL_LEPTON_H | Control_Proc 0x1e6550 2 B (GetWindowLongA / GetParent operands) | bytes same |
| D_A6 | D_n2 + 6-number enum after `#include "globals.h"` | exact except the 11 renames | bytes same |
| D_A6pre | same anchor before `#include "always.h"` | exact except the 11 renames | bytes same |
| OF (applied) | D_A6 with labels | exact except the 11 renames | SAME as D_A6 / the full-check object |
| OF_nozero | OF without GEO_ZERO | exact; but the object differs from OF (`.rdata$r` layout): GEO_ZERO kept | SAME |

C1 deltas (fe_deltas.txt, Control_Proc dump): D_noinc vs BASE: module globals -76, header globals -46..-91 (non-uniform: the
removed headers also moved first declarations of <cmath> / fastmath). D_n2 vs D_noinc: -6 for every global after globals.h and
for the 56 named locals (the LEVEL_LEPTON_H definition = 6 C1 numbers, as endC mapgen). D_A6 vs D_noinc: globals 0, named locals
0, IL-phase locals -10 (not claim-sensitive). The anchor stands at the dropped definition's place (after globals.h).
`_$E` renames (level2_ematch on the D_A6 object, uniform -36): 89->53, 91->55, 94->58, 96->60, 99->63, 101->65, 104->68, 106->70,
110->74, 113->77, 114->78; `_$E2` (RECT_NONE) unchanged.

## 3. planmgr (the missing retail slot)
- P1 (applied as P1L with labels): planning.h `extern Point2D PlanningMouseDown;`, struct PlanningPoint and the Planning_Empty
  declaration removed; planmgr.cpp `Point2D PlanningMouseDown;`, Planning_Empty body removed. Gauge on the 9 planning.h
  includers (event, infantry, init, planmgr, scenario, startup, techno, uicmnds, unit; 1,472 claims): only
  ?Planning_Empty@@YIXXZ symbol_missing. New `_$E206` = `c3` (16-byte padded), level2_ematch pairs it with 0x208340; no other
  planmgr `_$E` number moves (it is the last initialiser). P0 / P2 (keep the struct or the declaration) were defined but not
  needed.

## 4. COORD.H member comparison
- C1 (applied): COORD.H member `==` and `!=` (TS / m85 TPoint3D form) unconditional; Beacon.CPP's define replaced by a comment
  line; Init.CPP free `==` / `!=` and Ion.cpp free `==` replaced by a comment plus blank lines (line count kept). Gauge on all 93
  ra2 TUs: 3,383 claims, bad 0. C2 (member `==` only, Init keeps a free `!=`) defined, not needed.
- Generator: a copy of W/analysis/level2/commands (+ uicmnds/slots.txt) in work/l2: `sync_tmpl.py --src base Init.CPP --check`
  PASS (classes 56); `sync_tmpl.py --src tree Init.CPP` regenerated == source, template written to the copy only
  (result/generator/Init.tmpl.cpp, diff Init.tmpl.cpp.diff). The diff also shows a pre-existing drift of the canonical W
  template: line 648 `Copy_From` there vs `Blit_From` in P's Init.CPP (P is ahead; the synced copy carries P's text).

## 5. Full check / link / audits
See RESULT_SUMMARY.md. The full check ran after the last source edit (Beacon.CPP comment), the link check on that report.
