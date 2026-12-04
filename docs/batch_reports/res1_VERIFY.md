# VERIFY - own resources against GAME.EXE 1.001 (agent res1, 2026-12-02)

Inputs: `res/ra2_1001.rc` (sha256 57af7dc337a2b67482281aa5b3742ee0370d52b382107aa17ec6341d0c2b4bcc), `res/ra2_1001_text.h` (3f9ea20454f593cfa296d1589735d41b14fd1004cbca959e969a8b9146e078e6), own art `res/art/` (program.ico 48da6aab...ea34a, box_checked.ico e1ec1bcb...970b2, box_unchecked.ico 2c153907...6a959,
box_greyed.ico 0eb2fbcb...2e866, pointer.cur 19785cdf...72810); compiled with the portable VC6
`RC.EXE` (COMMON/MSDEV98/BIN) by `tools/res_build.py` -> own .res, 83,976 bytes, sha256 b1ae397ee159f976ef1552d1b2907a77d49637eb6c6491e59be6d90db9ee110a (two builds byte-identical).
Reference: `RA2Original/GAME.EXE`, sha256 7fe00ee3...588c6e (matches docs/BINARY_ANALYSIS.md), read-only.
`manifest.json` sha256 650fac0fd1dca9fd76c39b96c79bdbf1a7cf64c373e3a369c27e6f7da4b6ee46.

## Results

| check | result |
|---|---|
| leaves (type / id / language) | 109 of 109 present, no extra leaf: {'CURSOR': 1, 'GROUP_CURSOR': 1, 'GROUP_ICON': 4, 'VERSION': 1, 'ICON': 5, 'MENU': 1, 'DIALOG': 96} |
| byte size per leaf | 109 of 109 equal; total 80,390 bytes, same as retail |
| structure per leaf (`res_verify.py --game`) | 109 of 109: content spans at the same offsets, every byte outside them identical, skeleton equal |
| structure per leaf without GAME.EXE (`res_verify.py --manifest manifest.json`) | 109 of 109 (type, id, lang, size, skeleton sha256) |
| content differs | every text / palette+pixel payload differs from retail in its slot (0 equal slots), and none of our 1,015 non-empty texts (1,000 dialog, 6 menu, 9 version) equals any retail text anywhere; group directories have no content |
| LINK / CVTRES (`res_linkcheck.py`) | VC6 LINK 6.00.8168 accepts the .res (resource-only DLL, never run); CVTRES 5.00.1720.1 exit 0 |
| .rsrc section after linking, rebased onto retail | 86,064 bytes = retail size; 15,331 differing bytes, all inside payload spans (DIALOG 11,822, ICON 3,244, VERSION 165, CURSOR 56, MENU 44); OUTSIDE_PAYLOAD 0 |
| structural completeness proof (local only) | built with the LOCAL label header (retail CSF keys, `--local-text`, in res1/work only, deleted afterwards): all 103 non-image leaves byte-identical to GAME.EXE; .rsrc differed only in ICON 3,243 + CURSOR 56 bytes (our art; measured with an earlier program-icon design; the text and structure bytes are unaffected by the art) |
| determinism | two RC runs give the same .res sha256 |

Byte-level note: many payload bytes coincide by nature (the zero high byte of ASCII UTF-16, AND-mask zero bytes, palette
padding), so "differs" is judged per text / per image payload, not per byte.

## Per-leaf table (`res_verify.py --res own.res --game GAME.EXE --md`)

| leaf (type/id/lang) | size | size equal | structure equal | content differs | ok |
|---|---:|---|---|---|---|
| CURSOR/6/0x409 | 308 | True | True | True | PASS |
| GROUP_CURSOR/104/0x409 | 20 | True | True | n/a (directory) | PASS |
| GROUP_ICON/160/0x409 | 20 | True | True | n/a (directory) | PASS |
| GROUP_ICON/161/0x409 | 20 | True | True | n/a (directory) | PASS |
| GROUP_ICON/162/0x409 | 20 | True | True | n/a (directory) | PASS |
| GROUP_ICON/93/0x409 | 34 | True | True | n/a (directory) | PASS |
| VERSION/1/0x409 | 1016 | True | True | True | PASS |
| ICON/1/0x409 | 1384 | True | True | True | PASS |
| ICON/2/0x409 | 2216 | True | True | True | PASS |
| ICON/3/0x409 | 296 | True | True | True | PASS |
| ICON/4/0x409 | 296 | True | True | True | PASS |
| ICON/5/0x409 | 296 | True | True | True | PASS |
| MENU/160/0x409 | 150 | True | True | True | PASS |
| DIALOG/107/0x409 | 636 | True | True | True | PASS |
| DIALOG/115/0x409 | 2420 | True | True | True | PASS |
| DIALOG/148/0x409 | 632 | True | True | True | PASS |
| DIALOG/163/0x409 | 1134 | True | True | True | PASS |
| DIALOG/181/0x409 | 494 | True | True | True | PASS |
| DIALOG/182/0x409 | 312 | True | True | True | PASS |
| DIALOG/183/0x409 | 340 | True | True | True | PASS |
| DIALOG/184/0x409 | 800 | True | True | True | PASS |
| DIALOG/186/0x409 | 208 | True | True | True | PASS |
| DIALOG/187/0x409 | 680 | True | True | True | PASS |
| DIALOG/188/0x409 | 2614 | True | True | True | PASS |
| DIALOG/189/0x409 | 2546 | True | True | True | PASS |
| DIALOG/190/0x409 | 1242 | True | True | True | PASS |
| DIALOG/191/0x409 | 646 | True | True | True | PASS |
| DIALOG/192/0x409 | 1998 | True | True | True | PASS |
| DIALOG/193/0x409 | 878 | True | True | True | PASS |
| DIALOG/194/0x409 | 2682 | True | True | True | PASS |
| DIALOG/195/0x409 | 476 | True | True | True | PASS |
| DIALOG/196/0x409 | 168 | True | True | True | PASS |
| DIALOG/197/0x409 | 276 | True | True | True | PASS |
| DIALOG/198/0x409 | 408 | True | True | True | PASS |
| DIALOG/201/0x409 | 2670 | True | True | True | PASS |
| DIALOG/205/0x409 | 344 | True | True | True | PASS |
| DIALOG/206/0x409 | 138 | True | True | True | PASS |
| DIALOG/207/0x409 | 338 | True | True | True | PASS |
| DIALOG/208/0x409 | 128 | True | True | True | PASS |
| DIALOG/209/0x409 | 274 | True | True | True | PASS |
| DIALOG/210/0x409 | 340 | True | True | True | PASS |
| DIALOG/211/0x409 | 276 | True | True | True | PASS |
| DIALOG/212/0x409 | 122 | True | True | True | PASS |
| DIALOG/213/0x409 | 1948 | True | True | True | PASS |
| DIALOG/214/0x409 | 696 | True | True | True | PASS |
| DIALOG/215/0x409 | 608 | True | True | True | PASS |
| DIALOG/216/0x409 | 488 | True | True | True | PASS |
| DIALOG/217/0x409 | 212 | True | True | True | PASS |
| DIALOG/222/0x409 | 494 | True | True | True | PASS |
| DIALOG/225/0x409 | 234 | True | True | True | PASS |
| DIALOG/226/0x409 | 650 | True | True | True | PASS |
| DIALOG/230/0x409 | 728 | True | True | True | PASS |
| DIALOG/231/0x409 | 804 | True | True | True | PASS |
| DIALOG/232/0x409 | 174 | True | True | True | PASS |
| DIALOG/234/0x409 | 848 | True | True | True | PASS |
| DIALOG/236/0x409 | 356 | True | True | True | PASS |
| DIALOG/237/0x409 | 926 | True | True | True | PASS |
| DIALOG/238/0x409 | 444 | True | True | True | PASS |
| DIALOG/239/0x409 | 506 | True | True | True | PASS |
| DIALOG/240/0x409 | 148 | True | True | True | PASS |
| DIALOG/241/0x409 | 1860 | True | True | True | PASS |
| DIALOG/242/0x409 | 1804 | True | True | True | PASS |
| DIALOG/243/0x409 | 824 | True | True | True | PASS |
| DIALOG/244/0x409 | 820 | True | True | True | PASS |
| DIALOG/245/0x409 | 1300 | True | True | True | PASS |
| DIALOG/247/0x409 | 564 | True | True | True | PASS |
| DIALOG/248/0x409 | 78 | True | True | True | PASS |
| DIALOG/251/0x409 | 208 | True | True | True | PASS |
| DIALOG/252/0x409 | 174 | True | True | True | PASS |
| DIALOG/253/0x409 | 238 | True | True | True | PASS |
| DIALOG/254/0x409 | 400 | True | True | True | PASS |
| DIALOG/255/0x409 | 768 | True | True | True | PASS |
| DIALOG/256/0x409 | 500 | True | True | True | PASS |
| DIALOG/257/0x409 | 496 | True | True | True | PASS |
| DIALOG/258/0x409 | 2248 | True | True | True | PASS |
| DIALOG/259/0x409 | 620 | True | True | True | PASS |
| DIALOG/261/0x409 | 1344 | True | True | True | PASS |
| DIALOG/264/0x409 | 2294 | True | True | True | PASS |
| DIALOG/265/0x409 | 808 | True | True | True | PASS |
| DIALOG/266/0x409 | 330 | True | True | True | PASS |
| DIALOG/268/0x409 | 278 | True | True | True | PASS |
| DIALOG/269/0x409 | 188 | True | True | True | PASS |
| DIALOG/270/0x409 | 1344 | True | True | True | PASS |
| DIALOG/271/0x409 | 764 | True | True | True | PASS |
| DIALOG/274/0x409 | 368 | True | True | True | PASS |
| DIALOG/275/0x409 | 840 | True | True | True | PASS |
| DIALOG/276/0x409 | 1832 | True | True | True | PASS |
| DIALOG/277/0x409 | 284 | True | True | True | PASS |
| DIALOG/278/0x409 | 1408 | True | True | True | PASS |
| DIALOG/279/0x409 | 356 | True | True | True | PASS |
| DIALOG/283/0x409 | 294 | True | True | True | PASS |
| DIALOG/284/0x409 | 572 | True | True | True | PASS |
| DIALOG/285/0x409 | 1016 | True | True | True | PASS |
| DIALOG/286/0x409 | 342 | True | True | True | PASS |
| DIALOG/287/0x409 | 376 | True | True | True | PASS |
| DIALOG/288/0x409 | 186 | True | True | True | PASS |
| DIALOG/289/0x409 | 232 | True | True | True | PASS |
| DIALOG/290/0x409 | 368 | True | True | True | PASS |
| DIALOG/293/0x409 | 256 | True | True | True | PASS |
| DIALOG/294/0x409 | 168 | True | True | True | PASS |
| DIALOG/297/0x409 | 406 | True | True | True | PASS |
| DIALOG/3002/0x409 | 336 | True | True | True | PASS |
| DIALOG/3003/0x409 | 1000 | True | True | True | PASS |
| DIALOG/3012/0x409 | 564 | True | True | True | PASS |
| DIALOG/3014/0x409 | 3342 | True | True | True | PASS |
| DIALOG/3015/0x409 | 1632 | True | True | True | PASS |
| DIALOG/692/0x409 | 364 | True | True | True | PASS |
| DIALOG/693/0x409 | 348 | True | True | True | PASS |
| DIALOG/700/0x409 | 688 | True | True | True | PASS |
