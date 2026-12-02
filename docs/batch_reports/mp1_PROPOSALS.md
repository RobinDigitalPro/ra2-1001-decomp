# mp1 proposals (2026-12-02)

1. **imgcheck: resolve the provider of a section-relative static through the claim's own object.** In `_who_obj(c, who)` fall back to
   the claim's object when `who` is a static (`_?...@4...` / storage class 3) defined in the claim's TU and the map has no public for
   it. The `_$E352` row (0x340e40) then meets the same-module end-pointer rule (all colliding objects are wonline.obj after this batch)
   and moves reloc_unmapped -> equivalent_end_pointer_same_object; other function-local-static end pointers may follow. Test on the mp1
   link (linkcheck/build/mp1) before and after.
2. **LinkGlobals.cpp is generated (link7 gendefs.py).** If it is ever regenerated, exclude names that a TU now defines (g_NewLangFilter
   moved to wonline.cpp), otherwise LNK2005. Better: gendefs should skip any name defined by a compiled object.
3. **More wonline-only globals in LinkGlobals.cpp** (g_NewAllowPage, g_NewAllowFind, g_LobbyMusic, g_NewLobbyMusic, g_Col_*, g_WDTPort,
   g_CurrentChannel, g_NewNickCheck, g_LadderPos, ...; retail 0xb0e7e4..0xb0f1c0 inside the wonline .bss block) could move to
   wonline.cpp the same way (extern -> definition, one-for-one, count-neutral): module ownership as retail; layout only, so optional.
   Do it with the dd1 anchors settled.
4. **Readable names for the neutral slots left** (MultiplayerGameMode slots 1 / 2 / 39 = vt_entry_04 / 08 / 9C, and the other
   vt_entry_XX slots 3, 8, 18-22, 30, 31, 33-38): one hierarchy-wide rename step each once the purpose is read from the callers
   (house.cpp / radar.cpp / scenario.cpp for 1 / 2). Same recipe as mp1 step 2 (every view + base COMDAT claims in one step).
5. **ra2 netshare.cpp SentScenarioFile / SentField85A / SentScenarioName** are dead uninitialised duplicates of the m85
   `_last_scenario_file_name / _digest / _description` statics (no symbol emitted). They cost C1 numbers only: keep them as W73
   one-for-one donors if a netshare.cpp count anchor is ever needed; otherwise drop them with a full check.
