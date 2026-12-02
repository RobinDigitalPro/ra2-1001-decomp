# endF proposals (2026-12-02)

1. **Integrate** (RESULT_SUMMARY "Integration"): level2_apply_batch apply endF (13 files, 0 claim moves, 5 key removals), then
   result/tools/apply_symbol_updates.py for the 4 key address corrections, full check, link check, audits.
2. **Install the vtable-class diagnostic** (result/tools/level2_check.py; diff = 3 additions: member_class, vtable_class_conflicts,
   one report field + one summary line + docstring).  Test: result/tools/tests/test_level2_check_vtclass.py -> W/tools/tests.
   Expected today: `vtable_class_conflicts (diagnostic) 0`.
3. **Stale-key audit as a tool step** (LESSONS 1c / 2): list level2_symbols keys of evidence `data` whose address no claim
   binding uses for that name while the name's claims bind another address (object-defined / TU-static) - today the four
   geometry keys were such; a small read-only scan over the check report (bindings by symbol vs key) would catch the next ones.
   Report only; correct each with evidence (rule 8).
4. **level2_apply_batch: a `symbol_updates.json` step** (key exists with exactly the 'old' entry -> write 'new'), so a key
   correction does not need a separate script; same backup / refuse-twice rules.
5. **datatwin audit**: mark a row whose only second entity is a key-added external with no claim binding at that address as
   `STALE_KEY` instead of CONST_COPY (the four geometry rows), so CONST_COPY counts only real double definitions.
6. Not adopted here: removing the per-module external CELL_NONE / COORD_NONE definitions (finallink --cellfix stays the
   link-step answer, link7 P6); retyping Difficulty_Labels as non-const (it would change init.cpp / gamedlg.cpp declarations
   and its decoration for no claim gain).
