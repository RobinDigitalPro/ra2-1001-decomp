# Functions not yet byte-equal (2026-11-27)

All are functionally equal (near-equal). Size = function bytes; diff = latest known differing bytes.

## Game code (gameplay)

| # | Function | RVA | Size | Diff |
|---:|---|---|---:|---:|
| 2 | BuildingClass::Exit_Object | 0x402b0 | 6515 | 10 |
| 3 | BulletClass::AI | 0x5f380 | 6382 | 6 (register tie, end phase) |

## Other code (UI, network, render, platform), largest first

| # | Function | RVA | Domain | Size | Diff |
|---:|---|---|---|---:|---:|
| 1 | OwnerDraw::List_Proc | 0x1ee640 | UI/network/platform | 14526 | 11812 |
| 3 | IsometricTileTypeClass::Draw_Tile | 0x12a490 | render | 6967 | 1459 |
| 7 | Send_Statistics_Packet | 0x28e3f0 | UI/network/platform | 5051 | 2 (count-type, end phase) |
| 13 | Create_Game_Channel | 0x339df0 | UI/network/platform | 2181 | 1 (count-type) |
| 15 | CChatEventSink::OnUserList | 0x34e040 | UI/network/platform | 1989 | 1 (count-type, end phase) |
| 19 | WorldDominationTour::Selection::Show_State | 0x323340 | UI/network/platform | 1531 | 12 (count-type, end phase) |
| 20 | XSurface::Draw_Ellipse | 0x360000 | render | 1478 | isd 365, frame equal (register colouring rest) |
| 23 | SidebarClass::Reposition_Sidebar | 0x2770d0 | UI/network/platform | 1314 | 3 (count-type, end phase) |
| 27 | SurfaceCacheClass::CachePCX | 0x281d00 | render | 1046 | 9 (count-type, end phase) |
| 28 | OwnerDraw::Init_Control_Animation | 0x1e04d0 | UI/network/platform | 1021 | 96 |

Plus, parked for the end phase (code ready or count effect): InfantryClass 0x1089d0, UnitClass::Deploy/Undeploy 0x2f3270/0x2f3280, (SyncState ctor/dtor 0x21ad30/0x21ad80 and SuperClass::Place 0x292ef0 are matched since 2026-11-28) (0 bytes, claim waits for per-TU constant bindings).
| 30 | HouseTypeClass::Load | 0xf9460 | gameplay (save/load) | ? | about 361 (pragma removed 2026-11-30; structural, open) |
| 31 | ModemGuestDialogClass::Dialog_Proc | 0x192f70 | UI/network/platform | ? | about 609 (pragma removed 2026-11-30; structural, open) |
