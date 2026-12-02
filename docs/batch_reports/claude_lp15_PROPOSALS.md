# lp15 proposals

1. Keep P's List_Proc (isd2 74, 0x3738). Record the `wide` web as split-type with two named causes (RESULT_SUMMARY items 2-3):
   the GetWindowLongA import-pointer piece #288 whose region reaches the insert/get-text cases, and index#318's pop. Add one
   GUIDE line: "an import-pointer piece can be the first cutter of a local web; check its RELOADs and region (List_Proc wide)".
2. Next study (C2 read-only, c2study style): trace the REGION growth of `__imp__GetWindowLongA@8` piece #288 block by block
   (which block joined through which predecessor, gibbo's 8447 model: jump predecessors first, fall-through last, a block joins
   its first predecessor's region while a candidate register stays free). Questions: (a) through which predecessor do the
   0x4c7/0x4cc entry blocks (0x26af/0x26b7) and the get-text entry (0x2caf) join the region that starts at the dispatch
   reload (0x272) or at the WM_PAINT reload (0x1bf1); (b) what would stop it there. 1.001 has the same two reloads in the same
   bytes, so the region boundary is invisible in the image and must be inferred; the answer tells whether a natural source
   shape (case-group order, a fall-through, the post-switch GetWindowLongA's position) can move it.
3. In parallel, the second condition: index#318's pop must not cut `wide`. With the GetWindowLongA cut removed (diagnostics
   d_norbd / d_nopaintgwl) index no longer cuts it either, so test natural forms only on top of a fix for item 2; do not search
   index forms alone again (lp10/lp12/lp15: none works alone).
4. Tool proposal (owner decision, W/tools not touched): give level2_ilsplit `variants` a `--want-marker` option that derives
   the want lines per variant from text markers (as lp15/sv.py does) and let it print the byte measure from the observation
   object, so one build answers both questions.
5. Do not reopen these shapes: the 30 natural shapes and 5 pairs of TRIED.md (incl. meastes' nostr / position / `done:` forms,
   the function-level index, gibbo's strlen-first arm, the get-text meastes forms).
