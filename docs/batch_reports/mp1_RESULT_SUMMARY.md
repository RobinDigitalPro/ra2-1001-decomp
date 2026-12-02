# mp1 result summary (Claude agent, 2026-12-02): multiplayer family - one name per vtable slot, twins out, split-module statics

Scratch only: mp1/base = copy of P src + P/metadata level2_*.json at 2026-12-02T12:09:26Z (= canonical report check_2026-12-02T120009Z,
canonical link receipt 12:06Z); mp1/tree = base + this batch. Nothing written to P, W/tools, W/build/level2 or Codex/AIStation;
ownrdraw.cpp untouched; no image kept or run (`--no-keep`, images_left []). Compiles sequential.
One slip to report: I started `level2_codetwin_audit.py` once without arguments to read its usage; it ran with its defaults (report
120009Z, tree P) and rewrote W/analysis/level2/codetwin_audit/audit_20261202T120009.json and its cache W/build/level2_codetwin_audit
with the same content (same report, same tree; same summary line EXEC_TWIN 32 ..., same file size 2,440,959). No other effect.

## Changes (19 files, 12 in-place claim renames, 8 symbol-key removals proposed)
| task | change | claims | removed |
|---|---|---|---|
| 1 slot 15 | Fill_List_Box (owner name) with the callers' parameter list `(HWND, DynamicVectorClass<MultiMission const *> *, MultiMission const *)` in every view; ra2 Multiplayer.cpp body reads `maps->ActiveCount` / `(*maps)[i]` (exact); m85 multiplayer.h / mpcoop.h / mpcoop.cpp / netshare.cpp (2 calls) DrawTeamDropdown -> Fill_List_Box; ra2 MPLayer / MPObserver get `class MultiMission;` | 0x1b3ff0, 0x1a1810 | m85 multiplayer.cpp DrawTeamDropdown (twin of 0x1b3ff0) |
| 2 slots 1/2/9/11/25/27/32/39 | ra2 MPCoop.cpp placeholders take the owner names (vt_entry_04 / 08, IsAIAllowed, Assign_Start_Positions, vt_entry_9C(DVC<int>, int *)); slots 9 / 25 / 32 get readable invented names in every view (Request_Refresh, Decode_Campaign_Option, Player_Limit; labelled in multiplayer.h); callers in netshare / netdlg2 / wonline renamed | 0x19f190, 0x19f200, 0x19f230 (base COMDATs, m85 mpfreeforall.cpp), 0x1a2e90, 0x1a2ea0, 0x1a13d0, 0x1a09d0, 0x1a0ea0, 0x1a1fe0, 0x1a2e40 | 8 unreached m85 mpcoop.cpp twins (vt_entry_24 / 64 / 80 / 9C / 04 / 08, IsAIAllowed, Assign_Start_Positions) |
| 3 split statics | the unreferenced ra2 file-static copies SentGameSpeed / SentCredits / SentUnitCount / SentFlag880 / SentField87C (netshare.cpp), FirstTime (ModemHst.cpp), ModemResponseNames (NullMgr.CPP), PortNames (SerialEd.cpp) removed; the retail objects are the m85 function-local statics (Send_Lobby_Options `_last_*`, Init_Dialog `first_time`, `_send_resp`, Build_Port_List `portname`), already verified by object-defined content; keys `_Sent*`, `_FirstTime`, `_ModemResponseNames`, `_PortNames` proposed for removal (force_unused, gate = final check run without them) | - | 8 data definitions |
| 4 `_$E352` | g_NewLangFilter defined in wonline.cpp (its only user; `extern` -> definition, one-for-one) instead of LinkGlobals.cpp | - | LinkGlobals.cpp definition |

wonline.cpp (dd1's file): my three lines are the two `vt_entry_24()` calls (now `Request_Refresh()`, lines 9675 / 11204) and the
`g_NewLangFilter` declaration (line 6056); no COUNT ANCHOR line touched. Counts: every step count-neutral without anchors (fe traces
below); no kind-2 / kind-3; no STEERING.

## Task 4 answer (`_$E352`, retail 0x340e40)
Execution does not depend on it: the atexit destructor loads `_sound_names + 0x40` (one past the 16 Wstrings) as a loop start and
destroys `[esi-4]` 16 times; it never reads g_NewLangFilter. The row is layout / checker only. Ownership now follows retail (all
colliding linked objects - _sound_names, g_NewLangFilter, g_MatchOpponentName which our link places at the end address - are in
wonline.obj), but imgcheck still reports reloc_unmapped: `_who_obj` cannot resolve the function-local static `_sound_names` (no
public in game.map), so edge_same is False (PROPOSALS 1). The .bss order of our wonline.obj is VC6's hash order (g_PingServers,
_sound_names, g_MatchOpponentName, ...), not retail's, so true adjacency would need hash-slot work (optional layout, not proposed).

## Verification
- Full checks (level2_check --tree tree --meta tree/metadata): chk1 (task 1) 17,887/17,887; chk2 (+2) 17,887; chk3 (+3, +4)
  17,887; **final chk4 (keys removed) check_2026-12-02T123134Z: 17,887 matched, conflicts 0, vtable_class_conflicts 0,
  name_conflicts 8 (= base 8), data_twin_warnings 16 (= base).**
- fe traces (W54 / W61): house.cpp AI_Build_Defense 137 locals delta 0; wonline.cpp OnChannelJoin 77 / OnGameStart 26 locals and
  92 globals delta 0 (result/trace). Print_CRCs (queue.cpp), Reposition_Sidebar / SelectClass::Action (sidebar.cpp), WinMain
  (startup.cpp), Beacon do not include the changed headers; all exact in chk4.
- Whole-object gate (objgate2, canonical objects vs chk4, 26 TUs incl. every multiplayer.h includer): claims 1,903, bad 0,
  changed 0; onlyA = the removed twins / statics and their COMDATs and strings, onlyB = g_NewLangFilter.
- Link (tools6 standard, root mp1\linkcheck, report chk4): plain link rc 0; fold table regenerated from it (34 rows; canonical 43:
  exactly the 9 twins removed here are gone); fold link `--fold --pickfix-drop --reach-comdat kept`: LNK2001 0, LNK2005 0
  (LNK4037 391), check.scratch true, imgcheck exact 17,718 (= canonical), equivalent_folded_body 3, reloc_unmapped 9 (= canonical),
  mismatch_unexplained [], name_check_failures 0, no_retail_address 366 / 27,568 B (= canonical), crt retail 3582 / present 3582 /
  missing 0 / extra 12, final image 4,407,568 (= canonical), reach 15,355 claims from entry (=), images_left [], after_manifest [].
  Receipt: `D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\mp1\result\evidence\receipt_mp1_fold.json` (plain:
  receipt_mp1_plain.json; canonical before: receipt_canonical_base.json).
- vtgap: link level GAP 17 -> 16; every ??_7 copy 52 -> 43 (SLOTS.md).
- Audits (report chk4): codetwin EXEC_TWIN 32 -> 31 (GONE DrawTeamDropdown; NEW 0, RECLASS 0; NEW_CALLER 1 = DebugString EXEC_XTU low
  under the renamed callers), high 1 (= base); datatwin high 0, DATA_TWIN 2, SPLIT_STATIC 0, CONST_COPY 0, **STALE_KEY other_name
  8 -> 0** (unbound 37 unchanged); datacheck value_error 0, reloc_mismatch 0 (exact 15,817 -> 15,814 = the removed static defs).
- Drift: `python -I result\tools\dryrun.py` -> BAD 0 against current P (19 files no drift, 12/12 claim moves, 8/8 key removals).

## Integration (orchestrator, P)
1. `python -I D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\mp1\result\tools\dryrun.py` (must print BAD 0).
2. `python -I W/tools/level2_apply_batch.py apply mp1` (19 files, 12 claim moves, 8 symbol removals with force_unused + gate_report).
3. Full check (expect 17,887 exact, conflicts 0); standard link check per LINKCHECK.md - regenerate link_folds.json (expect 34 rows;
   the old 43-row table would refuse its 9 MP rows as stale), expect imgcheck exact 17,718, no_retail_address 366; codetwin EXEC_TWIN 31,
   datatwin STALE_KEY other_name 0.
4. REMATCH_ADD.md (3 invented names); copy LESSONS / PROPOSALS (rules 11 / 13).
