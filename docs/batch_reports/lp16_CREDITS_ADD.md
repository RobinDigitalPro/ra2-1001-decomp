# CREDITS_ADD (lp16, for P/docs/level2/SOURCES_CREDITS.md)

- meastes/redalert2-decomp @90107a38 (GPL-3.0-or-later), src/ownrdraw.cpp: OwnerDraw::List_Proc 0x5F6690 (exact in RA2 1.006 on
  2026-12-02) and its inline On_WM_NCDESTROY (0x5FF380 form, TibSun's WM_NCDESTROY surface release with the lookup's result tested
  first) adopted as the text of OUR List_Proc 0x1ee640 (lp16 final.cpp), adapted for 1.001 (no record null check, 1.001 LB_SETSEL
  growth, no IsAlternateColors store, Restore_Child inlined, two row-list pointers, LB_GETITEMRECT top local). Their four closing
  forms (gibbo101/ra2-decomp#463 comment of 2026-12-02) were tested one by one on our previous text (TRIED.md).
- gibbo101/ra2-decomp @22815c9 (GPL-3.0-or-later): the Yuri's Revenge ListBoxHandler text that most of meastes' List_Proc comes from
  (their statement), the one-condition get-text test and H7 (`node->id = 0;` after Add_Node); evidence for H7 in 1.001 recorded by lp16
  (inlined copy at 0x1f0e10 clears +4 after the head store; Combo_Proc's copy 0x1ee09e and Add_Node 0x1f8070 clear it before).
- Thank-you note for later (only with the user's go-ahead): the full port of meastes' List_Proc moved our 1.001 List_Proc from isd2 74
  to 10 (code size from 0x3738 to 0x3734; tables 29/36 -> 36/36) without any of our earlier STEERING / STEERING-COUNT lines.
