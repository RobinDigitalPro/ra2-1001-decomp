# virt1 lessons learned (2026-12-02)

1. **Unify a split class on the side with fewer uses, not on the side the brief names.** The m85 TibSun names (Detach, Owner,
   Fetch_Heap_ID, Is_Inactive, On_Ground, In_Air, As_Coord, Fetch_RTTI, ...) appear about 900 times in 98 m85 files and in 150+
   claimed overrides (51 Detach, 60 Fetch_RTTI, 71 Fetch_Object_Size); the ra2 provisional names (Pointer_Expired,
   Owner_House_Index, Array_Index, Kind_Of, ...) appear 37 + 61 times in 14 ra2 files with 29 claims. Neither set is proven 1.001
   (no virtual names in GAME.EXE; ra2 ABSTRACT.H says "names are provisional"). Renaming the ra2 view to the m85 decorations
   touched no m85 header (no count risk in the m85 canaries) and every step was count-neutral (full check 17,884 each time). A
   one-for-one m85 rename was impossible anyway for one slot: m85 ObjectClass already has its own `Target_Coord` virtual, so
   AbstractClass::As_Coord -> Target_Coord would have turned it into an override and shifted the vtable.
2. **VC6 accepts an incomplete enum declaration** (`enum HousesType;`, `enum RTTIType;`, `enum TheaterType;`) and decorates it as
   `W4HousesType@@`; calls returning it, comparisons with ints and `(RTTIType)0x39` casts compile without the definition. This
   gives a ra2 stub header the m85 decoration without pulling in m85 defines.h. In this tree the three declarations were
   count-neutral in all 18 ABSTRACT.H / ABSTYPE.H includers (full check).
3. **Header inline virtual vs out-of-line twin (W59 applies to renames too).** When the m85 side defines the slot body inline in its
   header (super.h Fetch_RTTI / Fetch_Object_Size, abstype.h Init_Theater, msengine.h Do_Custom_Draw, surface.h / xsurface.h /
   bsurface.h inlines), the renamed ra2 claim must be `inline` as well (both copies pick-any COMDATs); otherwise LNK2005. When
   the m85 side is out of line (abstract.cpp, super.cpp Detach, xsurface.cpp stubs), the m85 twin must leave in the same step.
   The codetwin audit then shows the inline pairs as EXEC_XTU low (same bytes, the linker keeps the m85 copy): benign.
4. **Removing in-class inline overrides is count-type, and the delta is not 2 per declaration.** Taking the six BuildingClass
   overrides (Is_In_Team ... Draw_Action_Line, one-line inline bodies) out of building.h moved every Print_CRCs local by -25 (fe
   trace), i.e. about 4 C1 numbers per inline override, and broke Print_CRCs, Spread_Units_Around_Cell, SelectClass::Action,
   Reposition_Sidebar and WinMain (+84 symbol conflicts). A same-place `enum CountAnchorVirt1 { 24 enumerators };` (25 numbers:
   tag + one per enumerator) gives delta 0 for all 244 Print_CRCs locals and the full check is exact again. Measure the delta
   with fe.py first, then size the anchor; an enum with N-1 enumerators supplies N numbers.
5. **Name equality is not execution: check the linker's pick, not only the slot name.** A slot whose name resolves through a
   level2_symbols key to the right RVA still runs whatever body the linker took for that name. vtgap.py now reports such slots as
   KEYED. Conversely, the reach tool (W56) follows references inside each object, so it marks the m85 mpcoop.cpp twins
   (vt_entry_04, ...) REACHED_FROM_CLAIM via mpcoop.obj's own `??_7MPCooperative` copy, although the linker keeps the ra2
   MPCoop.cpp copy (game.map) whose slots already name the claims. Before fixing a "virtual_slot" row, look up which object's
   `??_7` the map keeps.
6. **`??_E` vs `??_G` in vtables is not a gap.** 844 link-level slots name `??_E<Class>` where retail holds the claimed `??_G`;
   VC6 places both symbols at one address (game.map), so they are excluded from slot statistics.
7. **`sed -i` in Git Bash rewrites CRLF files as LF.** It changed m85 abstract.cpp's line endings (content and compile result
   unchanged); the batch builder caught it as a replay mismatch. Edit CRLF files with a byte-preserving script.
8. **A pure line deletion needs a context line in an edits.json pair.** Replacing the text of deleted lines by "" leaves their line
   separators behind; mkbatch2.py now always takes at least one context line for pure inserts / deletes and applies hunks last
   first so later context is already the new text.
9. **The owner rule decides the direction per class, not per batch.** For AbstractClass / Surface the m85 side owns the emitted
   vtables, so the ra2 views moved; for MultiplayerGameMode the claimed constructor (owner) is ra2 Multiplayer.cpp and all five
   ra2 views already agreed on Fill_Combo / Virtual_17 / Assign_Start_Positions(bool) / Create_Teams(DVC &), so the m85 header
   moved instead (one-for-one, including the char -> bool and pointer -> reference parameter changes: count-neutral, full check
   exact, scenario.cpp's virtual call unchanged). A slot whose views disagree on the parameter list (slot 15) is a separate
   decision, not a rename.
