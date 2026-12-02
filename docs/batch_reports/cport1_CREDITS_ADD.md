# cport1 credits additions (2026-12-02) for docs/level2/SOURCES_CREDITS.md

No new community code text is adopted by this batch. The CachePCX body was already adopted from gibbo101/ra2-decomp
src/srfcache.cpp @94adbad (GPL-3.0-or-later; credit line kept in srfcache.cpp); it is still identical to gibbo101 @e2e29f9.

Leads used (credit as research help):
- **meastes/redalert2-decomp @2280483** docs/VC6_MATCHING_NOTES.md (ownrdraw lane F94): the observation that 1.006 CachePCX
  0x68C600 changes by 9 bytes when ownrdraw.h gains declarations. It pointed us to a positional count gauge, which located the
  1.001 CachePCX residue in the C1 numbering between dsurface.h and pcx.h (closed with a labelled COUNT ANCHOR).
- **gibbo101/ra2-decomp @e2e29f9** and **meastes @2280483**: src/stats.cpp and include/special.h compared for
  Send_Statistics_Packet (no SHAD / FLAG field in YR or 1.006; nothing adopted), and the List_Proc forms tested in TRIED.md.
