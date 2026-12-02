# Recorded 1.001 measurements

Position matches use 14,526 retail bytes, including linked operands and tables. ISD2 separately counts aligned instruction differences. Both rows use the same station comparison.

| Delivered source | Matching positions | Misses | Section / instruction bytes | Stack frame | Calls | ISD2 (structural/register/slot) |
|---|---:|---:|---:|---:|---:|---|
| ListProc_best.cpp | 13,955 | 571 | 14,528 / 14,128 | 11,564 | 272 | 247 (151/62/34) |
| ListProc_best_valid.cpp | 13,362 | 1,164 | 14,528 / 14,128 | 11,564 | 272 | 130 (102/27/1) |

The earlier positional milestones were 10,931, 12,964 (+2,033), and 13,955 (+991). The positional leader is the prior delivery. The reviewed source sacrifices 593 positions and removes 117 aligned instruction differences relative to that leader. Both archived comparisons report unchanged signatures for the other co-built functions.

The positional leader uses an explicit narrow-character counting loop. It computes a used length but conflicts with the retail intrinsic. Its row/height reuse predates the explicit STEERING label. The reviewed source uses real strlen and wcslen and labels the real row/height reuse. Neither variant introduces a known kind-2 dummy local or kind-3 code in the List_Proc changes. This classification concerns changes to the function, not a blanket audit of inherited code throughout the translation unit.

## Delivered SHA-256
- ListProc_best_valid.cpp c87b8af08ec5cc629f73d94fa62330ebcc1474c3a4f516b1da70877b6dd4bfff
- ListProc_best.cpp 3500cce0f350b485e2756b2cc61e2d5ce53eb0ea793f09368f9c4a8c99b54262
- arraylist.h df448bc6e8cf234e4df7ed179aefc183cac1b0dc65d9abf24bda9b175acc3053
- dict.h c6ed970e587377160e9b054ef94a1d56ea6077793bf7de2368824c7dcbb2e093
