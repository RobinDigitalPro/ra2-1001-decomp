# lnk3 proposals (2026-12-02)

1. **Chain detector in level2_codetwin_audit.py.** Report EXEC_TWIN rows whose linked twin is claimed at another RVA
   (`def_claimed_at`) as one CHAIN group with the proposed rotation (slot -> body per vtable), and flag claimed names with two
   RVAs whose second RVA lies inside another TU's address run. It would have found the VectorCursor rotation directly.
2. **ra2 WDTSel `??_G rc_ptr<Territory>` (48 B, unreached).** The ra2 half of the split wdtsel module emits the scalar
   deleting dtor because it constructs rc_ptr<Territory> inline but never deletes an array; the m85 half's `??_E` (claim
   0x320500) wins the weak external. It disappears only when the split module is merged (one TU, as 1.001) - add it to the
   wdtsel merge item; no source trick in the ra2 half is natural.
3. **LinkExtras `~GenericNode` / `~GenericList` (224 B, unreached in the folded link).** Either (a) give the seven ra2 stub
   classes (coopcamp, MPCoop, Multiplayer, Restate, SendFile, WDTSel, WOLPersonaInformation) the m85 listnode.h inline
   destructors (Unlink / Next / Is_Valid stubs), measured per TU with fe.py, so their `??_G` copies stop referencing
   out-of-line dtors; or (b) let finallink's --pickfix-drop also drop a LinkExtras closure body whose every referrer was
   dropped. (b) is a tool change in W/tools and touches no game code.
4. **Inventory of .rdata (-7,152 B) and .data (-8,064 B).** List retail data ranges that no claim / symbol / startup entry
   binds and that our image lacks (or pools differently): a `level2_datamap`-style pass over level2_symbols + imgcheck
   bindings vs GAME.EXE section extents. Not an execution question (every read entity resolves), but it closes the PE picture.
5. **Is_Techno name.** The 0x2ed710 claim now carries the ra2 stand-in decoration `Is_Techno(ObjectClass const *)`; the
   probable 1.001 entity is the inline `AbstractClass::Is_Techno() const` (m85 abstract.h). When ra2 ABSTRACT.H gets the
   flag field (header batch, lnk2 PROPOSALS 4), switch UICmnds.cpp to the member and rename the claim.
