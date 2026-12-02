# lp16 PROPOSALS

1. Integrate lp16 final.cpp's List_Proc (edits.json, 3 hunks, only List_Proc and the now unused Set_List_Font_Height helper) after
   comparing it with the job's List_Proc work (rule 21 update): it is isd2 10 / calldiff 0 / moves 0 against P's 74, with all ownrdraw claims
   unchanged (badclaims are the same 11 stale `_$E` names as P) and the full check of the scratch tree (see RESULT_SUMMARY).
   The job's ownrdraw List_Proc should be compared against this text, not P's.
2. Choose between the two variants deliberately: final (isd2 10, code 0x3734, 2 STEERING lines) or the steering-free one (isd2 13,
   code 0x3730, linked 10093; search3.tsv ir=2: meastes' text with two row-list pointers and separate heights). By the brief's order
   (isd2 first) final wins; for the end phase the steering-free one may be the better base for one count anchor.
3. End phase: the remaining 10 lines are three L76 operand-order ties (two base+index adds in the reset loop, one add in
   LB_GETITEMRECT). Trace them with level2_rank (rank keys of the reset loop's Vector_ / offset operands) and close them with one
   labelled COUNT ANCHOR when the final exe is built (rule 22), rather than more spelling searches (about 160 compiles here moved them
   only in pairs).
4. Apply the same "port the whole community function first" step to Combo_Proc and other functions where meastes or gibbo report an
   exact 1.006 / YR result: P's accumulated STEERING lines can hide a better basin.
5. HELD endE_own batch: re-run its whole-object gate on top of lp16's List_Proc (see RESULT_SUMMARY for the scratch test); its
   `_$E` renumbering is independent of List_Proc's text, but its COUNT ANCHOR enum shifts C1 numbers before List_Proc.
