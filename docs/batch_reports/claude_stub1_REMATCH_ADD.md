# REMATCH additions (stub1, 2026-12-02)

No COUNT ANCHOR was added. The three parked member stubs are claimed with real declarations only. Their C1 count is balanced by
removing three declarations that 1.001 does not have, so the net change per header is zero.

| header | added (C1 numbers) | removed (C1 numbers) | net |
|---|---|---|---|
| m85 infantry.h | `void Unknown_5089D0(int);` after Enter_Occupiable (+2) | `bool Is_Immobilized(void) const;` (-2). 1.006 only: extra1/extra2 removed its body, it has no caller, and `BASECLASS::Is_Immobilized()` in unit.cpp names TechnoClass's member | 0 |
| m85 unit.h | `void Deploy(void); void Undeploy(void);` after Try_To_Deploy (+4) | `double Weed_Load(void) const;` and `void EMPulse_Blast(void);` (-4). Both 1.006 only: their bodies were removed earlier ("REMOVED ... no 1.001 counterpart" in unit.cpp) and they have no caller | 0 |

Each removed line is replaced in place by a `// level-2 1.001: REMOVED declaration ...` comment. Header line counts do not affect
`__LINE__` in the including .cpp files, and infantry.cpp and unit.cpp have no `__LINE__` users.

Trace (fe.py, queue.cpp Print_CRCs, hook 0x10705a0f; result/trace):
- With the plain additions (variant A), all 244 Print_CRCs locals are at +6 (fe_delta_q_A.txt). This is the batch-76 count effect.
- In variant E (= final G without the comment lines), all 244 locals and all 171 named globals are at 0 (fe_delta_q_E.txt).
- Rejected variant D removed the two existing dummy anchors (unit.h Get_Max_Speed_Anchor, foot.h On_Ground_Anchor) and two
  enumerators of building.h CountAnchorVirt1. Print_CRCs was at 0, but sidebar.cpp includes building.h without infantry.h or unit.h:
  Reposition_Sidebar locals went to -2 (fe_delta_s_D.txt) and it failed by 2 bytes (TacticalRect +/-8 bindings, 4 symbol
  conflicts). Rule from this: balance a count change inside the same header, so every includer gets a net 0.

Existing anchors are unchanged: unit.h Get_Max_Speed_Anchor, foot.h On_Ground_Anchor and building.h CountAnchorVirt1 stay as they
are.

REMATCH.md list entries (for the orchestrator):
- 0x1089d0 InfantryClass::Unknown_5089D0. Neutral address name (rule 22 option 3). ORDER_PLACED. Replace it when a name turns up
  (YR has none either: FUN_00522A50).
- 0x2f3270 / 0x2f3280 UnitClass::Deploy / Undeploy. ORDER_PLACED (rule 14): two identical `ret` bodies, assigned by YR source order.
  Promote or swap them if an independent clue appears.
