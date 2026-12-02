# lp16 result: List_Proc 0x1ee640 from meastes' exact 1.006 text

| candidate | isd2 (cls) | code | tables | linked | calldiff | moves |
|---|---|---|---|---:|---:|---:|
| P (ownrdraw.cpp sha 50a2974d) | 74 (slot 1 / struct 49 / reg 24) | 0x3738 | 29/36 | 10503 | 0 | 0 |
| best W68 combination of the four forms on P (h+rl+h7) | 64 | 0x3738 | 29/36 | 10512 | 0 | 0 |
| port0: meastes' text + 1.001 adaptations | 18 (struct 15 / reg 3) | 0x3730 | 36/36 | 12433 | 0 | 0 |
| **final.cpp** (port0 + two row-list pointers + LB_GETITEMRECT top local) | **10 (struct 10)** | 0x3734 | 36/36 | 5487 | 0 | 0 |
| alt_nosteer.cpp (no STEERING at all: separate heights, meastes' rect tail) | 13 | 0x3730 | 36/36 | 10093 | 0 | 0 |

NOT byte-exact. Final m.py line (result/final.cpp, sha 0a835d32):
`final_r isd2=10 cls={'struct': 10} code=0x3734 tables=36/36 | linked=5487 exact=6279/14526 raw=4840 size=14544 frame=0x2d2c isd=289 mnem=7h/170i calls=272/272 calldiff=0 badclaims=11 (stale _$E names, same as P)`
`final_r.obj isd2=10 cls={'struct': 10} code_end ours=0x3734 orig=0x3730 table_entries_agree=36/36 moves=0 moved=0 isd2_net=10 calldiff=0`
(badclaims = the same 11 stale `_$E` names as P; every other ownrdraw.cpp claim is byte-exact, verified below.)

## What was done
1. The four closing forms on P singly and in combination (TRIED.md 1-2): h -2, h7 -2, h+rl+h7 -10; the On_WM_NCDESTROY form is +49 to
   +443 on P's text (it fixes the add case's `wide` web, 12 -> 2, but breaks P's calibrated get-text / 0x4e8 / SETCOLOR steering).
2. Full port of meastes @90107a38 List_Proc + inline On_WM_NCDESTROY (port_lp.txt), adapted only where 1.001 provably differs: no record
   null check (1.001 code has none), LB_SETSEL clamps the index and grows the selection list to index+1 (P's verified 1.001 semantics),
   no IsAlternateColors store, Restore_Child inlined through P's Restore_List_Child, setSize through the per-TU resizeSelection0
   (= meastes' arraylist.h setSize). First compile: isd2 18, code 0x3730, all 36 table entries, calldiff 0. The W70/W71 `wide` residue
   is gone.
3. ~160 compiles of natural alternatives (search*.tsv). The remaining 10 lines are three L76 operand-order ties (reset loop x2,
   LB_GETITEMRECT add) = count-type, end phase. No kind 2/3; real strlen/wcslen; node->Reserved_04 = 0 is real code (H7), 1.001
   evidence: List_Proc's inlined Add_Node clears +4 at 0x1f0e10 after the head store; Combo_Proc's copy 0x1ee09e and Add_Node 0x1f8070
   before it. STEERING lines: the shared height (meastes) and the LB_GETITEMRECT top local, both labelled; all of P's earlier List_Proc
   STEERING / STEERING-COUNT / goto exits are gone.

## Checks
- edits.json: 3 hunks against current P ownrdraw.cpp (sha 50a2974d), List_Proc and its unused helper Set_List_Font_Height only;
  mkedits self-test ok.
- Whole object: every function in final's object except List_Proc is byte-identical to P's (278 functions).
- Full check of a scratch tree (lp16/tree = current P src + metadata, ownrdraw.cpp = final.cpp): `matched 17887/17887; conflicts 0`,
  library-name bindings unverified 0, vtable_class_conflicts 0. Report:
  D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\lp16\chk\check_2026-12-02T130241Z.json (log chk\run.log).
- HELD endE_own batch: its 4 edits apply unchanged on top of final.cpp; List_Proc is then object-identical (bytes and relocations) to
  final without endE, and every other function is identical to endE applied to P. No interaction: either can land first.
