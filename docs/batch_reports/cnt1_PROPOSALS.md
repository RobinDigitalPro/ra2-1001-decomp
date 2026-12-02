# cnt1 proposals (2026-12-02)

1. **Integrate the GetItem batch together with the ownrdraw owner.** batch_all changes four files; ownrdraw.cpp is one
   line (line 33, the CountAnchorLevelLeptonH enum outside List_Proc). Without that line Control_Proc 0x1e6550 moves by
   2 B, so the four files and the claim move must be applied in one step. If ow1 still holds ownrdraw.cpp, apply the batch
   right after ow1 delivers (re-run result/tools/dryrun.py first: BAD 0 needed).
2. **GUIDE line (W80):** "An addition is balanced by an EXISTING supplying COUNT ANCHOR that stands before the added
   declaration in each victim TU (N -> N - added); a new anchor in the same header or an anchor after the includes does not
   work (cnt1 GetItem fold: three 6 -> 4, fe deltas 0 from _house.h on)."
3. **C2 study for Send_Statistics_Packet:** hook the symbol-entry allocator (C2_RULES_4 R13, 0x10731dcb / 0x107072c6) with a
   filter on new cls-7 entries after the front end, take the return-address chain of the entry that becomes #940, and read
   the narrowing condition in C2.DLL (read-only, allowed by methods-review decision 2). The answer tells which IL shape
   keeps `CONV8(LOAD32)`; then search for a natural 1.001 source of that shape.
4. **CachePCX:** extend level2_ilsplit with a `--pieces SPLIT#` report that prints, for one split, the free list before it
   and the piece creation order with the web of each piece. That would show which of the three unnamed webs precede bpp,
   and which source construct makes them (a candidate for a kind-1 form).
5. **Stale lock after a stopped check:** level2_check leaves `.level2_check.lock` when its process is stopped. Agents should
   write a fresh `--out` folder after a stop (cnt1 used chk2) or use `--clear-stale-lock` only after verifying no compile runs.
