# ow1 TRIED (2026-12-02)

Columns: isd2 (corrected instruction diff), code end, exact = positional bytes exact of 14,526 (relocation-masked), calls.
P = current ownrdraw.cpp (f9b829ec): isd2 14, 0x3730, 14,490, 272/272. Raw lines: TRACE/var.log and s*.out; spec files:
tools/s*.py (V = {name: [(old, new)]} applied by tools/var.py to work/b0.cpp = P).

## List_Proc 0x1ee640

| # | family | variants | best result | note |
|---|---|---|---|---|
| 1 | rank trace of P (ranktrace, 4,482 sorts) | - | residue A = sort #271 (-height ID 1196 > -top ID 1046); residue B = #1599-#1645 (i*24, ID 2040/2042 > k6) | TRACE/rank_b0_key_sorts.txt |
| 2 | shared function-level `height` (cell tip + surface; meastes form) | sh | isd2 6, 0x3734, 6,277 | A and B closed; new ties at +0x1224 / +0x12b5 (clear loops, sorts #3385 / #3414); TRACE/hunks_sharedheight.txt |
| 3 | function-level height for the surface cell only | sh_sfonly | = P | first IL use decides the ID; no effect |
| 4 | dead initialised locals at the cell-tip case start, K = 1..40, on P | b0_k* | K 8/9/10: isd2 8, 0x3730, **14,516** | B closed (IDs pass 2048); K 3/11/19/27/35 -> 140+ (inline budget); TRACE/hunks_anchor8.txt |
| 5 | same, on sh | sh_k* | isd2 6 (K 1,2,8,9,10,16) | never closes the clear-loop ties |
| 6 | dead locals at other positions on sh (top, LB_SETSEL... SETCELL, GETITEMRECT, LB_DELETESTRING, LB_RESETCONTENT start), K 1-64 | top*, setc*, tip*, irect*, ds*, rc*, shrc* | isd2 6 | the clear-loop sorts depend on a cls-16 inline-formal ID, not on the locals pool |
| 7 | dead locals inside the surface arm before `height`, K 1/8/16/32/64 on P | arm* | K 8 = anchor8; K 32: height ID 1196 -> 1292 (+96) | A needs a wrap of ~850 IDs |
| 8 | named copies in the surface arm: `top`, `bottom`+`top`, `top + display.top`, `space = bottom - top` (alone and + anchor8) | p1-p6 | = P / = anchor8 | copy-propagated, object-identical |
| 9 | case-local / function-level `index` (LB_SETSEL, LB_SETTOPINDEX, LB_SETCURSEL, paint loop, 0x4c4 find loop, GETITEMRECT, LBUTTONDOWN) x {P, sh} x {K 0, 8} | s5, s10 | none better | mostly object-identical (W70); ssl reverses lp17 (13-19) |
| 10 | +1 surviving-entry attempts between paint and the clear loops on sh / P: named top index (WM_VSCROLL), named `item` for wparam (LB_DELETESTRING), owner inlined, id local (LB_RESETCONTENT) | s9 | = sh / = P or worse (owner / id forms 15-29) | named copies vanish; the owner forms change code |

Observed k6 hash rule (4 data points, k6dump_*.txt; MEASURED, not read in C2 code): an indirection operand `[ptr + off]`
whose +0x18 entry is an inline formal (cls 16) hashes as 0x4000 x ((ID - 1) mod 4) + 7 (IDs 4243 -> 0x8007, 4242 -> 0x4007,
4752 -> 0xc007, 4751 -> 0x8007); a cls-3 temp hashes (ID << 6) & 0xffff (C2 R1).

## Init_Control_Animation 0x1e04d0

| # | variant | result | note |
|---|---|---|---|
| 1 | current base | 96 B, isd 99 | equals ica1 |
| 2 | dead initialised locals after the record, K = 1 / 8 / 27 | 96 / 797 / 833 B | K 1 flat (R22 terms unchanged, L78); larger K moves the inline budget |

Everything else for ICA: ica1 TRIED rows 0-16 (batch_reports/ica1_TRIED.md), unchanged evidence.
