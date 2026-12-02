# endC proposals (2026-12-02)

1. **Integrate endC**: `python -I W/tools/level2_apply_batch.py apply endC` (8 files, 45 claim moves, 1 symbol removal with
   force_unused + gate_report), then the full check (expected 17,884 exact, conflicts 0) and the standard link check (startup table
   3,613). Copy result/tools/level2_check.py over W/tools/level2_check.py (diff: match_at / helper_candidates / renumber_reason, guarded
   verify and per-claim verdict; no change to any matched verdict) and keep result/tools/test_level2_check_e_renumber.py + test_fixtures
   next to it. Run the test with the new checker (PASS) and with --expect-crash on the old copy (documents the crash).
2. **var.py / gate scripts**: count symbol_missing and compile_failed rows (they carry no "tu"), as endC tools/var.py does. Same for
   any other agent gauge that filters report rows by tu.
3. **Beacon extra initialiser**: port the m85 Set_Coord_And_House text with an m85-like Coord (TPoint3D-derived, member operator==) local
   to the ra2 TU, or check whether a Coord passed by const reference in the m85 form flips the Y/Z registers; Place 0x2e340 must stay
   exact because it inlines the body. Alternatively move the ra2 BeaconClass ctor and Place to m85.
4. **Super 3**: plan the W29 init-block merge with one SuperClass class declaration (the ra2 ctors 0x291d00 / 0x291dd0 have no m85
   twin; Place has no ra2 twin since link5). Do it as a dedicated batch with a full check per step.
5. **GetItem fold**: with the copy constructor, trace Control_Proc / WinMain / Draw_Player_List (fe.py) and look for existing anchors
   there that a -2 adjustment could absorb (ownrdraw Session_Busy extern, wonline anchors, init.cpp); otherwise keep it end-phase.
6. **CCINIClass getters**: the ctor's C2 symbol set changes (new VectorClass<char*> vtable reference), so this is not a pure count
   item; compare the inline expansions of the ctor under C_n6 before any anchor work.
