# cport1 proposals (2026-12-02)

1. **GUIDE line (W81):** "Gauge a count-sensitive residue before EACH top-level #include of its TU: the effect can depend on
   the C1 numbering between two header groups (CachePCX: exact for 20..52 enumerators before ownrdraw.h or pcx.h, flat at the
   top and after pcx.h). A count change can permute C2's initial web ids and with them the piece order of a split
   (level2_ilsplit show --web: compare initial ids). Centre the anchor in its window."
2. **Re-gauge the other end-phase residues by position.** Every residue that earlier gauges called "insensitive" at one
   insertion point (e.g. the remaining Codegen-only near misses, List_Proc-free ownrdraw residues) deserves a per-#include
   position sweep with tools/gauge.py / gauge_enum.py (they take rel, anchor line, counts, TU, sym:rva).
3. **Look for a real 1.001 declaration for the CachePCX interval** (ownrdraw.h / pcx.h / bsurface.h region, about 21..53 C1
   numbers): meastes' and gibbo's ownrdraw.h members that our ownrdraw.h lacks are candidates, but any ownrdraw.h change touches
   ~42 includers (W73/W74 balancing); keep the TU-local anchor until such a declaration is proven.
4. **List_Proc:** if fewer steering lines are still wanted, a separate agent should port meastes' whole current List_Proc
   (W76) in its own scratch tree with the 1.001 differences (no null-record return etc.) and a long time budget; the single-site
   community forms are exhausted (TRIED.md).
5. **Send_Statistics_Packet:** keep cnt1's proposal (C2 study of the narrowing routine); no community lead exists.
