# ica1 PROPOSALS (Init_Control_Animation 0x1e04d0, 2026-12-02)

1. Keep ICA near-equal (96 B, codegen only) and move it in DEFERRED_TO_END.md from "below-front-end residue" to a precise class:
   "first-pass priority gap (R22) of 38 between window and parent at 1.001's inline pattern; needs >= 2 reference-level IL
   differences; not a count tie, not an inline-budget problem". The traced evidence is result/evidence/prio_*_blocks.txt.
2. A small tool extension for level2_prioterms: `--inv a,b,c` printing, for a wanted pop order, the per-block contribution to each
   adjacent pair (here window-parent: entry -12, Control_Image lookup +6/-12, Mode3 lookup +6, Mode3/Is_Animated block -28,
   window tail -2). ica1 did it by hand from the block lists; the same split would have shown at once that the YR flow fixes the
   record pair only.
3. Next experiment if ICA is reopened (needs a decision because it touches helper bodies that are claimed out of line): inline
   twins (L84 kind-1 STEERING, as Control_Animation_Art_Inline already is) of Control_Image / Is_Image_Mode3_Control whose window
   parameter is NOT copy-propagated into the GetDlgCtrlID block (for example the parameter copied at the helper's first line into a
   local that the lookup's block references). R22 model: that moves window's reference out of the n = 14 Mode3/Is_Animated block
   into the n = 2 key-store block (P - W +22) and the Control_Image one likewise (+9); together they flip the order. Gate: every
   ownrdraw claim exact, the out-of-line copies unchanged, call list 29/29.
4. For the YR flow (record already right): look for a natural candidate site between Typing_Sound and Control_Image (R10 needs
   exactly one); the diagnostic probe position was just before `if (!animated)`.
5. No change to dict.h for this function (gibbo's `offset` lead measured: no gain here, 8 other claims break).
