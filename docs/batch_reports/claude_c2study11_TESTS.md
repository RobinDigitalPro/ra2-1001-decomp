# c2study11 tests: predicted against measured (P List_Proc, base = P ownrdraw.cpp sha 50a2974d)

Measure: `scripts/sv.py` (lp15's tool, a local copy). It does one VC6 8168 observation compile per variant: the IL want test
(one ebp piece of `wide` over the head tests and the length test), and on the same object `ex.score` + `isd2`. The wide
growth is checked with `scripts/rt4.py` on the same variant source. Variant sources are in `c2study11/il/<name>.cpp`, the
log in `il/log.txt`, and the specs in `work/spec0.py`..`spec2.py`. All compiles ran one at a time, about 7 s each.

Baseline p0 = P:

```
WANT=no chain=s33<-GWL#288 s34<-index#318 s38<-scrollbar_width#348 s39<-message#362 | isd2=74 1/49/24 code=0x3738 | linked=10503 exact=11035/14526 calldiff=1
```

## Predictions from the rules (C2_RULES_11)

The question was which natural shapes stop "#288's region" before the insert case. The traces correct the premise: #288's
region never reaches the insert case (REGION_288 section 1). The question becomes which shapes change the two events that
really cut `wide` (R39):
- (E1) wide is the ONLY web left without a register at #288's pick, so the single-web BFS cuts it (R37);
- (E2) index's pick puts the head in a 437-block shared region with free {edi} (R38).

| family (brief) | prediction | reason |
|---|---|---|
| case-group order | no change to E1 or E2 (only ids and ties can move) | The R37 BFS follows successor lists from the layout-first live block (the entry). Its carried free set at the insert case is {edi} whatever the order, because ebp (dispatch), esi (prologue) and ebx (the insert case's own string) are removed on every path. |
| a fall-through (no `wide = 0` fall-through block) | strlen point stays; the def block stays a FIRST region with an end point | The def is still reached only from the dispatch and its successor is already labelled. |
| position of the post-switch GetWindowLongA call | no effect | Those calls are not #288 references (#288 has 3 refs: the dispatch reload and the WM_PAINT and WM_RBUTTONDOWN uses). Measured by lp15 d_nogwl: the chain is unchanged. |
| a block 1.001 really has, stopping the dispatch region before the head | none exists | 1.001's dispatch and head bytes equal ours up to the wide loads. A block that uses edi and ebx on the dispatch path would also change those bytes. |
| removing wide's get-text uses (narrowing order) | no change | ebx is then removed by the insert case's string piece instead of the get-text piece; the strlen still empties the set. |
| what COULD work (not local) | E1 changes only if another pick empties `wide` first together with 2+ webs, or if lparam's insert piece takes ebp (as in d_noidx) | The R36 path choice depends on pop history and scores (count/score type). |

## Measured

| name | shape | prediction | WANT | chain (first cuts of wide) | wide growth (rt4) | isd2 | code | linked | calldiff | verdict |
|---|---|---|---|---|---|---|---|---|---|---|
| p0 | P | - | no | s33<-GWL#288, s34<-index#318 | points L9713 strlen, ends of the L9686 / L10041 `wide = 0` blocks | 74 (1/49/24) | 0x3738 | 10503 | 1 | baseline |
| t1_gtfirst | get-text case group (0x4b5/0x4b7 ... 0x4cf) moved before the insert group (layout only; test, not a deliverable) | E1/E2 unchanged | no | s33<-GWL#288, s34<-index#318 (= P) | same three points (lines shifted) | 305 | 0x3728 | 1926 | 52 | prediction holds; layout change, worse |
| t4_gtnowide | get-text's two `if (wide)` tests written `if (message != 0x4b5 && message != 0x4b7)` (behaviour-equal: wide == 0 exactly for those messages) | E1 unchanged; the set at the insert case is {ebx, edi}, and ebx is lost at the string | no | s33<-GWL#290, s34<-index#320 | free set {ebx, edi} at the head (not {edi}); ebx removed at b622; point before L9713 stays | 84 (1/59/24) | 0x3740 | 2978 | 1 | prediction holds exactly; worse |
| t2_nofall | `case 0x4c7: case 0x4c8: case 0x4cc: case 0x4cd: { if (message <= 0x4c8) wide = 0;` (no fall-through) | strlen point stays; conditional def block is a FIRST region with an end point | no | s33<-GWL#289, s34<-index#319 | points L9713, end of the def block L9688, L10041 | 79 (1/54/24) | 0x3744 | 2972 | 1 | prediction holds; worse |

Diagnostics reused from lp15 (not deliverable), explained by the rules:
- **d_noidx** (`int index = 5`): lparam's insert piece takes ebp, so E1 does not happen. message's pick then empties wide
  with 17 other webs. The R38 head region runs to Add_Node, which gives 1.001's shape, in edi (rt3/rt5 traces in `work/`).
- **d_norbd**: wide#78 is already down to {ebp} (lparam took ebx), but without the WM_RBUTTONDOWN use the GWL piece no
  longer takes it. message (pop 504) takes ebp and empties wide instead, so the first cut comes from message's pick (rt3
  trace `work/d_norbd_rt3.pkl`).

## Second condition (lp15 PROPOSALS 3)

No natural shape removed the first cut, so index#318 could not be tested on top of a fix.

From R38: index's cut is a shared-region boundary at its own def block (b620, edi). It disappears only if the head region
does not share the dispatch-tree region whose free set is {edi}. That happens in d_noidx, where the region starts at the
dispatch after message's pick and no index web exists.

So both conditions are the same root fact: wide is first emptied while its whole range (entry, dispatch, head) is still one
web.

No candidate beat P (isd2 74). No final.cpp or edits.json was produced, and no full check was needed.
