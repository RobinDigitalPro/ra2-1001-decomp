# lp16 TRIED: List_Proc 0x1ee640 forms (isd2 / code / linked / calldiff / moves)

Measures: lp11 m.py (isd2 = corrected instruction diff, code end, linked = positional bytes with relocation votes) and
W/tools/level2_isd2.py --moves --calldiff (W69 block-move check). Baseline P (sha 50a2974d): isd2 74, code 0x3738, linked 10503,
calldiff 0, moves 0. 1.001: code 0x3730.

Form keys: ncd = WM_SIZE surface release in TibSun shape (getPointer result tested first, `(unsigned int const &)window`);
ncdk = same with P's key local; ncdf = a real inline On_WM_NCDESTROY(window); gt = get-text `result != LB_ERR && result != 0`;
h = one function-level height (cell tip + surface cell); dl / rl / rl2 = one pointer for both row lists in the delete / reset
case (rl null-tested, rl2 plain deletes); h7 = `node->Reserved_04 = 0;` after Add_Node.

## 1. The four meastes forms on P, singly (var.py)

| tag | forms | isd2 | code | linked | calldiff | moves |
|---|---|---:|---|---:|---:|---|
| s_ncd | ncd | fail | | | | |
| s_ncdk | ncdk | 123 | 0x3734 | 5469 | 1 | 0 |
| s_ncdf | ncdf | fail | | | | |
| s_gt | gt | 147 | 0x3734 | 3068 | 0 | 0 |
| s_h | h | 72 | 0x373c | 5515 | 0 | 0 |
| s_dl | dl | 80 | 0x373c | 5505 | 0 | 0 |
| s_rl | rl | 82 | 0x3738 | 10467 | 0 | 0 |
| s_rl2 | rl2 | 74 | 0x3738 | 10503 | 0 | 0 |
| s_h7 | h7 | 72 | 0x3738 | 10502 | 0 | 0 |

## 2. W68 combinations on P (combo.py, stopped after the no-ncd block and part of ncd; 50 rows, all in combos.tsv)

Best: h+rl+h7 isd2 64 (code 0x3738, linked 10512); h+rl 66; every combination with ncd is 500+ (calldiff 59).

| forms | isd2 | code | linked | calldiff | moves |
|---|---:|---|---:|---:|---|
| h+rl+h7 | 64 | 0x3738 | 10512 | 0 | 0 |
| h+rl | 66 | 0x3738 | 10513 | 0 | 0 |
| h+h7 | 70 | 0x373c | 5517 | 0 | 0 |
| h+rl2+h7 | 70 | 0x373c | 5517 | 0 | 0 |
| h+dl+rl+h7 | 70 | 0x373c | 5517 | 0 | 0 |
| rl2+h7 | 72 | 0x3738 | 10502 | 0 | 0 |
| dl+rl+h7 | 72 | 0x3738 | 10502 | 0 | 0 |
| h+rl2 | 72 | 0x373c | 5515 | 0 | 0 |
| h+dl+rl | 72 | 0x373c | 5515 | 0 | 0 |
| dl+rl | 74 | 0x3738 | 10503 | 0 | 0 |
| h+dl+h7 | 76 | 0x3738 | 5486 | 0 | 0 |
| h+dl+rl2+h7 | 76 | 0x3738 | 5486 | 0 | 0 |
| dl+h7 | 78 | 0x373c | 5507 | 0 | 0 |
| dl+rl2+h7 | 78 | 0x373c | 5507 | 0 | 0 |
| h+dl | 78 | 0x3738 | 5486 | 0 | 0 |
| h+dl+rl2 | 78 | 0x3738 | 5486 | 0 | 0 |
| rl+h7 | 80 | 0x3738 | 10466 | 0 | 0 |
| dl+rl2 | 80 | 0x373c | 5505 | 0 | 0 |
| gt+h+rl+h7 | 137 | 0x3734 | 3071 | 0 | 0 |
| gt+h+rl | 139 | 0x3734 | 3069 | 0 | 0 |
| gt+h+h7 | 143 | 0x3738 | 3105 | 0 | 0 |
| gt+h+rl2+h7 | 143 | 0x3738 | 3105 | 0 | 0 |
| gt+h+dl+rl+h7 | 143 | 0x3738 | 3105 | 0 | 0 |
| gt+h7 | 145 | 0x3734 | 3070 | 0 | 0 |
| gt+rl2+h7 | 145 | 0x3734 | 3070 | 0 | 0 |
| gt+dl+rl+h7 | 145 | 0x3734 | 3070 | 0 | 0 |
| gt+h | 145 | 0x3738 | 3104 | 0 | 0 |
| gt+h+rl2 | 145 | 0x3738 | 3104 | 0 | 0 |
| gt+h+dl+rl | 145 | 0x3738 | 3104 | 0 | 0 |
| gt+rl2 | 147 | 0x3734 | 3068 | 0 | 0 |
| gt+dl+rl | 147 | 0x3734 | 3068 | 0 | 0 |
| gt+h+dl+h7 | 148 | 0x3734 | 3112 | 0 | 0 |
| gt+h+dl+rl2+h7 | 148 | 0x3734 | 3112 | 0 | 0 |
| gt+h+dl | 150 | 0x3734 | 3112 | 0 | 0 |
| gt+h+dl+rl2 | 150 | 0x3734 | 3112 | 0 | 0 |
| gt+dl+h7 | 151 | 0x3738 | 3104 | 0 | 0 |
| gt+dl+rl2+h7 | 151 | 0x3738 | 3104 | 0 | 0 |
| gt+rl+h7 | 153 | 0x3734 | 3068 | 0 | 0 |
| gt+dl | 153 | 0x3738 | 3103 | 0 | 0 |
| gt+dl+rl2 | 153 | 0x3738 | 3103 | 0 | 0 |
| gt+rl | 155 | 0x3734 | 3066 | 0 | 0 |
| ncd+rl+h7 | 510 | 0x3728 | 2542 | 59 | ? |
| ncd+rl | 513 | 0x3728 | 2545 | 59 | ? |
| ncd+dl+h7 | 513 | 0x3724 | 2315 | 59 | ? |
| ncd+h7 | 514 | 0x3724 | 2329 | 59 | ? |
| ncd+rl2+h7 | 514 | 0x3724 | 2329 | 59 | ? |
| ncd+dl | 516 | 0x3724 | 2318 | 59 | ? |
| ncd+dl+rl2 | 516 | 0x3724 | 2318 | 59 | ? |
| ncd+rl2 | 517 | 0x3724 | 2332 | 59 | ? |
| ncd+dl+rl+h7 | 517 | 0x3728 | 2472 | 59 | ? |
| ncd+dl+rl | 520 | 0x3728 | 2475 | 59 | ? |

## 3. Full port of meastes' List_Proc (port_lp.txt -> work/port0.cpp) and variants on it

port0 = meastes @90107a38 text with the 1.001 adaptations (no record null check; LB_SETSEL clamps the index and grows the list to it;
no IsAlternateColors store; Restore_Child inlined via P's Restore_List_Child; per-TU resizeSelection0 = meastes' setSize).
ir* = LB_GETITEMRECT tail spellings, rs* = reset row-list deletes (rsP direct, rsL shared plain, rs2 two pointers), dl2 = two pointers
in the delete case, dlc = named `cells` reference, dlw = remove(wparam); x* = ablations on the natural port qnat (xh = separate heights,
xh7 = without H7, xgt = nested get-text test, xncd = P's inline surface release instead of On_WM_NCDESTROY).

| tag | forms | isd2 | code | linked | calldiff | moves |
|---|---|---:|---|---:|---:|---|
| port0 | none | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irA | irA | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irB | irB | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irC | irC | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irD | irD | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irE | irE | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irF | irF | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irG | irG | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irH | irH | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irI | irI | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irP | irP | 26 | 0x3730 | 9642 | 0 | 0 |
| p_rsP | rsP | 21 | 0x3730 | 8028 | 0 | 0 |
| p_rs2 | rs2 | 24 | 0x3734 | 5131 | 0 | 0 |
| p_rsL | rsL | 21 | 0x3730 | 8028 | 0 | 0 |
| p_dl2 | dl2 | 22 | 0x3734 | 5499 | 0 | 0 |
| p_dlc | dlc | 16 | 0x3730 | 7286 | 0 | 0 |
| p_dlw | dlw | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irK | irK | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irL | irL | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irM | irM | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irN | irN | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irO | irO | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irQ | irQ | 23 | 0x3730 | 8028 | 0 | 0 |
| p_irR | irR | 18 | 0x3730 | 12433 | 0 | 0 |
| p_irS | irS | 32 | 0x3734 | 3601 | 0 | 0 |
| p_dlc+rsP | dlc+rsP | 17 | 0x372c | 7164 | 0 | 0 |
| p_dlc+rsL | dlc+rsL | 17 | 0x372c | 7164 | 0 | 0 |
| q_nat | rs2+dl2+irD | 10 | 0x3734 | 5487 | 0 | 0 |
| n_xh | xh | 18 | 0x3730 | 14469 | 0 | 0 |
| n_xh7 | xh7 | 12 | 0x3734 | 5487 | 0 | 0 |
| n_xgt | xgt | 10 | 0x3734 | 5487 | 0 | 0 |
| n_xncd | xncd | fail | | | | |

## 4. search.py: coordinate descent + 40 random on port0 (11 toggles)

| toggles | isd2 | code | linked | calldiff |
|---|---:|---|---:|---:|
| rs=3 dl=1 dlc=0 ir=1 e8h=0 lbd=1 rec=0 sir=1 col=0 ssl=0 pcell=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=1 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=1 rec=0 sir=0 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=1 sir=0 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=1 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=1 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=1 | 16 | 0x3730 | 7286 | 0 |
| rs=2 dl=1 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=1 ssl=0 pcell=1 | 16 | 0x3730 | 7286 | 0 |
| rs=2 dl=1 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=1 col=0 ssl=0 pcell=0 | 16 | 0x3730 | 7286 | 0 |
| rs=1 dl=1 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=1 | 16 | 0x3730 | 7286 | 0 |
| rs=1 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 17 | 0x372c | 7164 | 0 |
| rs=2 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 17 | 0x372c | 7164 | 0 |
| rs=0 dl=0 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 18 | 0x3730 | 12433 | 0 |
| rs=2 dl=1 dlc=1 ir=0 e8h=1 lbd=0 rec=1 sir=0 col=0 ssl=0 pcell=1 | 18 | 0x3730 | 12433 | 0 |
| rs=0 dl=0 dlc=1 ir=1 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 19 | 0x372c | 7162 | 0 |
| rs=2 dl=1 dlc=0 ir=1 e8h=0 lbd=1 rec=0 sir=1 col=0 ssl=0 pcell=1 | 19 | 0x372c | 7162 | 0 |
| rs=2 dl=1 dlc=0 ir=1 e8h=0 lbd=0 rec=0 sir=1 col=1 ssl=0 pcell=0 | 19 | 0x372c | 7162 | 0 |
| rs=1 dl=0 dlc=1 ir=1 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=1 pcell=0 | 20 | 0x3730 | 7289 | 0 |
| rs=2 dl=0 dlc=1 ir=1 e8h=1 lbd=0 rec=0 sir=0 col=1 ssl=0 pcell=1 | 20 | 0x3730 | 7289 | 0 |
| rs=1 dl=0 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 21 | 0x3730 | 8028 | 0 |
| rs=2 dl=0 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 21 | 0x3730 | 8028 | 0 |
| rs=0 dl=1 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 22 | 0x3734 | 5499 | 0 |
| rs=3 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 22 | 0x3734 | 5499 | 0 |
| rs=0 dl=1 dlc=0 ir=1 e8h=1 lbd=1 rec=0 sir=0 col=0 ssl=0 pcell=0 | 22 | 0x3734 | 5499 | 0 |
| rs=1 dl=1 dlc=1 ir=1 e8h=0 lbd=1 rec=0 sir=0 col=0 ssl=0 pcell=0 | 23 | 0x3730 | 8028 | 0 |
| rs=0 dl=0 dlc=0 ir=1 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=1 | 23 | 0x3730 | 8028 | 0 |
| rs=3 dl=0 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 24 | 0x3734 | 5131 | 0 |
| rs=0 dl=1 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=0 pcell=0 | 24 | 0x3734 | 5131 | 0 |
| rs=0 dl=1 dlc=1 ir=1 e8h=1 lbd=1 rec=0 sir=0 col=0 ssl=0 pcell=1 | 24 | 0x3734 | 5131 | 0 |
| rs=0 dl=0 dlc=1 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=0 ssl=1 pcell=0 | 28 | 0x3730 | 10857 | 0 |
| rs=2 dl=1 dlc=0 ir=0 e8h=0 lbd=1 rec=0 sir=1 col=0 ssl=1 pcell=1 | 30 | 0x3730 | 10846 | 0 |
| rs=2 dl=1 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=1 col=0 ssl=1 pcell=1 | 30 | 0x3730 | 10846 | 0 |
| rs=2 dl=0 dlc=1 ir=0 e8h=1 lbd=1 rec=1 sir=1 col=0 ssl=0 pcell=0 | 31 | 0x3730 | 6468 | 0 |
| rs=0 dl=0 dlc=0 ir=0 e8h=1 lbd=0 rec=0 sir=0 col=1 ssl=0 pcell=1 | 32 | 0x3734 | 3601 | 0 |
| rs=3 dl=1 dlc=0 ir=1 e8h=1 lbd=0 rec=0 sir=1 col=0 ssl=1 pcell=0 | 32 | 0x3734 | 3587 | 0 |
| rs=2 dl=0 dlc=1 ir=1 e8h=1 lbd=1 rec=0 sir=0 col=0 ssl=1 pcell=1 | 32 | 0x3730 | 10823 | 0 |
| rs=1 dl=0 dlc=1 ir=0 e8h=1 lbd=0 rec=0 sir=0 col=0 ssl=1 pcell=0 | 33 | 0x3730 | 6457 | 0 |
| rs=2 dl=0 dlc=0 ir=0 e8h=1 lbd=1 rec=1 sir=0 col=0 ssl=0 pcell=1 | 33 | 0x3730 | 8067 | 0 |
| rs=3 dl=0 dlc=1 ir=1 e8h=1 lbd=1 rec=1 sir=0 col=0 ssl=1 pcell=0 | 34 | 0x3734 | 3586 | 0 |
| rs=3 dl=0 dlc=1 ir=0 e8h=1 lbd=0 rec=1 sir=1 col=1 ssl=0 pcell=0 | 34 | 0x3734 | 3586 | 0 |
| rs=0 dl=1 dlc=0 ir=1 e8h=0 lbd=1 rec=0 sir=0 col=1 ssl=1 pcell=1 | 34 | 0x3734 | 3586 | 0 |
| rs=3 dl=0 dlc=1 ir=0 e8h=1 lbd=1 rec=0 sir=0 col=0 ssl=0 pcell=0 | 34 | 0x3734 | 3586 | 0 |
| rs=1 dl=0 dlc=1 ir=1 e8h=0 lbd=1 rec=0 sir=1 col=0 ssl=1 pcell=1 | 34 | 0x3730 | 10812 | 0 |
| rs=3 dl=0 dlc=1 ir=1 e8h=1 lbd=1 rec=0 sir=0 col=1 ssl=0 pcell=0 | 34 | 0x3734 | 3586 | 0 |
| rs=1 dl=0 dlc=0 ir=0 e8h=0 lbd=0 rec=0 sir=0 col=1 ssl=1 pcell=1 | 35 | 0x3730 | 8066 | 0 |
| rs=1 dl=1 dlc=1 ir=1 e8h=0 lbd=0 rec=0 sir=1 col=1 ssl=1 pcell=1 | 35 | 0x3730 | 8066 | 0 |
| rs=0 dl=1 dlc=0 ir=1 e8h=1 lbd=1 rec=0 sir=1 col=0 ssl=1 pcell=1 | 36 | 0x3734 | 3586 | 0 |
| rs=3 dl=1 dlc=0 ir=0 e8h=1 lbd=1 rec=1 sir=0 col=0 ssl=1 pcell=0 | 37 | 0x3734 | 3584 | 0 |
| rs=2 dl=1 dlc=1 ir=1 e8h=1 lbd=1 rec=0 sir=1 col=0 ssl=1 pcell=0 | 37 | 0x3730 | 8065 | 0 |
| rs=3 dl=0 dlc=0 ir=0 e8h=1 lbd=0 rec=0 sir=0 col=0 ssl=1 pcell=1 | 38 | 0x3738 | 3674 | 0 |
| rs=1 dl=0 dlc=0 ir=1 e8h=0 lbd=1 rec=1 sir=0 col=1 ssl=0 pcell=0 | 216 | 0x3748 | 2996 | 4 |
| rs=1 dl=1 dlc=0 ir=0 e8h=0 lbd=1 rec=1 sir=0 col=1 ssl=0 pcell=1 | 222 | 0x3748 | 2991 | 4 |
| rs=2 dl=1 dlc=1 ir=0 e8h=1 lbd=0 rec=1 sir=0 col=0 ssl=1 pcell=0 | 225 | 0x374c | 3037 | 4 |
| rs=1 dl=0 dlc=1 ir=1 e8h=1 lbd=0 rec=1 sir=0 col=0 ssl=1 pcell=0 | 226 | 0x3748 | 2990 | 4 |
| rs=1 dl=0 dlc=1 ir=1 e8h=1 lbd=0 rec=1 sir=1 col=1 ssl=1 pcell=0 | 228 | 0x3748 | 2990 | 4 |
| rs=2 dl=1 dlc=1 ir=1 e8h=1 lbd=0 rec=1 sir=0 col=1 ssl=1 pcell=0 | 229 | 0x3748 | 3036 | 4 |
| rs=2 dl=1 dlc=1 ir=1 e8h=1 lbd=0 rec=1 sir=1 col=0 ssl=1 pcell=0 | 229 | 0x3748 | 3036 | 4 |

## 5. search2.py: from qnat (rs2+dl2+irD), 12 toggles, 3 rounds + 30 random

| toggles | isd2 | code | linked | calldiff |
|---|---:|---|---:|---:|
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=1 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=1 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=1 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=1 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=1 pti=0 gsi=0 tipx=0 pos=0 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=1 | 10 | 0x3734 | 5487 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 12 | 0x3734 | 5484 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=1 gsi=0 tipx=0 pos=0 | 13 | 0x3738 | 3170 | 0 |
| rs=0 dl=0 dlc=1 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 14 | 0x3738 | 5244 | 0 |
| rs=1 dl=1 dlc=1 ir=3 irrel=1 sti=0 ssi=1 sci=1 pti=0 gsi=0 tipx=0 pos=0 | 14 | 0x3730 | 7288 | 0 |
| rs=1 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 19 | 0x372c | 7162 | 0 |
| rs=2 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 19 | 0x372c | 7162 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=1 tipx=0 pos=0 | 20 | 0x3734 | 5499 | 0 |
| rs=3 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 22 | 0x3734 | 5499 | 0 |
| rs=0 dl=1 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 24 | 0x3734 | 5131 | 0 |
| rs=3 dl=1 dlc=0 ir=0 irrel=0 sti=1 ssi=1 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 24 | 0x3730 | 12399 | 0 |
| rs=1 dl=0 dlc=1 ir=1 irrel=0 sti=0 ssi=1 sci=1 pti=0 gsi=0 tipx=0 pos=1 | 24 | 0x3730 | 12399 | 0 |
| rs=1 dl=0 dlc=0 ir=3 irrel=1 sti=0 ssi=0 sci=1 pti=1 gsi=0 tipx=0 pos=0 | 25 | 0x3734 | 3059 | 0 |
| rs=1 dl=1 dlc=1 ir=1 irrel=1 sti=0 ssi=1 sci=1 pti=0 gsi=0 tipx=0 pos=0 | 26 | 0x3730 | 10857 | 0 |
| rs=2 dl=1 dlc=1 ir=3 irrel=0 sti=1 ssi=0 sci=1 pti=1 gsi=1 tipx=0 pos=0 | 29 | 0x3734 | 3025 | 0 |
| rs=0 dl=0 dlc=0 ir=3 irrel=1 sti=1 ssi=1 sci=1 pti=0 gsi=0 tipx=0 pos=1 | 32 | 0x3734 | 3587 | 0 |
| rs=2 dl=1 dlc=1 ir=2 irrel=0 sti=0 ssi=1 sci=1 pti=0 gsi=1 tipx=0 pos=0 | 32 | 0x3730 | 10823 | 0 |
| rs=1 dl=0 dlc=0 ir=1 irrel=0 sti=0 ssi=1 sci=1 pti=0 gsi=1 tipx=0 pos=1 | 34 | 0x3730 | 10823 | 0 |
| rs=3 dl=1 dlc=0 ir=1 irrel=0 sti=1 ssi=0 sci=1 pti=0 gsi=1 tipx=0 pos=1 | 35 | 0x3730 | 8066 | 0 |
| rs=1 dl=1 dlc=1 ir=2 irrel=0 sti=0 ssi=0 sci=1 pti=1 gsi=0 tipx=0 pos=1 | 35 | 0x3734 | 3024 | 0 |
| rs=1 dl=0 dlc=1 ir=2 irrel=0 sti=1 ssi=0 sci=0 pti=1 gsi=0 tipx=0 pos=0 | 38 | 0x3734 | 3071 | 0 |
| rs=2 dl=0 dlc=1 ir=0 irrel=1 sti=0 ssi=0 sci=1 pti=1 gsi=0 tipx=0 pos=0 | 41 | 0x3738 | 3117 | 0 |
| rs=0 dl=1 dlc=0 ir=3 irrel=1 sti=0 ssi=1 sci=0 pti=1 gsi=1 tipx=0 pos=0 | 93 | 0x373c | 3029 | 0 |
| rs=0 dl=0 dlc=0 ir=3 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 147 | 0x3734 | 2908 | 0 |
| rs=1 dl=1 dlc=0 ir=2 irrel=0 sti=0 ssi=1 sci=1 pti=0 gsi=1 tipx=0 pos=1 | 231 | 0x374c | 3035 | 4 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=1 pos=0 | 250 | 0x3730 | 5334 | 0 |
| rs=3 dl=1 dlc=1 ir=0 irrel=0 sti=0 ssi=0 sci=1 pti=0 gsi=0 tipx=1 pos=1 | 257 | 0x3728 | 2844 | 0 |
| rs=1 dl=0 dlc=1 ir=3 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=1 pos=0 | 261 | 0x372c | 2853 | 0 |
| rs=3 dl=1 dlc=0 ir=3 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=1 tipx=1 pos=1 | 261 | 0x372c | 2853 | 0 |
| rs=3 dl=0 dlc=0 ir=3 irrel=1 sti=1 ssi=0 sci=1 pti=1 gsi=0 tipx=1 pos=1 | 276 | 0x3730 | 2901 | 0 |
| rs=3 dl=1 dlc=0 ir=1 irrel=0 sti=0 ssi=1 sci=0 pti=0 gsi=1 tipx=1 pos=1 | 276 | 0x3730 | 2921 | 0 |
| rs=0 dl=1 dlc=0 ir=1 irrel=0 sti=0 ssi=1 sci=1 pti=0 gsi=1 tipx=1 pos=0 | 278 | 0x3730 | 5322 | 0 |
| rs=2 dl=1 dlc=1 ir=1 irrel=1 sti=1 ssi=1 sci=1 pti=1 gsi=1 tipx=1 pos=0 | 290 | 0x372c | 2899 | 0 |
| rs=1 dl=0 dlc=0 ir=3 irrel=1 sti=0 ssi=1 sci=0 pti=1 gsi=0 tipx=1 pos=1 | 303 | 0x372c | 2707 | 0 |
| rs=1 dl=0 dlc=1 ir=3 irrel=0 sti=0 ssi=1 sci=1 pti=1 gsi=0 tipx=1 pos=0 | 307 | 0x3730 | 2914 | 0 |
| rs=0 dl=1 dlc=0 ir=3 irrel=1 sti=0 ssi=1 sci=1 pti=1 gsi=0 tipx=1 pos=0 | 319 | 0x3734 | 2697 | 0 |
| rs=1 dl=1 dlc=0 ir=0 irrel=1 sti=0 ssi=0 sci=0 pti=1 gsi=1 tipx=1 pos=1 | 401 | 0x3740 | 2743 | 4 |
| rs=3 dl=0 dlc=0 ir=3 irrel=1 sti=1 ssi=1 sci=1 pti=1 gsi=1 tipx=1 pos=0 | 403 | 0x372c | 2924 | 0 |
| rs=1 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=1 gsi=1 tipx=1 pos=0 | 404 | 0x373c | 2693 | 4 |
| rs=1 dl=1 dlc=0 ir=1 irrel=1 sti=1 ssi=1 sci=1 pti=1 gsi=1 tipx=1 pos=1 | 434 | 0x3740 | 2707 | 4 |

## 6. search3 (search2.py with LP16_XH=1): from qnat without the shared height

| toggles | isd2 | code | linked | calldiff |
|---|---:|---|---:|---:|
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 13 | 0x3730 | 10093 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=1 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 13 | 0x3730 | 10093 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=1 pti=0 gsi=0 tipx=0 pos=0 | 13 | 0x3730 | 10093 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=1 | 13 | 0x3730 | 10093 | 0 |
| rs=0 dl=0 dlc=1 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 13 | 0x3730 | 10093 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=1 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 14 | 0x3730 | 14482 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=1 gsi=0 tipx=0 pos=0 | 17 | 0x3734 | 3022 | 0 |
| rs=0 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 18 | 0x3730 | 14469 | 0 |
| rs=0 dl=0 dlc=1 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 18 | 0x3730 | 14469 | 0 |
| rs=0 dl=0 dlc=0 ir=1 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 18 | 0x3730 | 14469 | 0 |
| rs=3 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 28 | 0x3734 | 5489 | 0 |
| rs=0 dl=1 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 28 | 0x3734 | 5489 | 0 |
| rs=1 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 30 | 0x3734 | 5489 | 0 |
| rs=2 dl=0 dlc=0 ir=0 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 30 | 0x3734 | 5489 | 0 |
| rs=1 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 30 | 0x3734 | 5489 | 0 |
| rs=2 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 30 | 0x3734 | 5489 | 0 |
| rs=3 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 34 | 0x3734 | 5515 | 0 |
| rs=0 dl=1 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 34 | 0x3734 | 5515 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=1 tipx=0 pos=0 | 37 | 0x3730 | 6473 | 0 |
| rs=0 dl=0 dlc=0 ir=3 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=0 pos=0 | 144 | 0x3734 | 2874 | 0 |
| rs=0 dl=0 dlc=0 ir=2 irrel=0 sti=0 ssi=0 sci=0 pti=0 gsi=0 tipx=1 pos=0 | 254 | 0x372c | 2890 | 0 |

## Toggle legend (search.py / search2.py; value 0 = the base text)
- search.py (base port0): rs 1=rsP 2=rsL 3=rs2; dl 1=dl2; dlc 1=named cells reference; ir 1=irD (top local); e8h 1=0x4e8 uses the
  function-level height; lbd 1=WM_LBUTTONDOWN uses the function-level height; rec 1=Control_Record instead of Get_Record; sir/col/ssl
  1=`(int &)wparam` / `(int &)lparam` instead of an int copy in SELITEMRANGE / SETCOLOR / SETSEL; pcell 1=paint `CellData * cell = NULL`.
- search2.py (base qnat = port0 + rs2 + dl2 + irD): rs 1=rsP 2=rsL 3=shared null-tested (meastes); dl 1=shared (meastes); dlc; ir
  1=`item_height += top` 2=meastes' out->top read-back 3=separate bottom local; irrel 1=no relative local; sti/ssi/sci/pti 1=the
  function-level index in SETTOPINDEX / SETSEL / SETCURSEL / the paint loop; gsi 1=GETSELITEMS without out/max locals; tipx 1=cell tip
  without x local; pos 1=`int position` instead of LRESULT.
- Neutral (object-identical in every context tried): e8h, sir, col, pcell, irrel, sti, ssi, sci, pos and the ir spellings irA/B/C/H/I/K/L/M/N/R.
  Moving: rs, dl, dlc, ir (top local), pti, gsi, tipx, ssl, and rec/lbd only in combination (inline decisions, calldiff 4).
