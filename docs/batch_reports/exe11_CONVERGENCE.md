# Round 10 convergence

Equal bytes at identical file offsets, grouped by the retail raw section boundaries. The whole-file total also includes headers and other ranges.

| Retail section | Round 9 | State 1 | State 2 |
|---|---:|---:|---:|
| .text | 522237 | 522237 | 522323 |
| .rdata | 69206 | 69206 | 69206 |
| .data | 81264 | 81277 | 81277 |
| .rsrc | 89994 | 89994 | 89994 |

| Layout | Retail | Round 9 | State 1 | State 2 |
|---|---:|---:|---:|---:|
| .data virtual size | 0x35de44 | 0x35bbe4 | 0x35bbe4 | 0x35bbe4 |
| .rsrc start RVA | 0x712000 | 0x710000 | 0x710000 | 0x710000 |

Ground contributes 86 equal bytes after the VQA change. The VQA records remain 0x50 late after recovering 0x0c of their previous 0x5c delay. SECTION start and per-function gates are in each state’s NUMBERS.md. The SESSION interval and fast-math boundaries remain open. See SESSION10.md and MATH_MAP_HOUSE10.md for the evidence required before declaring storage.
