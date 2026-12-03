# Round 12 result

Retain the reproduced round-11 state at b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5. It has 767,315 equal image bytes and 3,218 retail .text starts. Every tested source combination fell below that byte floor. There is no accepted state in this round. TEXT_CAUSES.md therefore describes the reproduced floor.

| Package | Changes from pin | Same-offset bytes | Retail .text starts |
|---|---|---:|---:|
| cand1 | Queue and traced count anchor | 713,872 | 3,091 |
| cand2 | Queue, template grouping and dialog | 712,235 | 3,092 |
| cand3 | cand2 plus the separate Foot virtual body | 713,512 | 3,508 |
| cand4 | Shared template definitions and Foot body only | 657,448 | 2,769 |
| cand5 | Shared template definitions only | 766,862 | 3,218 |
| cand6 | Dialog only | 766,599 | 3,219 |

The two fresh builds of the cand2 code produced the same SHA-256, 2000ddac2c5050225331c38b57162e681a916167e0ca9c9001b6c27152998165. Their documentation and explanatory metadata note differ. They reproduce the image regression. See each NUMBERS.md for its claim and section results. TRIALS.md includes the conditional template diagnostic. It is excluded from the source proposals because it changes the class definition across translation units.

In cand3 the first template at retail RVA 0xd4070 lands exactly there. The queue initializer lands at 0xd3e50, 80 bytes late. Against the floor, 989 tracked game-function starts gain their address and 693 lose it. These figures cover game-function witnesses only. The .text count includes other symbols. The full-image comparison loses 53,803 bytes.

In the specifically requested cand4, the first template lands at 0xd4040, 48 bytes early. The initializer at retail RVA 0xd3e00 stays in the queue translation unit at 0x21ae70. There are 250 game-function starts gained and 693 lost. Compared with cand5, adding Foot alone loses 109,414 equal image bytes. All measurements used static files.
