# cport1 REMATCH / DEFERRED additions (2026-12-02)

## REMATCH.md
- 2026-12-02 (agent cport1): **SurfaceCacheClass::CachePCX 0x281d00 byte-exact with a COUNT ANCHOR (kind 2, end phase).**
  m85 srfcache.cpp gets `enum CountAnchorSrfcachePcx { CountAnchorSrfcachePcx_1 .. _36 };` directly before
  `#include "pcx.h"`, labelled `// level-2 1.001: COUNT ANCHOR (end phase, cport1 2026-12-02) ...`. Body unchanged (gibbo101
  @94adbad form). Evidence: the residue is decided by the C1 numbering between dsurface.h and pcx.h (exact for 20..52
  enumerators there; also before ownrdraw.h; never after pcx.h; before dsurface.h only 44..52), which permutes C2's initial
  web ids of the parameters (bpp #7 / this #9 -> this #7 / bpp #8) so split 0 creates this's piece first and the two RELOADs at
  the bpp == 2 join come out in 1.001's order (level2_ilsplit, cport1/result/TRACE/CachePCX_0x281d00.md). 36 = centre of
  the window. Natural forms first: gibbo101 and meastes bodies verbatim, getValue forms, cnt1's 14 local forms: flat or
  worse. Replace with a real 1.001 declaration in that interval (ownrdraw.h / pcx.h region) when one is found; meastes saw the
  same function flip with thirteen extra ownrdraw.h member declarations in 1.006 (VC6_MATCHING_NOTES lane F94).
  Removed from level2_near_equal.json; new claim 0x281d00 (result/new_claims.json).
- 2026-12-02 (agent cport1): Send_Statistics_Packet 0x28e3f0 unchanged (2 B): no community form exists (YR and 1.006 do
  not send SHAD / FLAG); a positional count gauge (3 positions x 8 counts) is flat.
- 2026-12-02 (agent cport1): List_Proc: see TRIED.md target 3 (community forms for the two STEERING lines).

## DEFERRED_TO_END.md
- 2026-12-02 (agent cport1): **CachePCX 0x281d00 RESOLVED by a traced COUNT ANCHOR** (srfcache.cpp
  CountAnchorSrfcachePcx, 36 enumerators before pcx.h). This corrects cnt1's "SPLIT type, not count-type": the split and its
  free list are unchanged; the count changes the initial web numbering that orders the pieces created in split 0. Add the
  anchor to the final-exe COUNT ANCHOR list (TU-local, no other includer affected).
- Send_Statistics_Packet 0x28e3f0 stays near-equal (cnt1's narrowing location stands; position gauge flat).
