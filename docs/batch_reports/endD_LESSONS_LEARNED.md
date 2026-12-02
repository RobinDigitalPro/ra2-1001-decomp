# endD lessons learned (2026-12-02)

1. **A member operator and a free operator are different code.** BeaconClass::Set_Coord_And_House's Y/Z register swap (endC 6 B)
   resisted every free-operator form (template, by value, `!=` chain, late definition, operand order) but closed at once with a
   member `operator ==` (inlined `this` + one reference parameter), whether Coord was flat or TPoint3D-derived. When a twin differs
   only in register assignment and one side compares through a class member, port the member form first; the base-class shape
   of the type was irrelevant here.
2. **Probe a shared header in the work tree, then make the change opt-in.** Editing COORD.H only in the scratch work tree and
   compiling the one TU told in seconds what decides the tie. The applied change is a preprocessor opt-in (RA2_COORD_MEMBER_COMPARE),
   so the 66 other ra2 files that include COORD.H keep an identical token stream (no C1 numbers move) and the TUs with their own
   free operators (Init.CPP, Ion.cpp) need no change; the full check confirmed 17,884 exact.
3. **W29 merges can be cheap when the community has the bodies.** The two "no m85 twin" SuperClass ctors were byte-exact from the
   meastes / mischa85 text with only this super.h's member names and NullWString (not L"": the retail target is the .bss empty wide
   string, a literal would add a second name at that address). Adding the ctors and the whole GAMECONST block to m85 super.cpp
   moved no m85 claim except the one `_$E` rename; the ra2 side only needed RA2_GAMECONST_NONE + RA2_GAMECONST_NO_CELL_NONE.
4. **Match initialisers by bytes and targets, not by number.** tools/ematch.py pairs every `_$E` helper of an object with each retail
   initialiser (relocations masked) and prints the targets the pair requires; byte-identical helpers (Radians45 / RADIANS_60 /
   ANGLE_90) are then ordered by their constant and variable targets and the check verifies every binding.
5. **Keep line counts when the TU uses `__LINE__`.** Super.CPP's `__LINE__` users are `#line`-pinned, but the two new #define lines
   were still balanced inside the removed-ctor block so that no later line moves; m85 super.cpp has no `__LINE__` user (asserts
   compile out under NDEBUG), so its added lines are safe.
6. A gauge script must not assume a `tu` key: var.py crashed on the `_$E160` symbol_missing row (KeyError) until it used x.get('tu');
   the row is the signal of a renumbered `_$E` claim, not an error to skip.
