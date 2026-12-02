# mp1 slot table: MultiplayerGameMode / MPCooperative (2026-12-02)

One name and one parameter list per vtable slot in every view (m85 multiplayer.h / mpcoop.h, ra2 Multiplayer.cpp, MPBattle.cpp,
MPLayer.CPP, MPObserver.cpp, MPCoop.cpp, unnamed/TU_5A7F90.cpp, TU_5A8D20.cpp). Base vtable 0x792188 (owner: claimed constructor
0x1b37e0 in ra2 Multiplayer.cpp); MPCooperative vtable 0x791764 (constructor 0x19f720 claimed in m85 mpcoop.cpp; the linker keeps
ra2 MPCoop.cpp's `??_7MPCooperative`). Name choice: the owner's readable name where one existed; a readable invented name (rule 22,
labelled `// level-2 1.001: invented name <rva>`) where the purpose is clear from the callers; the neutral offset name
(vt_entry_XX) where it is not.

| slot | before (views disagreeing) | after (all views) | name kind | claims renamed (rva) | twin removed |
|---:|---|---|---|---|---|
| 1 | ra2 MPCoop `Slot01` / others `vt_entry_04` | `vt_entry_04()` | neutral (purpose unclear: true for MPCooperative; house.cpp / radar.cpp / netshare.cpp network-team tests) | 0x1a2e90 MPCooperative (inline) | m85 mpcoop.cpp `MPCooperative::vt_entry_04` |
| 2 | `Slot02` / `vt_entry_08` | `vt_entry_08()` | neutral (scenario.cpp "network round goes on" tests) | 0x1a2ea0 MPCooperative (inline) | m85 `vt_entry_08` |
| 9 | ra2 MPCoop `Request_Refresh` / others `vt_entry_24` | `Request_Refresh()` | invented 0x19f190 (MPCooperative's override sets PlayersChanged; netshare / netdlg2 / wonline call it after a lobby change) | 0x19f190 base (m85 mpfreeforall.cpp COMDAT); 0x19ff40 already this name | m85 `vt_entry_24` |
| 11 | `Slot11` / `IsAIAllowed` | `IsAIAllowed()` | owner name | 0x1a13d0 MPCooperative | m85 `IsAIAllowed` |
| 15 | ra2 `Fill_List_Box(HWND, DVC<int> const &, int)` / m85 + ra2 MPCoop `DrawTeamDropdown(HWND, DVC<MultiMission const *> *, MultiMission const *)` | `Fill_List_Box(HWND, DynamicVectorClass<MultiMission const *> *, MultiMission const *)` | owner name, callers' / override's parameter list | 0x1b3ff0 base (ra2 Multiplayer.cpp; body now reads `maps->ActiveCount`, `(*maps)[i]`: exact), 0x1a1810 MPCooperative (m85 mpcoop.cpp) | m85 multiplayer.cpp `MultiplayerGameMode::DrawTeamDropdown` |
| 25 | `Slot25(int, char *)` / `vt_entry_64(unsigned, char *)` | `Decode_Campaign_Option(unsigned, char *)` | invented 0x19f200 (Net2DecodeGameopt passes the digit after C and the text; MPCooperative reads the campaign house / colour lists) | 0x19f200 base, 0x1a09d0 MPCooperative (int -> unsigned: only `== 1`, bytes equal) | m85 `vt_entry_64` |
| 27 | `Slot27(bool)` / `Assign_Start_Positions(bool)` | `Assign_Start_Positions(bool)` | owner name (virt1) | 0x1a0ea0 MPCooperative | m85 `Assign_Start_Positions` |
| 32 | `Slot32()` / `vt_entry_80()` | `Player_Limit()` | invented 0x19f230 (-1 = no limit; Get_Scenario_Slot_Limit and the lobby's ScenarioMaxPlayers) | 0x19f230 base, 0x1a1fe0 MPCooperative | m85 `vt_entry_80` |
| 39 | `Slot39(DVC<MPlayerScoreType *>, int *)` / `vt_entry_9C(DVC<int>, int *)` | `vt_entry_9C(DynamicVectorClass<int>, int *)` | neutral, owner form (the list is never read; the by-value DVC<MPlayerScoreType *> stays instantiated elsewhere in MPCoop.cpp) | 0x1a2e40 MPCooperative | m85 `vt_entry_9C` |

All other slots already had one name in every view (virt1 / vslots1 / cleanup1). Slot-level proof (vtgap.py, ??_E/??_G excluded):

| measure | P (canonical link 12:06Z) | mp1 |
|---|---:|---:|
| link level (`--map`, kept ??_7 only) GAP | 17 | 16 (FreeForAll slot 15 now agrees; the 16 left are the template icf rows the link-step fold covers) |
| every ??_7 copy (no map) GAP | 52 | 43 (the 9 rows above: FreeForAll slot 15 + the 8 slots of mpcoop.obj's discarded MPCooperative copy) |
| fold rows needed by the standard link | 43 | 34 (exactly these 9 twins left the fold table; same final image size 4,407,568) |
