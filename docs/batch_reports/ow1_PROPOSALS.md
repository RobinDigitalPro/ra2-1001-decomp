# ow1 PROPOSALS (2026-12-02)

1. List_Proc: keep it near-equal (14,490 B). In DEFERRED_TO_END.md classify its residues precisely: A = rank sort #271
   (paint height local ID above item_rect.top), B = sorts #1599-#1645 (SETCELL index IDs 2040/2042 below the 2048 wrap).
   Closing pair found: shared height (A+B) which opens the clear-loop sorts #3385/#3414 (cls-16 inline-formal ID mod 4).
2. Next experiment (C2 code read, bounded): read how C2 allocates cls-16 inline-formal IDs (R13's lazily created fifth pool)
   and whether any declaration-level construct adds one entry there (an extra inline call with a parameter whose result is
   discarded is code, so kind 1 only if it really runs). If one exists, the shared height + that anchor before the clear loops
   is the end-phase candidate for full exactness.
3. Tool: promote ow1/tools/rkcmp.py (sorted-order diff of two ranktrace outputs) and k6trace.py / k6dump.py (indirection
   operand hash source) next to level2_rank.py; add a `--sorts N,M` excerpt mode to ranktrace so agents do not keep 700 kB
   traces.
4. The anchor8 option (result/held/) should only be reconsidered together with a closing form for residue A; it is fragile
   (chaotic K response) and closes 26 of 36 bytes.
5. Init_Control_Animation: no anchor route; the only lead remains ica1 proposal 3 (two reference-level changes through inline
   twins), which needs a decision because it touches helper forms around claimed out-of-line bodies.
