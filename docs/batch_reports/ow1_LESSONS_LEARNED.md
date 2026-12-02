# ow1 LESSONS_LEARNED (2026-12-02)

1. Read a residue's sort in the rank trace before searching: both List_Proc residues are R1/R12 sorts (paint #271, SETCELL
   #1599-#1645), found in minutes with ranktrace + a sorted-order diff of two variants (tools/rkcmp.py). The diff of P against
   one variant lists exactly which sorts flipped (33 for the shared height, 20 for 8 dead locals), which is the per-residue
   map the end phase needs.
2. Not every operand key is a local ID. An indirection operand (k6, `[ptr + off]`) hashes from the inline-formal (cls 16)
   entry behind it; four observations fit 0x4000 x ((ID - 1) mod 4) + 7. Dead `int` locals (locals pool) never moved those
   IDs at any position or count (1-64); removing one SURVIVING local (the shared height) moved them by -1. So a tie whose key is
   a cls-16 or temp ID needs a surviving entry, not a dead local, as its anchor.
3. A tie near the fold boundary (local IDs 2040 / 2042, 2048 wraps to a small hash) is closed by a few dead locals (K 8-10),
   but the response to K is chaotic (K 3, 11, 19, 27, 35 break the function by 140+ lines through the /Ob2 budget). Gauge the
   whole K range and the call list, never one K.
4. Local IDs follow first IL use, not source order: List_Proc's SETCELL loop index has ID 2040 while the later paint height
   has 1196 and the clear-loop formals 4243+. Dead locals placed in the cell-tip, SETCELL or GETITEMRECT case gave identical
   objects; only placement directly before the tied symbol's first use (surface arm) moved its ID.
5. Named copies (`int top = item_rect.top;`, `space`, `bottom`) are copy-propagated before the sort: the leaf stays the
   struct field. Only a symbol whose value is a call result (or otherwise not propagatable) keeps its own ID.
6. Fixing one tie by an ID change moves all later IDs: the shared height closes both List_Proc residues and opens two in the
   clear loops. Before accepting a count lever, rank-diff it and count every flipped sort, not only the targeted ones.
7. Init_Control_Animation stays a priority (R22) gap, not an ID tie: one dead local is flat; anchors cannot reach it.
