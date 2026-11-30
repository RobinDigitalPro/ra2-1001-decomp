# final2: ordered plan for the remaining end-phase work (AGENTS rule 22), 2026-11-30

Costs are in Claude agent runs of about 2-3 hours each, at the pace of link1-5, data2-4 and merge1-4. Gains are measured with the
final2 tools against the current tree, check_2026-11-30T202050Z: strict LNK2001 2,137 / 992 distinct; reserved diagnostic link
10,010 claims exact, 3,063 claims byte-identical.

The order follows dependencies. Byte-level work on data and headers waits until the linked layout stops moving. Count anchors
come last, because every TU edit moves the counts again (rule 9).

## 0. Fix the measurement convention first (about 0.25 run, tool only)
- **What:** build the link manifest from all P source TUs, not only from the TUs listed in the check report.
  - Each claimless TU should be either compiled into the link or deleted on purpose.
  - Today a TU silently leaves the link once its last claim moves. That caused the merge3/merge4 jump (2087 -> 2099) and the current
    2137 (m85 gadget.cpp).
- **Method:** `final2/scripts/ccless.py` + `claimless_eval.py`, folded into `finallink.py snapshot` (PROPOSALS 1). Add `classify.py` as `finallink.py unresolved`.
- **Gain:** comparable numbers across agents. Nothing blocks it.

## 1. Finish the strict link (leftovers of steps 1-3), 4-6 runs. Prerequisite for /OPT:REF and for step 6
| sub-step | what remains | method | cost | gain |
|---|---|---|---|---|
| 1a claimless TUs | 22 claimless m85 TUs still define 54 needed names (117 refs). Adding them gives 27 LNK2005 twins | Per TU, keep the claimless file and delete only its twin bodies (merge4 lesson 4), or move the needed unclaimed bodies into the module that owns the retail slot. Largest: gadget (40 refs), shapebtn (13), gdlgsupp (12), connect (8), control (7), conquer (6) | 1 run | -54 distinct / -117 refs |
| 1b missing data and GUIDs | 499 missing data (1,271 refs; .bss 408, .data 62, .rdata 29), 39 data pairs, 17 without an address, 102 GUIDs | Continue step 2: owner by retail order, then the span rule (link3 study; rerun its step2.py first). GUIDs: values exist for all; place each .rdata cluster in the TU at that position. wonline (Z run) and ownrdraw are count-type and wait for the end-phase anchors and List_Proc | 3 runs (wonline/ownrdraw later) | about -600 distinct / -1,500 refs. It also provides the definitions step 6 needs |
| 1c code names | 193 code pairs (42 differ only in decoration), 142 code names without an address (54 placeholder virtuals `MultiplayerGameMode::Virtual_NN`) | Rename callers to the claimed name (link1-5 routine). Bind placeholder virtuals to their vtable slot RVAs; then they become pairs or unclaimed functions | 1-2 runs | about -330 distinct / -560 refs |

Blocker: wonline and ownrdraw definitions cost count-sensitive claims (data3, data4). Those definitions go to step 8.

## 2. Step 3 rest: .text size (2-3 runs)
- **What remains:** linked .text is **235,871 B too large**. 1,324 unordered tail functions (244,124 B) have no retail slot.
  - Largest: m85 + ra2 netshare (22 K), BLIT_INSTANCES (14 K), convert (11.7 K), netdlg2 (11 K), coopcamp (10 K), WDTSel (8.5 K), mpcoop (8.4 K), modemgst (8.2 K), ModemHst + modemhst twins (14 K).
  - winasm (9.1 K) is the legitimate retail asm tail.
- **Method:** the same as extra1-3 and merge1-4: classify each tail function (twin of a claim, uncalled extra, inline copy that retail inlines); remove it or merge it into its module. Gate every TU and keep object-order pairs (15,173) from getting worse.
- **Gain:**
  - The CRT and import thunks (now about 232 KB late) and winasm's 27 tail claims can only land at their retail RVAs once .text has its retail size.
  - It also removes many of the 133 extra `_$E` initializers (step 6a).
- **Blocks:** step 5 and the library / thunk part of the whole-file compare.

## 3. List_Proc (Codex, step 8a; separate track, top single gain)
- **What remains:** the near-equal body is 14,544 B against the 14,528 B retail interval. That +16 shifts **7,483 claims** in the diagnostic link.
- **Gain:** a retail-sized body gives about 17,525 claims exact, up from 10,010.
- **Blocks:** whole-exe agreement after 0x1f1f00, and the ownrdraw data (Z run).
- **Interim:** nothing for P. Do not put a stub in P. Measurements can keep using the List_Proc-sized interval.

## 4. Step 4: assembly alignment (about 0.5 run)
- **What remains:**
  - detproc.asm assembles with `.text` alignment 16 under UASM. Retail places `_Detect_MMX_Availability` at 0x36aa8d, right after LIBCMT `__ftol`, which needs alignment 1. This gives the +3 transition.
  - The +1 at isoasm (alignment 4) follows from that +3 and goes away with it.
  - 27 asm claims are at +19 / +20.
- **Method:** give detproc a BYTE-aligned code segment, as retail MASM evidently had. Check every asm object's alignment against its retail start address: auduncmp, cliprect, isoasm, ... are 4; cmathstuff and detproc are 16; winasm fragments are 256.
- **Gain:** 2 transitions and about 27 claims.

## 5. Step 5: CRT and import-thunk order (about 1 run, after step 2)
- **What remains:**
  - 711 library functions: 610 / 710 consecutive pairs at retail spacing.
  - 370 thunks: 303 / 369 pairs.
  - The IAT is 0x604 against retail 0x5fc: 2 extra slots, one extra entry or DLL; check binkw32 and COMSUPP.
  - Retail has a debug directory (dir 6 at 0x385600, 28 B) that the linked image lacks, which means a different link option set (/DEBUG with a separate PDB / MISC).
- **Method:**
  - Library members follow LINK's first-reference search order. Derive the order of first references from the retail call graph.
  - LIBCMT is -Gy, so the members can also be pinned with /ORDER.
  - Import thunk and IAT order follow the import-library order and the order in which symbols are first referenced.
- **Gain:** about 96 KB of library code, the 2.2 KB of thunks and the 1.5 KB IAT.

## 6. Step 6: .rdata / .data / .bss layout (3-6 runs, after steps 1b, 2 and 3)
- **What remains:** **0 data symbols at their retail section offset** (.bss 579, .data 570 + 685 absent, .rdata 28 + 132 absent). .data vsize is 134 KB short and .rdata 9.3 KB short.
- **Method, in order:**
  - (a) Remove the **133 extra `.CRT$XCU` initializers** in 56 TUs (list in measurements.json `crt_xcu`; ownrdraw +12, TU_436920 +8; worlddom, event, ion, infantry, TU_670C60, scenario +7 each). Each one shifts the .data start; retail has 3,582.
  - (b) Add the missing definitions (step 1b).
  - (c) Check the contribution order per module against retail with `layout.py` (data follow .text module order, with 17 known inversions).
  - (d) Settle the order inside each module: VC6 emission order, and for .bss the uninitialised hash order (data3 lesson: model it before adding definitions).
  - (e) Literals (`??_C` strings, `__real`) come with the code. The first .rdata miss is at offset 1784, in animtype.
- **Gain:** the operand bytes of the **4,999 claims** that sit at the exact RVA but differ only in operands. That is the largest step from 3,063 byte-identical claims toward all of them. It also brings the .data / .rdata bytes.

## 7. Step 7: .rsrc (about 0.5 run)
- **What remains:** the section is missing (0x15030 = 86,064 B).
- **Method:**
  - A W-only script reads the resource directory of GAME.EXE and writes a `.res` (or `.rc` plus binaries) to W.
  - VC6 CVTRES / LINK then builds the `.rsrc`.
  - Compare the directory order and the data alignment.
  - Never commit the resources or the image.
- **Gain:** 86 KB, if CVTRES reproduces the order. Retail was linked by the same toolchain, which is likely to make that work.

## 8. Step 8b: count anchors and the remaining near-equal functions (last; about 2-3 runs plus user decisions)
- **Same-size residues:** ~255 bytes outside List_Proc, and no layout shift.
  - Draw_Tile 129, Init_Control_Animation 96, Exit_Object 10, CachePCX 9, BulletClass::AI 6, Send_Statistics_Packet 2, Draw_Ellipse 2, Create_Game_Channel 1, OnUserList 1.
  - Plus the final-exe list in DEFERRED_TO_END: Show_State 12; Reposition_Sidebar is closed by anchor1.
- **anchor1 measured** that OnUserList, Create_Game_Channel, Exit_Object, Send_Statistics, BulletClass::AI, CachePCX, Draw_Ellipse, Draw_Tile and Init_Control_Animation are not closable by an anchor.
  - Do them only on the final TU state.
  - Try first a construct that adds temporaries without code.
  - Then use the matched-asm fallback per the asm-fallback policy (rounds recorded in DEFERRED_TO_END.md, reported separately).
- **Also waiting for the final TU state:**
  - the wonline / ownrdraw data definitions (count-type);
  - the header-static drops (extra3);
  - the end-phase review of code-free steering.
- **CELL_NONE / COORD_NONE:** 72 modules define both strongly, giving 142 LNK2005 without the link-step localisation.
  - No pure C++ form was found (link1, data1).
  - **Needs a user decision:** either a documented link-step localisation in the final build script (like the repack table), or per-module names.
  - Recommendation: the documented link step. It keeps every per-module copy byte-identical.

## 9. Step 9: repack patches and whole-file compare (about 0.25 run, last)
- **Repack patches:** apply the 4 entries (14 B; CheckProtectedData 0x917f0, GetCDClass 0xd2010) after linking.
- **Headers:** only 67 of 300 non-zero header bytes agree now.
  - Most will follow from the sections: sizes, entry point, data directories.
  - TimeDateStamp and CheckSum need a post-link header patch. **User decision:** add them to the patch table as a "link stamp" entry.
- **Then:** a full-file byte compare with RA2Original/GAME.EXE. Never run the image.

## Summary
| step | runs | gain | blocked by |
|---|---:|---|---|
| 0 manifest convention | 0.25 | honest numbers | - |
| 1 strict link | 4-6 | 992 -> ~0 distinct | count-type wonline/ownrdraw (step 8) |
| 2 .text size | 2-3 | -236 KB; CRT and asm tail in place | - |
| 3 List_Proc (Codex) | Codex | +7,483 claims exact | Codex |
| 4 asm alignment | 0.5 | 2 transitions, ~27 claims | - |
| 5 CRT/thunk order | 1 | ~100 KB library/thunk/IAT | step 2 |
| 6 data layout | 3-6 | 4,999 operand-only claims; .data/.rdata bytes | steps 1b, 2 |
| 7 .rsrc | 0.5 | 86 KB | - |
| 8 anchors / near-equal | 2-3 + decisions | ~255 B + List_Proc | final TU state; user decisions (CELL_NONE, asm fallback) |
| 9 patches + compare | 0.25 | whole file | all; user decision on the header stamp |
