# c2study11 lessons learned

1. **"Region" means two different things in C2 8168.**
   - The blocks of a new piece are a dataflow fixpoint (R35: needed and available, union meets). They do not depend on
     layout or predecessor order.
   - The greedy, order-dependent growth (gibbo's model) only chooses where a web that was left without a register gets
     cut points (R37 for 1-2 webs, R38 for 3+ webs).

   Name the mechanism before reasoning about order.
2. **A trigger's pressure points are not its region.** lp15 read L9686/L9713/L10041 as #288's region. They are `wide`'s
   own growth stops. Check the trigger's live set (`rt2.py`) and who emptied the victim (`rt3.py`) before searching
   shapes near the cut.
3. **Single-web growth carries ONE free set through a BFS.** Unrelated branches visited earlier remove registers (here
   get-text's ebx). The region then ends at the first instruction that needs the last register, typically an inline
   string loop on edi. Removing one narrowing source (t4) does not help when another source on the same path removes
   the same register.
4. **The cut method depends on how many webs one pick empties** (fewer than 3: BFS; 3+ in a function of 100+ blocks:
   shared layout regions). That count is history: a single register choice elsewhere (lparam's ebx vs ebp, equal-score
   class) switches List_Proc's `wide` between P's shape and 1.001's shape.
5. **A model check makes the dataflow rule trustworthy cheaply.** Recompute the compiler's sets from dumped local sets
   and compare per block. 0 mismatches over 715 blocks at five splits settles R35 without further micro TUs.
6. **Prediction first, then a few compiles.** The rules predicted all three tested shapes (no change to the first two
   cuts), so further insert-local shape searches on `wide` are not useful.
7. Practical:
   - The point tuples carry the stale line word [0x107ac360], the last line the routine walked, so their lines are not
     their positions. Use their block instead.
   - Dumps of the whole block list (800+ blocks) through ReadProcessMemory take only a few seconds per split.
