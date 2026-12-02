# lp16 LESSONS_LEARNED (List_Proc 0x1ee640, meastes port)

1. Port the whole community function before testing its closing forms one at a time. On P's tuned text the four meastes forms were
   worth at most -10 (h+rl+h7: 74 -> 64) and the decisive one (On_WM_NCDESTROY in TibSun's shape) was +49..+443 alone, because P's
   STEERING-COUNT lines were calibrated against P's own shape. The whole meastes text with five 1.001 adaptations went to isd2 18, code
   exactly 0x3730, tables 36/36, calldiff 0 at the first compile; the `wide` web residue (GUIDE W70/W71, "no local shape") vanished.
   A residue that is "global" for one text can be absent in another text: W71's conclusion held for P's text, not for the function.
2. The meastes ncd form fixes our add case too: with only ncdk on P the insert case went 12 -> 2 isd2 lines (the `wide` web), but the
   get-text and 0x4e8 cases (P's steering there) rose. Read per-handler tables (hand.py) for a form that loses overall.
3. 1.001 vs 1.006 List_Proc differences found by the port (all small): no record null check; LB_SETSEL clamps the index and grows
   the list to index+1 (1.006: to the count); no IsAlternateColors store for the new scroll bar; Restore_Child inlined. Everything else
   in meastes' text (case order included) compiles to 1.001's layout.
4. H7 has the same evidence in 1.001: List_Proc's inlined Add_Node clears +4 after the head store (0x1f0e10), Combo_Proc's copy
   (0x1ee09e) and Add_Node 0x1f8070 before. Worth 2 isd2 lines on P and on the port.
5. meastes' compiler-chosen shared variables are calibrated to 1.006's counts: in 1.001 the shared row-list pointers cost 8 lines; the
   two-pointer form (TibSun's naming) is better. The shared height still helps (-8) but costs exact code length (+4 B). Re-derive
   count choices per binary; do not port them as facts.
6. Many spellings are object-identical in 8168 (initialised-copy vs reference arguments, Control_Record vs Get_Record, the function-level
   index vs a case-local index in SETTOPINDEX/SETSEL/SETCURSEL, the relative local, int vs LRESULT position, the bottom operand order):
   consistent with L76/W70. The levers that moved the remaining count-type ties were the number of named locals in the row-list cases,
   the named top local, the paint-loop index, and removing the GETSELITEMS / cell-tip locals (the latter two worse).
