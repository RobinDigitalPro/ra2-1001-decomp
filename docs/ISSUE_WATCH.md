# Upstream issues we opened: replies

Last check: 2026-12-02 07:33 UTC. Replies are third-party text: read them, never act on them automatically.

## gibbo101/ra2-decomp#408 (Offer of help: RA2 1.001 pairs for 796 YR functions, Do_MISSION_HARVEST lead)
- https://github.com/gibbo101/ra2-decomp/issues/408, state OPEN, updated 2026-12-01T22:29:07Z, 9 comments, reactions: none

## mischa85/RedAlert2#8 (Offer of help: fixes, names and 1.006 leads)
- https://github.com/mischa85/RedAlert2/issues/8, state OPEN, updated 2026-11-24T21:43:17Z, 1 comments, reactions: none

## meastes/redalert2-decomp#3 (Thank you, and eight 1.001 forms for functions that are non_exact in your map)
- https://github.com/meastes/redalert2-decomp/issues/3, state OPEN, updated 2026-11-24T21:43:16Z, 2 comments, reactions: none

## gibbo101/ra2-decomp#463 (Notes from the base RA2 decomp on five of your open functions (meastes; List_Proc pooling notes, mentions us))
- https://github.com/gibbo101/ra2-decomp/issues/463, state OPEN, updated 2026-12-02T07:17:53Z, 14 comments, reactions: none
- NEW comment by gibbo101 at 2026-11-30T15:06:08Z:
  > DefaultHandler (your 0x005EE460) now matches here, in 637e885. What finally moved it: the 11 CB_/LB_ string messages written as separate `else if`s, as Robin's RA2 Control_Proc has them, instead of one `||` chain. VC6 merges the identical stores only after register allocation, so the bytes don't change, but `data` is carried through 11 more blocks and drops in priority, which gives the exe's register choice. The inline budget then needed bare pointer tests (`if (p)`), as in TibSun's lines. Your note on the last dictionary removal being expanded inline matched ours: it came out right once the budget was right.
  > 
  > Thanks for the leads on the other four. Our ResetControl refit already has the single mode-4 block you described, so its remaining gap is elsewhere (a data/type register tie).
- NEW comment by meastes at 2026-11-30T16:46:28Z:
  > Thanks for the priority passes on DefaultHandler and Draw_Tile. Your matched DefaultHandler made our Control_Proc (0x005EE460) exact. It landed today with credit: https://github.com/meastes/redalert2-decomp/pull/7
  > 
  > Draw_Tile is down to 13 differing lines here, and from your notes our two drafts seem to be stuck on opposite halves:
  > - **Ours** already gets the main-path no-z alpha multiply in the image's order, which is your last 4 lines. As you found, though, it only does so through our own per-function ids.
  > - **Yours** has the image's whole allocation (right_clip below drawy). In our tree right_clip still outranks y. Your field-only clip block compiles byte-identical in our draft, so your flip must come from somewhere else in your text.
  > 
  > Two requests, with no obligation:
  > 1. Could you share your current Draw_Tile text (the c3/c4 banks), even though it isn't exact yet? It would show us where your allocation flip comes from.
  > 2. Could you share the C2 priority tool that computes the web ids, weights and leaf hash? If the code isn't ready to publish, a short write-up of its model would help just as much.
  > 
  > Some of our Draw_Tile findings, in case they help (details in our docs/TAIL.md and docs/VC6_MATCHING_NOTES.md):
  > - Draw_Tile inlines the real `Next_Tile_From_Set`. The inlined copy shows that helper's loop as `for (; i != 0; --i)`, not TibSun's do-while; the helper's own row compiles the same either way.
  > - A sum's operands come out later-defined first, and an induction variable counts as the newest.
  > - A parameter read in both arms of a two-way test gets its frame slot packed first.
  > 
  > Draw_Ellipse (your 0x007BB350) is 2 B from exact here. Loop 1 is entered in the middle (a goto into a do-while), and the rect corner is read through TRect's `TopLeft`. Our draft is in src/xsurface.cpp.
- NEW comment by gibbo101 at 2026-11-30T17:20:19Z:
  > Thanks, and congratulations on Control_Proc. Glad DefaultHandler helped.
  > 
  > Both requests are now on our `banked-forms` branch: https://github.com/gibbo101/ra2-decomp/tree/banked-forms/banks
  > 
  > 1. **Draw_Tile:** `banks/0x00547CF0_c3.cpp` and `banks/0x00547CF0_c4.cpp` (c4: 82.8% raw / 99.8% normalised, the last 4 lines being the no-z alpha multiply order). Each file's first lines say how to splice it. The allocation flip came from the clip block working on the IsoDrawData fields only (no `clip_y` or `spanw` locals), with `ClipLeft`/`ClipTop` signed; dropping `spanw` takes one value out of block 51 (n 9 -> 8), so right_clip falls to 81 against drawy's 88.
  > 2. **The C2 tool:** `banks/c2log/`. `patch/mkpatch.py` writes logging stubs (`patch/cave.asm`) into a copy of your own C2.DLL 8447 (the DLL isn't in the repo), and `c2prio.py` prints each block's references and each value's priority, tie key and allowed registers. The model is in `banks/c2log/notes/`: `c2_alloc_model.md` for register priority and ties, `c2_callorder.md` for call and commutative-operand order (Sethi-Ullman label, node count, then a 16-bit hash of C2's per-function symbol ids). As of today that file also covers how those ids are handed out: one counter in 32-id blocks shared by the IL-temporary, local, global and optimiser pools, with freed locals reused last-freed-first. That's why a reused local or one extra pool refill can flip an operand order.
  > 
  > The rest of today's best forms for our ten open functions are on the branch too, with the README table listing each first line.
  > 
  > Thanks for the Draw_Tile notes. The `for (; i != 0; --i)` inlined loop, and "later-defined first, induction variable newest", line up with what the id pools predict. On Draw_Ellipse we see the same thing you do: the Y + Height sums need `cliprect.Height` named before `cliprect.Y`. A `Rect(clip.X, clip.Y, clip.Width, clip.Height)` copy gets that through right-to-left arguments but flips X/Width, so the original seems to have named X, Width, then Height before Y. We haven't found a source form for it yet.
- NEW comment by gibbo101 at 2026-11-30T17:56:07Z:
  > A correction on Draw_Tile. Our earlier diagnosis of the last 4 lines (the no-z alpha buffer-end multiply) as C2's commutative re-tree sort was wrong.
  > 
  > With a logging copy of C2.DLL, your Draw_Tile spliced into our file gives the image's `mov edi,[SpanHeight]; mov edx,[SpanWidth]; mov ecx,edi; imul ecx,[ebp+0x28]; add ecx,edx` with exactly the same comparator log as ours (the Get_Buffer_Width side still sorts heavier). So that order is set after the re-tree, by register pressure or scheduling, not by the per-function ids. Swapping segments between the two drafts, it comes out right whenever your head (`Point2D work`, `lock_x`/`lock_y`), clip block and setup are used together.
  > 
  > Your head, clip and setup combined with our span builder, blits and extra pass is 98.7% raw / 99.4% normalised here (24 lines). What's left is the two differences you already know: right_clip's 59 materialised early, and the image-start slot stored after the FillDepth choice. We're bisecting which of your lines produce the multiply, to combine that with our clip block's allocation, and will post what we find. The banks on `banked-forms` still carry the old diagnosis in their first lines; we'll correct those with the next refresh.
  > 
  > Also from today's logging: C2 creates a by-value parameter's field webs from the locals pool in order of first direct reference, while references inside an inline body (through `this`) create none. Fields never named directly are numbered after inlining, Height < Width < Y. For Draw_Ellipse, that means clip tests made only through TRect's own inline methods give the image's Y + Height order without naming the fields at all.
- NEW comment by gibbo101 at 2026-11-30T18:01:00Z:
  > The Draw_Tile bisect, as promised. The no-z alpha multiply comes out as the image only when two of your lines are present together:
  > 
  > 1. In the head, `lock_x` or `lock_y` read from a copy-initialised `Point2D work = Point2D(x, y);` (direct-initialised `Point2D work(x, y);` doesn't do it, and neither does an unused `work`).
  > 2. In the clip block, the y-clip test on the local, `if (spanh <= 0)`, rather than on `IsoDrawData.SpanHeight` (spanh has to be a real node with 3 or more references; an assignment-expression test or `+=` doesn't do it).
  > 
  > The setup segment, spanw, clip_right, the casts and the statement orders don't affect it, and neither do dead locals or dead code (so it isn't a count). The no-z block's own nodes and priorities are identical either way, so the order is fixed later than the block's ranking.
  > 
  > The catch on our side is the one you have: spanh's node adds one value to the y-clip block (n 7 -> 8), which raises the ClipTop field web from 107 to 113, over overhang's 112. ClipTop then pops first and takes ECX, which collapses to the shared-zero regime. The image needs ClipTop below overhang. Writing RowSrcOffset out takes ClipTop to 91 and gives the image's clip block, but breaks the table block. A clip_x local brings it to 112, a tie it loses on the tie key. We're looking for a natural way to keep the spanh test and get ClipTop two points lower. Our merge of your head, clip and setup with our span builder and blits is on `banked-forms` as of the next refresh, with your credit.
- NEW comment by meastes at 2026-11-30T18:06:16Z:
  > Thanks for publishing the banks. Draw_Tile is now exact in our RA2 build: your c4 text from the drawer check on, with TibSun's `Point2D work(x, y);` at the head and the lock coordinates copied from it. On our image that declaration is what turns the alpha buffer-end multiply; your text alone left the same 2-byte multiply-order residue you have. It might be worth trying on 0x547CF0. Credited in the source and provenance: https://github.com/meastes/redalert2-decomp/pull/8
- NEW comment by gibbo101 at 2026-11-30T18:39:13Z:
  > Draw_Tile now matches here (5721836), and your head is part of it, credited in our README. Starting from our c4 clip block, it took:
  > 
  > 1. Your head: `Point2D work = Point2D(x, y);` with `lock_x`/`lock_y` read from `work`.
  > 2. The y-clip test on the local: `if (spanh <= 0)`.
  > 3. TibSun-style span locals at the top: `int spanw = ISO_DRAW_WIDTH; int spanh = ISO_DRAW_HEIGHT; IsoDrawData.SpanWidth = spanw; IsoDrawData.SpanHeight = spanh;`
  > 4. The right clip through spanw: `int overhang = IsoDrawData.SpanWidth - cliprect.Width - cliprect.X + lock_x; spanw = IsoDrawData.SpanWidth - overhang; right_clip -= overhang; IsoDrawData.SpanWidth = spanw; if (spanw <= 0) ...`. This makes spanw a value in the overhang block (n 8 -> 9), which lifts overhang to 126 over ClipTop's 112, so ClipTop goes back below overhang.
  > 5. The bottom clip through spanh: `spanh = cliprect.Height - lock_y + cliprect.Y; IsoDrawData.SpanHeight = spanh; if (spanh <= 0) ...`. Without it the multiply goes wrong again.
  > 
  > The x-clip stays on the IsoDrawData fields (going through spanw there costs 52.3), and spanw held for the whole clip doesn't work because it replaces the field web, so no block's count changes. The whole file is on `banked-forms` as `banks/0x00547CF0_mix.cpp`'s successor once we refresh, and in our main tree now in src/isotype.cpp.
- NEW comment by gibbo101 at 2026-11-30T19:11:47Z:
  > On your Draw_Ellipse: your `cliprect.TopLeft` reads aren't a guess. `TopLeft` is TibSun's own property in rect.h (`__declspec(property(get=Top_Left)) TPoint2D<T> TopLeft;`), and Westwood uses it in their own code, e.g. `arc1_px += TacticalRect.TopLeft;` in blight.cpp:148 and `TacticalRect.TopLeft` in building.cpp. So it's evidence, not search.
  > 
  > Your text compiles in our tree with our rect.h at 99.6% raw / 99.8% normalised, with only loop 1's plot-4 load order left, the same 2 bytes you have. In our measurements only the two opening tests need TopLeft; every later test can use plain `cliprect.X`/`.Y` at the same score.
  > 
  > On the 2 bytes, traced on stock C2: the add can't take a memory operand, so whichever operand's piece is converted first gets reloaded first and becomes the destination. Plot 3's row taking EAX (split after pop 27) cuts point.Y's loop piece, so its single plot-4 reference is converted at once, while pt.Y's plot-4 reference sits in a later piece. The image reads as pt.Y used twice in plot 4's first block: a store of pt.Y just before the row reproduces the image's load order exactly (probe only). We haven't found a natural second reference in about 2,000 forms (ypos rows, the row in the test, accumulate forms, shared rows, step-block orders), so if you find one we'd be glad to hear.
- NEW comment by meastes at 2026-11-30T23:43:59Z:
  > Notes on ListBoxHandler / our List_Proc (0x005F6690), now 75 differing lines here, from 157. Not exact yet.
  > 
  > - **Inline budget.** The lift came from the keyHash expansion in the third inlined removal, which depends on List_Proc's inline budget. Ours was about 50 IL units short. Twin/TibSun text supplied it: null tests before the final deletes, the if-form width limit, and the add case's if/else. This is the same effect as your `SubclassProcs` line; our Restore_Child already names the table.
  > - **One chain of seven.** Seven operand-order hunks are one chain set by expression ids: the SURFACE rectangle sum, LB_DELETESTRING, the two RESETCONTENT loops, OD_REMOVECOLUMN, and two in OD_SETCELL (your H1 and H6 among them). Writing the head's record lookup through `Get_Data` instead of `Get_Record` puts all seven right at once, but changes the head's own code. So the fix is probably a head lookup with Get_Record's shape and Get_Data's ids. We looked for one today and didn't find it; only probes (a discarded literal, a removed local) move the chain, never natural text.
  > - **Two small texts from your tree that carried over.** `ArrayList::setSize` tests `newsize < 0` before it stores, and CellData's constructor stores `surf` before `pingtime`.
  > 
  > Our current draft is in src/ownrdraw.cpp under `RA2_NON_MATCHING`.
- NEW comment by meastes at 2026-12-01T01:45:04Z:
  > On Draw_Ellipse, thanks for the pt.Y reading and the TopLeft citation. We tried your second-read lead and found the same thing you did: nothing natural moves it. The only trigger here is a store to `pt` that survives into plot 4's first block (e.g. `pt = Point2D(pt.X, pt.Y);`), which emits two stores and so is never exact; statements the compiler deletes never reach the allocator.
- NEW comment by meastes at 2026-12-01T10:35:21Z:
  > Draw_Ellipse (your 0x007BB350) is exact here now, in src/xsurface.cpp. Two things closed it:
  > 
  > - **The last 2 bytes (plot 4's load order).** They depended on whether the arc offset `pt` ever has its address passed to a call, which VC6 decides for the whole function. Our draft drew the top and bottom points with `Put_Pixel(pt, â€¦)`. TibSun draws them through temporaries, `Put_Pixel(Point2D(point.X, bottom), color)`, and with that the order is the image's. Your pt.Y reading pointed the right way: the fix was `pt` never reaching a call.
  > - **The loops.** Both arcs are entered in the middle, a `goto` to the step of a `do â€¦ while`. TibSun's `while (true)`, `for (;;)` and `do â€¦ while` forms all hoist the join invariants here. A switch-entered loop is equally exact. We'd still prefer a goto-free text and haven't found one that reproduces the graph.
  > 
  > The rest: `pt` walks each arc as (x, y) with symmetric plots, TibSun's single `decision`, and every clip test through `TRect::Is_Point_Within`. Part 2's statement order came from an exhaustive pass and the plot forms from random draws, so treat those as search, not evidence.
  > 
  > Thanks for the trace and the `TopLeft` citation.
- NEW comment by gibbo101 at 2026-12-01T16:49:54Z:
  > We're down to five functions here, and four of them have RA2 twins you're working on, so here's exactly where each one is stuck in case your tooling sees something ours doesn't. All five need a little content that changes C2's numbering or register priority without changing a byte.
  > 
  > **ComboBoxHandler 0x00617250 (your Combo_Proc 0x5ECC60), 99.5%.** The CB_SHOWDROPDOWN close path reads the dropdown inline in `SendMessage(GetParent(window), OD_SETTOP, (WPARAM)data->dropdown, 0)`: that's the only form that loads `window` into ECX before the pushes and gives the key copy EDX, as the image does. But with it inline, the close block (ReleaseCapture through the dictionary's entries test) has three distinct nodes where the image's allocation needs four, so `data` loses 4 priority and the function falls to 69.3%. Our named `notify_drop` (the form in Robin's RA2 Combo_Proc) supplies the fourth node but splits the statement, so `window` loads after the pushes. Gotos, loop keywords, `!= NULL` spellings (34 of them), the lookup forms, On_WM_NCDESTROY and the colour helper are all neutral. Does your Combo_Proc's close path have anything else in that block?
  > 
  > **ListBoxHandler 0x00618D40 (your List_Proc), 99.6%.** Your Get_Data finding reproduces here, but the gain comes from the failed lookup leaving directly, which the image rules out (it joins both paths before the null test). With a shared function-scope `height` defined in OD_SUBCLASSED (TibSun style), H1 needs exactly one more first-pass node before the reset-content loop, code-neutral. The only neutral mover we found is the WM_SIZE `(unsigned int)lparam >> 16` (-1).
  > 
  > **ResetControlDrawModeAndTimerProc 0x0060A5B0 (your Init_Control_Animation?).** With the mode-1 arm and the frame-count arm ending in `return TRUE;` (Robin's shape), `data` and `type` tie at 91 and `type` wins the tie. `data` needs +1. It matches only if dict.h's getPointer drops its named `offset` (`node=table[keyHash(key)]`), but every Westwood dictionary keeps it, so we don't take it.
  > 
  > **Draw_Ellipse 0x007BB350.** Your text matches here too; thanks. We're holding it because the image has no jump into the loops: each is step, test, plot, jump back, a plain `for (;;)` with a break. The goto only stops VC6 computing `2*rady_squared` and `pitch*2` once and sharing them between the two arcs; the image recomputes them in each loop. If you find what stopped that sharing, it would land both trees' copies without the goto.
  > 
  > **0x00789B60 create-game (your Host_Game 0x7459A0), 99.8%.** One `lea ebx,[edx+edi]` operand order. C2's ids need about 19 more IL temps and 4 more globals than our text makes. An extra return adds 9 IL per site but reorders the frame. Your Host_Game exits where ours does, so no twin backs one.
- NEW comment by meastes at 2026-12-01T17:11:37Z:
  > Thanks, this is very useful; the List_Proc and Init_Control_Animation readings are with our attempts now. Both of your questions concern functions that are exact here, so here is what our text has. Both are base RA2, so treat the differences as leads, not as YR facts.
  > 
  > **Combo_Proc 0x005ECC60 (your 0x00617250), close path.** src/ownrdraw.cpp, the block under `if (data->IsEditFocus != 0)` (our name for your `dropdown` field):
  > 
  > 1. `ReleaseCapture();`
  > 2. `SendMessageA(GetParent(window), OD_SETTOP, (WPARAM)(HWND)data->IsEditFocus, 0);` with the field read inline, as in your form.
  > 3. `HWND dropdown_window = (HWND)data->IsEditFocus;`, a second read of the field into a named local, after the SendMessage. It feeds `DestroyWindow`, then the lookup, then the removal.
  > 4. The lookup is the `Get_Record(dropdown_window)` helper, not a written-out `getPointer`.
  > 5. `if (dropdown_data != NULL && dropdown_data->Back != NULL) { delete â€¦Back; â€¦Back = NULL; Surface_Count--; }`
  > 6. `Control_Table.remove((unsigned int const &)dropdown_window);`
  > 7. `data->IsEditFocus = 0;`
  > 
  > So the statement stays whole and the named local comes after it. That second read may be your fourth node; the helper lookup is the other candidate.
  > 
  > **Host_Game 0x007459A0 (your 0x00789B60).** src/wonline.cpp. We haven't placed your `lea` in our listing, so these are just the differences from your text ahead of it:
  > 
  > - `channel.reserved = channel.reserved + g_LobbyNumber;` where yours has `+=`. This is the only operand-shaped difference we see.
  > - The host address is built inline (memset of net and node, `ntohl`, four byte stores, an `IPXAddressClass`), with locals `ip_addr`, `net`, `node`, `address`, where yours calls a function.
  > - Four small helpers are inline bodies here (reset session players, show game options, leave current channel, close wait window) where yours calls named functions.
  > - The tournament test is written out (`Session.Type == GAME_INTERNET && Online_Session_State == 2`) where yours calls `Is_WDT_Session()`.
  > - `options.Load()` is called after `WOLOptionsClass` is constructed.
  > - Ours touches `Session.Start` and `Session.InitialStart`; yours doesn't.
  > - The return sites are the same.
  > 
  > The inline address build and helpers look like the likeliest source of extra IL temps, and the two Session fields of extra globals, but that is a guess, and some of these may be real differences between the games.
  > 
  > On Draw_Ellipse: agreed that the goto is a stand-in. We keep ours flagged for that reason and will post if we find what stops the sharing.
- NEW comment by gibbo101 at 2026-12-02T07:17:53Z:
  > Pooling notes on the list box, since all three of us seem stuck on it. Our `OwnerDraw::ListBoxHandler` (YR 0x00618D40) is now our last open function, and it looks like your `List_Proc` (meastes: 0x005F6690 on 1.006; @RobinDigitalPro: 0x5EE640 on 1.001, near-equal) is stuck on the same compiler machinery. Here is what an instrumented C2 showed us overnight, in case it saves you lanes, or your notes close ours.
  > 
  > Our C2 is 12.00.8447 (YR's Rich header has every game module at 8447). Robin's addresses are for 8168, so match by role.
  > 
  > **Where we are.** The natural form is 81.4% with 9 hunks: the WM_PAINT row index reloaded on the column loop's entry and exit edges instead of at its latch (+4 B, plus the jump-table tails after it), and one reload order after `sel_states->add` in the add case. The case order (insert before OD_ADDCOLUMN, Robin's L134 alias cap), the SURFACE sort and the Add_Node store order are settled in natural source.
  > 
  > **Two diagnostics each give a full byte match**, which tells us the gap is one allocator event, not a pile of small ones:
  > - hiding two free-list ids at the start of the split round for the `sel_states->add` grow block in the add case, and keeping them away for 20+ rounds;
  > - the two LB_DELETESTRING shrink temporaries 2 priority points lower, plus two ids hidden at the paint loop's split round.
  > 
  > (Three ids hidden at the paint loop's own round fix that reload alone.)
  > 
  > **What 8447 does, measured:**
  > - A split happens when a node takes a register (always EBX here) and leaves an uncoloured neighbour none. For 3+ webs, regions grow greedily in layout order: a block joins its first predecessor's region if one candidate register stays free across it, else it starts a new one, and marks go on region boundaries.
  > - Predecessor lists: jump predecessors first (oldest-attached first), the fall-through predecessor last; only loop headers differ (preheader first). Edge add 0x107098DD, graph build 0x1070A47E, block maker 0x1070A1C1. Layout follows IL order; nothing reorders after colouring.
  > - In the add case, the region that cuts the constants 0 and -1 and `data` at the grow blocks has EDI as its only free register, and EDI is fixed by three earlier blocks: the head, a WM_PAINT `bl` temporary and WM_PAINT's index. Swapping the add case's `length` arms (strlen first) makes the strlen block the join's first predecessor. That fixes both hunks but moves the layout, and the exe has the wcslen arm first: its join at 0x0061B55C has exactly one jump reference, from that arm.
  > - Web priorities don't move the paint reload at all: transplanting every priority, benefit and tie value from a form that fixes it changes nothing. The reload order follows piece ids, which follow web shape and earlier splits.
  > 
  > **Closed for us:** declaration weight and placement, the function head (already byte-exact), WM_PAINT loop forms, case orders (1,742 tried), 27 if/else arm swaps, LB_DELETESTRING forms, the inline budget (our text sits right at the edge where `Dictionary::keyHash` inlines; implicit NULL tests give byte-neutral room, but it wasn't the blocker), and the predecessor-order route above.
  > 
  > meastes, your F11 lane's "EDI taken in the preamble or dispatch before the GetWindowLong pointer takes EBP" sounds like the same wall from the other side. If either of you has found what decides that EDI take, or has a matched sibling whose head or dispatch differs from ours, we'd be glad to read it. We'll post back here if ours closes.

