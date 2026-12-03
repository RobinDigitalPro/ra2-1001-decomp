# Text placement and the earliest remaining divergence

The first displaced contribution is still the Map-owned pointer initializer at retail RVA 0xd0d0, built at 0xd1a0 (+208). Its exit destructor is at 0xd1c0 instead of 0xd0f0. Deferring the Mouse destructor definition in the private diagnostic produced no placement gain. Earlier object experiments in exe8_MAP-EVIDENCE showed that altering function packaging can reproduce the local sequence, but the original invocation and a source-only production equivalent remain unproven.

Two independent later local order differences were repaired. Game_Controls_Dialog_Proc now precedes Game_Controls_Command at 0xcf7e0 and 0xcfb50. Keeping the declarations of the factory methods and VersionClass destructor early and defining the inline bodies after the globals moved the queue initializer from 0xd3e50 to 0xd3e00. Four method contributions now occupy 0xd4020 through 0xd4050 at 16-byte intervals. The following template stays at 0xd4070. Against the pin, 34 previously shifted game-function starts are exact and zero previously exact starts moved away. See text-moves.json for individual witnesses.

## After state3

# Ranked local .text ordering differences

18975 retail starts; 3568 exact; 5 missing.

A simulation sorts aligned game/assembly contributions within contiguous same-object runs and retains alignment fill and end addresses. Gains and losses count symbol starts. Each row represents a local ordering difference; upstream displacement can absorb every predicted gain.

| Rank | Source | Displaced touched | Gain | Loss | Net | Retail witness RVA |
|---:|---|---:|---:|---:|---:|---:|
| 1 | src/m85/src/startup.cpp | 453 | 0 | 0 | +0 | 0x28dad0 |
| 2 | src/m85/src/map.cpp | 313 | 0 | 0 | +0 | 0x1690d0 |
| 3 | src/m85/src/house.cpp | 293 | 293 | 0 | +293 | 0xf60a0 |
| 4 | src/ra2/Init.CPP | 280 | 0 | 0 | +0 | 0x11cab0 |
| 5 | src/m85/src/wonline.cpp | 276 | 0 | 0 | +0 | 0x351ea0 |
| 6 | src/m85/src/techno.cpp | 245 | 0 | 0 | +0 | 0x2cecc0 |
| 7 | src/m85/src/ownrdraw.cpp | 228 | 0 | 0 | +0 | 0x1f90e0 |
| 8 | src/m85/src/building.cpp | 227 | 227 | 0 | +227 | 0x538f0 |
| 9 | src/m85/src/mapgen.cpp | 220 | 0 | 0 | +0 | 0x18a810 |
| 10 | src/m85/src/planmgr.cpp | 196 | 0 | 37 | -37 | 0x212330 |
| 11 | src/m85/src/cell.cpp | 153 | 153 | 0 | +153 | 0x7cba0 |
| 12 | src/m85/src/taction.cpp | 148 | 0 | 0 | +0 | 0x2a86f0 |
| 13 | src/m85/src/foot.cpp | 142 | 142 | 0 | +142 | 0xcd9d0 |
| 14 | src/m85/src/rules.cpp | 128 | 0 | 0 | +0 | 0x2498b0 |
| 15 | src/m85/src/ccini.cpp | 120 | 120 | 0 | +120 | 0x6c780 |
| 16 | src/m85/src/aircraft.cpp | 116 | 116 | 0 | +116 | 0x1b610 |
| 17 | src/m85/src/tactical.cpp | 108 | 0 | 0 | +0 | 0x2a1e30 |
| 18 | src/m85/src/unit.cpp | 101 | 0 | 0 | +0 | 0x2feef0 |
| 19 | src/m85/src/team.cpp | 98 | 0 | 0 | +0 | 0x2b3d90 |
| 20 | src/m85/src/object.cpp | 97 | 0 | 0 | +0 | 0x1cdbd0 |

House has a predicted gain of 293 if its scalar deleting destructor can follow the methods. It currently appears directly after the no-init constructor. The prior exe10_HOUSE9 object experiments identify its weak scalar fallback in the IPersistStream vtable. Merely declaring the destructor inline had no effect and suppressing vtables broke the constructor bodies. The simulation establishes a testable order, not a verified source change.
