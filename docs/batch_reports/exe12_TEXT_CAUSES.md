# Ranked local .text ordering differences

18975 retail starts; 3197 exact; 6 missing.

A simulation sorts aligned game/assembly contributions within contiguous same-object runs and retains alignment fill and end addresses. Gains and losses count symbol starts. Each row represents a local ordering difference; upstream displacement can absorb every predicted gain.

| Rank | Source | Displaced touched | Gain | Loss | Net | Retail witness RVA |
|---:|---|---:|---:|---:|---:|---:|
| 1 | src/ra2/unnamed/TU_4D2270.cpp | 530 | 0 | 0 | +0 | 0xd4070 |
| 2 | src/m85/src/startup.cpp | 453 | 0 | 0 | +0 | 0x28dad0 |
| 3 | src/m85/src/map.cpp | 313 | 0 | 0 | +0 | 0x1690d0 |
| 4 | src/m85/src/wonline.cpp | 298 | 297 | 0 | +297 | 0x351ea0 |
| 5 | src/ra2/Init.CPP | 280 | 0 | 0 | +0 | 0x11cab0 |
| 6 | src/m85/src/techno.cpp | 245 | 0 | 0 | +0 | 0x2cecc0 |
| 7 | src/m85/src/planmgr.cpp | 231 | 0 | 2 | -2 | 0x212330 |
| 8 | src/m85/src/ownrdraw.cpp | 228 | 0 | 0 | +0 | 0x1f90e0 |
| 9 | src/m85/src/building.cpp | 227 | 227 | 0 | +227 | 0x538f0 |
| 10 | src/m85/src/mapgen.cpp | 220 | 0 | 0 | +0 | 0x18a810 |
| 11 | src/m85/src/house.cpp | 196 | 0 | 97 | -97 | 0xf60a0 |
| 12 | src/m85/src/cell.cpp | 153 | 153 | 0 | +153 | 0x7cba0 |
| 13 | src/m85/src/taction.cpp | 148 | 0 | 0 | +0 | 0x2a86f0 |
| 14 | src/m85/src/foot.cpp | 141 | 68 | 0 | +68 | 0xcd9d0 |
| 15 | src/m85/src/rules.cpp | 128 | 0 | 0 | +0 | 0x2498b0 |
| 16 | src/m85/src/ccini.cpp | 120 | 120 | 0 | +120 | 0x6c780 |
| 17 | src/m85/src/aircraft.cpp | 116 | 116 | 0 | +116 | 0x1b610 |
| 18 | src/m85/src/infantry.cpp | 108 | 0 | 0 | +0 | 0x108c60 |
| 19 | src/m85/src/tactical.cpp | 108 | 0 | 0 | +0 | 0x2a1e30 |
| 20 | src/m85/src/unit.cpp | 100 | 0 | 1 | -1 | 0x2feef0 |

The first raw .text difference is at section +0x1d6. The first displaced game contribution is _$E88 (retail RVA 0xd0d0, built 0xd1a0). The raw byte and the function-start measurements answer different questions.

The TU_4D2270.cpp contribution enters 0x10 early. After its first 123 contributions a 0x30-byte queue initializer at retail RVA 0xd3e00 is absent from that object; 515 later functions carry a 0x40 residual. Template-generated methods are interleaved by specialization in the build and grouped by operation in retail. Sorting all 530 affected starts inside the object predicts zero net new exact starts. Startup has 444 contiguous factory methods at +0x380, with nine later COMDATs in front. Reordering alone still leaves +0xc0. In Building, ten 16-byte virtual defaults and a 32-byte deleting destructor occupy the first 0xc0 bytes of a region where retail emits them later. These illustrate why different owners need different source fixes. Owner estimates overlap upstream causes and cannot be summed as guaranteed gains.

WOnline offered the largest positive modeled net gain (+297). COFF relocations at retail RVA 0x330960 and 0x330990 identify the neighboring Wstring initializer targets. Inserting the existing 32-byte Is_Tournament_Session definition between g_MatchOpponentName and g_GameString_B0F1BC predicts 21 gained starts and none lost in the local rotation of 57 starts. The actual build moved .text from 3197 to 3218 exact starts. The complete file gained 442 equal bytes. Remaining WOnline starts are documented in PROPOSALS.md.
