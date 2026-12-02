# Deferred to the end (user, 2026-11-21: "Maybe leave them as last ... if all the rest is done, it might give us clues")

These cases depend on the rest of their TU, or on context that is not available yet. Do not spend agent time on them until the surrounding code is complete; then revisit in this order.

| Item | Why deferred | Where the state is |
|---|---|---|
| startup WinMain 0x283970 (10070 bytes) | 1.001 `__LINE__` values show ~100 more source lines between TXT_DLL_INVALID (1904/1905) and TXT_VIDEO_ERROR (2048/2049); no reference has them. About 20 zero-code inline sites after Init_Keys are missing, ten Rect objects behave like named block locals, and the fileptr reload is merged once | w61_startup.claims.json, m85fix_startup.claims.json |
| queue Print_CRCs 0x221b90 (11223 bytes, hash order 1/16) + the faithful queue copy | matches by symbol-numbering coincidence; the faithful Wait_For_Players/Process_Receive_Packet break it | parked/queue_r6, KEY "VC6 symbol numbering" |
| HEADER_BATCH #14 (houstype CountryName) and #16 (ownertalk Port) | both faithful, but they cost Print_CRCs; apply together with the faithful queue copy | HEADER_BATCH.md |
| sidebar SelectClass::Action 0x2761a0 (3003 bytes, hash order) | one swapped reload pair once the geoconst includes are in; #14 happens to fix it | OPEN_PATTERNS sidebar note |
| planmgr Planning_Update 0x20bbf0 (4 bytes, hash order) | symgauge: 1 bit | w62_planmgr.claims.json |
| wonline Pick_Lobby, ownrdraw Trackbar_Proc | header-count / hash victims (dropped_w5c.json, dropped_trackbar.json) | dropped_*.json |
| palette SchemeNode names (0x1fae20 / 0x1faf00 swapped) | the faithful form is 2 bytes off (base/index order in the inlined Clear) | parked/palette_schemenode |
| the GAMECONST middle-5 initializers (sidebar, bounce, findpath) | not placeable by content; claim them by order once the TU is otherwise complete | TU_REATTRIBUTION.md |
| ownrdraw Focus_Next_Tab_Item 0x1d75d0 as `(HWND, bool)` | faithful (callers `setne dl`, callee `and esi,0xff`; 48/48 either way), but the changed mangled name costs Trackbar_Proc 0x1f30a0 (hash order, 8 offsets). wonline/mainopt/netdlg2 already call it with bool; apply together with the other hash-order fixes | header_backups/ownrdraw.cpp.before_focusbool_20261122 (the bool form is a 2-line change at lines 150/583) |
| wonline near misses confirmed hard by two independent agents (Claude + Codex batch 2, 53 variants): WOL_Game_Setup_Dialog_Proc 0x33d030 (57, tail placement), Create_Game_Channel 0x339df0 (3, operand order), Locale_Dialog_Proc 0x33f8e0 (4, slot), Handle_User_Leave 0x335d80 (2, edi/ebp), WOL_Buddy_Dialog_Proc 0x346940 (1 instr, inline cut), OnFind 0x350070 (1 inline site), OnUserList 0x34e040 (1 byte, lea operand order; near-miss body in parked/wol_v_wonline), Connect_To_Server 0x336a80 (inline gauge 5..12, parked/wol_v_wonline) | likely hash order (swaps) or a construct that is only visible once the TU is complete; revisit with symgauge when wonline is otherwise done | aistation_up/batch2_out/result/REPORT.md, agents/wol_*_wonline.claims.json "open", parked/wol_t_wonline |

Rule: when a TU reaches "everything else matched", re-run `tools/level2_symgauge.py` on its hash-order functions. A faithful complete TU should then either match, or show by its gauge offset how many declarations are still missing or extra.

## WinMain lead (2026-11-22): the "missing ~100 lines"
- 1.001 `__LINE__`: TXT_DLL_INVALID 1904, TXT_VIDEO_ERROR 2048, so 144 source lines lie between them.
- m85 1.006 startup.cpp: TXT_DLL_INVALID at line 743, TXT_VIDEO_ERROR at line 897, so 154 lines. The IPX "Network/DestNet" parser block (netbuf, strtok, BridgeNet, lines 809..) sits BETWEEN them.
- Our reconstruction: DLL_INVALID at 982 and VIDEO_ERROR at 1020 (38 lines), with the DestNet block BEFORE DLL_INVALID (lines 895-928). So the ~100 "missing" lines are most likely this IPX block and its neighbours, which in the 1.001 source come after the comctl32 DLL check, as in 1.006.
  - Check the 1.001 code ORDER of the DLL check against the DestNet parse.
  - If 1.001 also runs it before, the block may sit in a single-caller `static` helper that VC6 inlines. That keeps the code earlier while the source lines stay in WinMain's span, e.g. a helper defined in the middle.
- gibbo101 (YR 1.001 WinMain, attempts.csv 2026-11-21, 92.5% natural, forced match via dk8827's PR #306):
  - the frame slots match only when an inlined single-caller static `Read_Setup_Options` holds the netbuf/node/net/x/IPX locals beside RegisterClasses' inlined locals;
  - about 3 more named 4-byte locals in the surface and mouse setup.
  - Their WinMain source is not in the repository; only the notes are, in data/attempts.csv rows 2611/2804/3207/3944/3986 and docs/AGENTS.md:281. BUGS.md: the DestNet parser writes the node without a length check.
- 2026-11-22 WinMain agent result:
  - The IPX-order explanation is REFUTED: the 1.001 DestNet parse runs before the DLL check, and CRITICALLY_LOW is at 1830 < 1904.
  - A Read_Setup_Options static helper (modelled on EA RA1 STARTUP.CPP; INFERRED) gives 1.001's inline cuts and slots. WinMain went from 4609 to 689 bytes, and its frame is now equal (0xe0c).
  - Still open:
    - the fileptr reload around `new ZBuffer`;
    - one more named 4-byte local in the Parse block (fileptr..netptr);
    - about 106 source lines after the DLL check with no code (comments or disabled code).
  - Notes: agents/m85fix_startup_winmain.claims.json.
- 2026-11-22 WinMain round 2:
  - 486 bytes / 22 masked hunks (from 4609 / 219). The frame is EXACT: every ebp offset maps +0, size 0xe0c.
  - The only difference left is the order of `mov edi,[ebp-0x70c]` against `xor esi,esi` in the ZBuffer and ABuffer arms. This is a HASH-ORDER case: symgauge matches fully with N=59 dead externs before WinMain (or N=26/46/59 after `HANDLE AppMutex;`).
  - Meaning: the original startup.cpp has more declarations before WinMain than ours. Revisit when startup.cpp is otherwise complete. Do not add probes.
  - The ~106 extra source lines after the DLL check are still unexplained (no byte effect); the `#line` workaround stays.
  - Notes: agents/m85fix_startup_winmain2.claims.json; sweeps in W/build/level2/symlab/wm2_*.
- **2026-11-22 14:18 UTC: WinMain MATCHED and CLAIMED** (`_WinMain@16`, 10080 bytes, all bindings verified; startup.cpp 90/90).
  - The last bit was symbol-numbering order. The Read_Setup_Options prototype moved to the RA1 STARTUP.CPP position (before VideoBackBufferAllowed). This is weak evidence: 11 of 12 natural placements match. If a later edit flips it, re-run symgauge rather than tuning with dead declarations.
  - Also needed: sun.h CONFIG_FILE_NAME became "RA2.INI", and checker support for SEH (VC6 library functions from level2_library.json, the absolute __except_list = 0, and $L code labels inside claimed functions).
  - Still open, with no byte effect: the ~106 lines after the DLL check and ~950 lines before RegisterClasses (`#line` workaround).
- 2026-11-22 queue g3: Queue_AI_Multiplayer is MATCHED (TS order in Generate_Real_Timing_Event).
  - The faithful combined copy parked/queue_g2/queue_g2_faithful.cpp also matches Wait_For_Players (5307), Process_Receive_Packet (1117) and Draw_Sync_Bars (741), +7165 bytes in all. But Print_CRCs goes 8 bytes off (hash order). symgauge just before Print_CRCs matches at N = 17 and 47.
  - Draw_Sync_Bars needs an extern `RGBClass const` RedColor (255,0,0) at 0xa9e351, defined by the rgb.cpp initializer 0x233fb0: a header proposal for rgb.h. Applying it removes one queue initializer, so 6 `_$E` renames follow (map in notes.json).
  - Apply all of this together, as the Print_CRCs item, once the rest of queue.cpp is complete.

## A6 media round (gap agent, 2026-11-22): no match; proposed as deferred / matched-asm candidates
Counts unchanged: wave.cpp 31/31, voxel.cpp 21/21, unvqtblc.cpp 6/6; no P source edits. All four are stuck in BOTH our rounds (m85fix, fable11/13, m85fix11, g2, A6) and gibbo101's YR counterparts (attempts.csv up to 2026-11-20).
- wave Build_Wave_Shape 0x318470 (2368 bytes, same size, ~27 bytes): early `push esi` (&WaveStartMiddle, +0x431) and the start_right copy (+0x597) are scheduling-only. A6 varsearch (W/analysis/level2/parked/wave_g2/bws1.json, bws2.json, with results): statement orders of StartCoord/PositionCoord/EndCoord/Count/Vertices, distance2d_f position/type, dz position, ctor-form start vectors, a named WaveStartMiddle reference: all neutral or worse. Same two spots unsolved in gibbo YR Draw_NonMagnetic.
- voxel Init_Voxel_Matrices 0x30cc20 (3290 bytes, same size, 25 bytes): esi/edi swap of the zero/i*12 web against &LightDirectionVectors[i]. A6 (parked/voxel_g2/vox1.json): references at the loop top, `Matrix3D(true)`, `i < 256`, inline theta, indexed tilt_matrix operand: all identical code. gibbo: TibSun's all-reference loop has the right registers but a 3-byte-short `[esi+4]` load.
- wave Load 0x316d90 (349 bytes): gauge unchanged (needs +3 inline call sites after the placement new; m85fix11/fable11). gibbo's matched YR Load has the same 5 sites plus only the YR Type==3 branch; no natural +3 construct found. Would also emit 0x319290 (DVC<CellClass*> ctor, 93 bytes).
- unvqtblc UnVQ1_4x2_Table 0x300c60 (923 bytes): parked/unvqtblc_g2 (~32 masked hunks) and gibbo's 77.1% bank (constant 2 hoisted into ebp) remain best; not re-run.
- Notes: W/analysis/level2/agents/m85fix_{wave,voxel,unvqtblc}_g2.claims.json "open" (A6 entries). Suggest: no further Claude rounds; revisit with symgauge when the TUs are otherwise complete, then consider the matched-asm fallback.

## A6 media (2026-11-22): no match in 2 rounds (g2 and A6) plus gibbo101; deferred, a Codex candidate
- wave Build_Wave_Shape 0x318470: same size, about 27 bytes off at two spots.
  - At +0x431, the early `lea esi`/`push esi` of &WaveStartMiddle comes before the EndCoord stores.
  - At +0x597, the start_right copy is scheduled against the dz integer work.
  - Neutral variants: Count order, constructor-form vectors, a named Point2D&.
  - Worse: an early distance2d_f (34), dz moved earlier (76), EndCoord before PositionCoord (39).
  - gibbo101 has the same two spots unsolved in YR Draw_NonMagnetic.
  - Specs: W/analysis/level2/parked/wave_g2/bws1.json and bws2.json.
- voxel Init_Voxel_Matrices 0x30cc20: same size, 25 bytes off, with an esi/edi swap in the light-vector loop.
  - Reordering the quaternion identities scores 16 hunks, but it is wrong against 1.001.
  - gibbo101 has the mirror problem: the registers are right, but one load is 3 bytes short.
  - Spec: parked/voxel_g2/vox1.json.
- wave Load 0x316d90: 1.001 behaves as if there were 3 more inline call sites after the placement new, and no natural construct for that was found. gibbo101's YR Load is the same apart from the Type==3 branch. The Swizzle_Pointer form is unknown.
- unvqtblc UnVQ1_4x2_Table 0x300c60: the best is about 32 masked hunks (the parked g2 bodies); the gibbo101 bank reaches 77.1%.

## building Captured 0x443f0 (2026-11-22, three rounds: B6, B12, B16): deferred, a Codex candidate
- 1.001 is 3312 bytes. With 6 natural edits and 1 dead probe in the window between Power_On and the Distance condition, it has 0 byte differences. One natural inline unit in that window is still missing.
- Window rules (B16):
  - Any top-level inline call counts as a unit. Asserts and named locals do not.
  - The real Production_Status_Changed member is one unit lighter than the free stand-in.
  - Sites inside Adjust_House_Power break Power_On/Do_MISSION_DECONSTRUCTION.
- Notes: agents/m85fix_building_b16.claims.json, b12_building/parked_captured_gauge.json.

## house Random_Cell_In_Zone 0xebf50 and Where_To_Place_Building 0xef8c0 (B3 and B20, 2026-11-22): deferred
- Random_Cell_In_Zone, 1280 bytes with a 20-byte jump table, best 22 hunks. 1.001 stores the masked dir and reads the fraction back from memory; VC6 always forwards it from eax. About 450 helper variants were tried. Next: caller-side forms or the declaration of the caller's dir.
- Where_To_Place_Building, best 42 hunks. The static-table Cell temporaries are packed into one slot group in a different order. That order is neither by $T number nor by first use; it looks like an A3-type weight effect.
- Notes: agents/m85fix_house_b20.claims.json.

## ownrdraw _$E107 0x1d7450 (Control_Table Dictionary destructor) and _$E109 (B1, B21, 2026-11-22): deferred, a hash-order area
- The only difference: 1.001 calls ??_GWideWstring out of line inside the inlined ~WinData. 1.001 spends more inline budget in the ~Dictionary -> clear -> DNode -> ~WinData chain.
- Only probes match (asserts or dead calls in a TU-local specialization of ~Dictionary/clear). Trackbar_Proc 0x1f30a0 breaks or holds depending on the count.
- Untested lead: gibbo's HWND key type for the control table, a large edit that renames the claimed Dictionary symbols.
- _$E109 0x1d73b0 passes the forward rule once _$E107 matches.
- Notes: agents/b21_ownrdraw/parked_e107_gauges.json.

## End-phase hash-order package: header changes that only lose queue Print_CRCs 0x221b90 (2026-11-22)
Print_CRCs (and WinMain in one case) breaks with almost any header change that adds symbols, because of the hash or symbol-numbering coincidence. These changes each unlock real matches and wait for the moment Print_CRCs is solved as part of the package:
- **techtype.h, Unused2 as a class-typed member** `TechnoUnused2 { TechnoUnused2(void) : Value(0) {} }` (F7, INFERRED; evidence: the NoInit ctor 0x2cfc50 also zeroes +0x390). It unlocks the TechnoTypeClass main ctor 0x2cf0b0 (2976 bytes) and loses Print_CRCs (4 bytes).
  - Files: agents/f7_techtype/ (edits.json, header_patch.json, hdrcheck result).
- **script.h, the ScriptTypeClass::Detach override** (B31). It unlocks script 0x260150 and loses Print_CRCs plus WinMain (486 bytes).
  - Files: agents/b31_script/.

## team TeamClass::AI 0x2ad120 (B26, F1, F6, F10; 2026-11-22): deferred
- 10 hunks, the scratch-register rotation only. 1.001 has X=edx at the inlined MOVECELL, which needs +1 or +2 single-use temps between DESTROY_MEMBERS and MOVECELL. Nothing outside the window can move it, because From_Name resyncs the pointer.
- The remaining leads are type-level:
  - the `mov ecx,offset Map` this-load of Find_Nearby_Shroud as a rotation temp in 1.001 (the global Map declaration);
  - the Zone load as a single-use temp.
- Both need a header test with hdrcheck, so they belong with the hash-order package if they touch shared headers.
- Notes: agents/f10_team, f1_team, f6_team.
- **2026-11-22 (user): "If more functions work if we break print_crc, then the others might be correct and print_crc wrong."** Adopted as the working hypothesis.
  - The techtype.h change has independent evidence, so Print_CRCs' current match (11,232 bytes, only 4 bytes affected) is probably the coincidence.
  - F14 now looks for the faithful Print_CRCs source UNDER the techtype.h change. Everything is applied together once the combined hdrcheck loses nothing, so coverage never drops: dropping Print_CRCs now would trade 11.2 KB of matched code for 3 KB.
  - The script.h change also breaks WinMain (486 bytes) and stays a second stage.
- **2026-11-22 (user): "Test the 2 paths independently before making conclusions."** PATH A (F16): Print_CRCs is right, so find a techtype form that loses nothing. PATH B (F14): techtype.h is right, so re-match Print_CRCs under it. Each writes agents/<folder>/verdict.json. Decide only after comparing the two.
- **PATH B result (F14, 21:20 UTC): inconclusive, but a strong package.**
  - techtype.h + script.h + the faithful queue copy (parked/queue_g2/queue_g2_faithful.cpp: the 1.001 forms of Wait_For_Players, Process_Receive_Packet and Draw_Sync_Bars, extern SyncBarOutlineColor, the 1.006-only functions removed) together give 0 differences for Print_CRCs and WinMain.
  - It adds byte-identical TechnoTypeClass ctor (2976), ScriptTypeClass::Detach (144), Process_Receive_Packet (1120), Draw_Sync_Bars (752), and probably Wait_For_Players (5307).
  - hdrcheck snap11/f14_comb2: lost 7, all queue `_$E` renames (byte-identical under new names; the map is in agents/f14_printcrcs/notes.json).
  - techtype.h ALONE does not match naturally.
  - Mechanism: two adjacent spill reloads (i/housep) after fprintf at 4 loop bottoms, driven by a TU-wide declaration hash (period 64).
  - Files: agents/f14_printcrcs (combined_patch.json, edits.json, verdict.json).
  - Waiting for PATH A (F16) before deciding.
- **PATH A result (F16, 21:30 UTC): NOT SUPPORTED.**
  - No loss-free form exists in the current headers: any change in declaration count or layout breaks Print_CRCs, and no existing 4-byte type with an inline dword-storing ctor exists.
  - The ctor body form is refuted (the store lands at the wrong place).
  - So Print_CRCs' current match depends on our exact declaration set, i.e. on TU history.
- **COMPARISON (coordinator):**
  - A has no natural solution. B gives a consistent package of independently derived natural edits: techtype.h class member, script.h Detach, the 1.001 forms of three queue functions. Under the package Print_CRCs and WinMain are both 0, there are 4-5 new matches (about 10 KB), and hdrcheck only renames 7 queue `_$E` initializers.
  - RECOMMENDATION: apply the B package. Waiting for the user's go-ahead.
- **APPLIED 2026-11-22 21:33 UTC (user: "Use path B"):**
  - What went in: techtype.h (TechnoUnused2 class member), techtype.cpp, script.h (Detach override), script.cpp, and the faithful queue.cpp (24 edits). The 7 queue `_$E` initializers were renamed by move plan pathB_queue_E_renames. Backups are in W/analysis/level2/pathB_backup_20261122.
  - New claims: TechnoTypeClass ctor 0x2cf0b0, ScriptTypeClass::Detach 0x260150, Wait_For_Players 0x21c680, Draw_Sync_Bars 0x21e510. Print_CRCs and WinMain still match.
  - Process_Receive_Packet 0x21df30 is byte-identical but waits for its callee Extract_Compressed_Events (an unverified binding).
  - Full check: 17,592/17,592, 0 conflicts, 0 overlaps, coverage 90.07%.

## Parked changes that each cost one or a few existing claims (user question 2026-11-22; re-test after path B)
Several of these cost Print_CRCs, whose hash state changed with path B, so all are re-tested now (F21):
1. **HEADER_BATCH #16, ownertalk.h:** remove `unsigned short Port` (1.001's entry is 40 bytes). Unlocks 8 ownertalk functions (2406 bytes). Cost: Print_CRCs (before path B).
2. **HEADER_BATCH #25, voc.h:** the TS Sound_Effect inline (replaces mech's INFERRED Scold_Sound). Gains 0 (faithfulness only). Cost: Print_CRCs.
3. **HEADER_BATCH #23, abstype.h:** `int operator == (char const *) const`. Cost: Is_Type_Named 0x1cae60. Gain: a bullet near miss.
4. **HEADER_BATCH #20, abstract.h/object.h:** a Center_Cell class inline. Gains 0, 4 hash-order losses.
5. **HEADER_BATCH #26:** costs base Read_INI, uicmnds Is_Techno, unit Draw_It (the TU-local helpers stay).
6. **H2 parked velocity.h** (the body-form copy ctor, the converting ctor, the missile line). Missile goes 327->66 bytes. Cost: house AI_Build_Defense (4 bytes) + Print_CRCs (12), both two adjacent spill reloads swapped (the hash class).
7. **ownrdraw _$E107 for-loop candidate** (Codex batch 14). Unlocks _$E107 and then _$E109. Cost: 2 other functions (which ones: see batch14_out).
8. **F11:** the do/while(0) SetWindowLong form in all 11 dialog procs (only Locale_Dialog_Proc has it now). Cost: OnChannelJoin 4 bytes, no extra gain.
Not this pattern: #15 ownrdraw.h (lost 69), the B3 ddist.h form (lost about 20), #4 timer.h (needs a claim move).
More of the same pattern (added 2026-11-22 after the user's follow-up question):
9. **ownrdraw Focus_Next_Tab_Item (HWND, bool):** faithful, but costs Trackbar_Proc (hash order).
10. **HEADER_BATCH #14 houstype.h CountryName ctors:** unlocks the HouseTypeClass ctor 0xf85f0 (600 bytes), reportedly also fixes sidebar SelectClass::Action (3003 bytes), adds declarations; never fully hdrchecked.
11. **wonline unclaimed near-miss bodies OnFind/OnGameStart:** left out because they turn OnChannelJoin (5.3 KB) into an esi/edi swap.
12. **ownrdraw _$E116:** at the TU end instead of its faithful place, to protect Trackbar_Proc.
Recurring hash-order victims: Print_CRCs, Trackbar_Proc, OnChannelJoin, Pick_Lobby, Draw_Player_List, unit Draw_It, mapgen 0x183940, SelectClass::Action. F21 re-tests all 12 grouped by victim.

## F21 re-test of the parked changes on snap12, after path B (2026-11-22)
Each item was run alone (full level2_hdrcheck for header items, a TU rebuild for TU-local items), then all 64 subsets of the six header items over the victim TUs. Files: W/analysis/level2/agents/f21_retest (summary.json, patches/, sweep1_table.txt, log_*.txt).

| # | Change | Lost on snap12 | Gained | Verdict |
|---|---|---|---|---|
| 1 | #16 ownertalk.h Port removal | none | 6 ownertalk functions (the other 2 are already claimed) | **loss-free, ready** (01_ownertalk_port/) |
| 2 | #25 voc.h Sound_Effect | WinMain (486) | none | parked; Print_CRCs now holds |
| 3 | #23 abstype.h int operator== | Is_Type_Named (9, real code) | none | **closed: refuted**. Every 1.001 caller of 0x4107c0 and of 0x5cae60 tests `al`, so operator== returns bool |
| 4 | #20 Center_Cell inline | mapgen 0x183940, Trackbar_Proc, Print_CRCs, WinMain, Draw_Player_List | none | rejected |
| 5 | #26 Is_Techno inline | Trackbar_Proc, Print_CRCs, OnChannelJoin, uicmnds Is_Techno (4, real) | none | parked. With `bool flag` (p26b) the uicmnds copy matches and only the three hash-order victims remain |
| 6 | H2 velocity.h (rebased) | none alone | no claim (missile 327 -> 66 bytes) | parked: together with #16 it costs Print_CRCs (4) |
| 7 | ownrdraw ~WinData for-loop | ~WinData 0x1f7ff0 (31), DNode ??_G 0x1fa1a0 (55): real code, not hash order | _$E107, _$E109 | parked |
| 8 | F11 do/while(0) in all dialog procs | OnChannelJoin (4) | none | parked; holds only together with #25 or #20 |
| 9 | Focus_Next_Tab_Item (HWND, bool) | none (Trackbar_Proc holds) | faithful signature; the claim moves to `?Focus_Next_Tab_Item@@YI_NPAUHWND__@@_N@Z` | **loss-free, ready** (09_focus_bool/) |
| 10 | #14 houstype.h CountryName | AI_Build_Defense (4), Print_CRCs (8), WinMain (486) | HouseTypeClass ctor 0xf85f0 (608 bytes). SelectClass::Action 0x2761a0 is not fixed | parked; best subset #25+#14 loses only Print_CRCs (8) |
| 11 | wonline OnFind/OnGameStart bodies | none (OnChannelJoin holds) | none | neutral; apply when the bodies match |
| 12 | ODTooltip at its faithful place (_$E116) | Trackbar_Proc (8) | placement only | parked; no tested partner keeps Trackbar except #20 |

- Verified package: #16 + item 9, full hdrcheck f21_pkgA: 0 real losses (the one listed loss is the renamed Focus_Next_Tab_Item claim). Adding item 11 and the b21 ~WinData move (f21_pkgB) changes nothing.
- Victim classes: Print_CRCs, AI_Build_Defense, OnChannelJoin and Trackbar_Proc are swaps of two adjacent loads or stack slots; WinMain is one 486-byte numbering shift, the same under #25, #14 and #20, and #25+#14 or #25+#26 cancel it.
- Loss-free alone does not add up: #16 and H2 each lose nothing, and together they lose Print_CRCs. Run hdrcheck on the exact set that is applied.
- Trackbar_Proc under item 12 (symgauge, externs at ownrdraw.cpp line 148): 2 code variants; it matches for N = 7, 10, 11, 13-18, 27-46, 51-61, and not for 0-6.
- No faithful change to a victim's own TU was found for Print_CRCs, WinMain or Trackbar_Proc beyond the queue copy already applied in path B.

## face.h DirType operator>= conflict (P6, 2026-11-23)
fly Nearing_Target 0xbe390 and the COMDAT 0xbf7a0 match with the assignment-count body `{ int a = As_Int(); int b = rvalue.As_Int(); a = abs(a); b = abs(b); return(a >= b); }` (gibbo101 include/face.h @f522351dd2 as the lead), but hover Process 0xfb4c0 then also cuts the comparison (1750 bytes), and Zone_Reset, Print_CRCs and SelectClass::Action move by hash order. Every body that cuts in fly without gauge sites also cuts in hover (6 bodies gridded). Needs either a hover form that keeps its inline expansion under that body, or an end-phase hash-order package. Files: W/analysis/level2/agents/p6_fly/.

## houstype.h CountryName constructors (Codex batch 25, 2026-11-23)
HouseTypeClass::HouseTypeClass(char const *) 0xf85f0 (608 bytes) matches with two CountryName constructors in houstype.h (`CountryName() {}` and `explicit CountryName(char const *)`, meastes houstype.cpp as reference) plus edits_houstype_1.json, but the header change costs three hash-order victims: map Zone_Reset 0x14c060 (4 bytes), one sidebar claim and one startup claim (46 users checked; queue/Print_CRCs kept). Reverted (apply_b25_houstype_h). Same class as the face.h case above: solve together in the end-phase hash-order package. Files: W/analysis/level2/aistation_up/batch25_out/.
- UPDATE 2026-11-23 11:55 UTC: the face.h DirType conflict above is RESOLVED differently: Codex batch 26 matched fly Nearing_Target and 0xbf7a0 with a fly-local tolerance type and a stand-alone comparison in fly.cpp (no face.h change). The houstype.h case remains (Codex batch 27 victim rematch).
- UPDATE 2026-11-23 12:55 UTC: the houstype.h case above is RESOLVED by the victim rule: Codex batch 27 found forms of Zone_Reset, SelectClass::Action and WinMain that match under the new header; the package is applied and the HouseTypeClass constructor is claimed.
- 2026-11-23 count-type, end phase: queue.cpp SyncState ctor/dtor 0x21ad30/0x21ad80 (batch 38): matches only with a dummy local `enum { LayerCount }` (kind 2, AGENTS.md rule 9).
- 2026-11-24 count-type end phase (batch 48, several rounds without gain; Can_Repair_Bridge was later closed by the gibbo 8c1df26 port, batch 54): Spread_Units_Around_Cell 0x220ac0 (4), Do_MISSION_MISSILE 0x480f0 (10), Can_Repair_Bridge 0x166110 (3), Read_RMG_INI 0x176750 (97), Init_Voxel_Matrices 0x30cc20 (25), Projectile_Motion 0x190670 (51), Reposition_Sidebar 0x2770d0 (1), Send_Statistics_Packet 0x28e3f0 (1), Search_For_Tiberium_Weighted 0xcb740 (2), StripClass::Draw_It 0x274f90 (2). Revisit with kind-2 declarations or matched-asm at the final-exe stage.

## 2026-11-25 deep_p1 result (job 7ee55e10): the hash-order package is APPLIED
The techtype.h Unused2 member, the script.h Detach override and the faithful queue forms are already in the tree; Print_CRCs (batch 63 form: Frame read directly, house iterator at first traversal) and WinMain are exact under them (A = B; 5,336 claims in 97 TUs, 1,753,501 bytes). Decision A, no integration change. Print_CRCs still loses 4 bytes when real declarations are added to queue.h (removals are safe): after any change in this closure, rerun the A/B/C comparison (GUIDE V5). 300 of 814 Print_CRCs relocation targets are still open bindings (not byte differences). Report: batch_reports/deep_p1_REPORT.md.
- **SyncState ctor/dtor 0x21ad30/0x21ad80 (2026-11-25, batch 67):** byte-exact as separate out-of-line definitions (80/80, 32/32), but emitting them shifts 4 bytes in Print_CRCs (TU count effect, GUIDE V5/L22). End phase, together with the Print_CRCs count fix.
- **3 member stubs (2026-11-25, batch 76):** InfantryClass 0x1089d0 (ret 4) and UnitClass::Deploy/Undeploy 0x2f3270/0x2f3280 (ret) are exact as sources, but their two new member declarations in infantry.h/unit.h cost Print_CRCs and WinMain (count effect, GUIDE V5). Count-type, END PHASE: apply together with the Print_CRCs count fix. Sources and patches parked in W/analysis/level2/parked/b76_member_stubs.

## BulletClass::AI 0x5f380 (2026-11-28, Claude agent bullet1)
- Register-weight tie, non-count: every form reproducing 1.001's X/Y hold across __ftol (+0x1043) moves bridge_height from EDI to EBX in the ballistic step; count probes flat. Retry with a real-use source search once the full TU and headers are final.
- Header candidate: `TVelocity3D(BASECLASS const & planar, T z) : BASECLASS(planar), Z(z) {}` in velocity.h (gibbo has it) would remove the `double z` steering line; deferred because of V10 (count effect on Print_CRCs/WinMain).

## Do_MISSION_MISSILE 0x480f0 and BulletClass::AI 0x5f380 (2026-11-28, Claude agent own4)
- Do_MISSION_MISSILE: 10 bytes, one warhead load scheduled after a push instead of before the shift; flat across deep d1 (739 sources) and own4 (56 specs incl. L58/L59). Codegen-only tie from the surrounding block (a micro TU schedules it naturally). End phase, with the full file linked.
- BulletClass::AI: register-weight tie with two witnesses: (a) `int x = (int)position.X; ...; coord = Coord(x, y, z);` after the impact block fixes +0x1043 but flips bridge_height/mask to EBX/EDI (2447 bytes); (b) the same conversion before the impact/forced stores keeps EDI but misorders those stores (isd 117). Untried lever: the 1.001 Ballistic_Move inline level as a whole (L50). End phase.

## MapGeneratorClass::Read_RMG_INI 0x176750 (2026-11-28, Claude agent own5)
- 97 bytes: one inline choice of VectorClass<int>::Clear in temporary destructors, coupled with the site-2 operator= and ~CCFileClass; no count state of ~330 builds gives all three original choices. Inline-budget tie, likely a shared-header cost; retry in the end phase with the full file linked.

## Link phase: per-module header constants (2026-11-28)
- super.cpp (geoconst2.h) and voxel.cpp (geoconst1.h + geoconst2.h) now define their own copies of header constants, as 1.001 does per module. Because globals.h declares several of them `extern` first, CELL_SLOPE_ANGLE, CELL_DIAG_SLOPE_ANGLE, BRIDGE_LEPTON_HEIGHT, CELL_NONE and COORD_NONE become EXTERNAL definitions in both objects: a linked build may report LNK2005. Resolve in the link phase (e.g. drop those extern declarations for the defining TUs), keeping the per-object bytes.
- Dedupe: voxel.cpp now emits the 13 GAMECONST initializers at 0x30c8a0..0x30ca70 that src/ra2/unnamed/TU_70C8A0.cpp claims (and src/ra2 Super.CPP init claims overlap super.cpp). One owner per function (rule 10) in the dedupe pass.

## SidebarClass::Reposition_Sidebar 0x2770d0 (2026-11-28, Claude agent gib5)
- 1 byte, count-type, invariant under 127 natural forms; meastes calibrated the same twin. End phase (count-type, kind-2 dummy declaration allowed there).

## MapRegionClass::Split_Region 0x16bd10 (2026-11-28, Claude agents own5, own9, own10)
- Register-allocation tie: 1.001 does not keep i (eax) or this (ebx) in registers through loop 3 (an 8-byte `jmp; mov eax,[i]` head, latch reload of i, late reload of ebx); ours keeps both across the continue edge. Nothing inside loop 3 moves it (~130 compiles: loop spellings, declaration order/scope, per-loop counters, region locals, 75 own9 knobs, gauges); only cutting the `remaining` loop shifted it, so the cause is elsewhere in the function; the slot pairing also differs (1.001 pairs i with node). Best witness own10/result/mapgen_split_witness (1389 bytes, right size 4016, call list and frame). Next: slot pairing and the loop-1 swap at +0x41a; corpus of ~35 jmp-over-reload heads in claimed mapgen.cpp functions (own10/scanhead.py).

## Create_Game_Channel 0x339df0 and Spread_Units_Around_Cell 0x220ac0 (2026-11-28, Claude agent own11)
- Both are 1.001-specific operand/reload-order ties: the 1.006 binary (and meastes' exact 1.006 body for Spread_Units) has OUR order. Count probes, flags and rewrites flat. End phase with the full file linked.

## Exit_Object 0x402b0 and Dropship_Screen 0xa68a0 (2026-11-28, Claude agent gp1): COUNT-TYPE, coupled
- Dropship: base/index order flips at K mod 32 = 13..27 initialised dead locals, but the +0x16ec lea needs K < 8. Exit_Object: `add edx,ecx` at 14 probes but the frame shrinks 0x12c -> 0x128; one period-32 counter. Both need an end-phase count anchor (labelled kind-2 dummy declaration allowed there, AGENTS rule 9).

## Commutative operand order is count-type (2026-11-28, Claude agent c2study, C2.DLL rule)
- VC6 C2.DLL sorts commutative operands by a rank key whose low 16 bits hash symbol IDs; only the function's own initialized locals move it. Operand-order residues therefore are count-type: Create_Game_Channel 0x339df0 (both 1.001 forms at K=78..86), and very likely Exit_Object 0x402b0 and Dropship_Screen 0xa68a0 (period-32 flips, agent gp1). End phase: a labelled kind-2 count anchor per function (AGENTS rule 9), chosen with the rank-key rule (docs/level2/lessons/C2_RULES_20261128.md).

## Do_MISSION_MISSILE 0x480f0 and BulletClass::AI 0x5f380: register-pressure ties (2026-11-28, Claude agent gp3)
- Do_MISSION_MISSILE: the warhead load takes 1.001's position when any one real value goes away (yaw live past Create_Bullet, speed's memory home, the discarded Get_Height_GL call); one extra live int puts it back. 24 velocity.h forms did not help. BulletClass::AI +0x218: the same scheduler effect in reverse. End phase.

## UPDATE 2026-11-28: Spread_Units_Around_Cell 0x220ac0 is MATCHED (Claude agent gp4, early `closest = NULL` initialisation); remove it from the end-phase list. Extract_Compressed_Events stays (scheduler tie).

## MapClass::Set_Map_Dimensions 0x145970 (2026-11-28, Claude agent gp5): COUNT-TYPE
- The bitfield-copy links' 2-/3-operand forms are the commutative operand sort (GUIDE L76): target restore state [49], P [29]; >950 natural variants never reach it. End phase: count anchor chosen with the rank-key rule (lessons/C2_RULES_20261128.md); the cellcount edi/ebp tie with L78 (lessons/C2_RULES_2_20261128.md).

## UPDATE 2026-11-28: MapRegionClass::Split_Region 0x16bd10 is MATCHED (Claude agent gp7); remove it from the end-phase list.

## UPDATE 2026-11-28: MapGeneratorClass::Read_RMG_INI 0x176750 is MATCHED (Claude agent gp8); remove it from the end-phase list. Set_Map_Dimensions (sm3): restore link [29] is already the cheapest reachable state; the 573 count-type bytes need the end-phase anchor; starting point for the entry 17 bytes: sm3/else_base.cpp.

## HouseClass::Random_Cell_In_Zone 0xebf50 (2026-11-28, Claude agents gib3, sm2, sm4, sm6, sm7): defined-behaviour floor 141 bytes
- 1.001 writes the 16-bit Facing and then reads the whole Raw dword whose upper half was never written; only the low word reaches the result. Every defined form needs one extra store (+4 bytes) that 1.001 does not have. Witness sm7/work/E6.cpp: function-scope dir + tail block, frame 0x34, all five cases exact relative to their position; without the defining 4-byte init it would differ by 5 bytes only. Byte equality needs a USER ruling: accept 1.001's uninitialised upper-half read as a labelled exception (kind 3 is rejected by AGENTS rule 9), or the matched-asm fallback in the end phase.

## 2026-11-29 (agent small1) count-type, end phase
- SidebarClass::Reposition_Sidebar 0x2770d0: 3 bytes, two commutative operand swaps (L76); 1 byte before the Recalc match, which removed a dead helper.
- Create_Game_Channel 0x339df0: 3 bytes, two commutative operand swaps (L76). No more spelling searches.

## End-phase review of code-free steering (user, 2026-11-29: "Ok for kind 1 steering. We'll see what happens in the end. Just make a clear note of it")
Statements that VC6 deletes without emitting code, accepted as kind 1 for now, to be re-judged when the final exe is built
(keep, replace by a natural form, or reclassify):
- OwnerDraw::Adjust_Control_Position 0x1e1760 (ownrdraw.cpp): `if (kind == 0x102) { x += 0; }` gives the final height compare 1.001's operand order (meastes ab17dba form; agent own12). A NOP is not an alternative: it adds a byte and inline asm changes the whole function.
- Same family, accepted earlier: the dead `= 0` / `= NULL` inits of GUIDE L77 and the redundant `continue` of L79 (Split_Region); see REMATCH.md.
- SurfaceCacheClass::CachePCX 0x281d00: 9 bytes, reload-order tie of this/bpp at the bpp==2 join (C2 rule R2); 16 variants flat (agent small2, 2026-11-29).
- WorldDominationTour::Selection::Show_State 0x323340: 12 bytes, scratch-register pick for `state` (+0xf5) and a commutative add (+0x1b7) (agent small2, 2026-11-29).
- BulletClass::AI 0x5f380: 6 bytes, R6 register-priority tie (bridge_height edi vs ebx); X,Y,Z store order reachable only with the flip (agents bullet2, gp9, 2026-11-29).
- BuildingClass::Do_MISSION_MISSILE 0x480f0: 10 bytes, scheduler/register-pressure tie; gibbo's text equals ours; >800 forms flat (agent gp9, 2026-11-29).
- IsometricTileTypeClass::Draw_Tile 0x12a490 (3422) and XSurface::Draw_Ellipse 0x360000 (1198): register web-priority (R6) residues with call list and frame equal; hand variants exhausted (agent port1, 2026-11-29). Reopen only with a web-priority tool or a matched twin.
- CChatEventSink::OnUserList 0x34e040: 1 byte, commutative lea operand order inside the inlined ArrayList<User>::get (agent wol1, 2026-11-29).
- Net2DecodeGameopt 0x1beaf0: scratch-register rotation from 0x4fe (one pick behind), structure equal (agent net1, 2026-11-29).
- Send_Statistics_Packet 0x28e3f0: 2 bytes operand width; no original uninitialised read (agent net1, 2026-11-29).

## Final-exe list (user, 2026-11-29: "Wait for final exe"): traced count ties that need a labelled kind-2 dummy
Evidence: batch_reports/claude_tie1_*, claude_tie2_*, claude_web1_REPORT, claude_web2_*, claude_web3_*, claude_net1_REPORT.
- BuildingClass::Exit_Object 0x402b0 (10): sort, AdjacentCell[5].X ID 2508 over As_Cell 2088 (IDs above 2048 fold).
- (MATCHED 2026-11-29, agent mst9: not count-type: four loops shared one counter) MapClass::Set_Map_Dimensions 0x145970.
- BulletClass::AI 0x5f380 (6): scheduler order coupled with web colouring.
- SidebarClass::Reposition_Sidebar 0x2770d0 (3), Selection::Show_State 0x323340 (12): sort + scratch pick order.
- SurfaceCacheClass::CachePCX 0x281d00 (9): splitter reload order.
- CChatEventSink::OnUserList 0x34e040 (1), Create_Game_Channel 0x339df0 (1): induction-temp lea sort.
- Send_Statistics_Packet 0x28e3f0 (2): load/shift operand width.
- Draw_Tile 0x12a490 (1459) and Draw_Ellipse 0x360000 (isd 365): web colouring plateaus.
- XSurface::Draw_Ellipse 0x360000 (isd 365): add to the final-exe list (web colouring needs decision about 90 above top/bottom/pitch; agent web4).
- OwnerDraw::List_Proc 0x1ee640 (when it is integrated): the latch-versus-edge reload at 0x07a9 is count-type (C2 R28/R29, agent c2study9).

## wonline data names and definitions (agent data3, 2026-11-30): count-type, end phase
- 7 multi-name addresses and 8 Birth/NewNick pairs: renaming either side costs 2 claims (0x340e40, 0x351e90; `_$E` renumbering). 65 wonline .bss definitions cost claims 0x334590 / 0x3384e0 and land 2/65 at the retail offset: the module's .bss layout needs a model (uninitialised hash order, alphabetical zero-init) before definitions. ownrdraw 12 and txtlabel2 3 definitions: gate-clean but map 0/12 and 0/3. Evidence: W/analysis/level2/claude_agents/data3/result/left_out.json.

## wonline Z run remainder and ownrdraw Z run (agent data4, 2026-11-30)
- wonline: 13 late-declared Z globals + g_SuspendChatPump need their first declaration in the extern block (lines 72-147); every such move costs Draw_Player_List 0x334590 (also OnGameStart / OnChannelJoin): count-type, COUNT ANCHOR with the final exe. Unknown Z holes 0xb100a3..a7, 0xb100dc, 0xb10130, 0xb10138, 0xb10140..5b.
- ownrdraw Z run 0xa5df08-0xa5df67: waits for the List_Proc delivery (Surface_Count 0xa5df2c inside; Control_Proc statics after ODLastTooltipTime in retail).
- RTTI `??_R3` attribute bit 4 (1 vs 5) depends on the build path and identifier set: settle with the final build.
- LoadProgressMgr::Draw_It (unclaimed): `class Point2D : public TPoint2D<int>` swaps the operand order of the inlined RGB-to-pixel shifts (count-type, L76); GAME.EXE has the standalone Point2D order. Re-check when Draw_It is matched (agent link5, 2026-11-30).
- Header-static drops that are count-type (agent extra3, 2026-11-30): mapgen and wonline LEVEL_LEPTON_H, sidebar LPP/PPL/R45 (every probed set fails); ownrdraw keeps 13 of 14 (only GeoZero dropped), techno keeps GeoZero, startup keeps COORD_NONE. Retry after the module merges; otherwise COUNT ANCHOR / final-exe decision.
- XSurface::Draw_Ellipse 0x360000: 2 bytes (loop-1 plot-4 load order); NOT count-type (agent ell2): CSE coupling between plot 1's and plot 4's equal row sums; next lever a C2 CSE trace. Draw_Tile 0x12a490: 129 bytes register / frame-slot placement; recheck after meastes' next lane (O165 note).
- 2026-11-30 (agent ne1): OnUserList 0x34e040 and Create_Game_Channel 0x339df0 MATCHED with labelled COUNT ANCHORs (C2 R12/R13 induction-temp lea sorts; code-free loops / dead blocks), plus anchors keeping OnChannelJoin 0x34cb20 and OnGameStart 0x34e810. Count-sensitive: any later wonline.cpp edit must re-gauge (ne1 var.py <file> <spec> oul,cgc,ogs,ocj --claims). Still open, not closable by temp / anchor gauges: Exit_Object 10, BulletClass::AI 6, Send_Statistics_Packet 2, CachePCX 9, Draw_Ellipse 2 (CSE), Draw_Tile 129, Init_Control_Animation 96.
- 2026-12-01 (agent twins2): Set_Notice. Renaming m85 INoticeSource::Unknown_Virtual_0 -> Set_Notice (claim 0x217f90 back to Set_Notice) changes queue.cpp Print_CRCs 0x221b90 (count-type: the rename adds an identifier while INoticeSink keeps Unknown_Virtual_0). End phase: rematch Print_CRCs under the renamed header, or rename INoticeSink's virtual in the same step once its name is decided.
- 2026-12-01 RESOLVED (agent port1): XSurface::Draw_Ellipse 0x360000 and IsometricTileTypeClass::Draw_Tile 0x12a490 MATCHED with the meastes bab7c11 bodies (lanes O206 / F147, no count calibration); remove them from the final-exe list (lines above for Draw_Tile / Draw_Ellipse are historical).
- 2026-12-01 RESOLVED (agent bullet1): BulletClass::AI 0x5f380 MATCHED (meastes bab7c11 F78 Ballistic_Move); end-phase review of code-free steering: its dead speed-limit block (REMATCH).
- 2026-12-01 (agent twins3) final-exe list: Command_Beacon 0x2eb320 / Command_Cheer 0x2eac40 twins. Renaming the m85 tab.h declarations to the claimed names flips techno.cpp ??_R3TechnoClass@@8 attributes 1 -> 5 (claims exact). Options: (a) labelled COUNT ANCHOR keeping the old declarations in tab.h (bisect: twins3 scripts r3bisect.py / specs r3t.json); (b) leave the twins and patch the RTTI attribute as non-game data at the final build (rule 22). Decide at the final build.
- 2026-12-01 (agent twins3): wonline.cpp Update_Channel_Player_Limit 0x33ce40 reads LobbyEntries[0] (= OpenNode); at the count-anchor re-gauge replace it one-for-one with OpenNode, or a documented link alias once no other object defines LobbyEntries.
- 2026-12-01 (agent fieldtwin1) COUNT ANCHORs (end phase): m85 super.h `extern SuperWeaponType CurrentSuperWeaponType;` and sidebar.cpp `extern bool IsCameoTextShown;` (no definition, no user; removing them breaks Reposition_Sidebar 0x2770d0 / AI_Build_Defense 0xf0690); sidebar.h `static Rect DirtyRect;` / `static bool IsSidebarRedrawPending;` kept unmeasured (W40). Retire or replace one-for-one at the final build.
- 2026-12-01 (agent wonline1): wonline.cpp re-gauged after ScoreData -> Session.Score and LobbyEntries[0] -> OpenNode: all 366 claims exact; OnChannelJoin 0x34cb20 COUNT ANCHOR is now 2 `do { } while (0);` (window 2 / 10 / 11 exact; 0, 1, 3, 12 break OnChannelJoin; 4-9 also break OnGameStart). The other anchors are unchanged. The LobbyEntries item above is RESOLVED for claimed code (0xa5a89c stays SPLIT_STATIC while unclaimed 1.006 netshare code uses the array).
- 2026-12-01 (agent link8) COUNT ANCHORs (end phase): house.cpp `extern int MuteSWLaunches;` (AI_Build_Defense 0xf0690) and ownrdraw.cpp `extern bool Session_Busy;` (Control_Proc 0x1e6550): no users left (Session.MultiplayerObserver / Session.NetOpen). super.cpp still reads MuteSWLaunches as a separate global (LNK2001): `#include "session.h"` there is count-type (breaks 0x291c40); end-phase item.
- 2026-12-01 (agent vslots1): TechnoClass slots 173 / 201 base bodies keep Scatter_Incoming_Infantry / Is_Immobilized and are bound by 2 link aliases (GotHijacked / IsUnderEMP). Renaming the base virtual breaks Print_CRCs / AI_Build_Defense / Reposition_Sidebar / SelectClass::Action (gate t1a): end phase, rename the techno.cpp claims 0x2cd680 / 0x2ce3f0 and keep the old non-virtual declarations as labelled COUNT ANCHORs.
- 2026-12-01 (agent link9) COUNT ANCHORs (end phase): wonline externs Online_Session_Return (OnChannelJoin 0x34cb20) and WDTScenarioID (OnGameStart 0x34e810) kept, labelled; their uses are Session.unknown_10 / Session.TournamentTerritory. The 1.006 NAT block (Connect_Player_Pairs etc.) removal is count-type on the same claims: one traced anchor or removal with the anchor at the end phase. Online_Session_State / GameHostName / g_WDTServerHost wait for the near-equal Send_Statistics_Packet; MPPlayers waits for LdPrgMgr Draw_It.
- 2026-12-01 (agent cleanup1) final-exe list: removing the 1.006 overrides FootClass::On_Ground 0x5cda70 / UnitClass::Get_Max_Speed 0x6ce400 moves Print_CRCs 0x221b90 and AI_Build_Defense 0xf0690; a same-place non-virtual declaration (labelled COUNT ANCHOR) keeps both (prepared: claude_agents/cleanup1/result/batch_anchor_footunit, gate 69 TUs / 5,977 claims exact, codetwin high 10 -> 8). NOT applied yet: the trace is canary bisection, rule 21 asks for the deciding compiler stage. GetItem fold 0x4f6220: a member-wise ScoutStruct copy constructor makes GetItem identical but moves Reposition_Sidebar (count-type).
- 2026-12-01 (agent trace1): On_Ground / Get_Max_Speed COUNT ANCHORs APPLIED with a compiler-stage trace (C1 symbol sequence number -> named web numbering -> R28 piece ids -> R27 latch reload order in Print_CRCs / AI_Build_Defense); the 1.006 overrides are gone (retail slots = base bodies). GetItem fold 0x4f6220 stays count-type (a ScoutStruct copy constructor moves Reposition_Sidebar and 4 more claims in the _house.h gate): end phase.
- 2026-12-01 (agent init1) COUNT ANCHOR (end phase): firewall.h keeps the 1.006 FirewallHelper constructor declaration for its other includers (removing it moves wonline OnChannelJoin 0x34cb20 / OnGameStart 0x34e810); firewall.cpp drops it via RA2_FIREWALL_NO_CTOR. Needs a W54 stage trace at the end phase. Open: wonline KeepAliveTimer[MAX_PLAYERS] initialiser (_$E352, 1.006-only, read by unclaimed Resend_Pending_Requests / Queue_Peer_Timeout; wonline count-sensitive).
- 2026-12-01 (agent merge5) extra startup initialisers left (21 of retail 3,582 + 21): ownrdraw 12 (List_Proc rule), wonline _$E2 / mapgen _$E7 (dropping a shared 0.5 constant changes Draw_Player_List 0x334590, Create_Urban_Area 0x16bd10, Split_Region 0x183940: count-type), wonline KeepAliveTimer, super 3 / beacon 1 / progress 1 (claimed code in both TUs reads one constant: cross-tree move), sidebar second zero rectangle (count-type: Reposition_Sidebar, SelectClass::Action).
- 2026-12-01 (agent names6) count-type name conflicts for the end phase (need a W54 trace + labelled COUNT ANCHOR): CCINIClass getters x5 in coopcamp (const INIClass stub members change the claimed CoopCampaignListClass ctor 0x902f0 zero register ebx -> edi), BitText::Print / Instance in Beacon (_$E numbering), Hash_Window (ownrdraw.cpp, outside List_Proc).
- 2026-12-01 RESOLVED (agent ne2): BuildingClass::Exit_Object 0x402b0 MATCHED (meastes @5c9abd3 arm order + Adjacent_Cell + direct NavCom read; no anchor); remove it from the count-type lists above. Send_Statistics_Packet / CachePCX / Init_Control_Animation are NOT count ties (flat under 24-44 declaration shifts): below-front-end residues, end phase.
- 2026-12-01 (agent dead1) wonline.cpp: 20 dead 1.006 bodies (4,736 B) kept because removing them is count-type (early 3 move Draw_Player_List / Pick_Lobby, late 17 move OnChannelJoin / OnGameStart): remove with the end-phase anchor re-gauge. savever.cpp:911 explicit instantiation pulls 2 extra OLE imports (CLSIDFromProgID, GetActiveObject): VC6 cannot trim members; emit the 4 claimed members from their retail-owner TUs instead (dead1 PROPOSALS 2).
- 2026-12-02 (agent endB): RESOLVED without anchor: MuteSWLaunches (super.cpp includes session.h; only _$E/_$S renumbering, claim 0x291c40 renamed), BitText::Print / Instance in Beacon (only _$E +1, 2 claim renames), Command_Beacon / Command_Cheer (port3 names + --r3fix). TRACED (W54, one C1 sequence number each; labels updated): house.cpp MuteSWLaunches extern (AI_Build_Defense), ownrdraw.cpp Session_Busy extern (Control_Proc), firewall.h FirewallHelper ctor declaration (OnChannelJoin / OnGameStart). Still open: GetItem fold, CCINIClass getters x5, sidebar second zero rectangle and mapgen _$E7 (level2_check crashes in verify() when an _$E number moved without its claim rename: apply the renames first), Set_Notice, super / beacon / progress extra initialisers.
- 2026-12-02 RESOLVED (agent endA): wonline.cpp is the 1.001 module: 20 dead 1.006 bodies, KeepAliveTimer, the NAT block (Start_Talking_To, SessionPortAllocator::Allocate_Player_Ports in session.cpp, IPXAddressClass closure bodies in LinkExtras), the LEVEL_LEPTON_H initialiser and the link9 externs are removed; 5 traced COUNT ANCHORs (enum declarations: 6 / 16 / 16 / 1 / 1 C1 sequence numbers at lines 14, 275, 1427, 5109, 8824). Any later wonline edit before line 11071 or a firewall.h declaration change must re-gauge OnChannelJoin / OnGameStart.
- 2026-12-02 (agent endC): RESOLVED sidebar second zero rectangle (anchor 6), mapgen `_$E7` (anchor 6), Set_Notice (abstract.h anchor 1,
  claim 0x217f90 renamed), progress extra initialiser (cross-tree move, 2 claims to m85 progress.cpp). Startup table 3,616 -> 3,613
  (retail 3,582). level2_check no longer crashes on a renumbered `_$E` claim (result/tools/level2_check.py: verdict not_matched /
  symbol_missing with reason "_$E renumbered: ... candidates [...]").
- STILL OPEN (traced): beacon extra initialiser (moving 0x2dd60 onto the ra2 twin leaves a Y/Z register swap, 6 B; four forms tried;
  Place 0x2e340 inlines the body), super 3 (needs the W29 init-block merge: ra2 ctors 0x291d00 / 0x291dd0 or m85 Place 0x292ef0 must
  cross), CCINIClass getters x5 (coopcamp ctor 0x902f0: +17 numbers and a new C2 symbol; no same-place anchor because the change adds
  numbers), GetItem fold 0x4f6220 (ScoutStruct copy constructor makes GetItem exact but adds +2 numbers in _house.h; Reposition_Sidebar
  is fixable with the sidebar anchor 6 -> 4, but Control_Proc 0x1e6550, WinMain 0x283970 and Draw_Player_List 0x334590 also move).
- 2026-12-02 (agent endD): RESOLVED beacon extra initialiser (member Coord::operator == per-TU header form, claim 0x2dd60 to ra2
  Beacon.CPP) and super 3 extra initialisers (W29 merge into m85 super.cpp: 12 GAMECONST initialisers + 2 ctors, 1 `_$E` rename).
  Startup table 3,613 -> 3,609 (retail 3,582). Symbol keys ?Key_Message_Hook@@YIXH_N@Z (0x5228e0 = claim Set_Key_State) and
  ?Flag_A25FB9@@3_NA (0xa25fb9 = Session+0x9f1) removed as unreferenced (force_unused, gate = endD full check). Re-gauge note:
  any later edit of m85 super.cpp's geometry includes renumbers its 13 `_$E` claims.
- 2026-12-02 (agent endE): the "27 extra" startup initialisers were 16 LIBCMT .CRT$X* roots (not game slots), 12 ownrdraw header-constant copies and -1 for the missing planmgr slot 0x7b613c (Planning_Empty = its return-only initializer). APPLIED: planmgr Point2D PlanningMouseDown (`_$E206` = 0x608340) and COORD.H member == / != for all ra2 TUs. After integration W/tools/level2_retailcrt.py: retail 3,582 entries, 0 without our claim, 0 claimed targets outside retail; the only unclaimed game entries are the 12 ownrdraw copies. HELD: ownrdraw part (claude_agents/endE_own, COUNT ANCHOR 6 + 11 renames) until List_Proc is delivered; then compile Codex's List_Proc in the endE_own ownrdraw.cpp, compare with level2_fncmp.py, and integrate both together.
- 2026-12-02 (agent endF): RESOLVED CONST_COPY rows 17 -> 0 without anchors (GUID reads through the MIDL `_i.c` names instead of `__uuidof`; one definition + `extern` for GameDlg / netshare / GDlgSupp tables; one file-scope mapgen `_random_range`; 4 stale geometry symbol keys corrected to wolstart's owner copies). PlayerCountGameOption::Get_Status 0x31d530 is ORDER_PLACED (no RTTI class, no reference); DiskSwap::Request_Disk 0x98530 keeps its name (Force_Available calls DiskSwap slots 1 / 2). Generator note: GameSpeedNames / Difficulty_Labels are defined in GameDlg.CPP now; regenerating LinkGlobals.cpp from the old link7 dataplan would re-add them (LNK2005).
- 2026-12-02 (agent dead2): 46 linked bodies (6,496 B) without a 1.001 address removed in 22 files (14 claimless linked TUs + 8 with claims). Linked unproven code: no_retail_address 501 / 42,912 B -> 458 / 37,200 B; retail_named_unclaimed 17 -> 13; image -8 KB. HELD (count-type, inline budget): ra2 WDTSel.cpp twins Enter_Back / Leave_Back / Show_Description / Select_At (removing them makes Choose_Territory inline Map::Find_Territory, so the claimed COMDAT 0x324e70 vanishes) with WDTTerr Set_State / Set_Pending (called by them); WDTSel Play_Sound (claimed Enter_Map / Leave_Map call it: W29 rename to Play_SFX first). Remaining groups (linked_extra.md): explicit template members 368 bodies / 30.4 KB (VC6 cannot drop members of an instantiation line), pickfix copies 70 / 5.5 KB (link step), virtual slots 42 / 2.7 KB (m85 TibSun virtual names: 71 vtables run m85 abstract.cpp twins instead of the claimed 1.001 bodies - header batch virt1), twins of claims 21 / 1.7 KB (icf_fold).

- 2026-12-02 (agent virt1): one name per vtable slot for AbstractClass (10 slots + SuperClass Detach / Fetch_RTTI /
  Fetch_Object_Size + 5 ra2 type classes), AbstractTypeClass slot 24, MSEngine slot 1, TechnoClass slots 156 / 169 / 177 / 189 /
  194 / 243 (BuildingClass COUNT ANCHOR above) and the Surface / XSurface / BSurface / DSurface slots 7, 13-16, 19, 20, 23-26, 28, 29, 34, 35 (the ra2 vtable copies of slots 8 /
  17 / 18 now name the claimed m85 Draw_Ellipse / Plot_Line / Draw_Dashed_Line and their 3.3 KB of unreached ra2 twins left):
  and MultiplayerGameMode slots 14 / 17 / 27 / 40 (m85 multiplayer.h takes the owner's ra2 names): 602 link-level vtable slots now
  reach the claimed body (vtable_slots.md). Left: FreeForAll / MultiplayerGameMode slot 15 (byte-identical m85 twin; the ra2
  views and the claimed MPCooperative override / netshare callers disagree on its parameters - PROPOSALS 1), the unexecuted m85
  mpcoop.cpp twins (PROPOSALS 2) and 16 template icf slots (link-step folding, dead2 PROPOSALS 2).
- 2026-12-02 (agents lp15 + c2study11): OwnerDraw::List_Proc `wide` web (8 bytes, 0x26b7-0x27df, code 0x3738 vs 0x3730) is split-type with a global cause (R36-R38: lparam#80's ebx/ebp pick at pop 398 and pop order empty `wide`; its own growth reaches the insert case with only edi free). 33 local natural shapes fail (lp15 TRIED.md, c2study11 TESTS.md). Candidate for end-phase whole-function count work together with List_Proc's other count-type ties, not for kind-1 shape searches.
- 2026-12-02 (agent img1): mapgen.cpp Direction_Weighted_Cell_Distance 0x179f20 keeps `static const float zero` (a second 0.0f object, equal value, no execution difference); 1.001 loads the pooled __real@4@0 with `fld dword`, every literal / local form tried gives `fld qword [__real@8@0]` (8 forms, img1 evidence). 20 link rows proven equal-execution and left: 12 extent rows (loop end pointer + field offset), Place_Cliff / Normalize_Delay `a[i-1]`, 5 MPMATH .bss order (layout only), wonline `_$E352` (neighbour g_NewLangFilter in LinkGlobals.cpp: MP batch).
- 2026-12-02 RESOLVED (agent stub1): the "3 member stubs (2026-11-25, batch 76)" entry above. InfantryClass 0x1089d0, UnitClass::Deploy / Undeploy 0x2f3270 / 0x2f3280 are claimed (17,887 claims) without an anchor: three dead 1.006-only declarations in the same headers were removed one-for-one (REMATCH 2026-12-02 stub1).
- **2026-12-02 (agent dd1):**
  - Anchors reviewed: none has a natural replacement (ANCHORS.md).
  - **GetItem fold 0x4f6220:** the copy constructor in place of ScoutStruct(HouseClass *) does not compile (house.cpp 467-468
    converts through it). _house.h has no 1.006-only declaration. Still open.
  - **CCINIClass getters x5 (0x902f0):** NOT count-type. With five INIClass-scope declarations (C1 / C2 / C3, with or without
    const), the named locals and the TU total stay at 0. Extra inline temporaries and a VectorClass<char *> vtable reference
    cause the 1,448-byte register-web difference. Next step: a C2 inline trace.
  - **Super 3 extra initialisers:** resolved earlier (endD).
- 2026-12-02 (agent lp16): List_Proc residue 13 isd2 lines (commutative operand / base-index orders, L76; one register, one stack slot): count-type, end phase. The `wide` web residue of lp15 / c2study11 is GONE in the ported text (W71's "global" verdict held for the old text only). tmpl1: VectorClass<ScoutStruct>::GetItem stays an extra until ScoutStruct gets its memberwise copy ctor (final-exe anchor); then claim 0xf6220 moves to house GetItem<ScoutStruct>.
