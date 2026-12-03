# Round 8 trials

The section columns are .text, .rdata, .data, .bss and .rsrc in that order. Each score is against the same retail input.

| Trial | Equal file bytes | Change from pin | At-retail starts | Linked exact |
|---|---:|---:|---|---:|
| Incoming state 3 | 711,817 | 0 | 3195 / 427 / 3060 / 0 / 0 | 17,743 |
| cell8 | 710,298 | -1,519 | 3200 / 433 / 2591 / 0 / 0 | 17,737 |
| queue8 | 658,163 | -53,654 | 3068 / 427 / 4021 / 0 / 0 | 17,743 |
| header8 | 711,835 | +18 | 3197 / 427 / 3060 / 0 / 0 | 17,741 |
| mathAlign8 | 710,992 | -825 | 3193 / 427 / 3060 / 0 / 0 | 17,743 |
| mathKeepTrial8 | 711,786 | -31 | 3195 / 427 / 3060 / 0 / 0 | 17,743 |
| cleanA8 | 711,835 | +18 | 3197 / 427 / 3060 / 0 / 0 | 17,743 |

* cell8 applied the uniform Cell constructor separately. Eight named functions changed instructions. The earliest affected RVA is Spread_Units_Around_Cell at 0x220ac0. See cell8-obj.txt for the first changed instruction in each.
* queue8 combined the incoming owner and WOL state, existing math-table provider and queue ownership patch. The linked classifications survive while the independent raw checker loses the claims at 0x21fff0, 0x220a50 and 0x220ac0. All three have zero raw byte differences; the common failing binding is MegaMissionQueue, which the checker reports as lacking address evidence. See cand1.
* header8 includes the uniform screen definition, the sidebar adjustment and three TU-local count reductions. The WOL and startup regressions disappear. The two remaining instruction changes are in queue.cpp. All six earlier RVA witnesses are in MAP8.md.
* The single-count queue sweep found separate solutions for Spread and Print. With the original anchor at 61 and seven enumeration entries immediately before the Print definition, the two corrections coexist. cleanA8 uses that source.
* mathAlign8 changes the math data alignment to four bytes. mathKeepTrial8 retains the original empty paragraph-aligned text section while making only the data section DWORD-aligned.
* HOUSE8.md records the isolated House emissions and controlled direct links. Their .text score and the whole-image score use different denominators.
