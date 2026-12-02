# c2study11 proposals (owner decisions; nothing outside c2study11 was written)

1. **GUIDE lines, one rule each:**
   - "A piece's blocks are a dataflow fixpoint (needed AND available, R35); layout and predecessor order do not change
     them."
   - "A web left without a register by a pick is cut by its own growth: a per-web BFS for 1-2 webs (R37), shared
     layout-order regions for 3+ webs in a function of 100+ blocks (R38). Its cut points can lie far from the trigger."
   - "Before searching shapes for a split residue, run rt3 (who emptied the web, alone or with others) and rt2 (the
     trigger's live set)."
2. **Correct the List_Proc `wide` record** (lp15 RESULT_SUMMARY item 2, WORK_QUEUE): #288's region is the dispatch tree,
   the WM_PAINT head and WM_RBUTTONDOWN (21 blocks), not the insert or get-text cases.
   - The cuts are wide's own BFS (strlen point; the `wide = 0` blocks end in memory), followed by index's R38 boundary in
     a 437-block region.
   - Classify the residue as split-type with a global cause: the R36 path choice depends on lparam's ebx/ebp pick and on
     pop order (count/score type).
   - Stop insert-local shape searches for `wide`: lp15's 30 shapes plus the 3 here.
3. **Tools.** Consider adding `rt3.py` (who empties a web) and `rt4.py`/`rt5.py` (the growth traces) to W/tools as
   `level2_regiontrace.py`, after review, because they localise split causes in seconds.
   - Optional `level2_ilsplit` additions: a `--emptied NAME` report (R36: pop, picker, register, alone or with N webs)
     and the growth path used.
4. **Possible next study (only if List_Proc stays a priority): find which pick in 1.001 first empties `wide` together with
   2 or more webs.**
   - A cheap lead: lparam#80's ebx/ebp choice at pop 398. Both have the same available set {ebx, ebp}, but d_noidx
     picks ebp.
   - Trace R23's scores at that pick in P and in d_noidx to name the neighbour or hint that decides it, then look for a
     natural shape that 1.001 has which moves that neighbour.
   - Caution: 1.001's final string register is ebx, so the 1.001 route probably differs from d_noidx. The study should
     look for an earlier 3+-web emptying pick that includes `wide`, not copy d_noidx.
5. **End phase.** Record `wide` (8 bytes, 0x26b7-0x27df) as split-type history together with List_Proc's other count-type
   ties. It is a candidate for whatever whole-function count work the end phase does, not for kind-1 shape searches.
