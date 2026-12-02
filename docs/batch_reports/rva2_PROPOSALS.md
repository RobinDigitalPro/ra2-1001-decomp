# rva2 proposals (owner decisions)

1. **level2_twinfold: resolve the one-body guard instead of only refusing it.** Add the call-site vote of
   result/tools/twin_evidence.py to the refused row (which retail RVA the twin's callers reach) and print the ready claim move, so the
   next such pair becomes a metadata batch without a separate agent.
2. **GUIDE line (W72 extension):** "A claimed name with two retail RVAs: the RVA whose retail call sites lie in exact claims that
   relocate to the twin belongs to the twin; move that claim to the twin in the TU that emits it (rva2: 14 of 14, unanimous)."
3. **datatwin `--stale-keys`: add the reference test.** A row whose key no compiled object defines or references, and whose address
   is inside a bound object or bound under another name, is a removal candidate; print `referenced_by` per row (symindex) so the
   remaining rows are only the ones a source still uses. Treat `_$S<n>` names as compiler history, never as a source reference.
4. **Name batch follow-ups (source + metadata, not done here):** the 8 kept `other_name` keys are ra2 split-module statics
   (netshare.cpp `_SentCredits` / `_SentGameSpeed` / `_SentUnitCount` / `_SentField87C` / `_SentFlag880`, ModemHst `_FirstTime`,
   NullMgr `_ModemResponseNames`, SerialEd `_PortNames`) beside the bound m85 function-local statics: W26 twins for the dedupe of
   those ra2 TUs. Pairs where the dropped name may be the better 1.001 name need evidence first (e.g. `?Commands` vs
   `?AllCommands`, `?SwizzleManager` vs `?Swizzler`, `?Font` vs `?TextFont`); level2_dropped_symbol_names.json keeps them.
5. **Session field names as documentation.** The 60 removed Session+offset keys (WDTSetting_*, Session*, ?Counter, ?WDTPlayingSoviet) (and VisibleRect / Houses fields) carry useful field
   meanings; if wanted, turn them into a SessionClass layout note (offset -> name) instead of global symbol keys.
