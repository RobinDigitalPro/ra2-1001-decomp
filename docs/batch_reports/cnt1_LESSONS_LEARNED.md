# cnt1 lessons learned (2026-12-02)

1. **An addition can be balanced by an existing anchor that stands BEFORE the added declaration.** W61 says an addition
   cannot be anchored back by a new same-place anchor. But a victim TU that already carries a supplying COUNT ANCHOR before
   the header (here three 6-number anchors before house.h) can give the numbers back: 6 -> 4 makes every symbol from
   _house.h on keep its old number. fe deltas confirm it: globals after _house.h 0, locals 0 (a few +1 / +2 that no claim
   depends on). An anchor AFTER the includes (wonline E3a 16 -> 14) leaves the symbols in between shifted and broke
   OnChannelJoin.
2. **A positive anchor in the added header does not help.** k = 1..16 extra numbers right after ScoutStruct never fixed
   Reposition_Sidebar or Draw_Player_List; Control_Proc was exact only at k = 3. Victims of a count shift are fixed by
   restoring their numbers, not by moving them further.
3. **Find which TU owns a retail body by its neighbours.** 0x4f6220 lies between house.cpp's ScoutStruct template members,
   so the claim belongs to house's GetItem<ScoutStruct>, and blight's identical GetItem<SubzoneConnectionStruct> is the
   folded twin (it left the no_retail_address list of the link).
4. **Check the victim list again before re-using an old trace.** endC's WinMain victim is gone in today's tree; only three
   victims remain. A full check with the plain change first is cheap (5 min) and sets the real target.
5. **A reload pair at a join is decided by split piece ids, not by C1 numbers.** level2_ilsplit shows the RELOAD tuples
   and the split that created both pieces; the free-list depth and the number of pieces made before the first web decide
   the order. C1 shifts move both parameters together and cannot flip it (CachePCX).
6. **A load-width residue can be located from the IL symbol it reads.** In Send_Statistics_Packet our site 1 reads a
   compiler-made byte-view symbol (#940, cls 7, after the last named global), so the narrowing is decided in C2's IL
   simplification. Temporaries, dead locals, the field-split cap and address exposure leave it unchanged.
7. **Rebase before delivering.** P changed while the agent worked (lnk3 changed wonline.cpp); the dry run found the drift.
   Re-copying base and re-applying the edits from edits.json is quick; the checks then run on the rebased tree.
