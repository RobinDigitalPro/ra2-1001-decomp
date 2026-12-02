# virt1 proposals (2026-12-02)

1. **MultiplayerGameMode slot 15 (the last source-side slot gap: FreeForAll vtable).** virt1 step 8 / 9 gave m85
   multiplayer.h the owner's names for slots 14 / 17 / 27 / 40 (Fill_Combo, Virtual_17, Assign_Start_Positions(bool),
   Create_Teams(DVC &); count-neutral, full check exact). Slot 15 stays: FreeForAll's vtable names
   `DrawTeamDropdown(HWND, DVC<MultiMission const *> *, MultiMission const *)` (m85 multiplayer.cpp twin, byte-identical: codetwin
   "low"), while the claimed base body is ra2 Multiplayer.cpp `Fill_List_Box(HWND, DVC<int> const &, int)` 0x1b3ff0. The views
   disagree on the parameters: ra2 MPCoop.cpp and the claimed m85 MPCooperative override 0x1a1810 use the DrawTeamDropdown form,
   and the claimed m85 netshare.cpp callers pass `&maps` (DVC<MultiMission const *>). One name per slot needs one parameter
   list for base, override and callers: test in a scratch tree whether ra2 Multiplayer.cpp's Fill_List_Box body stays exact as
   `DrawTeamDropdown(HWND, DynamicVectorClass<MultiMission const *> *, MultiMission const *)` (pointer instead of const
   reference, pointer elements instead of int: both 4 bytes, the body only reads and passes the elements), then rename the ra2
   views (MPBattle, MPLayer, MPObserver, Multiplayer, TU_5A7F90 / TU_5A8D20 stubs) and remove the m85 multiplayer.cpp twin.
2. **Drop the unexecuted m85 mpcoop.cpp twins (vt_entry_04 / 08 / 24 / 80, IsAIAllowed, vt_entry_64 576 B,
   Assign_Start_Positions (was StartingPositionsToHouseBaseCells) 224 B; 880 B).** The kept `??_7MPCooperative` is the ra2 MPCoop.cpp copy (game.map), whose
   slots name the claims; the m85 bodies are linked only because mpcoop.obj's discarded vtable copy names them. Removing them
   needs the m85 mpcoop.h declarations renamed to the claimed ra2 decorations (or the ra2 placeholder names Slot01 / Slot02 /
   Slot11 / Slot25 / Slot27 / Slot32 / Slot39 renamed to the owner's m85 names together with the ra2 base stubs) - part of the
   MP family batch above.
3. **Tool: reach should follow the linker's COMDAT pick.** level2_reach.py marks bodies reachable through a `??_7` copy that the
   linker discarded (path `ctor|o00267 -> ??_7MPCooperative|o00267`, while game.map keeps o00103's copy). Resolving each
   relocation through the map's kept definition would turn 7 "virtual_slot REACHED_FROM_CLAIM" rows into UNREACHED and make the
   virtual_slot inventory exact. Add tools/vtgap.py (link level, `--map`) to W/tools/level2_link/scripts as the slot-level proof
   for vtable renames (it reports agree / GAP / KEYED per kept vtable slot).
4. **Link-step folding for the template icf slots (16 of the 21 remaining slot gaps).** RLEBlit*::Blit (10, m85 convert.cpp vs ra2
   BLIT_INSTANCES.cpp parameter decorations), VectorCursor ++ / -- (2), VectorClass<ScoutStruct>::GetItem (2, the endC GetItem
   fold) and VectorClass<MSSfxEntry *>::GetItem vs ra2 VECTOR.H's Fetch (2): dead2 PROPOSALS 2 (alias the twin name to the claim
   when masked bytes and relocation targets are identical) covers them without source edits.
5. **Readable names for two placeholder slots kept from the owner.** Surface slot 26 keeps the m85 placeholder `entry_64(Point2D)`
   (ra2 called it Can_Blit(int, int)); MultiplayerGameMode / MPCooperative still carry vt_entry_* / Slot* placeholders. Rename them
   (rule 22 invented names) in one place once the owner header can take a count-checked one-for-one rename; wwmouse.cpp is the
   only m85 caller of entry_64.
6. **Integration of the UICmnds template.** UICmnds.cpp changes outside the generated slot blocks (Owner_HouseClass / Owner /
   Fetch_RTTI calls): after applying the batch run `python -I W/analysis/level2/uicmnds/sync_tmpl.py` and `build.py --check`
   (must say equal).
