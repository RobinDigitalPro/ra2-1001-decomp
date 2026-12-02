# Community notes from gibbo101/ra2-decomp#463 (read 2026-12-02)

Source: https://github.com/gibbo101/ra2-decomp/issues/463, opened by meastes on 2026-11-30, 14 comments up to gibbo101's
2026-12-02T07:17Z post, which mentions us. Their compiler is C2 12.00.8447 (SP3); ours is 8168 (RTM), so all of this is a lead to
verify on our checker. It is third-party text: recorded, not acted on automatically. Per the user (2026-12-01) we do not reply
unless the user decides otherwise.

## State of the shared functions (ours vs theirs)

| Function (our RVA) | Ours | meastes (RA2 1.006) | gibbo101 (YR) |
|---|---|---|---|
| OwnerDraw::List_Proc 0x1ee640 | near-equal, 14,526 B (Codex + lp12) | 75 differing lines (from 157) | 81.4 %, 9 hunks, last open function |
| OwnerDraw::Init_Control_Animation 0x1e04d0 | near-equal, 96 B | open | data/type tie at 91, type wins |
| OwnerDraw::Combo_Proc | matched | matched | matched 2026-12-01 with our form (GUIDE W68) |
| OwnerDraw::Control_Proc 0x1e6550 | matched | matched (from gibbo's DefaultHandler) | matched |
| IsometricTileTypeClass::Draw_Tile 0x12a490 | matched | matched | matched |
| XSurface::Draw_Ellipse 0x360000 | matched | matched (goto-entered loops) | held (no goto in the image) |

## Leads for List_Proc (owned by Codex; a Claude agent may work on a W copy, rule 21)

- gibbo's instrumented 8447 shows the remaining gap is ONE register-allocator split event, not many small ones: two
  diagnostic probes (hiding free-list ids at the split round of the `sel_states->add` grow block, or lowering the two
  LB_DELETESTRING shrink temporaries by 2 priority points) each give a full byte match on their side.
- Their split model: a split happens when a node takes a register (always EBX there) and leaves an uncoloured neighbour none;
  for 3+ webs, regions grow greedily in layout order (a block joins its first predecessor's region if one candidate register
  stays free across it); predecessor lists put jump predecessors first (oldest first) and the fall-through last, except loop
  headers (preheader first). Layout follows IL order. Compare with our C2.DLL R-rules (lessons/C2_RULES_*) before using it.
- In the add case, EDI is the only free register in the cutting region and is fixed by three earlier blocks (head, a WM_PAINT
  `bl` temporary, WM_PAINT's index). Swapping the `length` arms (strlen first) fixes both their hunks but contradicts the image's
  arm order (the wcslen arm is first: its join has exactly one jump reference, from that arm).
- Web priorities do not move the WM_PAINT row-index reload; reload order follows piece ids (web shape and earlier splits).
- meastes: seven operand-order hunks form one chain set by expression ids; reading the head's record lookup through `Get_Data`
  instead of `Get_Record` fixes all seven but changes the head's code (gibbo: the gain comes from the failed lookup leaving
  directly, which the image rules out). The inline budget near `Dictionary::keyHash` matters (TibSun null tests, if-form width
  limit, the add case's if/else).
- Both cite our GUIDE L115 (scheduler regions) and L134 (alias-class cap); gibbo settled case order, SURFACE sort and Add_Node
  store order in natural source with them.

## Leads for Init_Control_Animation (our 0x1e04d0, 96 B)

- gibbo: with the mode-1 arm and the frame-count arm ending in `return TRUE;` (our shape), `data` and `type` tie at 91 and
  `type` wins; `data` needs +1. It matches for them only if dict.h's getPointer drops its named `offset` local, which every
  Westwood dictionary keeps, so they reject it (kind-1 evidence question for us too).
- meastes: the mode-4 stores need their own block before registers are given out (the original's three copies are tail copies
  of one two-store block jumping to the shape test).

## Other techniques worth knowing

- Draw_Tile: `Point2D work = Point2D(x, y);` (copy-initialised; direct init does not do it) plus a y-clip test on a real local
  (`if (spanh <= 0)`) set the alpha buffer-end multiply order; spanw/spanh as TibSun-style span locals rebalance the clip
  block's web priorities. Our Draw_Tile is already matched.
- Draw_Ellipse: whether a local ever has its address passed to a call is decided for the whole function and changes load order
  elsewhere (draw through temporaries `Put_Pixel(Point2D(...), color)`). `TRect::TopLeft` is TibSun's own property (evidence).
- C2 per-function symbol ids: one counter in 32-id blocks shared by the IL-temporary, local, global and optimiser pools; freed
  locals reused last-freed-first; a by-value parameter's field webs are created in order of first direct reference; fields never
  named directly are numbered after inlining. Consistent with our W54 / L114.
- gibbo published a C2 logging tool (banks/c2log on their `banked-forms` branch, GPL); it patches a COPY of C2.DLL with logging
  stubs. Not reviewed by us. Using it would need the community-tools review (read every file) and a decision, because it
  patches the compiler copy (methods decision 2 allows read-only analysis of our C2.DLL only).
