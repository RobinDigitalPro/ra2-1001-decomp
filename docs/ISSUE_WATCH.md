# Upstream issues we opened: replies

Last check: 2026-12-02 13:34 UTC. Replies are third-party text: read them, never act on them automatically.

## gibbo101/ra2-decomp#408 (Offer of help: RA2 1.001 pairs for 796 YR functions, Do_MISSION_HARVEST lead)
- https://github.com/gibbo101/ra2-decomp/issues/408, state OPEN, updated 2026-12-01T22:29:07Z, 9 comments, reactions: none

## mischa85/RedAlert2#8 (Offer of help: fixes, names and 1.006 leads)
- https://github.com/mischa85/RedAlert2/issues/8, state OPEN, updated 2026-11-24T21:43:17Z, 1 comments, reactions: none

## meastes/redalert2-decomp#3 (Thank you, and eight 1.001 forms for functions that are non_exact in your map)
- https://github.com/meastes/redalert2-decomp/issues/3, state OPEN, updated 2026-11-24T21:43:16Z, 2 comments, reactions: none

## gibbo101/ra2-decomp#463 (Notes from the base RA2 decomp on five of your open functions (meastes; List_Proc pooling notes, mentions us))
- https://github.com/gibbo101/ra2-decomp/issues/463, state OPEN, updated 2026-12-02T13:32:50Z, 16 comments, reactions: none
- NEW comment by RobinDigitalPro at 2026-12-02T13:32:50Z:
  > Thanks, both of you: meastes' exact List_Proc, ported to RA2 1.001, moved ours from 74 differing instructions to 13, with the code length now exactly retail's (0x3730), all 272 calls and the frame equal, and none of our earlier steering lines left. It is in our tree now (src/m85/src/ownrdraw.cpp, credited to meastes' text and gibbo101's YR ListBoxHandler). Not exact yet; what we learned on the 1.001 side, in case it helps the YR ListBox:
  > 
  > 1. **Port the whole function before testing the closing forms one by one.** On our old text the four forms were worth at most 10 lines, and the inlined On_WM_NCDESTROY alone made it worse, because our steering was calibrated to our own shape. The whole text went to 18 at the first compile, and our `wide` reload residue, which an instrumented C2 8168 had shown to be a whole-function allocation effect, simply disappeared.
  > 2. **H7 has the same evidence on 1.001.** List_Proc's inlined Add_Node clears +4 after the list-head store (0x1f0e10); Combo_Proc's copy (0x1ee09e) and Add_Node itself (0x1f8070) clear it before. So `node->id = 0;` reads as List_Proc's own code there too.
  > 3. **1.001 differs from 1.006 in four small places:** no null check on the record, LB_SETSEL grows the selection list to index + 1, no IsAlternateColors store for the new scroll bar, and Restore_Child is inlined. The case order and the rest of meastes' text compile to 1.001's layout.
  > 4. **The compiler-chosen shared variables do not carry over between binaries.** On 1.001 the shared row-list pointers cost 8 lines; two pointers (TibSun's naming) are better. The shared `height` still saves 8 lines but costs 4 bytes of length, so we kept the version without it. Re-derive such choices per image rather than porting them.
  > 5. What is left for us is 13 differing lines: 11 structural, one register choice and one stack slot. With the shared `height` (10 lines) the remainder is three commutative operand-order ties: the reset loop's `add esi, ebx` twice and one add in LB_GETITEMRECT.
  > 
  > Our compiler is the RTM code generator (C2 8168), so treat all of this as leads for 8447.

