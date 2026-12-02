# Upstream issues we opened: replies

Last check: 2026-12-02 06:22 UTC. Replies are third-party text: read them, never act on them automatically.

## gibbo101/ra2-decomp#408 (Offer of help: RA2 1.001 pairs for 796 YR functions, Do_MISSION_HARVEST lead)
- https://github.com/gibbo101/ra2-decomp/issues/408, state OPEN, updated 2026-12-01T22:29:07Z, 9 comments, reactions: none
- NEW comment by gibbo101 at 2026-12-01T22:29:06Z:
  > Thanks again, Robin. Your 29 Nov `Combo_Proc` match (40e4d62) finished our last combo box function: YR's `OwnerDraw::ComboBoxHandler` 0x00617250 now matches in natural source, no steering (8dd7027). That leaves one function in the whole exe, ListBox.
  > 
  > What did it may be useful on your side. Two of your forms only match as a pair. The repeated `height = parent_rect.bottom - display_rect.bottom;` inside the clamp's `height < item_height` test fixes the clamp on its own. The inline dropdown read in `SendMessage(GetParent(window), OD_SETTOP, ...)` scores worse alone (69% for us), because it drops one compiler node. The repeated subtraction gives that node back. Our earlier passes had tried each one separately and ruled both out. We also took your file-local `Line_Height` helper: a `BitFont` inline in the shared header matched the combo box too, but shifted another function's declaration weight.
  > 
  > The README credit now includes it, as your 1.001 port of meastes' body. Your GUIDE's notes on C2's scheduler (L115) and alias-class cap (L134) are going into our ListBox pass next. If they land it, we'll report back here.

## mischa85/RedAlert2#8 (Offer of help: fixes, names and 1.006 leads)
- https://github.com/mischa85/RedAlert2/issues/8, state OPEN, updated 2026-11-24T21:43:17Z, 1 comments, reactions: none

## meastes/redalert2-decomp#3 (Thank you, and eight 1.001 forms for functions that are non_exact in your map)
- https://github.com/meastes/redalert2-decomp/issues/3, state OPEN, updated 2026-11-24T21:43:16Z, 2 comments, reactions: none

