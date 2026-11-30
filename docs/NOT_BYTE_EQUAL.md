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
| 1 | OwnerDraw::List_Proc | 0x1ee640 | UI/network/platform | 14526 | isd2 74, 10,503 positional bytes, size 14,544 (frame/calls equal; Codex build12964 + Claude lp11 combined by agent lp12, 2026-11-30) |
| 3 | IsometricTileTypeClass::Draw_Tile | 0x12a490 | render | 6967 | 129 by position, isd 31 (meastes O171/O183 body, ell2 2026-11-30; register / frame-slot rest) |
| 7 | Send_Statistics_Packet | 0x28e3f0 | UI/network/platform | 5051 | 2 (count-type, end phase) |
| 13 | Create_Game_Channel | 0x339df0 | UI/network/platform | 2181 | 1 (count-type) |
| 15 | CChatEventSink::OnUserList | 0x34e040 | UI/network/platform | 1989 | 1 (count-type, end phase) |
| 20 | XSurface::Draw_Ellipse | 0x360000 | render | 1478 | 2 by position, isd 12 (meastes O170 TopLeft body, ell2 2026-11-30; plot-4 load order left) |
| 27 | SurfaceCacheClass::CachePCX | 0x281d00 | render | 1046 | 9 (count-type, end phase) |
| 28 | OwnerDraw::Init_Control_Animation | 0x1e04d0 | UI/network/platform | 1021 | 96 |

Plus, parked for the end phase (code ready or count effect): InfantryClass 0x1089d0, UnitClass::Deploy/Undeploy 0x2f3270/0x2f3280, (SyncState ctor/dtor 0x21ad30/0x21ad80 and SuperClass::Place 0x292ef0 are matched since 2026-11-28) (0 bytes, claim waits for per-TU constant bindings).
