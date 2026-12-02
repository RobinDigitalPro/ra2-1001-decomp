# lp15 lessons (List_Proc 0x1ee640, `wide` web)

1. One observation compile can serve both tests: level2_ilsplit's trace leaves `<name>_il.obj` (same flags as m.py with
   `--lp3`), so the IL want test and the byte measure (ex.score, isd2) come from one ~7 s build (lp15/sv.py). Compute the want
   lines per variant from markers (here: every line reading `wide` between `case 0x4cc:` and Add_Node) so that edits that add
   or remove lines do not break the test.
2. An import-pointer web (`__imp__GetWindowLongA`) is a normal register web with a home in the IAT: one piece can carry
   several RELOADs (dispatch 0x272 and WM_PAINT 0x1bf1 here) and its region can span cases that never call the import, as
   long as the web is live there (later uses after the switch). Such a piece can be the first cutter of an unrelated web
   (`wide`) whose code looks purely local. Look at `show --il` for RELOAD tuples of the import web and at `--points` of its
   pop before trying local shapes.
3. A residue can need two independent conditions. Diagnostics that remove one cutter (index constant, or one GetWindowLongA
   call) each reproduce half of 1.001's picture (the right piece shape in the wrong register, or the right first split with
   the head in memory). Record both halves; do not expect a single local shape to close it.
4. Symbol-level changes do not move webs in VC6 8168: renaming a local, its type (int/LRESULT), its declaration point in the
   same block, a function-level variable shared by several cases, a jump to a shared label before `break`, and `&&` vs nested
   ifs were all object-identical (22 of 30 shapes). Only shapes that change def-use flow or the call shape (a text local,
   strlen-first arm, a pre-assigned length) moved the history, and all of them moved it globally (isd2 +124..+515).
5. A goto over an initialised local in the same case scope is C2362 in VC6; wrap the rest in a block (meastes' form) when
   testing shared-exit labels.
