# dead2 REMATCH / DEFERRED additions (2026-12-02)

- W26 removals (no rematch needed): see RESULT_SUMMARY / batch_all/removed.json. Labels `// level-2 1.001: REMOVED <name> -
  dead2: ...`; line counts kept (`#line` directives and `__LINE__` users unchanged).
- DEFERRED_TO_END (count-type, inline budget): src/ra2/WDTSel.cpp merge-leftover twins Selection::Enter_Back (0x323ff0 =
  claim On_Cancel_Enter, m85 wdtsel.cpp), Leave_Back (0x324100 = On_Cancel_Leave), Show_Description (0x324af0 =
  Set_Long_Description), Select_At (0x323210 = Select_Territory_At), 608 B together. Removing Enter_Back / Leave_Back /
  Show_Description makes Choose_Territory inline Map::Find_Territory, and the claimed out-of-line COMDAT
  Map::Find_Territory 0x324e70 is no longer emitted (symbol_missing). Remove with the final-exe gauge, or give Find_Territory
  another natural out-of-line user first.
- Kept with WDTSel: src/ra2/WDTTerr.cpp Territory::Set_State (0x725b70 = claim Set_Owner_State) and Set_Pending (0x725d50 =
  claim Set_Target_Anim): the kept unclaimed WDTSel bodies call them (the first link gave LNK2001 x2 from WDTSel.obj). They go
  together with the WDTSel twins.
- Kept, a claim calls it: src/ra2/WDTSel.cpp Selection::Play_Sound (twin of claim Play_SFX 0x324a50; claimed Enter_Map /
  Leave_Map call it and their calls bind to 0x724a50). Removing it needs those two callers to call Play_SFX (a W29 rename
  in WDTSel, then a re-gauge), not a deletion.
- Kept from dead1 (unchanged): wonline.cpp unreached bodies (count-type), BitFont::Missing_Char, netshare Set_Slot_Country,
  uicmnds Select_All_Combatants / Group_Is_Selection / Is_Owned_Active, explicit instantiations with claimed members.
- Not attempted (inlined use by a claimed caller visible in source): m85 progress.cpp ProgressScreenClass::Get_Current_Progress(int)
  (16 B; used at line 458 / 519 of the same TU).
- Finding for a header batch (not a rematch): m85 AbstractClass virtual names differ from the claimed 1.001 names, so 71
  linked vtables run the m85 abstract.cpp twins (PROPOSALS 1).
