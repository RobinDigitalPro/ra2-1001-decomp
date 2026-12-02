# lp15 result: List_Proc 0x1ee640, the `wide` web

| candidate | isd2 (slot/struct/reg) | code | size | linked | exact | calldiff |
|---|---|---|---:|---:|---:|---:|
| P (ownrdraw.cpp sha 50a2974d) | 74 (1/49/24) | 0x3738 | 14544 | 10503 | 11035 | 1 |
| **lp15 final = P unchanged** | **74 (1/49/24)** | 0x3738 | 14544 | 10503 | 11035 | 1 |

m.py line of the final (lp15/work/P0.obj, identical object to final.cpp):
`P0 isd2=74 cls={'slot': 1, 'struct': 49, 'reg': 24} code=0x3738 tables=29/36 | linked=10503 exact=11035/14526 raw=9766 size=14544 frame=0x2d2c isd=347 mnem=19h/182i calls=272/272 calldiff=1`

Nothing beats P. No natural shape keeps `wide` in one ebp piece through 0x26b7-0x277e: 46 compiles (30 natural shapes, 5 W68
pairs, 8 diagnostics, 3 duplicates/fixes), every one checked with the IL-level want test and the byte measure on the same object
(TRIED.md). 22 of the natural shapes are object-identical to P; the others are worse (isd2 77..589).
final.cpp = P byte for byte; edits.json = [] (mkedits self-test ok). No REMATCH entries.

## What was learned about the `wide` web (current P, ilsplit traces in lp15/il/*.pkl)
1. 1.001's target as IL pieces: one ebp piece over the two head tests and the length test (+5, +11, +23 from `case 0x4cc:`),
   a separate eax piece for `Reserved_0C` (+30/+31), nothing in the strlen arm.
2. The first cut is the GetWindowLongA import-pointer piece #288 (pop 494, prio -4, ebp). It is ONE piece with two reloads,
   at the dispatch (L9519 = 0x272) and in WM_PAINT (L10107 = 0x1bf1), used in WM_RBUTTONDOWN and WM_PAINT; its region also
   covers the insert and get-text cases, so after it takes ebp, `wide` has no register at L9686 (0x4c7 `wide = 0`), L9713
   (inline strlen) and L10041 (get-text `wide = 0`) -> split 33. The second cut is index#318 (pop 499, prio -6, edi; 50+
   points). Message's dispatch piece (#362, prio 95) only exists after scrollbar_width's pop (-14) and then sends the head
   piece to memory.
3. Diagnostics locate the levers: with `index` constant (lp10's d_noidx) or scrollbar_width given more uses, the head piece
   gets 1.001's exact SHAPE (one piece {wide=0, head tests, length test} + eax {Reserved_0C}) but in edi; removing the
   WM_RBUTTONDOWN or WM_PAINT GetWindowLongA removes the GetWindowLongA AND index cuts (message's split becomes the first) but
   the head then stays in memory. Two conditions are needed together: the GetWindowLongA region must not reach the insert
   case, and index's pop must not cut wide.
4. The allocation is def-use/flow based: symbol names, scopes, declaration positions, a function-level `index`, shared
   `goto` exits to the case break, `&&` vs nested ifs: all object-identical. lenarm (strlen arm first, gibbo's 8447 lead)
   removes both cuts but through a count-type change from split 16 (isd2 377) and contradicts 1.001's arm layout.

Classification (R33): split-type, decided by the GetWindowLongA import-pointer region growth (layout/predecessor order) and
index's pop, both outside the insert case's local control flow. No natural kind-1 form found; stays open (see PROPOSALS).

Full check of the scratch tree (lp15/tree = current P src + level2 metadata, final.cpp = P ownrdraw.cpp): `matched 17884/17884;
conflicts 0`, library-name bindings unverified 0, report
D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\lp15\chk\check_2026-12-02T094959Z.json (log chk\run.log).
