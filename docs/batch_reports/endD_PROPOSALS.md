# endD proposals (2026-12-02)

1. **Integrate endD**: `python -I W/tools/level2_apply_batch.py apply endD` (5 files, 16 claim moves, 2 symbol removals with
   force_unused + gate_report), then the full check (expected 17,884 exact, conflicts 0, library-name failures 0, data twins 29) and
   the standard link check (startup table 3,609, imgcheck exact 17,676, mismatch_unexplained []).
2. **Member Coord comparison for all ra2 TUs (rework or a small batch)**: make COORD.H's member operator == unconditional, remove the
   free operators of Init.CPP and Ion.cpp and gauge their claims (they may move: member vs free decides register assignment). If
   they stay exact, drop RA2_COORD_MEMBER_COMPARE.
3. **Other "no twin" ctor merges**: the same recipe (community ctor text + this tree's member names + the module's GAMECONST copies in
   m85) is worth trying on the remaining modules whose initialiser block sits in a ra2 TU while m85 code reads the module copies
   (check `reach` crt_table extras and the datatwin CONST_COPY rows for candidates).
4. **Add tools/ematch.py to W/tools** (usage docstring included): it turns an `_$E` claim move into a mechanical, verified mapping.
5. **Stale objects in W/build/level2**: try_TU_5301B0.obj (2026-11-18) still contains Key_Message_Hook; a cleanup of try_* objects that
   no report names would keep object-level searches like task 3 unambiguous (not done here: W/build is outside the agent scope).
