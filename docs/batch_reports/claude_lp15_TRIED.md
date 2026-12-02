# lp15 tried shapes: List_Proc 0x1ee640, the `wide` web (P ownrdraw.cpp sha 50a2974d)

Measure: `lp15/sv.py` = one VC6 8168 observation compile per variant (`level2_ilsplit` hooks, read-only) and, on the SAME
object, lp14's `ex.score` + `isd2` (lp3/inc_lp3 headers, the m.py measure). Full log: `lp15/il/log.txt`; IL pickles
`lp15/il/<name>_il.pkl`; variant sources `lp15/il/<name>.cpp`; specs `lp15/spec1.py` .. `spec8.py`, `specd.py`, `specd2.py`.

WANT (1.001's shape, read from the 1.001 bytes 0x26b7-0x27df): ONE ebp piece of `wide` referenced at every line between
`case 0x4cc:` and the Add_Node line that reads wide = the two head tests (+5, +11) and the length test (+23), lines
relative to `case 0x4cc:`. 1.001 additionally reloads wide into eax for `Reserved_0C` (+30/+31) and has no wide in the
strlen arm. P: ebp piece {+23 length test, +26 strlen-arm reload, +30, +31}, head tests from memory through eax.

P baseline (m.py, work/P0): `P0 isd2=74 cls={'slot': 1, 'struct': 49, 'reg': 24} code=0x3738 | linked=10503 exact=11035/14526
size=14544 frame=0x2d2c calls=272/272 calldiff=1`; chain of wide: s33<-GetWindowLongA#288 (pop 494, prio -4), s34<-index#318
(pop 499, -6), s38<-scrollbar_width#348 (pop 526, -14), s39<-message#362 (pop 527, 95), s56<-result.

"= P" means object-identical List_Proc (same isd2/linked/exact/code and the same split chain).

## Natural shapes (candidates)

| name | shape | WANT | wide pieces (reg:lines) | isd2 (slot/struct/reg) | code | linked | calldiff | verdict |
|---|---|---|---|---|---|---:|---:|---|
| nostr | no `string` local, `(wchar_t const *)lparam` at every use (meastes form) | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| idxlr | `LRESULT index = result` (meastes `position` type) | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| position, positionlr, pos, row, item, idx | insert-case `index` renamed (own symbol name) | no | = P | 74 | 0x3738 | 10503 | 1 | = P (6 builds) |
| idxtop | `int index;` declared at the case top, assigned after the error test | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| f_srch, f_caret, f_mouse, f_ins, f_3, f_srch_ins | function-level `int index;` shared by the search loop / LB_SETCARETINDEX / mouse / insert cases (meastes form) | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| f_4 | function-level index for search + caret + mouse + insert | no | = P | 77 (1/51/25) | 0x3738 | 10500 | 1 | worse |
| nolen | no `length` local: `Add_Node(wide ? wcslen(..) : strlen(..))` | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| nest | rest of the case under `if (result != LB_ERR && result != LB_ERRSPACE) {..}` instead of `break` | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| errgoto | `goto add_done` over `index`/`node` initialisations | - | - | - | - | - | - | invalid C++ (C2362), redone as done1 |
| done1 | failure `goto list_add_done;` + label before the case's closing break (meastes O203 `done:` idiom), rest in a block | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| done1n | done1 + nostr | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| done2 | done1n + the get-text NULL node also `goto list_add_done` (meastes O203) | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| r0cafter | `node->Reserved_0C = wide` moved after the copy, before LB_SETITEMDATA | no | ebp:23,26,30,35 | 77 (1/52/24) | 0x3738 | 10506 | 1 | worse |
| textloc | `LPARAM text = lparam; if (wide) text = Wide_To_Narrow(..)` before the message test | no | edi:4,6,12 ebp:24,27,31,32 | 284 | 0x3718 | 1900 | 39 | worse (changes the call shape) |
| wloc | `int is_wide = wide;` case copy used by all tests | no | (head via is_wide) ebp:23,26,30,31 | 198 | 0x373c | 2994 | 1 | worse |
| lenarm | `if (!wide) strlen else wcslen` (gibbo101 #463 lead) | no | edi:23,25,30,31 | 377 (36/287/47) | 0x3738 | 3124 | 1 | worse; also contradicts 1.001's arm layout (wcslen arm first) |
| lenwide0 | lenarm written `if (wide == 0)` | no | = lenarm | 377 | 0x3738 | 3124 | 1 | = lenarm |
| lenpre | `length = strlen(..); if (wide) length = wcslen(..);` | no | eax:-1,5,11 eax:29,30 | 242 | 0x3728 | 3071 | 1 | worse |
| lenpre2 | wcslen arm first, `else` on its own line | no | = P | 74 | 0x3738 | 10503 | 1 | = P |
| gt_m1 | get-text case in meastes form (`if (node == NULL) break;`, plain node->Data) | no | = P pieces | 129 | 0x3750 | 1897 | 2 | worse |
| gt_m2 | gt_m1 with P's text local | no | = P pieces | 141 | 0x374c | 1882 | 2 | worse |
| gt_plain | P's get-text with plain `node->Data` (no text local; lp11 form) | no | = P pieces | 79 (1/50/28) | 0x373c | 10461 | 1 | worse (as lp12 found) |

## W68 pairs of the non-identical forms

| name | WANT | wide pieces | isd2 | code | linked | calldiff |
|---|---|---|---|---|---:|---:|
| r0c_lenarm | no | edi:23,25,30,35 | 369 | 0x3738 | 3056 | 1 |
| r0c_lenpre | no | edi:29,34 eax:-1,5,11 | 225 | 0x3720 | 10472 | 1 |
| r0c_textloc | no | edi:4,6,12 ebp:24,27,31,36 | 284 | 0x3718 | 1900 | 39 |
| lenarm_textloc | no | edi:24,26,31,32 edi:4,6,12 | 411 | 0x3714 | 1883 | 39 |
| lenpre_textloc | no | eax:30,31 edi:4,6,12 | 589 | 0x3708 | 1847 | 39 |

(f_4 and r0cafter, the only near-P forms, are each +3 and were also covered by r0c pairs; idx/scope forms are object-identical,
so pairs with them reduce to the single forms.)

## Diagnostics (NOT deliverable: they change behaviour; used only to locate the deciding pops)

| name | change | WANT | wide pieces | wide chain | isd2 |
|---|---|---|---|---|---|
| d_noidx | `int index = 5;` (lp10's diagnostic) | no (register) | **edi:-1,5,11,23 + eax:30,31** = 1.001's piece shape, edi instead of ebp | s35<-message (first) | 334 |
| d_sbw | scrollbar_width given extra uses | no (register) | edi:-1,5,11,23 + eax:30,31 | s31<-GetWindowLongA#6, s34<-parent | 798 |
| d_nogwl | post-switch `GetWindowLongA(window, GWL_ID)` removed | no | = P | s33<-GetWindowLongA (still first) | 81 |
| d_noidx_nogwl | both | no | edi:-1,5,11,23 + eax:30,31 | s35<-message | 340 |
| d_norbd | WM_RBUTTONDOWN's GWL_STYLE GetWindowLongA removed | no | ebp:23,30,31 (head in memory) | s34<-message FIRST (no GWL/index cut) | 787 |
| d_nopaintgwl | WM_PAINT's GWL_STYLE GetWindowLongA removed | no | ebp:23,30,31 | s36<-message FIRST | 629 |
| d_nostrlen | `length = 7` in the strlen arm | no | ebp:23,30,31 + eax:-1,5,11 | s30<-index, s34<-scrollbar_width, s35<-message | 156 |
| d_wide0mem | `wide = message - 0x4c7` | no | = P | = P | 147 |

46 compiles in total (all sequential, about 7-9 s each).
