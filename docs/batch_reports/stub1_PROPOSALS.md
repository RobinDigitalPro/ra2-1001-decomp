# Proposals (stub1, 2026-12-02)

1. **Keep a list of "count reserves": dead 1.006 declarations that are still in headers.** A reserve is a declaration whose body
   was removed as "no 1.001 counterpart" and which has no caller. tools/deaddecl.py found these left over: unit.h `Reload_AI` and
   `Jellyfish_AI` (2 numbers each). foot.h `Optimize_Moves` and `Unknown_Virtual_4D0` need a check first (they have occurrences).
   Any later real 1.001 member added to the same header can take a reserve's numbers, as done here, so it needs no anchor. The
   dummy anchors `Get_Max_Speed_Anchor` (unit.h) and `On_Ground_Anchor` (foot.h) are reserves of the same kind. Do not remove a
   reserve on its own: that is a -2 count change. Suggested work: run deaddecl.py over all m85 headers and record the reserves per
   header in DEFERRED_TO_END.md.
2. **DEFERRED_TO_END.md:** close the entry "3 member stubs (2026-11-25, batch 76)". Its sources moved from
   W/analysis/level2/parked/b76_member_stubs into the tree, with no anchor (REMATCH_ADD.md).
3. **level2_order_placed.json:** add the three claims with status ORDER_PLACED and the evidence strings of new_claims.json. The
   orchestrator writes P metadata.
4. **GUIDE rule (one line):** "Before anchoring a count ADDITION, remove a declaration that 1.001 lacks from the SAME header (a
   REMOVED 1.006 body whose declaration was kept); balance per header, because includers differ (stub1: sidebar.cpp vs queue.cpp)."
