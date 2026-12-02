# REGION_288: piece #288 and the cut of `wide`, block by block (P List_Proc, ownrdraw.cpp sha 50a2974d)

Witness: `c2study11/work/base.cpp` (= P ownrdraw.cpp = lp15 base_P.cpp). Compile flags: the lp3 set (`--lp3`).
L0 = 9462: the source lines below are absolute lines of base.cpp. Block numbers are layout indices in C2's block list at the
time of the dump, so they shift by +1..+3 between dumps.

Traces:
- `work/base_rt.pkl` (rt.py on __imp__GetWindowLongA@8);
- `work/base_rt2.pkl` (rt2.py, #288 at its pop);
- `work/base_rtw.pkl` (rt.py on wide);
- `work/base_rt3.pkl` (rt3.py);
- `work/base_rt4.pkl` (rt4.py);
- `work/base_rt5.pkl` (rt5.py).

## 1. How #288 is made (split 14, after the pop of newSlots#373; R35)

The import-pointer web is split seven times: splits 1, 2, 6, 7, 8, 12 and 14. Each split makes one new GWL piece. At split
14, GWL#92 (bit 8 in the first group of 23 webs) gets these sets:

| block | lines | case | IN_reg/OUT_reg | events | joined from (pred with OUT_reg) |
|---|---|---|---|---|---|
| b28 | 9519 | before the switch | .O | D9519 (the reload left by an earlier split) | - (region start: GEN_avail) |
| b29-b35 | 9519 | dispatch compare chain 1 | IO | - | b28, b29, ..., b34 (chain) |
| b65, b66 | 10103-10107 | WM_PAINT entry | IO | - | b35 (jump-table block) -> b65 -> b66 |
| b67 | 10107 | WM_PAINT | .O | D10107 (second reload, the 0x1bf1 load) | b65 |
| b68 | 10107-10109 | WM_PAINT | IO | - | b66, b67 |
| b69 | 10110-10112 | WM_PAINT | I. | U10111 (GetWindowLongA(window, GWL_STYLE)) | b68 |
| b413-b418 | 9519 | dispatch compare chain 2 | IO | - | b28 -> b413 -> ... -> b418 |
| b427 | 10005 | WM_RBUTTONDOWN | IO | U10005 (GWL_STYLE) | b418 |
| b428 | 10006-10009 | WM_RBUTTONDOWN | I. | U10009 (GWL_ID inside MAKEWPARAM) | b427 |

The region is 21 blocks and one component (`an.py work/base_rt.pkl 14`; the model check has 0 mismatches over 715 flagged
blocks). #288 has refs 3. At its pop (494, prio -4), the live set +0x48 holds exactly the same 21 blocks (b28-b35, b66-b70,
b416-b421, b430-b431 in that dump's numbering).

Answer to brief question 2:
- The 0x4c7/0x4cc entry blocks (0x26af/0x26b7, our b609/b610) and the get-text entry (0x2caf, b707/b708) do NOT join #288's
  region through any predecessor.
- GWL is neither needed nor available there. No GWL use is reachable from those cases without a later def, and
  #288's live set never contains them.
- What stops the growth: the dataflow has no "growth" at all. The region simply ends where no path leads to a use
  (needed = false) beyond the dispatch tree branches that lead to WM_PAINT and WM_RBUTTONDOWN.
- The post-switch `GetWindowLongA(window, GWL_ID)` calls belong to other GWL pieces. lp15's d_nogwl, which removes one of
  them, leaves the cut unchanged.

## 2. Why #288's pick still cuts `wide` (R36): the available-set history of wide#78 (rt3.py)

| pop | picked web | prio | register | wide#78 available set before the pick |
|---|---|---|---|---|
| 86 | item_count#143 | 84 | esi | ebx, ebp, esi |
| 92 | node#303 | 80 | esi | ebx, ebp |
| 398 | lparam#80 (insert `string`, L9711-9721) | 39 | **ebx** (lparam's own set was {ebx, ebp}) | ebx, ebp |
| 494 | __imp__GetWindowLongA@8#288 | -4 | **ebp** | ebp -> empty |

- wide#78 is live in the dispatch tree, from `int wide = 1;` at L9468 to the 0x4cc and get-text uses. So it interferes
  with #288 there.
- At pop 494 it is the only neighbour left without a register: `0x107251e5` gets 1 web, so `0x1072561a` runs (R37).
- d_noidx (`int index = 5`, lp10/lp15 diagnostic): lparam's insert piece #166 (the same lines, prio 35) picks ebp. wide#78
  keeps ebx past the GetWindowLongA pick (#1, ebp). message#644 (pop 506, ebx) then empties it together with 17 other webs
  (R38).

## 3. wide's own growth before split 33 (R37; rt4.py, 66 steps)

| steps | blocks | carried free set | what narrowed it |
|---|---|---|---|
| 0 | b1 L9468 (`int wide = 1`, FIRST) | empty -> regs - busy at the def | - |
| 1-9 | prologue b2..b21, then b28 | ebx, ebp, esi, edi | b2: the calls take eax/ecx/edx |
| 10-20 | b13..b23 | ebx, esi, edi | b28: the GWL reload def in ebp |
| 21-38 | b417, b590, b30 ... b497, **b610** (0x4cc entry), b708 (get-text entry) | ebx, edi | b23 (L9499-9501): esi |
| 39-64 | dispatch rest; insert b611..b624; get-text b709..b719 | **edi** | b708: lparam's get-text piece in ebx |
| 62 | b622 L9713 (strlen arm) | edi -> empty | `repne scasb` uses edi: **POINT before L9713** |
| 65 | b609 L9686 (`wide = 0`, 0x4c7/0x4c8, FIRST) | - | successor b610 already labelled: **POINT at its end** |
| 66 | b707 L10041 (`wide = 0`, get-text, FIRST) | - | successor b708 already labelled: **POINT at its end** |

Split 33 (R35) then makes wide#552 from these points. The components cover the entry, the dispatch, the head, the result test
and the length test, plus the get-text uses. The two `wide = 0` blocks keep the value only in memory.

## 4. The second cut (index#318, pop 499, 14 webs; R38; rt5.py)

- The shared region that holds the insert head (region 1) starts at the entry and covers 437 blocks.
- Its free set shrinks: b2 removes eax/ecx/edx, b23 removes esi, b28 removes ebp, b50 (L9855) removes ebx. Only {edi} is
  left.
- b620 (L9708-9710, `int index = result; if (wide)`) has edi busy (index), so it starts region 13.
- The points on the b619/b620 boundary separate the head tests from the length test. That gives P's pieces: the head from
  memory through eax, and ebp {length test, strlen-arm reload, Reserved_0C}.
- In d_noidx there is no index web, so the head region continues to Add_Node (L9715). That gives 1.001's shape.

## 5. What 1.001 implies

- 1.001 has the same GWL ebp load at the dispatch (0x272; c2study10 iatregs.py, lp15).
- In the insert case it has the same final registers: string ebx (0x2775), index edi (0x277c), wide ebp.
- Its wide head piece starts with a reload at the 0x4cc entry (0x26b7) and stays in ebp through the strlen arm.

Under R37 that is impossible for a single-web BFS that starts at the function entry:
- ebp is always removed at the dispatch (#288), esi in the prologue, and ebx by the insert case's own string.
- So the strlen always ends that region.

So in 1.001, `wide` was first cut differently: by a pick that emptied it together with 2 or more other webs (R38), or before
#288 held ebp. This is an inference, not a trace.
