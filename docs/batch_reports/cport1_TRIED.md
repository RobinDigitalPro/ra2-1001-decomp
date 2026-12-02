# cport1 TRIED (2026-12-02)

Community refs: gibbo101/ra2-decomp @e2e29f9 (YR, C2 8447), meastes/redalert2-decomp @2280483 (RA2 1.006, 8168). Read only.
All runs: cport1/tools/var.py (edit cport1/tree, level2_check subset, masked diff via dd.py, restore). Specs in TRACE/.

## 1. SurfaceCacheClass::CachePCX 0x281d00 (was 9 B) - BYTE-EXACT (count anchor)
| form | adaptation | result |
|---|---|---|
| gibbo101 body | none needed: P already holds it verbatim (@94adbad = @e2e29f9 for this function) | 9 B |
| meastes body verbatim | function-level pal16 that doubles as old_entry storage + getValue (aliasing form; tested only, not deliverable) | 9 B (same 2 instr) |
| meastes body, real pal16[256] and old_entry | removes the aliasing | worse (epilogue) |
| gibbo body + getValue (with / without surf = NULL) | helper call form | worse (epilogue) |
| count gauge (externs / one enum) at 5 points of srfcache.cpp | meastes' F94 note: 1.006 CachePCX flips with ownrdraw.h counts | exact for 20..52 enumerators before ownrdraw.h or pcx.h |
| **delivered**: `enum CountAnchorSrfcachePcx` (36 enumerators) before `#include "pcx.h"` | labelled COUNT ANCHOR (end phase, cport1), trace in TRACE/CachePCX_0x281d00.md | **0 B**, srfcache 18/18 + new claim; full check 17,889 / 17,889 |

## 2. Send_Statistics_Packet 0x28e3f0 (2 B) - unchanged
| form | result |
|---|---|
| gibbo101 / meastes stats.cpp | no SHAD / FLAG field in YR or 1.006: no community read of the bitfields to port |
| gibbo101 / meastes special.h | SpecialClass identical to ours (unsigned one-bit fields): nothing to port |
| count gauge: 8 counts x 3 positions (before addon.h, house.h, wonline.h) | 2 B in all 24 runs |
Recorded as tried; stays near-equal.

## 3. OwnerDraw::List_Proc 0x1ee640 (exact with 2 STEERING lines) - not integrated
Base: 14,528-byte object body exact (ownrdraw 243/243). Community forms for the two steering sites (lp.json):
| variant | form | List_Proc | other |
|---|---|---|---|
| L1 / L1b | community ArrayList::replace (no `bounded` copy; `!Entries_` / `Entries_ == 0`) | 26 B | 2 conflicts |
| L2 | WM_PAINT `int height = ...Get_Height(); int width = ...Get_Width();` (meastes / gibbo locals) instead of `Rect dim` | 10 B | - |
| L4 / L4b | function-level `int height;` (meastes / YR handler) + `height = ...; int width = ...;` | 10 B | - |
| L3 / L5 / L5b | both sites together | 36 B | 2 conflicts |
Every community form loses bytes; the steering count cannot drop this way. A whole-function port of meastes' current List_Proc
(W76) was not attempted within the time cap (1.006 text, null-record return and other 1.006 differences to adapt; ~1,300 lines).
Init_Control_Animation not touched.
