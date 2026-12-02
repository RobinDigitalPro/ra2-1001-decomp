# lp14 result: List_Proc 0x1ee640, Codex ListProc_best_valid (13,362) x P

| candidate | isd2 (slot/struct/reg) | code | size | linked | exact | calldiff |
|---|---|---|---:|---:|---:|---:|
| P (sha 50a2974d) | 74 (1/49/24) | 0x3738 | 14544 | 10503 | 11035 | 1 |
| Codex valid13362 | 130 (1/102/27) | 0x3730 | 14528 | 13368 | 13444 | 22 |
| P + Codex LB_ADDSTRING arm order only (A) | 120 (1/95/24) | 0x3730 | 14528 | 11157 | 11621 | 22 |
| **lp14 final = P unchanged** | **74 (1/49/24)** | 0x3738 | 14544 | 10503 | 11035 | 1 |

Nothing beats P. Codex's three code hunks: the LB_ADDSTRING arm order reaches 1.001's code size only by moving the LB_ERRSPACE
rollback block away from 1.001's far position (0x2ac7), compensating the unchanged 8-byte `wide`-web excess; the unsigned casts
are object-identical; the 0x4cf order/reference costs isd2 +10. All 8 subsets plus 6 finer splits measured (HUNKS.md,
subsets8.txt, per_handler.txt). final.cpp = P byte for byte; edits.json = [] (self-tested). The List_Proc object of final.cpp is
identical to P's. Full check: see chk/ (path in the hand-back).

Process note: one m.py compile (FINAL) overlapped the start of the background full check; all other compiles were sequential.

Full check (scratch tree lp14/tree = P src + level2 metadata, final.cpp = P ownrdraw.cpp): `matched 17884/17884; conflicts 0`,
library-name bindings unverified 0, repack table 12 entries verified; report
D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\lp14\chk\check_2026-12-02T091527Z.json (log chk\run.log).
