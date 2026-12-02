# c2study11 result: how C2 8168 decides a split piece's region (List_Proc `wide`, GetWindowLongA piece #288)

Everything was read-only: hwtrace hardware breakpoints and c2study's decompile dump. 17 trace runs and 4 measure compiles ran
one at a time, about 4-10 s each. The baseline sample showed CPU at about 4%, disk 99.7% idle and 11.9 GB free.

## Answers

1. **The code, rules R35-R38 (C2_RULES_11.md).** A new piece's blocks are NOT grown greedily. Three steps decide them:
   - `0x10723db6` builds local sets: GEN_need (first event is a use), GEN_avail (last event is a reference) and KILL (any
     use, def or point).
   - `0x107240bd` runs the dataflow: needed backward, then available forward restricted to needed. The results are
     IN_reg (+0x24) and OUT_reg (+0x28).
   - `0x10724278` builds union-find components over the layout range.

   The result does not depend on block or predecessor order. A Python recomputation matches the compiler in every block
   at five splits.

   The greedy growth that gibbo101 describes exists in 8168, but it places the CUT POINTS of webs that a pick left without
   any register (`0x107169c9` -> `0x107251e5`):
   - with fewer than 3 such webs, or fewer than 100 blocks (`[0x1079e88c]` = block count): a per-web forward BFS with one
     shared, shrinking free set (`0x1072561a` / `0x1072588b`, R37);
   - otherwise: gibbo's shared layout-order regions (R38). A block joins its first labelled predecessor's region (jump
     predecessors first, fall-through last), else a successor's, else it starts a new one; points go on region
     boundaries.
2. **#288's region** is 21 blocks: the dispatch tree from the L9519 reload, the WM_PAINT head and WM_RBUTTONDOWN
   (REGION_288 section 1; rt2 confirms the live set at its pop). The 0x4c7/0x4cc entries and the get-text entry never
   join it, through any predecessor. So lp15's premise was wrong.
   - #288's pick (ebp) cuts `wide` because wide interferes with it in the dispatch tree and is the only web left without
     a register. Its available set was {ebx, ebp, esi}: esi went to item_count (pop 86), ebx to lparam's insert `string`
     piece (pop 398), ebp to #288 (pop 494).
   - wide's OWN single-web BFS then sets the cuts. It carries {edi} into the insert case (ebp lost at the dispatch, esi in
     the prologue, ebx at the get-text entry). The inline strlen ends the region (point before L9713). The two
     `wide = 0` blocks are FIRST regions with a point at their end.
   - index#318's pick (14 webs, R38) then splits the head from the length test. The head lies in a 437-block shared
     region whose free set is {edi}.
3. **Predictions and tests (TESTS.md).** The rules predict that no insert-local or layout shape changes either event:
   case order, fall-through, the post-switch GWL position, the get-text narrowing, and no dispatch-path block exists that
   1.001 has.

   Three natural shapes were tested: t1_gtfirst, t4_gtnowide and t2_nofall. All three behave exactly as predicted (same
   first two cuts, WANT no) and are worse than P (isd2 305 / 84 / 79).

   The second condition (index#318) was not testable on top of a fix. By R38 it shares the root of the first:
   - wide is first emptied while it is still one web over the entry, the dispatch and the head;
   - d_noidx avoids both conditions only because lparam's insert piece takes ebp there, so the first emptying pick is
     message's 18-web pick.

## Status

- Nothing beats P (isd2 74, 0x3738). There is no final.cpp, no edits.json and no full check.
- Classification of the `wide` residue: split-type, decided by global allocation history, in two parts:
  - the R36 path choice (alone vs 3+ webs at the emptying pick), which depends on pop order and on lparam's ebx/ebp score
    (count/score type);
  - the R38 shared-region boundary.

  No natural local shape can fix it. It stays open, with end-phase relevance.

Files:
- `result/`: C2_RULES_11.md, REGION_288.md, TESTS.md, LESSONS_LEARNED.md, PROPOSALS.md.
- `scripts/`: rt.py, an.py, rt2.py, rt3.py, rt4.py, rt5.py, an5.py, rt6.py, plus local copies of lp15's sv.py, ex.py,
  isd2.py and m.py.
- `work/`: traces `*_rt*.pkl`, specs.
- `il/`: test variants and the log.
