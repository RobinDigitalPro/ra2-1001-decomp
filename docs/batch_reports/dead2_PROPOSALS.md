# dead2 proposals (2026-12-02)

1. **AbstractClass / TechnoClass / SuperClass / Surface virtual-name unification (largest "reached" extra group).** The 42
   `virtual_slot` rows (2,736 B) are reached only from vtables. For AbstractClass the retail vtable 0x785dd8 (rtti_catalog)
   holds the CLAIMED 1.001 names (Pointer_Expired 0x10220, Owner_House_Index 0x10230, Owner_House 0x10240, Array_Index 0x10250,
   Is_Dead 0x101e0, Is_On_Floor 0x102c0, Is_In_Air 0x102d0, Target_Coord 0x102e0, ...), while m85 abstract.h still declares the
   TibSun / 1.006 names (Detach, Owner, Owner_HouseClass, Fetch_Heap_ID, Is_Inactive, On_Ground, In_Air, As_Coord,
   Unknown_Virtual_0, Set_Notice). The 71 vtables emitted by m85 TUs therefore point at the unclaimed m85 abstract.cpp twins
   instead of the claimed bodies: the slots run twin code, not the claim. Fix as its own header batch: rename the m85 virtuals
   to the 1.001 names (one owner per body), canaries, FULL check (W61: a rename can shift the C1 symbol counter; measure the
   sign with fe.py), wonline / OnChannelJoin / OnGameStart re-gauge, then the twins leave. Same pattern for TechnoClass (6 inline
   virtuals), SuperClass (3), MPCooperative / MultiplayerGameMode (12), BSurface / XSurface / Surface (9), MSEngine (1).
2. **Link-step folding of the `twin_of_claim` template copies (21 rows, 1,664 B).** A claimed caller's call to e.g.
   `IndexClass<int,INIEntry*>::Add_Index` is bound by the check to 0x510150, which is claimed as
   `IndexClass<int,CommandClass const*>::Add_Index` (name_conflicts class icf_fold). Retail has one body there; our link has
   both. Rule 22 allows a link-step treatment: finallink could alias the twin name to the claimed symbol when the masked
   bytes AND relocation targets are identical (comdat_signature), so one body is linked and the claim's call lands on the
   claimed body. Tool owner work (W/tools), not an agent source edit.
3. **Drop unreferenced pickfix-localised copies at link time (70 rows, 5,536 B).** `--pickfix` localises a differing pick-any
   copy (`localize definition in private object`) even when no code of its object references it (captured_refs 0 for 40 of
   the 69 plan rows); NOREF then keeps it in .text. Retiring copies with captured_refs == 0 instead of localising them removes
   them without a source change (non-game, rule 22). The ones with captured refs need a source fix (the TU's class view differs
   from the claimed TU's: e.g. ??_GBitText 32 B vs claimed 80 B: BitText.cpp sees a trivial destructor).
4. **Claimless linked TUs: add to the link exclusion when only data remains.** After dead2, bench, bfiofile, bullettype,
   combuf, firewall, gamedlg, link, mplayer, netdlg, pkstraw, skirmish, terrtype and textbtn hold no linked code. They are
   still linked (tree_cc) for their data / globals; a per-TU check of what they still define (and whether a claimed TU
   already defines it) would let link_exclude.json drop them like connect.cpp / control.cpp.
5. **Merge-leftover sweep.** level2_symbols entries noted `merge1: old name of the claim moved to ...` whose old-name body is
   still compiled in the ra2 TU are always W26 twins (WDTTerr / WDTSel / NetDlg found here). A small script listing every
   `merge*` note whose old symbol is still defined in a linked object would catch the rest in one pass.
