# mp1 lessons learned (2026-12-02)

1. **A slot whose views disagree on the parameter list is settled by the claimed callers, not by the base body.** The claimed base
   body (Fill_List_Box 0x1b3ff0) only reads the list and passes each element through as LPARAM, so `DynamicVectorClass<int> const &`
   and `DynamicVectorClass<MultiMission const *> *` give identical bytes; the claimed override (0x1a1810) and the claimed netshare
   callers (`&maps`) fix the pointer form. Keep the owner's name, take the callers' parameters: 2 claim renames, no body change
   elsewhere, count-neutral (the extra DVC<MultiMission const *> instantiation in ra2 Multiplayer.cpp moved no claim).
2. **A one-for-one virtual rename across the whole hierarchy is cheap when every view is edited in the same step.** vt_entry_24 /
   64 / 80 -> Request_Refresh / Decode_Campaign_Option / Player_Limit touched 15 + 9 + 10 identifiers in 11 files (m85 headers, callers,
   6 ra2 views) and 3 base COMDAT claims in mpfreeforall.cpp: fe delta 0 in house.cpp and wonline.cpp, full check exact. No overload
   pair existed for the old names inside the hierarchy (W61 risk checked by grep before choosing names).
3. **Unreferenced initialised file statics are still emitted by VC6** (`static int SentCredits = -1;` appears in netshare.obj
   and links as a second entity at the retail address), while unreferenced UNinitialised ones are not (SentScenarioFile[14] has no
   symbol). Only the first kind are W26 data twins; check the object, not the source.
4. **imgcheck's same-module end-pointer rule needs a public for the referenced symbol.** Function-local statics (`_?_sound_names@...`)
   are not in game.map, so `_who_obj` returns None and the row stays reloc_unmapped even when every colliding object is in one
   module. Moving the neighbour (g_NewLangFilter) into the module was necessary, not sufficient.
5. **Never start an audit tool without arguments to read its usage.** level2_codetwin_audit.py has no --help guard and ran on its
   defaults (canonical report, P tree, canonical output file). Read the docstring with sed / head instead.
6. **Removing out-of-line twins can drop COMDAT instances only they used** (mpcoop.obj lost `VectorClass<Cell>::operator==` and its
   `??_7` with Assign_Start_Positions' by-value DVC<Cell>); the whole-object gate lists them under onlyA - harmless when other objects
   still provide them (link LNK2001 0).
