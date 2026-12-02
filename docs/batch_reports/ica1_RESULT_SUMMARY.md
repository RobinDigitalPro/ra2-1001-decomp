# ica1 RESULT: OwnerDraw::Init_Control_Animation 0x1e04d0 (2026-12-02)

**Not byte-exact; no source change delivered.** It stays near-equal: 96 of 1,021 bytes, codegen only, call list 29/29, frame
0x1c. Nothing tried beats P validly. new_claims.json is `[]`, batch_all is empty (files.txt empty, claim_moves.json `{}`), and
level2_near_equal.json is unchanged. dryrun.py: BAD 0 against current P.

## The residue, traced (C2 8168, read-only hardware traces)
- The 96 B are one register permutation plus the scratch picks and epilogue pops that follow from it. Ours: window esi, record edi,
  parent ebp. 1.001: parent esi, window edi, record ebp.
- R23 pick: esi, edi and ebp all score 0 for the three webs, and ebx costs 1800 (byte web). So each web takes the first free
  register in pop order. 1.001 therefore needs the first-pass pop order **parent > window > record**.
- Ours (prioterms, R22 sums exact): window 146 > record 115 > parent 108. That is two inversions.
- parent - window = -38, by block (evidence/prio_cur_blocks.txt):

  | block | contribution |
  |---|---:|
  | entry (window 3 references, parent 2, n 6) | -12 |
  | Control_Image lookup: key store / GetDlgCtrlID | +6 / -12 |
  | Mode3 key store | +6 |
  | Mode3 GetDlgCtrlID + Is_Animated prologue (n 14) | -28 |
  | window tail | -2 |

- `level2_orderseek`: no single edit flips the order. Every solution needs at least 2 reference-level IL edits, for example
  parent +1 in the entry block and +1 in the Mode3/Is_Animated block. This confirms c2study7.
- Deciding stage: the colourer pop order (0x107208a2, R22). It is not the R23 pick, not the inline budget (calls 29/29), and not
  a count/ID tie: 6 declaration/assignment/order variants are object-identical.

## What moved
- gibbo's YR control flow (mode chain, then `if (!animated)` image / else shape; TRIED row 4) fixes the record inversion. At
  1.001's inline pattern, record drops 115 -> 103 below parent.
- It needs that pattern restored first. In YR IL order no inline pool gives Typing_Sound out of line and Control_Image expanded
  (R10 gap of 25 units), so one extra candidate site between them is required. The diagnostic used an empty probe plus dead pads
  (kind 2, not deliverable): 128 B, isd 57 (P: 96 B, isd 99), with only window/parent left swapped.
- No natural extra site was found, so this is NOT delivered. It is recorded as the lead for the record inversion.

## Community leads checked
- gibbo `return TRUE` in the frame arm: object-identical.
- gibbo getPointer without the named `offset` (diagnostic header copy, never P): no ICA gain, and 8 other ownrdraw claims break.
- meastes' mode-4 three-copy lead: 1.006 only. 1.001 has one mode-4 store pair.
- Porting the whole community function first (W76): gibbo's YR body is TRIED row 4/5. meastes' 1.006 body has a record null
  check that 1.001 does not, and its flow equals rows 4-6.

## Checks
- Every variant compile also checked every ownrdraw.cpp claim (ex.py claims). The rows that flipped Control_Proc / Trackbar_Proc /
  Owner_Button_Proc are listed in evidence/tried.log; none was kept.
- Code-free kind-1 statements (rule 9) referencing parent change only the inline budget: with the budget given back, the object
  and the priorities equal P's. C2 sees no extra parent reference (TRIED row 15).
- Full check of the unchanged scratch tree (`--tree ica1/base --meta ica1/base/metadata --out ica1/chk`): `matched 17887/17887;
  conflicts 0`, vtable_class_conflicts 0, library-name bindings unverified 0. Report:
  D:/CodexTemp/RedAlert2Temp/analysis/level2/claude_agents/ica1/chk/check_2026-12-02T142120Z.json (log chk/run.log).
- Drift: P's ownrdraw.cpp changed after the copy by one List_Proc line (Codex `index`). Compiled from current P, ICA is still
  mismatch 96 / isd 99 and every ownrdraw claim is exact (only List_Proc's object differs). dryrun.py: BAD 0.
