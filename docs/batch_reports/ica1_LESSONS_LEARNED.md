# ica1 LESSONS_LEARNED (Init_Control_Animation 0x1e04d0, 2026-12-02)

1. Separate the residue into its inversions before searching. ICA's 96 B are TWO pop-order inversions of three webs (1.001 needs
   parent > window > record; ours is window > record > parent). A source shape can fix one and keep the other: gibbo's YR control
   flow (mode chain first, then `if (!animated)` image / else shape) drops record 115 -> 103 below parent at 1.001's inline pattern,
   while window - parent stays at -38. Score shapes per inversion (prioterms order), not by bytes: the YR+probe diagnostic has MORE
   differing bytes (128) than P (96) but isd 57 against 99 and one inversion fewer.
2. A community control flow can carry a different inline-site order. YR's flow moves the image fetch (Control_Image) after Mode3 and
   Is_Animated in IL order; R10 then cannot give 1.001's pattern (Typing_Sound out of line, Control_Image expanded) for ANY pool:
   Typing_Sound needs B - 82 < 130 n_TS, Control_Image needs B - 497 >= 130 n_CI, and n_TS = n_CI + 3 leaves a 25-unit gap. One
   extra candidate site between them closes it. Do the R10 arithmetic for a ported flow before pad sweeps.
3. gibbo's two leads for this function do not transfer to 8168/1.001: `return TRUE` in the frame arm is object-identical, and
   getPointer without the named `offset` (diagnostic header copy) leaves the window/parent order unchanged while breaking 8 other
   ownrdraw claims through the inline budget. A tie on their side (91 vs 91) is not a gap of 38 on ours.
4. meastes' mode-4 lead is 1.006-only: 1.001 has one mode-4 store pair (0x1e0727 / 0x1e072c), not three tail copies.
5. Declaration forms are flat again (record assignment, parent declaration split, Record_Kind routes for Animated/Loops/Art): the
   residue is reference structure in the inline lookups (window referenced in each inlined helper's GetDlgCtrlID block, parent in
   its key-store block), not ID or hash counts.
