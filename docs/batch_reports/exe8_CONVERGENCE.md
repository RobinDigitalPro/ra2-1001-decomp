# Round 7 convergence

All changes below are relative to the integrated round-6 state 1. Baseline 679,043 equal file bytes. The last column counts new or changed nonexact classifications by RVA. A file-byte gain alone does not qualify a state.

| Build | Source change | Equal bytes | Delta | .text | .rdata | .data | .bss | .rsrc | Linked exact | Changed nonexact |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| wolA | 14 WOL definitions near first use | 678739 | -304 | 0 | 6 | 0 | 0 | 0 | 17742 | 1 |
| wolB | 14 WOL definitions at end of source | 678739 | -304 | 0 | 6 | 0 | 0 | 0 | 17743 | 0 |
| geoA | Infantry GeoZero and CellDiagonal order | 678720 | -323 | 0 | 0 | -52 | 0 | 0 | 17743 | 0 |
| geoWol16 | Infantry plus all 16 WOL records | 679530 | 487 | 0 | 0 | -52 | 0 | 0 | 17743 | 0 |
| comboQ | Round-6 state 2 plus independent queue initializer | 674880 | -4163 | 324 | 0 | 1425 | 0 | 0 | 17743 | 0 |
| comboGeo | Round-6 state 2, queue, and infantry | 674789 | -4254 | 350 | 0 | 1424 | 0 | 0 | 17743 | 0 |
| ownerQ | Isolated template owner plus queue | 639629 | -39414 | -119 | 0 | 1425 | 0 | 0 | 17743 | 0 |
| mapOnly | GScreenClass refs deferred, diagnostic header | 678975 | -68 | 2 | 0 | 0 | 0 | 0 | 17743 | 0 |
| tableA | Five math tables in separate C++ source | 695628 | 16585 | 0 | 0 | 0 | 0 | 0 | 17743 | 0 |
| asmOnly | Five math tables in source-backed assembly | 696508 | 17465 | 2 | 0 | 0 | 0 | 0 | 17743 | 0 |
| mathWol | Assembly provider and 16 WOL records | 697344 | 18301 | 2 | 0 | 0 | 0 | 0 | 17743 | 0 |
| mathMap | Assembly provider and uniform map header, before Sidebar correction | 696511 | 17468 | 4 | 0 | 0 | 0 | 0 | 17738 | 7 |
| comboMathCell | Round-6 state 2, queue, assembly math provider and uniform Cell source | 690642 | 11599 | 331 | 0 | 956 | 0 | 0 | 17737 | 9 |
| mathCleanA | Clean verification build A, assembly provider | 696508 | 17465 | 2 | 0 | 0 | 0 | 0 | 17743 | 0 |
| mathCleanB | Clean verification build B, assembly provider | 696508 | 17465 | 2 | 0 | 0 | 0 | 0 | 17743 | 0 |
| owner only | m85 template owner split (agent build) | 693166 | 14123 | 8 | 0 | 464 | 0 | 0 | 17743 | 0 |

Numbers in the section columns are changes in symbol counts at the retail address. The file-byte deltas include relocation operand and data bytes. The isolated owner measurement is archived in checkpoint/OWNER_GATE.md.

## Resumed builds

| Configuration | Equal bytes | .text at retail | .rdata | .data | Linked exact | Result |
|---|---:|---:|---:|---:|---:|---|
| Math + WOL | 697344 | 3187 | 423 | 2596 | 17743 | Accepted state 2 |
| Math + m85 owner | 710635 | 3195 | 423 | 3060 | 17743 | Candidate 3, one build |
| Math + WOL + m85 owner | 711817 | 3195 | 427 | 3060 | 17743 | Accepted state 3 |
| State 3 + corrected map header | 711845 | 3197 | 427 | 3060 | 17738 | Rejected |

All four had zero .bss and .rsrc retail starts. State 3's equal-byte gain by retail file range is +6838 text, +1464 rdata, +24473 data and -1 outside the sections.
