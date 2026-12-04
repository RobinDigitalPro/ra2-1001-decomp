# Plan: a byte-identical GAME.EXE (equal SHA-256), started 2026-12-02

## Decision (user, 2026-12-02)

User: "Met byte equal had ik gehoopt op 100procent zekerheid dat de exe ging werken". Then: "Post-link-patch enkel rond repack zaken momenteel. Bezorg [het team] alle info om deze stappen uit te voeren, stap voor stap".

- **Goal:** the GAME.EXE built from this repository is identical to RA2Original/GAME.EXE, and the SHA-256 is equal: `7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e`, 4,387,088 bytes.
  - An identical file proves equal behaviour without running it.
  - This supersedes the 2026-11-30 "placement is free" refinement in END_PHASE_PLAN.md as the end goal. That refinement stays as the definition of a function claim.
- **Post-link patches:** allowed ONLY for the repack (`metadata/level2_repack_patches.json`, 14 regions, 96 bytes).
  - Layout must come from source, from object and link order, from link options (for example `/ORDER`), and from the documented link tables.
  - This narrows AGENTS rule 22 ("non-game parts may be patched") until the user decides otherwise.
- **No regression on any measure** (rule no-regression-any-measure):
  - every claim stays exact;
  - the linkstd imgcheck exact count never goes down; the 2026-12-02 canonical value is 17,740;
  - datacheck, twins and crt stay equal or get better.
- **One step per job.** We review and integrate each job before the next one is submitted.

## Measured starting point (canonical linkstd 2026-12-02T223537Z, report check_2026-12-02T223220Z)

| | built | retail | difference |
|---|---|---|---|
| file | 4,378,896 | 4,387,088 | -8,192 |
| .text vsize | 0x38456a | 0x383ecd | +1,693 |
| .rdata vsize | 0x2cf9e | 0x2eb8e | -7,152 |
| .data vsize | 0x35bae4 | 0x35de44 | -9,056 |
| .rsrc | 0x15030 | 0x15030 | 0 (with the original resources) |
| entry | 0x3745f0 | 0x3713d0 | follows the layout |
| SizeOfImage / SizeOfCode / SizeOfInitializedData | differ | | follow the layout |
| CheckSum | computed | 0x435fbb | 0x435fbb is LINK /RELEASE of the UNPATCHED image (repack1 proof): an identical pre-repack image gives it naturally |
| TimeDateStamp, machine, characteristics, linker 6.0, OS 4.0, stack / heap, subsystem | equal | | |
| imports (15 DLLs, 368 imports), CRT startup table (3,582 entries) | equal content | | order of thunks / library objects not yet proven |

imgcheck: exact 17,740. The other rows are equivalent_end_member 11, end_pointer 55, same_object 23, header_constant 55, negative_index 6, byte_mismatch 1 (repack Force_Available) and no_retail_address 4. Every one of these non-exact rows is a layout effect: it becomes exact when the layout is identical.

How the current build reaches its image:
- **Pre-link object steps** in finallink: cellfix, pickfix, r3fix, labels, aliases, folds, pickfix-drop.
- **Post-link steps:**
  - stamp: BuildNumber / BuildDate, now compiled in source, no patch;
  - repack: allowed;
  - dbg_misc: a copy of the 272-byte retail debug MISC record;
  - timestamp: set to the retail value;
  - checksum: computed.

Under the new rule, dbg_misc and timestamp must be justified in step 5: either a genuine toolchain step (for example Westwood's REBASE / splitsym run produced the debug record and may set the stamp) or a user decision.

## Steps (one job each)

1. **Measure (exediff).**
   - A whole-file comparison tool between the built image and retail.
   - It maps every differing byte range to a contribution: header field, section header, function, data symbol, library object, import thunk, padding.
   - Classes: shifted (same content, other offset), missing, extra, differs only by an address that follows from a shift, really differs.
   - Per section it gives the retail order of contributions against ours, and the first divergence.
   - It explains .text +1,693, .rdata -7,152 and .data -9,056 down to the byte.
   - Baseline report plus the input for step 2. No source changes.
2. **Code layout.**
   - The retail order of every .text contribution: game COMDAT functions (-Gy), asm PROCs, library objects (LIBCMT / LIBCPMT / COMSUPP / OLDNAMES), import thunks.
   - Order them with LINK 6.00 `/ORDER:@file` and with the object and library order on the link line. Padding and alignment must equal retail.
   - Remove the extra code (the 4 no_retail_address bodies, dead copies) in source or in the link list.
   - Target: every .text byte at its retail offset (relocation targets will still differ until steps 3 and 4).
3. **.rdata.**
   - Content and order: vtables, RTTI, string literals, float constants, jump tables in .rdata, import directory / IAT / names, the debug directory, and the 7 KB that is missing.
   - Order comes from object order and in-TU emission order, so the fix is in source and link order.
4. **.data / .bss.**
   - Every global in its real module and in its definition order (VC6 emits per TU in definition order; .bss by the symbol-hash order, see `level2_bsslayout.py`).
   - The 1,801 pointer-bearing data definitions mapped and proven.
   - The 9 KB that is missing.
   - The dat1 notes (layout-held moves: g_UserInfo, Ground, CrateData, CrateWater) apply here: a move is only taken together with its placement fix.
5. **Repack and header.**
   - Apply the repack table: the only post-link patch.
   - Then entry, sizes and CheckSum follow.
   - TimeDateStamp and the debug MISC record: find the genuine toolchain step (REBASE / splitsym of VC6, options) that produces them. Otherwise report them for a user decision. Do not patch them silently.
6. **Proof.** SHA-256 of the built file equals the retail SHA-256. A fresh clone and a build with `tools/game_build/build_game.py` must reproduce it.

## Fixed rules for every job

- **Never run** GAME.EXE or a built image.
- **No GAME.EXE, retail bytes, assets or derived .res** in a result or in a repository: only hashes, offsets, sizes and symbol names.
- **Game code stays byte-exact.**
  - No kind-3.
  - No new STEERING or COUNT ANCHOR lines unless they are needed and traced, and then labelled.
  - Every changed TU passes the full claim check.
- **Post-link patches:** only the repack table.
- **Deliverables of every job:** REPORT.md, METHODS.md, LESSONS_LEARNED.md, PROPOSALS.md, and the measured numbers before and after. Do not change P or W, and do not post anything.

## Log
- 2026-12-02: plan written; job for step 1 prepared.
- 2026-12-02: step 1 submitted, AIStation job b03f4545.
- 2026-12-03 user decision: TimeDateStamp and the 272-byte debug MISC record may be post-link patched (with the repack table these are the only allowed post-link patches). Job b03f4545 informed.
- 2026-12-03 job b03f4545 delivered steps 1-4 (absolute equal bytes 250,584 -> 1,056,183 = 24.07%; 17,740 exact kept). NOT integrated: (1) its finallink step pins compiled objects by SHA-256 (layout_crt.json), but VC6 objects carry the compile time, so every fresh compile fails ('Initializer object identity changed: animtype.cpp', local verify build W/build/exe1_verify); (2) the gain comes from rewriting compiled objects before the link: 3,960 static COMDATs made external with invented names _KXXXXXX so /ORDER can place them, .CRT$XCU renamed to .CRT$XCx sections to order initializers. P restored from backups/exe1_step4. Awaiting user decision: object rewriting allowed, or genuine route (retail object order + definition order in source, no /ORDER).
- 2026-12-03 user decision: genuine route (retail object order + definition order in source), no object rewriting. Job b03f4545's object-rewriting steps rejected; its measurements and exediff tool are reused.
- 2026-12-03 genuine-route job submitted: AIStation d2db07a7 (input aistation_up/exe2_in, goal exe2_goal.txt, 6 h); duplicate 2b6fb0dd (client timeout on the first submit) cancelled before execution. Lesson: after a submit_job timeout, list_jobs first - the job may have been accepted.
- 2026-12-03 INTEGRATED exe2 step 4 (job d2db07a7, genuine route): no /ORDER, object order from tools/game_build/vendor/finallink/module_ranks.json, GUID library members via metadata/link/layout_guid_members.rsp (/INCLUDE), Abstract.cpp + Connect.CPP definition order. Local verification (W/tools/level2_build_strict.py = the job profile: r3fix off, post-link only repack/timestamp/MISC): imgcheck exact 17,743 (was 17,740), no class worse, equal absolute bytes 572,769 of 4,387,088 (was 250,584), SHA-256 daec8be8...; level2_check Abstract/Connect 71/71. Backup W/analysis/level2/backups/exe2_step4. Not yet published: build_game.py default profile still has r3fix / computed checksum (next job folds the strict profile in).
- 2026-12-03 round 2 submitted: AIStation e741a594 (input aistation_up/exe3_in, goal exe3_goal.txt, 6 h): merge m85/ra2 twin modules, retail definition order, data; fold strict profile into build_game; find the machine/tree dependence of the image hash.
- 2026-12-03 INTEGRATED exe3 state1 (job e741a594): build_game.py strict default profile (r3fix off, LINK checksum, post-link only repack/timestamp/MISC), compiler_view.py (VC6 compiles an LF snapshot under a temporary R: DOS device, removed after the build; makes the image independent of machine, path and CRLF/LF), BitText twin merged into src/m85/src/bittext.cpp (src/ra2/unnamed/BitText.cpp deleted, 6 claim moves). Local build from P: SHA-256 ac612546... = the job's two clean clones (reproducible across machines), imgcheck exact 17,743, classes unchanged, equal absolute bytes 572,163 (the earlier local 572,769 came from the path-dependent compiler output and was not reproducible), level2_check bittext/Abstract/Connect 86/86. Backup W/analysis/level2/backups/exe3_state1.
- 2026-12-03 published 0875168e (layout from object order, reproducible build, 17,743). Round 3 submitted: AIStation 720b6ae3 (input aistation_up/exe4_in, goal exe4_goal.txt, base 0875168e).
- 2026-12-03 INTEGRATED exe4 state2 (job 720b6ae3): ToolTip object order + two SuperClass definitions moved to m85/super.cpp. Local build SHA-256 61f532f5... = the job clean builds; imgcheck exact 17,743, classes unchanged; equal bytes 572,237 (+74); level2_check super 49/49. Backup W/analysis/level2/backups/exe4_state2. Next: round 4 changes strategy to address convergence front to back (first divergence .text 0x1d6, .text +1,629 bytes).
- 2026-12-03 published 0054510d. Round 4 submitted: AIStation 066143d9 (input aistation_up/exe5_in, goal exe5_goal.txt): address convergence front to back, at-retail-RVA count as primary metric.
- 2026-12-03 INTEGRATED exe5 state7 (job 066143d9, address convergence): .text delta +1,629 -> +157, IAT 383/383 at retail, equal bytes 572,237 -> 579,245; local build SHA-256 99c03b82... = the job clean builds; imgcheck exact 17,743, classes unchanged; level2_check of the 9 changed TU groups 445/445. Includes removal of the duplicate m85 Game_Controls_Dialog_Proc (extra unclaimed code), new src/ra2/directx_guids.cpp, layout_guid_members extended. Backup W/analysis/level2/backups/exe5_state7.
- 2026-12-03 published 8fdf4998. Round 5 submitted: AIStation 40828761 (input aistation_up/exe6_in, goal exe6_goal.txt).
- 2026-12-03 INTEGRATED exe6 state5 (job 40828761): equal bytes 579,245 -> 678,911; .text delta +157 -> -3; at retail .text 2,323 -> 3,182, .rdata 383 -> 423, .data 2,568 -> 2,596. Header inline forms (GenericList destructor inline in its using modules, audio / file headers), GeoZero copy in event.cpp, build_game/compiler_view refinements. Local build SHA-256 887e9fed... = the job clean builds; full check 17,891/17,891, conflicts 0; imgcheck exact 17,743, classes unchanged. Backup W/analysis/level2/backups/exe6_state5.
- 2026-12-03 published 576e2057 + 511838d1 (credit line). Round 6 submitted: AIStation e0cf7386 (input aistation_up/exe7_in, goal exe7_goal.txt).
- 2026-12-03 INTEGRATED exe7 state1 (job e0cf7386): Logic initialisation order (layer.h / layer_inline.h / logic.h / _logic.cpp, queue / sidebar / startup / wonline lines). equal bytes 678,911 -> 679,043, .text at retail 3,182 -> 3,185; local SHA-256 60bd2dd5... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. NOT integrated: state2 (+548 at retail incl. the 3 missing game starts and the extra WDTSel destructor removed, but equal bytes -27,054: violates no-regression); kept as candidate for round 7. Backup W/analysis/level2/backups/exe7_state1.
- 2026-12-03 published 833e0389. Round 7 submitted: AIStation f58e85c6 (input aistation_up/exe8_in, goal exe8_goal.txt; state 2 of round 6 as candidate, strict gate: equal bytes and at-retail counts both >= baseline).
- 2026-12-03 INTEGRATED exe8 state3 (job f58e85c6): the five fast-math tables as their own assembly module (src/m85/src/asm/fastmathtab.asm, transcribed from our LinkGlobals literals; order per OpenTS fastmathtab.asm), WOL definitions, m85 template ownership. Equal bytes 679,043 -> 711,817; at retail .text 3,195, .rdata 427, .data 3,060. Local SHA-256 1308b2da... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Backup W/analysis/level2/backups/exe8_state3.
- 2026-12-03 published f1ea667b. Round 8 submitted: AIStation 1abd47c9 (input aistation_up/exe9_in, goal exe9_goal.txt).
- 2026-12-03 INTEGRATED exe9 state1 (job 1abd47c9): uniform GScreenClass header (gscreen.h + gscreen_refs.inl) with localised calibration. Equal bytes 711,817 -> 711,835, .text at retail 3,197. Local SHA-256 77dc9db2... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Backup W/analysis/level2/backups/exe9_state1.
- 2026-12-03 published 6a8e0646 (round-8 state). Round 9 submitted: AIStation 680db5e4 (input aistation_up/exe10_in, goal exe10_goal.txt; priority .data extent 0x22e0 short).
- 2026-12-03 INTEGRATED exe10 state1 (job 680db5e4): the two VQA library version records (src/m85/src/vqalib_version.cpp; VerTag / ReqTag). Equal bytes 711,835 -> 766,774; .rsrc now at the retail file offset (RVA still 0x2000 low, .data 0x2260 short). Local SHA-256 5c6c936f... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Backup W/analysis/level2/backups/exe10_state1.
- 2026-12-03 published 6e69a6de. Round 10 submitted: AIStation 2b3fe77e (input aistation_up/exe11_in, goal exe11_goal.txt).
- 2026-12-03 INTEGRATED exe11 state2 (job 2b3fe77e): VQA records ordered after task.cpp, Ground defined in const.cpp. Equal bytes 766,774 -> 766,873. Local SHA-256 66213117... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Backup W/analysis/level2/backups/exe11_state2.
- 2026-12-03 published a0aaf6ee. Round 11 submitted: AIStation a5fa659a (input aistation_up/exe12_in, goal exe12_goal.txt; SESSION interval evidence, TEXT_CAUSES top 20).
- 2026-12-03 INTEGRATED exe12 state1 (job a5fa659a): Is_Tournament_Session between its Wstring neighbours in wonline.cpp (+21 .text starts, +442 equal bytes). Local SHA-256 4867516c... = the job clean builds; wonline 367/367 (the job full 17,891/17,891); imgcheck exact 17,743. TEXT_CAUSES: upstream blocker = queue initializer 0xd3e00 missing from TU_4D2270 (515 functions +0x40). Backup W/analysis/level2/backups/exe12_state1.
- 2026-12-03 published b3d91113. Round 12 submitted: AIStation 9da23d78 (input aistation_up/exe13_in, goal exe13_goal.txt; queue initializer 0xd3e00 with Print_CRCs anchor re-gauge allowed, TU_4D2270 template grouping).
- 2026-12-03 round 12 (9da23d78): NO accepted state. Every combination below the 767,315-byte floor. Queue initializer move with traced anchor (cand1) -53,443 bytes; cand3 (queue + templates + dialog + Foot) +290 .text starts at retail (3,508) but -53,803 bytes. Equal bytes is not monotone under correct upstream fixes (later blocks that were aligned by coincidence shift). Asked the user whether address convergence may dip equal bytes temporarily.
- 2026-12-03 user decision: equal bytes may dip temporarily during address convergence (new gate in AGENTS.md).
- 2026-12-03 INTEGRATED exe13 cand3 under the new gate (job 9da23d78): queue definition beside DoList in TU_4D2270 (CountAnchorPrintCRCs re-gauged 61 -> 66, traced, REMATCH), template grouping, dialog order, Foot virtual body. At retail .text 3,218 -> 3,508, .data 3,060 -> 3,985; equal bytes 767,315 -> 713,512 (allowed dip). Local clean build = second independent build: SHA-256 3a5050c8... equal to the job; full check 17,891/17,891; imgcheck exact 17,743, classes unchanged. Backup W/analysis/level2/backups/exe13_cand3.
- 2026-12-03 published a201329a (cand3, new gate). Round 13 submitted: AIStation bede1a07 (input aistation_up/exe14_in, goal exe14_goal.txt).
- 2026-12-03 INTEGRATED exe14 state3 (job bede1a07): queue initializer exactly at 0xd3e00, GeoZero / geoconst headers, infantry / infatype / GameDlg / TU_4D2270 order. At retail .text 3,568 (+60), .data 4,011 (+26); equal bytes 715,609 (+2,097). Local SHA-256 8f4dbafb... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Backup W/analysis/level2/backups/exe14_state3.
- 2026-12-03 published cbf5dd44. Round 14 submitted: AIStation 59c6bf99 (input aistation_up/exe15_in, goal exe15_goal.txt; unidentified bracketed storage may get a labelled invented / Global_ name per rule 22).
- 2026-12-03 user: "Probeer maar nieuwe aanpak" - switch to a structural approach after round 14: complete original module list from retail, then rebuild one module family at a time (merge twins, retail definition order, providers, labelled anchor re-gauges where needed). Round 14 (59c6bf99) steered to deliver MODULE_PLAN.md + module_plan.json at its end.
- 2026-12-03 INTEGRATED exe15 state1 (job 59c6bf99): Ion initializer order (CELL_NONE / COORD_NONE), fast-math border storage Global_7E98F8 (2,060 B) and Global_810144 (2,048 B) as labelled invented-name storage (rule 22, evidence in REMATCH). At retail 8,008 (+2); .data virtual deficit 0x2260 -> 0x1260, .rsrc RVA one page closer; equal bytes 695,151 (allowed dip). Local SHA-256 ede4d4d5... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. MODULE_PLAN delivered. Backup W/analysis/level2/backups/exe15_state1.
- 2026-12-03 published 9b9dc81d. Structural job 1 submitted: AIStation 83cd61a9 (input aistation_up/exe16_in, goal exe16_goal.txt).
- 2026-12-03 INTEGRATED exe16 state2 (structural job 1, 83cd61a9): Egos merged into m85/egos.cpp (ra2/Egos.CPP deleted), CampScor kept in its retained TU (m85/campscor.cpp deleted). At retail 8,030 (+22); equal bytes 751,577 (+56,426). Local SHA-256 46d2a652... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. 10 families failed (inline / omitted-destructor effects of merging). Backup W/analysis/level2/backups/exe16_state2.
- 2026-12-03 published fb8e650e. Structural job 2 submitted: AIStation 91582f36 (input aistation_up/exe17_in, goal exe17_goal.txt; definition-order / inline-visibility rule).
- 2026-12-03 INTEGRATED exe17 state4 (structural job 2, 91582f36): Beacon (m85/beacon.cpp deleted), Event, CoopCamp (m85/coopcamp.cpp deleted), Dropship. At retail 8,075 (+45); equal bytes 755,573. Local SHA-256 d399f98b... = the job clean builds; full check 17,891/17,891; imgcheck exact 17,743. Lesson: VC6 inlines a same-TU callee even when defined after the caller, so twins with a retail direct call are genuine separate modules. Backup W/analysis/level2/backups/exe17_state4.
- 2026-12-03 published 07536815. Structural job 3 submitted: AIStation 981ddac7 (input aistation_up/exe18_in, goal exe18_goal.txt).
- 2026-12-04 user: "Eerst onderzoek alvast". Community check: gibbo101, meastes and mischa85 all reach an identical exe as a hybrid (own functions at original addresses via /ORDER, unmatched code / data / imports / rsrc from the user's original exe); none builds it purely from source. Research job submitted: AIStation 556def82 (input aistation_up/res1_in, goal res1_goal.txt): VC6 emission order and inline decisions (per-file /Ob1, pragmas, emission rules, destructor emission, inline budget). Structural job 3 state1 (+2) not integrated yet.
- 2026-12-04 research job 556def82 done: #pragma auto_inline(off) scoped around the callee reproduces NetShare's direct call in one TU (all 138 claims exact; /Ob1 breaks 10 claims); destructor emission rules (first eligible ctor / out-of-class non-inline dtor); BUT 0 extra starts: the five twin families are each uniformly displaced by an upstream offset (NetShare +0x3410), so sorting / merging alone gains nothing until the upstream displacement is fixed. Pragma = steering pragma, rejected by rule 20 unless the user allows. Reports docs/level2/batch_reports/res1_*.
- 2026-12-04 user decision: /ORDER allowed; hybrid verification build with a per-category inventory of everything taken from the original (user decides per category).
- 2026-12-04 hybrid verification job submitted: AIStation a7f6c218 (input aistation_up/hyb1_in, goal hyb1_goal.txt): H1 max-from-source + original fill, H0 without object edits, per-category inventory of original bytes and object edits.
- 2026-12-04 hybrid job a7f6c218 done: H1 hybrid reproduces retail SHA-256 7fe00ee3... in two clean builds; 4,325,311 bytes (98.59%) from our build, 61,777 (1.41%) from the original; all 17,891 claims exact at their retail RVA. Native LINK with /ORDER + object edits (private keys 3,964, CRT renames 333, common_cpp 106, asm 12 + 36 placements, 2 duplicate publics, 2 deferred) places all 17,891 starts; native image 3,673,828 bytes equal; the rest via the compositor (relocations recomputed in retail coordinates, data placed by evidence) plus donor fill. H0 (no edits) fails LINK 1120. Inventory docs/level2/batch_reports/hyb1_HYBRID_INVENTORY.md. Awaiting user decisions per category. Tool patch (tools/game_build/hybrid_*.py) not integrated yet.
- 2026-12-04 user decision: A + B approved for our build and GitHub; C pending. Next: a job that folds A + B into build_game.py as the standard layout, donor fill only behind an explicit reported option.
- 2026-12-04 A+B integration job submitted: AIStation dfe94ddf (input aistation_up/hyb2_in, goal hyb2_goal.txt).
- 2026-12-04 user: work on C first - know what it is, and build our own understood, checkable version where possible (e.g. resources). Brief prepared: aistation_up/hyb3_goal.txt, to submit after the A+B job dfe94ddf (base = its result).
- 2026-12-04 A+B job dfe94ddf delivered: default build (--layout retail, own resources) SHA-256 e87fc400..., 17,891/17,891 starts at retail RVA, 46,799 differing bytes left, all inside the C inventory (98.93% equal); explicit donor run = retail SHA. Metadata contains addresses / names only, no original bytes. Applied to P (backup W/analysis/level2/backups/hyb2; BUILD.md hunk mapped to docs/level2/BUILD.md); local verification running. C job submitted: AIStation d8417c6f (input aistation_up/hyb3_in, goal hyb3_goal.txt, base.diff = A+B).
- 2026-12-04 VERIFIED A+B in the public clone: build --res own --verify gives SHA-256 e87fc400... (= the job), 4,340,289 of 4,387,088 bytes equal (98.93%), imgcheck 17,891/17,891 exact at retail. Published.
