# mp1 REMATCH.md additions (2026-12-02)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. Invented names (AGENTS rule 22, labelled in
src/m85/include/multiplayer.h as `// level-2 1.001: invented name <rva>`); replace them when evidence for a 1.001 name appears:

| rva | invented name | slot | previous names (claim_moves.json keeps the old decorations) | basis |
|---|---|---|---|---|
| 0x19f190 (base), 0x19ff40 (MPCooperative) | `MultiplayerGameMode::Request_Refresh()` | 9 | m85 vt_entry_24; ra2 Request_Refresh (provisional) | MPCooperative override sets PlayersChanged; netshare / netdlg2 / wonline call it after a lobby change |
| 0x19f200 (base), 0x1a09d0 (MPCooperative) | `Decode_Campaign_Option(unsigned, char *)` | 25 | m85 vt_entry_64; ra2 Slot25(int, char *) | Net2DecodeGameopt passes the digit after `C` and the option text; MPCooperative parses the campaign house / colour lists |
| 0x19f230 (base), 0x1a1fe0 (MPCooperative) | `Player_Limit()` | 32 | m85 vt_entry_80; ra2 Slot32 | base -1 (no limit), MPCooperative 2; Get_Scenario_Slot_Limit and the lobby's ScenarioMaxPlayers use it |

Neutral offset names kept (purpose unclear): slots 1 / 2 / 39 `vt_entry_04 / vt_entry_08 / vt_entry_9C` (MPCooperative claims
0x1a2e90 / 0x1a2ea0 / 0x1a2e40, formerly Slot01 / Slot02 / Slot39).
