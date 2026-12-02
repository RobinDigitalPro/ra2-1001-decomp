# pcr1 lessons learned (2026-12-02)

1. A count window is periodic in the C1 symbol number: Print_CRCs / SUAC repeat exactly with period 64 (dead-local gauge 0..70).
   So one TU-local anchor can absorb ANY header change before the victim by resizing (0..63 numbers); the shared header itself
   needs no anchor when its includers' only victim is that TU.
2. Probes must be on their own line: tokens after `#include "x.h"` are ignored by the preprocessor. inl1's "enum after tube.h never
   moves Print_CRCs" came from that; on its own line a 9-enumerator enum moved every local by +10.
3. Measure each natural edit's FE delta first (fe.py, 30 s): (void) lists +1 each, a named view used 9 times -> 9 casts = +7,
   dropping 5 casts -5, moving a declaration 0, a meastes ARRAY_SIZE spelling 0. A natural edit set with no subset in the window
   is quickly proven (32 subsets, 4 s each) before reaching for an anchor.
4. Look for the community's "in place of" notes: meastes' velocity.h says the planar constructor replaced the unused
   `TVelocity3D(double angle, T magnitude)`. Swapping one constructor declaration for another of the same name was count-neutral
   (FE delta 0) and removed a per-TU HDRSEL switch outright - the W73 trade inside the same header.
5. An INFERRED file-local helper can be the expansion of a real member: map.cpp's Shift_Tube is TubeClass::Shift (both community
   headers). Check community headers for a member with the helper's body before calling it inferred.
6. Fake member declarations in shared headers (count anchors) can often move into the victim TUs: removing foot.h / unit.h
   anchors moved only Print_CRCs and AI_Build_Defense, which each already had (or got) one TU-local anchor. Others did not:
   abstract.h's SetNotice anchor serves Control_Proc / Reposition_Sidebar / WinMain too. Test each with one full check.
7. A gauge killed mid-run leaves the scratch files edited and a stale check lock: restore from base and clear the lock of your own
   folder only (`--clear-stale-lock`) - never kill exp.py-driven runs without restoring.
8. The target moves while you work: P gained two claims and 34 dat1 files in 1 hour. Rebase (copy every non-batch P file into
   base and tree), re-run the full check and the dryrun before delivery; a pre-existing non-match (Send_Statistics_Packet, 0 byte
   differences, three unverified data bindings) must be compared with the P base, not blamed on the batch.
9. mkbatch's pure-insert at end of file anchored on `};\n\n`, which does not exist when the file ends with `};\r\n`: the dryrun's
   result_equal caught it. Anchor end-of-file inserts on the last unique line.
