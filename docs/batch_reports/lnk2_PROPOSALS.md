# lnk2 proposals (2026-12-02)

1. **imgcheck: classify the 55 remaining header-constant rows by their real cause (tools batch).** Before the HEADER_CONSTS
   name test, run the end-pointer / negative-index / end-member proofs on the COLLIDING edge: when every partner of the
   ambiguous pairing is another object's `S + k` with k >= S's COFF extent (exact end, or end + alignment padding before an
   8-byte-aligned double) or an indexed `S - k`, and the constant itself is defined in the claim's own object, the claim is
   `equivalent_end_pointer` (or a new `equivalent_owner_copy_placement`) rather than `equivalent_header_constant`. lnk2's
   `tools/hcproof.py` already computes defined_in_claim_object, the inline addend and the extent per edge; its result for the
   lnk2 link is result/evidence/hcproof_lnk2.json. Then `equivalent_header_constant` would mean only "a second copy the
   source could still remove", which is what the class name promises.
2. **BlitTransLucent50<unsigned short> (last BLIT_INSTANCES line, 2 rows / 48 B).** Give m85 blitblit.h the TibSun
   optimize-off BlitForward specialization (the text BLIT_INSTANCES.cpp lines 57-90 carry) so convert.cpp emits the claimed
   0x86e60 body itself; then the line goes and the claim moves like the ten RLE Blit claims. Header change: canaries + full
   check (W61 sign measurement). Same pattern for xsurface `BlitTrans<unsigned char>` (tmpl1 PROPOSALS 2).
3. **Stub-address census.** Two more `?DebugString@@YAXPBDZZ` claims (0x24f0d0 saveload.cpp, 0x312360 vqa.cpp) and
   `DebugStringNoPrefix` 0x96240 have no claimed referrer at all (rtrefs: no claim relocation reaches 0x24f0d0 / 0x312360).
   They are probably further atexit stubs whose `push` sits in a not yet claimed or near-equal body; rerun
   `tools/rtrefs.py` once those bodies are claimed and rename like 0x284d0 / 0x13ea60 / 0x261230.
4. **AbstractClass::Is_Techno for ra2 UICmnds.cpp (2 rows / 864 B + 1 fold row).** m85 uicmnds Select_All_Combatants /
   Group_Is_Selection exist only to emit the claimed COMDAT 0x2ed710. The ra2 AbstractClass (ABSTRACT.H) has no flag field
   and no Is_Techno; a header batch that gives it the m85 inline member (10 ra2 includers: measure with fe.py, W73 balance in
   the same header) would let UICmnds.cpp emit the COMDAT, drop its free Is_Techno twin and both m85 bodies.
5. **Play_Sound in ra2 WDTSel.cpp (folded twin of Play_SFX).** Renaming the declaration and calls to Play_SFX and removing the
   in-TU definition changes Enter_Map / Leave_Map from byte 0 (evidence: work/bak, tchk report 2026-12-02T141909Z): find why
   (EH / inline knowledge of a visible definition) before the end-phase re-gauge.
6. **LinkGlobals generator guard.** Both removed second entities came from LinkGlobals.cpp storage stubs at an address that a
   claimed `_$E` initialiser of another TU writes. When regenerating LinkGlobals.cpp, skip a name whose retail address is the
   write target of a claimed initialiser (the module's own static copy owns it) and report it as a source reference to fix.
