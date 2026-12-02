# dat1 lessons learned (2026-12-02)

1. **Owner of a global from bound neighbours.** Every verified claim binding into .rdata / .data whose symbol the link defines in
   ONE object (or, for a file static / header constant, the binding claim's own object) is a module anchor. The two anchors around
   an address give the owner when they agree (N), otherwise the module-order gap between them (A). Exclude cellfix-localised header
   constants (CELL_NONE / COORD_NONE are defined once by the link step, so they all point at wolstart.cpp) and pick-any names
   (`??_7`, `??_R`, `__real@`, `??_C@`). Tool: dat1/tools/owners.py (2 s on the canonical report + map).
2. **meastes redalert2-decomp is a strong cross-check for data owners**: it defines 164 of the 297 names; where both exist they mostly agree, but
   not always: AudioAllowed (meastes init.cpp; GAME.EXE has it between two startup.cpp statics) and MessageLoopCount (meastes
   audfile.cpp; GAME.EXE between ionblast and ipxconn). Neighbours win; meastes alone is not owner evidence.
3. **Rewrite the owner's own `extern` line** (column 0, single declarator) into the definition: line count and declaration count stay,
   so 167 moves into count-fragile TUs (wonline, init, mono) kept every claim exact. Appending one line at the END of a TU was also
   neutral in all 30 TUs here.
4. **A LinkGlobals definition can hide a data twin with a different TYPE**: ExceptionReturnStack was `void *` in LinkGlobals (ra2
   Conquer writes it) and `unsigned int` in m85 except.cpp (the handler reads it). Different decorations never collide at link time;
   compare every generated definition with an owner-module definition of the same NAME, not only of the same decoration.
5. **A split module's static member goes to the half whose header declares it** (BitText::Instance -> m85 bittext.cpp): adding a
   static data member to the ra2 half's local class would be count-bearing (W40).
6. **Moving data changes imgcheck classes in both directions**: a loop bound `array + n*stride + k` past an array is exact only when
   the linked neighbour after the array mirrors retail. Two building.cpp claims became exact (the moved BuildingRunAwayOnDamage now
   follows `_facing_bits`), three wonline claims and one const.cpp initialiser became proven-equivalent when g_UserInfo / Ground /
   CrateData / CrateWater moved. Measure every data move with the link, not only with the claim gate.
7. **A claimless owner TU is compiled only by the link** (`_zbuffer.cpp` failed in the manifest, LNK2001 x13): the claim gate does not
   see it. Compile-test claimless owners (or run the link) before the full check.
8. **The .rdata size gap is mostly library GUIDs**: GAME.EXE carries a 6,048-byte block of 378 UUID / DXGUID GUIDs that no code reads;
   our libraries contribute 13. RTTI (975) and vtables (1,192) are complete.
