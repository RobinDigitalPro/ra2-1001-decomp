# Functions not yet byte-equal (2026-11-27)

All are functionally equal (near-equal). Size = function bytes; diff = latest known differing bytes.

## Game code (gameplay)

| # | Function | RVA | Size | Diff |
|---:|---|---|---:|---:|

## Other code (UI, network, render, platform), largest first

| # | Function | RVA | Domain | Size | Diff |
|---:|---|---|---|---:|---:|
| 1 | OwnerDraw::List_Proc | 0x1ee640 | UI/network/platform | 14526 | isd2 74, 10,503 positional bytes, size 14,544 (frame/calls equal; job build12964 + agent lp11 combined by agent lp12, 2026-11-30) |
| 7 | Send_Statistics_Packet | 0x28e3f0 | UI/network/platform | 5051 | 2 (count-type, end phase) |
| 27 | SurfaceCacheClass::CachePCX | 0x281d00 | render | 1046 | 9 (count-type, end phase) |
| 28 | OwnerDraw::Init_Control_Animation | 0x1e04d0 | UI/network/platform | 1021 | 96 |

Plus, parked for the end phase (code ready or count effect): InfantryClass 0x1089d0, UnitClass::Deploy/Undeploy 0x2f3270/0x2f3280, (SyncState ctor/dtor 0x21ad30/0x21ad80 and SuperClass::Place 0x292ef0 are matched since 2026-11-28) (0 bytes, claim waits for per-TU constant bindings).

Update 2026-12-02: InfantryClass 0x1089d0 and UnitClass::Deploy / Undeploy 0x2f3270 / 0x2f3280 are claimed (agent stub1); the parked list above is now SyncState / SuperClass::Place only where still listed in DEFERRED_TO_END.

Update 2026-12-02 (lp16): OwnerDraw::List_Proc 0x1ee640 is now isd2 13 (code 0x3730 = retail, frame and 272 calls equal, no STEERING), meastes' exact 1.006 text ported; residue count-type (end phase).

Update 2026-12-02 (job lead + lp17): OwnerDraw::List_Proc 0x1ee640 is 14,490 / 14,526 bytes exact (36 bytes in two operand-order ties, isd2 14, no block move).

Update 2026-12-02: OwnerDraw::List_Proc 0x1ee640 is BYTE-EXACT and claimed. Near-equal left: Init_Control_Animation 0x1e04d0 (96 B, R22 priority / pop order), SurfaceCacheClass::CachePCX 0x281d00 (9 B, split piece ids R27/R28), Send_Statistics_Packet 0x28e3f0 (2 B, bitfield load narrowed in IL simplification). None is game logic.

Update 2026-12-02: SurfaceCacheClass::CachePCX 0x281d00 is BYTE-EXACT and claimed (traced COUNT ANCHOR in srfcache.cpp, cport1). Near-equal left: Init_Control_Animation 0x1e04d0 (96 B, external job round 5), Send_Statistics_Packet 0x28e3f0 (2 B).

Update 2026-12-02: OwnerDraw::Init_Control_Animation 0x1e04d0 is BYTE-EXACT and claimed. One near-equal function left: Send_Statistics_Packet 0x28e3f0 (2 B, external job 662f9b61 with the community sources).

Update 2026-12-02 22:xxZ: Send_Statistics_Packet 0x28e3f0 is BYTE-EXACT. NO function of GAME.EXE is left that is not byte-equal (17,891 claims; level2_near_equal.json empty).
