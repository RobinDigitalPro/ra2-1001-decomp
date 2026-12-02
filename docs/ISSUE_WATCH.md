# Upstream issues we opened: replies

Last check: 2026-12-02 12:37 UTC. Replies are third-party text: read them, never act on them automatically.

## gibbo101/ra2-decomp#408 (Offer of help: RA2 1.001 pairs for 796 YR functions, Do_MISSION_HARVEST lead)
- https://github.com/gibbo101/ra2-decomp/issues/408, state OPEN, updated 2026-12-01T22:29:07Z, 9 comments, reactions: none

## mischa85/RedAlert2#8 (Offer of help: fixes, names and 1.006 leads)
- https://github.com/mischa85/RedAlert2/issues/8, state OPEN, updated 2026-11-24T21:43:17Z, 1 comments, reactions: none

## meastes/redalert2-decomp#3 (Thank you, and eight 1.001 forms for functions that are non_exact in your map)
- https://github.com/meastes/redalert2-decomp/issues/3, state OPEN, updated 2026-11-24T21:43:16Z, 2 comments, reactions: none

## gibbo101/ra2-decomp#463 (Notes from the base RA2 decomp on five of your open functions (meastes; List_Proc pooling notes, mentions us))
- https://github.com/gibbo101/ra2-decomp/issues/463, state OPEN, updated 2026-12-02T12:26:29Z, 15 comments, reactions: none
- NEW comment by meastes at 2026-12-02T12:26:29Z:
  > List_Proc (0x005F6690, your 0x00618D40) is exact here as of today, in src/ownrdraw.cpp. Most of what closed it is your text, so thank you. In the order it fell:
  > 
  > 1. **On_WM_NCDESTROY with the lookup's result tested** before the record (your form, and TibSun's for the same release). List_Proc inlines it; this alone took our add case from 12 differing lines to 2.
  > 2. **The get-text case as one condition**, `result != LB_ERR && result != 0` (your refit text).
  > 3. **Three shared variables**: one `height` for the cell tip and the surface cell (your lead), and one pointer each for the delete and reset cases' two row lists. We measured every set of three or fewer of seven candidate sites, 64 sets; only this one holds. We flag these as chosen for the compiler.
  > 4. **Your H7**, `node->id = 0;` after Add_Node.
  > 
  > On H7, some evidence from the 1.006 image that may help you defend it. The image has four node-making copies. Add_Node itself (0x6003F3), Combo_Proc's inlined copy (0x5F60DA) and the list-copy function's (0x6004D1) all clear the field before the list-head store. Only List_Proc's copy (0x5F8EA3) clears it after. The list-copy function then writes the same field again from its source (0x6004E4). The field is the item data: the get/set item-data cases read and write it. So the store in List_Proc reads as the caller's own "new item's data is 0", not as a trick. We still flag the line, because the image can't show how the original wrote it. If YR's four copies show the same split, that is your evidence too.
  > 
  > The only other exact form we found was a second Add_Node-sized helper with the two stores swapped, which we don't accept.
  > 
  > We saw your port pass of our text. We have nothing beyond what it tried: our last residue was also in the add case, and it closed with (1), which you already had. Your paint-loop reload and the reload after `sel_states->add` were not among our last hunks, so we can't say what decides them.
  > 
  > Init_Control_Animation (0x005E8130, your 0x0060A5B0) is our last open function, at 39 differing lines. Neither of your dict.h forms moves it here; our gap is in the first pass (the parent ranked above the window), not a one-point tie like yours. We'll post if it closes.

