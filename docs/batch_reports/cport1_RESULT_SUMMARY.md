# cport1 result summary (2026-12-02): community ports for the last near-equal functions

Scratch only: cport1/base = copy of current P src + P/metadata level2_*.json at 2026-12-02T19:28:01Z (base/COPIED_UTC.txt);
cport1/tree = base + this batch. Nothing written to P, W/tools, W/build/level2 or AIStation. Compiles sequential; no image run.

## Outcome
| target | result |
|---|---|
| CachePCX 0x281d00 (9 B) | **BYTE-EXACT** with a TU-local labelled COUNT ANCHOR (kind 2, end phase, traced): srfcache.cpp `enum CountAnchorSrfcachePcx` (36 enumerators) before `#include "pcx.h"`. New claim; removed from level2_near_equal.json. |
| Send_Statistics_Packet 0x28e3f0 (2 B) | unchanged: no community form (YR / 1.006 have no SHAD / FLAG field); position gauge flat |
| List_Proc 0x1ee640 (2 STEERING) | not integrated: the community forms of both steering sites cost 10 to 36 B |

## Key finding
The CachePCX residue is COUNT type, not the split type recorded by cnt1: C1 numbers between dsurface.h and pcx.h permute
C2's initial web ids of the parameters (bpp #7 / this #9 -> this #7 / bpp #8); split 0 then creates this's piece first, so the
two RELOADs at the bpp == 2 join follow 1.001's order. Exact window 20..52 enumerators (before ownrdraw.h or pcx.h only).
Lead: meastes' note that 1.006 CachePCX flips with ownrdraw.h declaration counts. Trace: TRACE/CachePCX_0x281d00.md.

## Verification
- Full check `level2_check --tree tree --meta tree/metadata --out chk`: **17,889 / 17,889 matched, conflicts 0**,
  name_conflicts 6 (second_declaration, as before), vtable_class_conflicts 0 (check.log, check_2026-12-02T193951Z.json).
- Dry run `python -I result/tools/dryrun.py`: **BAD 0** against current P (no drift in the 2 files, edits apply once, results
  equal, 0x281d00 / symbol not yet claimed in P).
- Link check not run (the anchor is an enum: no code, data or symbol); run the standard link check after integration.

## Integration (orchestrator)
1. `python -I result/tools/dryrun.py` (BAD 0), then `python -I W/tools/level2_apply_batch.py apply cport1`
   (srfcache.cpp + metadata/level2_near_equal.json), add result/new_claims.json (0x281d00) to level2_functions.json.
2. Full check and standard link check.
3. REMATCH_ADD.md -> REMATCH.md / DEFERRED_TO_END.md (anchor on the final-exe COUNT ANCHOR list); CREDITS_ADD.md;
   GUIDE line from PROPOSALS.md 1.
