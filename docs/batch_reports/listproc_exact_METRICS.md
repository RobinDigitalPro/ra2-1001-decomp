14,526/14,526 linked positions; ISD2 0 (slot 0, struct 0, reg 0); code 0x3730; frame 0x2d2c; calls 272/272; calldiff 0; tables 36/36. No block move or size compensation. 264 peer functions identical to P. The two new STEERING constructs are initialized locals. Neither adds any count anchor, aliasing, uninitialized read, volatile, pragma or assembly. All other constructs are inherited. Explicit annotation and keyword inventory follows the recorded command.
"D:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\github_lp16_20261202\setsel_index\published_83lexcos\bin\CL.EXE" -nologo -c -O2 -Ob2 -Gr -GR -DNDEBUG -Gy -DWIN32 -W0 "-ID:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\github_lp16_20261202\setsel_index\published_83lexcos\tree\src\m85\src" "-ID:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\github_lp16_20261202\setsel_index\published_83lexcos\tree\src\m85\include" "-FoD:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\github_lp16_20261202\setsel_index\published_83lexcos\exact.obj" "D:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\github_lp16_20261202\setsel_index\published_83lexcos\tree\src\m85\src\ownrdraw.cpp"
33:enum CountAnchorLevelLeptonH { CountAnchorLevelLeptonH_1, CountAnchorLevelLeptonH_2, CountAnchorLevelLeptonH_3, CountAnchorLevelLeptonH_4, CountAnchorLevelLeptonH_5 }; // level-2 1.001: COUNT ANCHOR (end phase, endE) 6 C1 symbol numbers: the count of the LEVEL_LEPTON_H definition (globals.h) that RA2_GEO_DROP removes; without it Control_Proc 0x1e6550 moves 2 B (GetWindowLongA / GetParent operands). Traced (W54, fe.py D_noinc / D_n2 / D_A6): -6 for every global and named local after globals.h, 0 with the anchor
379:extern bool Session_Busy; // level-2 1.001: COUNT ANCHOR (end phase, link8): no use left (Session_Busy is Session.NetOpen, Session+0x2374); removing the declaration changes Control_Proc 0x1e6550. Traced (endB 2026-12-02, W54): 1 C1 symbol sequence number (FE +0x28); without it every named local of Control_Proc is -1 (fetrace/numdelta: cls4 -1 x187), C2 renumbers the named webs (3,396 bytes differ). // RA2: as above
406:**	RA2: how far a sidebar-anchored control sits in from the edge (none in a game session).
1089:#pragma auto_inline(off) // level-2 1.001: Is_Tested_Control and Adjust_Control_Position call Is_Listed_Kind out of line
1103:#pragma auto_inline(on)
1327:// level-2 1.001: STEERING inline twin of Control_Animation_Art (same body): 1.001 expands it in Init_Control_Animation
2917:    ConvertClass *drawer_b = (ConvertClass *)Get_Button_Anim_Drawer(); // RA2: as above; level-2 1.001: STEERING redundant cast (the callee returns ConvertClass *; removing the casts changes Control_Proc 0x1e6550, names1)
3197:// level-2 1.001: STEERING inline twin of Play_Dialog_Move_In (GUIDE L84): 1.001 expands it in Control_Proc (its only
3199:// level-2 1.001: STEERING the twin is split into two top-level expansions (_Ready: session check, record lookup and
3208:    char (Dictionary<unsigned int, WinData>::*lookup)(unsigned int const &, WinData **) = &Dictionary<unsigned int, WinData>::getPointer; // level-2 1.001: STEERING member pointer: 1.001 calls getPointer (0x5F93C0) here
3886:// level-2 1.001: STEERING (own14) the animation fields are written through the cast of record->Animation; the two
3895:    // level-2 1.001: STEERING (own16) explicit temporaries for the image, the shape and the typing sound: together 15 front-end
3905:        int sound = Control_Typing_Sound((unsigned int)parent, window); // RA2: as above; level-2 1.001: STEERING temporary (see above)
3913:            Surface *image = (Surface *)Control_Image((unsigned int)parent, window); // RA2: as above; level-2 1.001: STEERING temporary (see above)
3925:                void const *shape = Control_Animation_Shape((unsigned int)parent, window, allocated); // RA2: as above; level-2 1.001: STEERING temporary (see above)
3960:	int value = kind; // level-2 1.001: STEERING named copy: +5 front-end units (C2 R9) keep the size in the 166..174 window that
4062:#pragma intrinsic(abs) // RA2: as above
4273:#pragma auto_inline(off) // level-2 1.001: Move_Child_For_Resolution calls Move_Centred_Control out of line (INFERRED, as for Is_Listed_Kind)
4285:#pragma auto_inline(on)
4360:    // level-2 1.001: STEERING a statement VC6 deletes (no code is emitted for it): with it the closing height
5711:	int count = hwndarray.length(); // level-2 1.001: STEERING named count (C2 R13 symbol-ID pools: gives 1.001's load order of the hoisted GetParent/GetWindowLongA imports in the owner walk)
5875:		for (int index = 0, scan = 0; index < hwndarray.length(); ++index) { // level-2 1.001: STEERING declare the traversal index first to match the modal-list register allocation.
6023:        // level-2 1.001: STEERING the new text is read from lparam directly (no named copy): keeps the TU label count that
6227:                    HWND dialog; // level-2 1.001: STEERING one dialog copy for both move-in halves (1.001 holds it in esi; a second parameter copy reloads it)
6354:	// level-2 1.001: STEERING style is declared before color: TU count-type frame-slot tie (GUIDE L103, AGENTS rule 6;
6405:					drawer = (ConvertClass *)Get_Button_Anim_Drawer(); // RA2: as above; level-2 1.001: STEERING redundant cast (the callee returns ConvertClass *; removing the casts changes Control_Proc 0x1e6550, names1)
7274:// level-2 1.001: STEERING return the record separately to preserve the keyHash call.
7365:// level-2 1.001: STEERING reference the child HWND to preserve its reload after GetParent.
7544:		goto call_original; // level-2 1.001: STEERING preserve the original default dispatch block.
8568:#pragma intrinsic(log) // RA2: as above
9446:	int bounded = pos; // STEERING: keep the bounded index local before the empty-list check.
9455:	(Vector_ + bounded)->~CellData(); // level-2 1.001: STEERING-COUNT plain element pointer (build12964 form, lp12): P's byte-distance form costs OD_SETCELL 6 lines (0x251d) under this List_Proc
10177:										Rect dim(0, 0, cell->surf->Get_Width(), cell->surf->Get_Height()); // STEERING: retain both surface dimensions in one Rect.
11546:// level-2 1.001: STEERING inline twin of Show_Dialog (same body, GUIDE L84). 1.001 expands Show_Dialog in both WM_INITDIALOG
11578:    // in one scope) plus the labelled STEERING temporaries below: together they give Default_Dialog_Proc the front-end size at which
11609:            int kind = *(WORD *)lparam; // level-2 1.001: STEERING named kind (front-end size for the C2 R10 inline budget; no code)
11625:            HGDIOBJ brush = GetStockObject(BLACK_BRUSH); // level-2 1.001: STEERING named brush (front-end size for the C2 R10 inline budget; no code)
11643:                int compare = wcscmp(text.get(), L""); // level-2 1.001: STEERING named result (front-end size for the C2 R10 inline budget; no code)
11648:            const unsigned short *tip = text.text(); // level-2 1.001: STEERING named text pointer (front-end size for the C2 R10 inline budget; no code)
