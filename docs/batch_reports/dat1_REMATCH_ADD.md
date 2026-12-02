# dat1 REMATCH additions (2026-12-02)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. All 225 moves are plain definitions in the owning module
(extern line rewritten or one appended line), labelled `level-2 1.001 (dat1)`.

For the record (not steering):
- ra2 Conquer.CPP lines 515-517: `extern unsigned int ExceptionReturnStack / Address / Frame;` (was `void *`): decoration unified
  with the m85 except.cpp definition (data twin removed). Byte-neutral (asm stores, %08X DebugString arguments).
- Layout-held, end-phase layout pass: g_UserInfo (wonline), Ground / CrateData / CrateWater (const.cpp) stay in LinkGlobals.cpp
  only because their move turns 4 exact imgcheck rows into proven-equivalent ones (ENTITIES.md, RESULT_SUMMARY.md).
