# Functions not yet byte-equal (2026-11-27)

All are functionally equal (near-equal). Size = function bytes; diff = latest known differing bytes.

## Game code (gameplay)

| # | Function | RVA | Size | Diff |
|---:|---|---|---:|---:|
| 2 | BuildingClass::Exit_Object | 0x402b0 | 6515 | 10 |
| 3 | BulletClass::AI | 0x5f380 | 6382 | 6 (register tie, end phase) |
| 5 | MapClass::Set_Map_Dimensions | 0x145970 | 5335 | 103 |
| 10 (scheduler tie, end phase) | BuildingClass::Do_MISSION_MISSILE | 0x480f0 | 3036 | 10 (scheduler tie, end phase) |

## Other code (UI, network, render, platform), largest first

| # | Function | RVA | Domain | Size | Diff |
|---:|---|---|---|---:|---:|
| 1 | OwnerDraw::List_Proc | 0x1ee640 | UI/network/platform | 14526 | 11812 |
| 2 | OwnerDraw::Control_Proc | 0x1e6550 | UI/network/platform | 7269 | 135 lines (size 7280 vs 7269; count-type rest) |
| 3 | IsometricTileTypeClass::Draw_Tile | 0x12a490 | render | 6967 | 2580 |
| 6 | Net2DecodeGameopt | 0x1beaf0 | UI/network/platform | 5591 | rd 37 instruction lines (register rotation, end phase) |
| 7 | Send_Statistics_Packet | 0x28e3f0 | UI/network/platform | 5051 | 2 (count-type, end phase) |
| 12 | Run_Online_Menu | 0x3474e0 | UI/network/platform | 2539 | 25 |
| 13 | Create_Game_Channel | 0x339df0 | UI/network/platform | 2181 | 3 (count-type, end phase) |
| 15 | CChatEventSink::OnUserList | 0x34e040 | UI/network/platform | 1989 | 1 (count-type, end phase) |
| 19 | WorldDominationTour::Selection::Show_State | 0x323340 | UI/network/platform | 1531 | 12 (count-type, end phase) |
| 20 | XSurface::Draw_Ellipse | 0x360000 | render | 1478 | 1198 |
| 22 | Standard_Dialog_Proc | 0x1f77c0 | UI/network/platform | 1450 | isd 123 (structural, open) |
| 23 | SidebarClass::Reposition_Sidebar | 0x2770d0 | UI/network/platform | 1314 | 3 (count-type, end phase) |
| 27 | SurfaceCacheClass::CachePCX | 0x281d00 | render | 1046 | 9 (count-type, end phase) |
| 28 | OwnerDraw::Init_Control_Animation | 0x1e04d0 | UI/network/platform | 1021 | 449 |

Plus, parked for the end phase (code ready or count effect): InfantryClass 0x1089d0, UnitClass::Deploy/Undeploy 0x2f3270/0x2f3280, (SyncState ctor/dtor 0x21ad30/0x21ad80 and SuperClass::Place 0x292ef0 are matched since 2026-11-28) (0 bytes, claim waits for per-TU constant bindings).
