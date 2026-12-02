# ow1 RESULT: the two ownrdraw near-equal functions (2026-12-02)

**No function became byte-exact; no source change is delivered.** new_claims.json is `[]`, batch_all is empty (files.txt
empty, claim_moves.json `{}`), the scratch level2_near_equal.json is unchanged. One partial COUNT ANCHOR option is HELD
(result/held/, not for integration now). dryrun.py: BAD 0 against current P.

Base: ow1/base = P src + metadata copied 2026-12-02 (ownrdraw.cpp sha256 f9b829ec...). Measures: lp11/lp16 ex.py + isd2.py
retargeted to ow1/base (result/tools; W/tools/level2_isd2.py --moves --calldiff), W/tools/level2_ex.py `ica`. Traces:
c2study4 ranktrace (read-only hwtrace) plus two ow1 extensions (k6trace.py, k6dump.py) that expose the hash source of
indirection operands. About 330 compiles, all sequential.

## OwnerDraw::List_Proc 0x1ee640 - P: 14,490 / 14,526 exact, isd2 14, code 0x3730, calls 272/272, moves 0

Both residues are commutative-operand rank sorts (C2 R1/R12, 0x10705a0f), i.e. ID ties; the stage that decides each:

| residue | sort (ranktrace #, P) | operands and keys | 1.001 needs | what moves it |
|---|---|---|---|---|
| A paint surface cell, +0x831 (10 B) | #271-#277 (and #2620, #3024 re-runs) op16d n=3 `bottom - top - height` | -height (local ID 1196, hash 0x959c) > -item_rect.top (ID 1046, 0x82dc) | top above height: ID(height) mod 2048 < ID(top) | only a function-level `height` (meastes' shared cell-tip / surface height): height ID 1196 -> 144. Dead locals before height raise its ID (+32 locals = +96 IDs); wrap past 2048 needs ~280. Named copies of top / bottom / space are copy-propagated (object-identical). |
| B OD_SETCELL replace, +0x251d (26 B) | #1599-#1645 op16d `Vector_ + i*24` | i*24 (local IDs 2040 / 2042, hash 0xff5a / 0xff9a) > Vector_ load (k6 0xfed8) | k6 first | IDs pushed past 2048 (fold wraps to 0x1001): 8-10 dead initialised locals (K 8, 9, 10 only), or the shared height |

Combinations (TRACE/var.log, s5-s10.out):
- shared height (`sh`): A and B closed, isd2 6, but two NEW ties in the WM_NCDESTROY / LB_RESETCONTENT clear loops
  (+0x1224, +0x12b5; code 0x3734, +4 B): sorts #3385 / #3414 `Vector_ load (k6) + offset temp`. k6's hash comes from the
  inline-formal (cls 16) entry behind it (+0x18 -> entry ID 4243 in P, 4242 with sh): hash = 0x4000 x ((ID-1) mod 4) + 7,
  P 0x8007 > temp 0x6b00 (ID 6572, cls 3 hash (ID<<6)&0xffff); sh 0x4007 < 0x6ac0. Neither 1-64 dead locals (case start,
  cell-tip start, other cases), nor case-local / function-level `index` forms, a named top-index, a named wparam copy or the
  owner / id forms move that cls-16 ID without breaking more (best stays isd2 6, code 0x3734).
- P + 8 dead locals (`anchor8`): B closed, A open: **14,516 / 14,526 exact, isd2 8, code 0x3730**, calls 272/272. The K
  response is chaotic (K 3 -> isd2 140, K 11 -> 146: the dead statements also spend the /Ob2 budget), so it is a fragile
  partial anchor; HELD in result/held/ (labelled COUNT ANCHOR text, edits.json against current P), not proposed for P while
  residue A has no closing form.

Verdict: A is the decisive residue. Its only closing lever found (the shared height, a 1.006 compiler-chosen variable
per lp16) moves the tie into the clear loops through the cls-16 ID count; the end-phase answer is a count anchor that
supplies exactly one inline-formal/temp entry before the clear loops in the shared-height text, which no tested declaration
form provides (dead `int` locals go to the locals pool and leave cls-16 IDs unchanged).

## OwnerDraw::Init_Control_Animation 0x1e04d0 - 96 / 1,021 B (unchanged, confirmed on the current base)

Deciding stage (ica1, unchanged): the colourer's first-pass pop order (R22 priority, 0x107208a2), not a rank sort and not
an ID tie: parent 108 < record 115 < window 146 where 1.001 needs parent > window > record (gaps 38 and 7; orderseek: >= 2
reference-level IL edits). A count anchor cannot close it: dead locals do not change R22 terms (L78); measured K = 1 dead
local -> identical 96 B, K = 8 / 27 -> 797 / 833 B (inline budget). What would close it: two real reference changes (ica1
proposal 3: inline twins of Control_Image / Is_Image_Mode3_Control whose window parameter is copied before the lookup
block), a decision outside this run.

## Checks
- Full check of the unchanged scratch tree (`level2_check --tree ow1/base --meta ow1/base/metadata --out ow1/chk`):
  `matched 17887/17887; conflicts 0`, library-name bindings unverified 0, vtable_class_conflicts 0. Report:
  W/analysis/level2/agents/ow1/chk/check_2026-12-02T161718Z.json (log chk/run.log).
- Held option (result/held/ownrdraw_anchor8.cpp = P + held/edits.json, labelled COUNT ANCHOR): List_Proc isd2 8, 14,516 exact,
  calls 272/272, and every ownrdraw.cpp claim byte-exact (ex.py claims: badclaims 0). Not a full check; not for integration.
- dryrun.py: BAD 0; base == P for ownrdraw.cpp, arraylist.h, dict.h, ownrdraw.h at the end of the run.
- No P, W/tools, W/build/level2 or AIStation writes; all compiles in ow1/tools/work and ow1/work.
