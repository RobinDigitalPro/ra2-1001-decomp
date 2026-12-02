# Issue texts (2026-11-22). POSTED with the user's approval ("Post them please"):
- gibbo101/ra2-decomp: https://github.com/gibbo101/ra2-decomp/issues/408
- mischa85/RedAlert2: https://github.com/mischa85/RedAlert2/issues/8

## 1. gibbo101/ra2-decomp

**Title:** Offer of help: RA2 1.001 pairs for 796 YR functions (FUN_ placeholders), and a Do_MISSION_HARVEST lead

**Body:**

Hi! We are working on a byte-matching reconstruction of Red Alert 2 1.001 (`GAME.EXE`) with Visual C++ 6.0. ra2-decomp has helped us a lot (it is credited in our notes), and we would like to give something back.

We published notes for you here: https://github.com/RobinDigitalPro/ra2-decomp-help/tree/main/for-gibbo101-ra2-decomp

- **`pairs.csv`:** 796 of our matched RA2 functions, paired by code similarity with YR functions that ra2-decomp still has as `FUN_` placeholders or as partial attempts.
  - 528 are identical after masking addresses.
  - 573 of your placeholders get one clear candidate.
- **`snippets/`:** our C++ source for 590 of them, with the RA2 and YR addresses in each header.
- **`leads.md`:** for example `UnitClass::Do_MISSION_HARVEST` (0x0073E5E0, 99.9% on your side). RA2 0x2f7220 loads the three distances in the same order as YR, byte for byte, and our source form for the chrono arm is included. There are also notes on Setup_Match_Map and a few others.
- **`vc6_rules.md`:** VC6 code-generation rules we found along the way.

Caveats:
- An RA2 match is not a YR match. Offsets differ, and we build with the RTM code generator (c2 8168) while you use SP3, so everything needs your own checker.
- Some of our forms are marked INFERRED, so please judge them against your honesty rules.
- There is no game data, no executables and no disassembly in the repository.

This is not a pull request and needs no action from you. Take whatever is useful, and feel free to close this issue.

Licence: the snippets are GPL-3.0-or-later, with EA's section 7 terms. The tables and notes are MIT.

Thanks for all your work!

## 2. mischa85/RedAlert2

**Title:** Offer of help: fixes, names and 1.006 leads from an RA2 1.001 reconstruction

**Body:**

Hi! Our byte-matching reconstruction of Red Alert 2 1.001 (`GAME.EXE`, VC6) started from your RedAlert2 source tree, so thank you. We would like to give something back.

We published notes for you here: https://github.com/RobinDigitalPro/ra2-decomp-help/tree/main/for-mischa85-RedAlert2

- **`fixes.md`:** 14 hand-checked plain fixes that are not specific to 1.001, each with a diff and the evidence. Examples: `SUN.INI` that should be `RA2.INI`, the super-weapon name table, a few strings and tables, the RTTI-proven names Reestablish, UndoInfoStruct and SpawnControl, and Planning_Adjusted_Pixel, which planning.h declares but nothing defines.
  - It also has about 100 functions whose corrected form occurs exactly once in a 1.006 copy, at addresses you have not matched yet.
- **`missing.md`:** functions, TUs and names (with RTTI evidence) that our tree has and yours does not.
- **`vc6_rules.md`:** VC6 code-generation rules we found.
- **`1006_check.csv`:** the per-function results of that 1.006 comparison.

Caveats:
- Our 1.006 copy is the same build as yours (same timestamp, sections and relocations) but has a different file hash, because it is signed and some bytes differ. So the 1.006 results are leads to verify on your exe, not claims.
- Most of our changes are specific to 1.001 and are not offered.
- There is no game data, no executables and no disassembly.

This is not a pull request and needs no action from you. Take whatever is useful, and feel free to close this issue.

Licence: the code is GPL-3.0-or-later, with EA's section 7 terms. The tables and notes are MIT.

Thanks for all your work!

## DRAFT 2026-11-24: gibbo101/ra2-decomp#408, update 3 (NOT POSTED; needs the user's go-ahead)

Files: W/analysis/level2/gibbo_package3/:
- pairs_unmatched.csv, 64 rows: your current unmatched work list, filtered against manifest @1b47a17;
- pairs_summary.md;
- snippets/, 15 files, our byte-identical RA2 1.001 source, GPL-3.0-or-later.

These would be committed as update_3/ in RobinDigitalPro/ra2-decomp-help, like updates 1 and 2.

> Thanks for testing update 2. Here is update 3, from the RA2 1.001 side.
>
> **Allocate_Surfaces (your 0x00533FD0): evidence for the flag.** On RA2 1.001 we match it byte for byte (RVA 0x118a70, our init.cpp) as `bool Allocate_Surfaces(const Rect&, const Rect&, const Rect&, const Rect&, bool hidden_first)`. The fifth parameter is a real `bool`: the callers in conquer.cpp, mainopt.cpp, saveload.cpp and startup.cpp pass `false`/`true`. No `Memory_Flag` helper is needed on 1.001. The form that matches computes two named bool locals before the allocations and passes them to the DSurface constructors:
> ```cpp
> bool tile_in_system = !VideoBackBufferAllowed;
> bool sidebar_in_system = !Options.AllowVRAMSidebar;
> ```
> The full body is in snippets/0x00533FD0.cpp (similarity 0.977 to your YR body). It is RA2 evidence, not proof for YR, but it suggests the named-local form.
>
> **Pairs for your remaining work list.** Of the 64 YR functions still unmatched on your side, 28 pair with a function we have byte-identical on RA2 1.001 (pairs_unmatched.csv). The strongest leads, with our source in snippets/:
> - Create_Region_From_Cell (1.000);
> - five OwnerDraw CellData/ColumnData ArrayList members (1.000);
> - Allocate_Surfaces (0.977);
> - Register_Zone_Connection_Entries (0.961);
> - Generate_Random_Map (0.961);
> - DriveLocomotionClass::Draw_Matrix (0.959, at both of your addresses);
> - ShipLocomotionClass::While_Moving (0.901);
> - Is_Same_Cell_Zone (0.894);
> - Spark_AI (0.871);
> - WinMain (0.847).
>
> **Methods that worked for us this week,** in case they help:
> - a victim rule: when good header changes keep breaking the same claimed function, rematch that function instead of rejecting the change;
> - three approaches per function group (port / chunk / triangulate against the 1.006 source / sibling / cluster / compiler rules), all tried and scored;
> - a link check that showed duplicate definitions between two source trees as the cause of drift.
>
> Your new commits (Find_Path_Regular, Place_Veins, Mech Movement_AI, CacheBMP, ...) helped us directly; six of them now match on RA2 1.001 too. Thanks again.

## DRAFT 2026-11-24: meastes/redalert2-decomp#3, update 2 (NOT POSTED; needs the user's go-ahead)

Files: W/analysis/level2/meastes_package2/ (pairs.json, snippets/ with 16 files). They would be committed as for-meastes-redalert2-decomp/update_2/ in RobinDigitalPro/ra2-decomp-help.

> A follow-up to the eight 1.001 forms in this issue. Since then we matched 17 more functions that your manifests/original_target/non_exact.json still lists, byte for byte on RA2 1.001 (VC6 8168, /O2 /Ob2 /Gr /GR /Gy). Our source for 16 of them is in [update_2](https://github.com/RobinDigitalPro/ra2-decomp-help/tree/main/for-meastes-redalert2-decomp/update_2) (GPL-3.0-or-later). Each file header gives your 1.006 entry, its size, and our 1.001 RVA.
>
> | Your entry | Function | Bytes |
> |---|---|---:|
> | 0075F530 | CChatEventSink::OnChannelJoin | 5,780 |
> | 005919A0 | MechLocomotionClass::Movement_AI | 5,575 |
> | 006C5570 | TechnoClass::unknown_6c5570 | 2,998 |
> | 005820B0 | MapGeneratorClass::Grow_Water_Region | 2,230 |
> | 0047AD00 | CellClass::Place_Veins | 2,191 |
> | 0063A880 | Do_Chrono_Reinforcements | 1,567 |
> | 004370E0 | BounceClass::AI | 1,448 |
> | 004A0050 | DriveLocomotionClass::Draw_Matrix | 1,189 |
> | 00676010 | ShipLocomotionClass::Draw_Matrix | 1,189 |
> | 0041F1C0 | AlphaShapeClass::Draw_In_Area | 1,048 |
> | 006A7E80 | Tactical::Draw_Pixel_Effects | 954 |
> | 0070C0A0 | UnVQ1_4x2_Table | 923 |
> | 006A8560 | Tactical::Draw_Tiles | 824 |
> | 0054FDA0 | MapClass::Compute_Zone_Connections | 804 |
> | 00521A90 | IonBlastClass::One_Time | 541 |
> | 0060D110 | the PCX loader | 360 |
>
> VoxelAnimClass::VoxelAnimClass (0070C800) also matches on our side; we can send that one separately.
>
> Several bodies (Mech Movement_AI, Place_Veins, IonBlast One_Time, Draw_Pixel_Effects, UnVQ1_4x2_Table) came from gibbo101/ra2-decomp's YR matches, ported to RA2 1.001; credit to them.
>
> Between 1.001 and 1.006 some of these differ in code, so treat them as forms to try, not drop-ins.

## DRAFT 2026-12-02: gibbo101/ra2-decomp#463, List_Proc on 1.001 (POSTED 2026-12-02 13:32Z with the user's go-ahead: issuecomment-7347050891)

> Thanks, both of you: meastes' exact List_Proc, ported to RA2 1.001, moved ours from 74 differing instructions to 13, with the code length now exactly retail's (0x3730), all 272 calls and the frame equal, and none of our earlier steering lines left. It is in our tree now (src/m85/src/ownrdraw.cpp, credited to meastes' text and gibbo101's YR ListBoxHandler). Not exact yet; what we learned on the 1.001 side, in case it helps the YR ListBox:
>
> 1. **Port the whole function before testing the closing forms one by one.** On our old text the four forms were worth at most 10 lines, and the inlined On_WM_NCDESTROY alone made it worse, because our steering was calibrated to our own shape. The whole text went to 18 at the first compile, and our `wide` reload residue, which an instrumented C2 8168 had shown to be a whole-function allocation effect, simply disappeared.
> 2. **H7 has the same evidence on 1.001.** List_Proc's inlined Add_Node clears +4 after the list-head store (0x1f0e10); Combo_Proc's copy (0x1ee09e) and Add_Node itself (0x1f8070) clear it before. So `node->id = 0;` reads as List_Proc's own code there too.
> 3. **1.001 differs from 1.006 in four small places:** no null check on the record, LB_SETSEL grows the selection list to index + 1, no IsAlternateColors store for the new scroll bar, and Restore_Child is inlined. The case order and the rest of meastes' text compile to 1.001's layout.
> 4. **The compiler-chosen shared variables do not carry over between binaries.** On 1.001 the shared row-list pointers cost 8 lines; two pointers (TibSun's naming) are better. The shared `height` still saves 8 lines but costs 4 bytes of length, so we kept the version without it. Re-derive such choices per image rather than porting them.
> 5. What is left for us is 13 differing lines: 11 structural, one register choice and one stack slot. With the shared `height` (10 lines) the remainder is three commutative operand-order ties: the reset loop's `add esi, ebx` twice and one add in LB_GETITEMRECT.
>
> Our compiler is the RTM code generator (C2 8168), so treat all of this as leads for 8447.
