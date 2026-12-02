# ow1 REMATCH / DEFERRED additions (2026-12-02, no source change)

- OwnerDraw::List_Proc 0x1ee640 (agent ow1): still 14,490 / 14,526. Residue A (+0x831, 10 B) = commutative rank sort #271
  (-height local ID 1196 above -item_rect.top ID 1046; 1.001 needs top first); residue B (+0x251d, 26 B) = sorts #1599-#1645
  (SETCELL i*24, local IDs 2040/2042, above the Vector_ load). The shared function-level height (meastes form) closes A and B
  but opens the clear-loop sorts #3385/#3414 (+0x1224, +0x12b5; Vector_ load hash from a cls-16 inline-formal ID, +4 B code).
  8-10 dead initialised locals close B only (14,516 B, isd2 8; HELD in agents/ow1/result/held, fragile K response).
  Count-type, end phase; needs an anchor that adds one cls-16/temp entry before the clear loops in the shared-height text.
- OwnerDraw::Init_Control_Animation 0x1e04d0 (agent ow1): still 96 B; R22 first-pass priority gap (ica1), not an ID tie:
  one dead local is flat (96 B), 8/27 move the inline budget. No count-anchor route.
