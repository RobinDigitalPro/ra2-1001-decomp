# pcr1 proposals (2026-12-02)

1. GUIDE line: "A count victim's window repeats with period 64 in the C1 symbol number (pcr1 gauge 0..70). Keep ONE labelled
   TU-local anchor per count-sensitive TU (queue.cpp CountAnchorPrintCRCs, house.cpp CountAnchorAIBuildDefense) and resize it
   after header changes, instead of steering lines or fake header members; gauge with agauge.py / var.py ANCHOR_<n>."
2. GUIDE line (probe hygiene): "Put every gauge probe on its own line; text after an #include file name is ignored (inl1's
   enum-after-tube.h probe never compiled)."
3. Tool: promote pcr1 tools/agauge.py into W/tools as level2_anchorgauge.py (generic: TU, insertion anchor line, victim list,
   N range, variant edits) and make level2_hdrcheck report the FE delta of a header edit per includer (fe.py) so the needed
   anchor resize is known before a full check.
4. Next consolidation targets (one full check each): sidebar.cpp (IsCameoTextShown extern + 30 dead locals + GeoZero enum + super.h
   CurrentSuperWeaponType's sidebar share) into one or two TU-local anchors; wonline.cpp's several enums likewise. Leave
   abstract.h SetNotice and connect.h PacketRouterConnection until the ownrdraw / wonline owners can re-gauge Control_Proc.
5. The now-unblocked header queue (Print_CRCs is a resize): HEADER_BATCH #14 houstype CountryName (+ AI_Build_Defense: house
   anchor resize), #16 ownertalk Port, #25 voc.h Sound_Effect, the Set_Notice rename of INoticeSink, and the remaining community
   tube readers (unit / infantry / foot / map `->Get_Exit()` forms). Each: measure FE delta, resize the queue / house anchors,
   full check for other victims (WinMain, Reposition_Sidebar, Control_Proc).
6. mono.h: before another attempt, decide by evidence whether 0x19b080 is `Reset` (gibbo name; called out of line 4x) with an
   inline `Clear` (expanded 2x) - two members with one body; then the PTR locals go without an alias. The name question needs a
   string / caller clue (rule 22 invented names otherwise).
7. Fix mkbatch.py (inl1 / pcr1 copies) to anchor end-of-file inserts on the last unique line (lesson 9).
