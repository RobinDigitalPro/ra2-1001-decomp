# rva2 lessons learned (2026-12-02)

1. **Second-RVA owner from retail call sites, decided mechanically.** For a claimed name with two retail RVAs, scan GAME.EXE for
   rel32 call/jmp sites to each RVA; every site inside an exact claim has the same offset in the claim's compiled object, so the
   relocation there names the callee the source really calls. All 14 one-body-guard pairs resolved this way with unanimous votes
   (one RVA's callers all relocate to the twin, the other's all to the claimed name). One RVA (0xce6d0, DistributionObject<CellClass>
   ??_E) has no retail reference at all; its partner 0x2b5ee0 is called from Suggested_New_Team with the AITriggerTypeClass ??_E, so
   the unreferenced body keeps the old name. Tool: result/tools/twin_evidence.py (read-only, ~13 s).
2. **The twin's TU is the one that emits it, not the retail neighbourhood.** IndexClass<INIEntry> ctor / Add_Index and
   Increase_Table_Size<INISection> sit at 0x1101xx-0x1106xx (between init.cpp claims in retail) but only ini.cpp emits these COMDATs
   in our tree; the claims move to ini.cpp and still match (placement is free, rule 22). The level2_symbols autobind entries of the
   twin names already pointed at exactly these RVAs - an independent cross-check (the autobind came from the callers' operands).
3. **Claim moves remove `icf_fold` name conflicts.** The check's name_conflicts fell 14 -> 8 (all 6 removed were the icf_fold
   entries of these pairs); claim count unchanged (17,884): Part A moves claims, it adds none.
4. **Stale data keys split cleanly by one question: does any compiled object name the key?** An index of every symbol name of the
   full-check objects plus the canonical link objects (result/tools/symindex.py, ~1 s) separates the 194 rows into 45 still defined
   or referenced (keep) and 149 nobody names. All 64 unreferenced `unbound` keys lie inside a claim-bound object (Session 0xa255c8,
   VisibleRect, Houses): field-twin keys (`SessionColor` = Session+0x12c, `DSurfaceWidth` = VisibleRect+8, `ScoreHouseCount` =
   Houses.ActiveCount). The 83 unreferenced `other_name` keys are older names of objects that the claims bind by their own object
   definition (TU-static / function-local static) or by another key.
5. **`_$S<n>` guard keys are history, not source references.** `_$S58` / `_$S64` are defined (as statics) in vqa.cpp / WorldDom /
   TU_4D2270, but those objects use the numbers for other guards; the retail guards are bound as `_$S25` / `_$S31`. A name-index hit
   on a compiler-generated name is not evidence that a source uses the key.
6. **Keeping dropped names without adding risky keys.** Survivor names bound by object definition (TU statics like
   `_BRIDGE_LEPTON_HEIGHT`, defined in several objects) must not get new level2_symbols keys (W65 (c) stale-key risk). The dropped
   names go to one new metadata file (level2_dropped_symbol_names.json, full old entry + reason) and, where the survivor is a key,
   into its note through symbol_updates.json.
