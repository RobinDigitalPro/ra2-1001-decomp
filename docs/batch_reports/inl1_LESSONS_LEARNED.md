# inl1 lessons learned (2026-12-02)

1. A shared-header form and the caller texts tuned to the old form must be tested together. The explicit-DirType ::Direction
   (meastes inline.h) lost laser Draw_It (140 B) and mech Movement_AI (853 B) alone, and the community caller texts lost alone
   (laser 1,147 B); together all 26 includers stayed exact and four building / mech workarounds went. The REMATCH verdict
   "Do NOT change the shared ::Direction" was measured with steered callers only.
2. Before keeping a function-pointer / member-pointer local (L133), measure the callee with fesize: callees at 166-174 units sit
   just under the 174 auto-inline limit, so the 1.001 text was a few units larger. Ordinary Westwood spellings closed two:
   `if (drawer != NULL)` (174 -> over) and a single-exit classifier with a result variable (166 -> over), both with identical
   out-of-line bytes. Callees of 91-138 units are budget cases; a <= 40 callee is always inlined by 8168.
3. Port the community body of the HELPER together with its callers: one meastes ballistic.h body replaced three local variants
   (gas, spark, bounce) and five STEERING lines; the spark function alone with our shared step stayed 617 B off.
4. An inline decision can follow the caller text, not the helper body: Collapse_White_Space's community body with our
   Read_Text_File still missed (309 B); the community caller made the `__forceinline` copy unnecessary.
5. Print_CRCs (queue.cpp) is the common blocker of true header forms in headers it includes (tube.h +13 C1 numbers -> 4 B;
   velocity.h planar constructor -> 4 B; mono.h in-class Clear). A file-scope enum after `#include "tube.h"` never moves it
   (1..64 numbers), dead locals in an earlier function do (gp2 gauge): its window is not a plain C1-number window.
6. A STEERING label can be wrong in the other direction: EgoClass::Scroll's "two return paths" is Westwood's text (EA RA1
   EGOS.CPP). Check EA / TS text before calling a form steering.
7. An `#include` of a new shared header placed where the TU had its own definition keeps the TU's declaration order; at the top of
   bounce.cpp it did not compile (TacticalMap / Get_Slope_Matrix declared later).
8. Removing a const-reference temporary (`Coord const & x = Coord(...)`) renumbers the TU's later `_$E` once (L44): rename the
   claim in the same batch (0x518c0 `_$E309` -> `_$E308`).
9. fesize probes write `<tu>_fes.cpp` next to the TU; a failed probe leaves it in the scratch tree and the link manifest would take
   every tree TU (W33). List scratch files before every check / link (tools/treediff.py marks SCRATCH; mkbatch.py refuses them).
10. The "inline twin" reasons in old labels can be stale: Drive/Ship Draw_Matrix's plain `if (!Is_Angled())` has 1.001's
    instruction count (327) and differs only in registers / order, so its residue is scheduling, not an inline refusal.
