# lp14 lessons (List_Proc 0x1ee640, job valid13362 x P)

1. A candidate that reaches the retail code size is not automatically structurally closer. The job's 0x3730 comes from moving the
   LB_ERRSPACE/rollback block next to the success path (arm order `if (!node)` first), which shortens branches by exactly the
   8 bytes the unchanged `wide` web costs. Check WHERE the size is saved (per-handler isd2 + move hunks) before preferring the
   retail size: equal size can be a compensation just like the counted strlen loop (L104, lp12/lp13).
2. Arm order of an if/else sets block placement: the arm written first follows the test, the else arm is placed later. 1.001's
   `je` to a far LB_ERRSPACE block matches P's `if (node) {...} else {LB_ERRSPACE}`; a far `je` target in retail is a source
   witness for "the failure arm is the else arm".
3. isd2 doubles a moved block (delete n + insert n) while positional bytes reward the aligned tail after it; with calldiff 1 -> 22
   as a third signal, a block move is easy to recognise. Report calldiff next to isd2 and size.
4. The 0x4cf `!=` order with a reference stays +10 isd2 in every context tested (P, P+A, both orders x copy/reference): this
   hunk is now ruled out alone and pairwise (W68).
5. The List_Proc merge loop (comb.py with P as base + an in-region group filter, subs.py, var14.py, same.py, hand.py) settled
   this delivery in 15 builds of about 3 s. Building the TU with ALL in-region groups first proves that out-of-region drift does
   not affect the target.
