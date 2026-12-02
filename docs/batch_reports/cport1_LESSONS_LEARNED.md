# cport1 lessons learned (2026-12-02)

1. **A count gauge must sweep positions, not only amounts.** CachePCX was "flat" under extern / member-function gauges at
   other places (ne2, cnt1), yet a gauge before ownrdraw.h / pcx.h has a 33-wide exact window and the top-of-file and after-pcx.h
   gauges stay flat up to 32..128. The effect depends on the C1 numbering BETWEEN two header groups, so one insertion point
   can miss it entirely. Gauge before each top-level #include of the TU (cheap: ~1 s per srfcache compile).
2. **"C1 shifts move both webs together" is not a proof of insensitivity.** C2's initial web ids of parameters / locals are a
   permutation that the count changes; a split that creates pieces in id order then reorders them. Compare initial web ids
   (level2_ilsplit `show --web`) between a base and a gauge run before classifying a reload-order residue as split type.
3. **Community notes on what flips a function are as valuable as their source.** meastes' 1.006 note (CachePCX flips with
   ownrdraw.h counts) located the 1.001 residue in minutes, although their body text gave nothing new.
4. **Centre a count anchor in its window** (here 36 of 20..52) so later header edits by other agents (inl1 on shared inline
   headers) do not silently re-open the residue; record the window with the anchor.
5. Community forms of List_Proc's two steering sites (generic replace, height/width locals, function-level height) all lose
   bytes against the current tuned text; the lp/W80 conclusions for these two sites stand.
