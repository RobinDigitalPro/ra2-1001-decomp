# lp14 hunk table: OwnerDraw::List_Proc 0x1ee640 (job ListProc_best_valid 13362 x P)

Inputs: P ownrdraw.cpp sha 50a2974d (LF), job ListProc_best_valid.cpp sha c87b8af0 (CRLF, compared as LF). Measure: lp14 copy of
the lp11 m.py (VC6 8168, lp3/inc_lp3 headers); isd2 = lp4 isd2.py; linked/exact = positional bytes of 14,526; code = our code size
(1.001: 0x3730). "Identical" = same.py (List_Proc bytes + relocations, $L labels renamed by first use).

The two TUs differ in 51 difflib groups. 34 lie outside List_Proc (lines 12-6931 and 11204-12096: later P changes, kept as P).
P + all 17 in-region groups reproduces the job's List_Proc (isd2 130, linked 13368; bytes identical, only the user label
`$list_tip_zero$8121x` number differs), so the outside groups do not influence List_Proc.

| group | content | effect | verdict |
|---|---|---|---|
| g26, g27 | P's STEERING-COUNT comments on replace() / display.bottom (the job has none) | comment only, object-identical | keep P (documented steering) |
| g28-g33, g36-g38 | blank lines | whitespace only, object-identical | keep P |
| A = g34+g35 | LB_ADDSTRING (0x4cc): job `if (!node) { result = LB_ERRSPACE; } else { ... }`; P `if (node) {...} else { result = LB_ERRSPACE; }` | isd2 74 -> 120 (0x4cc region 12 -> 58: the 23-instruction LB_ERRSPACE/rollback block moves from 1.001's 0x2ac7 to right after the success path, delete 23 + insert 23), code 0x3738 -> 0x3730, linked +654, calldiff 1 -> 22 | rejected: compensation, see below |
| B = g39+g40 | LB_GETITEMRECT unsigned casts and the job's own STEERING comment on the row/height reuse | object-identical in every context (u_B = P, u_A_B = u_A, u_B_E = u_E) | rejected (readability; P already labels the same reuse STEERING-COUNT with its measurement) |
| E = g41+g42 | 0x4cf: job `message != 0x4cf` text case first, `wchar_t *const &text = node->Data` (labelled STEERING); P `== 0x4cf` first, text copy | alone isd2 +10 (0x4cf 8 -> 12, 0x4e8 0 -> 7, tail -1), linked -25; under A +10, linked +2211 | rejected: worse isd2 alone and with A; finer splits (both orders x copy/reference) all worse than P |

## Why A's 0x3730 is not structure
1.001 (0x27b2): `test esi,esi; je 0x2ac7` - the NULL node jumps FAR, to `mov [esp+0x20],0xfffffffe` (LB_ERRSPACE) followed by the
rollback (LB_DELETESTRING, node unlink). P places that block exactly there (no move hunk). The job's arm order pulls it next to the
success path, which shortens branches and absorbs P's 8 extra bytes. Those 8 bytes come from the unchanged `wide` web in the same
handler (1.001 loads `wide` once into ebp at 0x26b7; both P and A reload it through eax/ebp four times, hunks 26b7-27df identical
in P and A), the open lp10 head-split problem. Equal code size is therefore reached by a misplaced block plus a register
difference, i.e. a size compensation (L104); every later byte then aligns, which explains the +2,865 positional bytes of the job version
over P while isd2 rises by 56. The job LESSONS (rollback "separates the wide and narrow copies") describe the same move.

## Pairwise / W68
Only three code units, so all 8 subsets were built (subsets8.txt) - every rejected unit was also tested in each pair. The finer
E splits were rebuilt on top of A as well (var14.py). No pair beats P on isd2; the only 0x3730 points (A, A+E, A + E splits)
are all isd2 >= 120.

## Pareto front (isd2, code size, linked)
P (74, 0x3738, 10503); A (120, 0x3730, 11157); A+E = job version (130, 0x3730, 13368). Decision rule (b): lowest isd2, 0x3730
preferred only at equal or lower isd2 -> P.
