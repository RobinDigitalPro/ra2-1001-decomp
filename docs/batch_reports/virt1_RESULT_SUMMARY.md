# virt1 result summary (Claude agent, 2026-12-02): vtables call the claimed 1.001 bodies (virtual-name unification)

Scratch only: virt1/base = copy of P src + P/metadata level2_*.json at 2026-12-02T05:03:50Z (base full check chk_base
check_2026-12-02T050505Z: 17,884 matched); virt1/tree = base + this batch, tree/meta = base metadata + 53 claim renames. Nothing
written to P or W/tools; ownrdraw.cpp, List_Proc, wonline.cpp and the near-equal functions untouched; no image kept or run
(--no-keep, images_left []). Compiles sequential. Drift check at delivery (tools/dryrun.py): all 33 batch files and every
P/metadata level2_*.json still equal base, every edit applies once and gives the agent file, 53/53 claim moves resolve.

## Direction chosen (and why it differs from the brief's wording)
The brief proposed renaming the m85 virtuals to the claimed ra2 names. Measured cost: the m85 names occur ~900 times in 98 m85
files and in 150+ claimed m85 overrides (51 Detach, 60 Fetch_RTTI, 71 Fetch_Object_Size, ...); the ra2 names occur 98 times in 14
ra2 files with 29 claims. Neither set is binary evidence (GAME.EXE has no virtual names; ra2 ABSTRACT.H / COM.H say "names are
provisional"), and one m85 rename is impossible: m85 ObjectClass has its own `Target_Coord` virtual, so As_Coord -> Target_Coord
would turn it into an override. So, per the brief's alternative (W49-W51: one name per slot, the vtable owner's decorations win),
the ra2 views took the m85 decorations of the 71+ m85-owned vtables, the m85 twin bodies left, and the claims were renamed in place
(same rva, same TU). For MultiplayerGameMode, whose constructor (vtable owner) is claimed in ra2 Multiplayer.cpp, the m85 header
took the owner's ra2 names instead.

## Groups (each step: full check 17,884 matched, conflicts 0)
| step | group | change | claims renamed | twins removed |
|---|---|---|---:|---|
| 1 | AbstractClass slots 10, 14-17, 20-22, INoticeSink / INoticeSource | ra2 ABSTRACT.H / COM.H / Abstract.cpp + 6 ra2 TUs take Detach(const *), Owner (`enum HousesType;`), Owner_HouseClass, Fetch_Heap_ID, Is_Inactive, On_Ground, In_Air, As_Coord, Unknown_Virtual_0(int, int), Set_Notice(int) (thiscall, as claim 0x217f90) | 17 | m85 abstract.cpp 10, m85 super.cpp Detach |
| 2 | slots 11 / 12 (SuperClass + 5 ra2 type classes) | ra2 Kind_Of / Size_Of -> Fetch_RTTI (`enum RTTIType;`) / Fetch_Object_Size in 14 ra2 files; ra2 SuperClass bodies `inline` (W59, m85 super.h has them inline) | 12 | - |
| 3 | AbstractTypeClass slot 24 | ra2 Load_Theater_Art(int) -> `inline Init_Theater(TheaterType)` (`enum TheaterType;`) | 1 | - |
| 4 | MSEngine slot 1 | ra2 MapSel / WDTSel Virtual_01(int) -> Do_Custom_Draw(Surface *) (vslots1 PROPOSALS 3) | 1 | - |
| 5 | TechnoClass slots 156 / 169 / 177 / 189 / 194 / 243 | building.h's six BuildingClass overrides removed (1.001 has none: retail Techno and Building vtables share the bodies); claims named TechnoClass; labelled COUNT ANCHOR (25 numbers, traced) | 6 | - |
| 6 | Surface / XSurface / BSurface slots 23-26, 28, 29 | ra2 SURFACE.H: const Lock / Unlock / Can_Lock, entry_64(Point2D), Bytes_Per_Pixel, Stride (m85 owner, W50); `mutable LockLevel` | 7 | - |
| 7 | XSurface slots 7, 13-16, 19, 20, 34, 35 (+ ra2 copies of 8, 17, 18) | ra2 SURFACE.H / TU_75F270 take the m85 xsurface.h decorations (placeholders Slot13..Slot20 named) | 9 | m85 xsurface.cpp 9; ra2 TU_75F270 Draw_Ellipse / Plot_Line / Draw_Dashed_Line / Clip_Line (3.3 KB, unreached twins of m85 claims) |
| 8, 9 | MultiplayerGameMode slots 14 / 17 / 27 / 40 | m85 multiplayer.h / mpcoop.h / mpsiege.h / scenario.cpp take the owner's ra2 names Fill_Combo, Virtual_17, Assign_Start_Positions(bool), Create_Teams(DVC &) | 0 | m85 multiplayer.cpp PopulateTeamDropdown / CreateMPTeams / StartingPositionsToHouseBaseCells |

Resisted / count trace: step 5 without an anchor moved Print_CRCs 0x221b90, Spread_Units_Around_Cell 0x220ac0,
SelectClass::Action 0x2761a0, Reposition_Sidebar 0x2770d0 and WinMain 0x283970 (+84 symbol conflicts; trace/chk4_without_anchor.json).
fe trace (trace/fe_delta_*.txt): removing the six in-class overrides is -25 for all 244 Print_CRCs locals; the same-place
`enum CountAnchorVirt1 { 24 enumerators };` (tag + 24 = 25 numbers) gives 0 for every symbol, and the full check is exact. All other
steps were count-neutral without anchors (ra2 side, plus one-for-one owner renames in m85 multiplayer.h).
Not done: MultiplayerGameMode slot 15 (Fill_List_Box vs DrawTeamDropdown: the ra2 views, the claimed m85 MPCooperative override
and the claimed netshare callers disagree on its parameters; m85 twin is byte-identical) - PROPOSALS 1.

## Verification (final state)
- **Full check** (level2_check --tree tree --meta tree/meta --out chk9, evidence/check_2026-12-02T060843Z.json): 17,884 rows, all
  matched (0 not_matched / symbol_missing / compile_failed), symbol_conflicts 0, library-name failures 0, vtable_class_conflicts 0,
  name_conflicts 14 (= base), data twins 16 (= base).
- **Whole-object gate** (tools/objgate2.py, chk_base vs chk9 objects, 47 TUs, rename map applied): claims 4,151, bad 0; changed only
  the intended vtables (TU_410A40 XSurface / BSurface, mpcoop / mpfreeforall MPCooperative / FreeForAll: renamed slot names);
  onlyA = the removed twins and their strings / COMDATs.
- **Link check** (level2_build_exe --root virt1\linkcheck --tag virt1 --no-keep; receipt evidence/linkcheck_virt1_receipt.json):
  exit 0, LINK rc 0, LNK2001 0, LNK2005 0 (LNK4037 391), check.scratch true, imgcheck exact 17,696 (= base), mismatch_unexplained [],
  name_check_failures [], images_left [], after_manifest []. crt: retail 3582 / present 3582 / missing 0; game entries 3594
  (claimed 3582, unclaimed 12); extra 12; library roots 16 (= base).

| link (same tool, same day) | base (P state, linkbase) | virt1 |
|---|---|---|
| link-level vtable slots not reaching the claim (tools/vtgap.py --map, ??_E excluded) | 619 | 17 |
| linked_code_by_proof no_retail_address | 458 / 37,200 B | 413 / 32,384 B |
| inventory virtual_slot (dead2 tools/inventory.py) | 39 / 2,320 B | 7 / 880 B |
| inventory explicit_template (no_retail_address) | 367 / 28,816 B | 357 / 25,776 B |
| final image size | 4,423,952 | 4,419,856 |

602 link-level slots now reach the claimed body (result/vtable_slots.md: claim, slot, number of vtables, the twin it ran before).
The 7 virtual_slot rows left are the m85 mpcoop.cpp twins: the kept `??_7MPCooperative` is ra2 MPCoop.cpp's (game.map), whose
slots already name the claims; reach counts mpcoop.obj's discarded copy (PROPOSALS 2 / 3). The 17 slots left: FreeForAll slot 15
and 16 template icf folds (RLEBlit Blit x10, VectorCursor ++ / -- x2, VectorClass GetItem x4).
- **Audits** (--compare against the base audit): codetwin EXEC_TWIN 80 -> 42, claimed callers 1,284 -> 1,132, GONE 38 (the fixed
  groups); NEW 1 + NEW_CALLER 1 = `Init_Theater@AbstractTypeClass` EXEC_XTU low and RECLASS 7 = the Surface header inlines
  EXEC_TWIN -> EXEC_XTU low: same decoration, byte-identical COMDAT copies, the linker keeps the m85 copy (benign, W48); high 1 (=
  base). datatwin: high 0 (DATA_TWIN 2, SPLIT_STATIC 0, CONST_COPY 0). datacheck: value_error 0, reloc_mismatch 0.
- UICmnds generator: sync_tmpl.py + build.py run on a scratch copy of W/analysis/level2/uicmnds with the tree's UICmnds.cpp: blocks
  found once, generated file equal (result/uicmnds/UICmnds.tmpl.cpp is the synced template).

## Deliverables (virt1/result/)
batch_all/ (33 per-file folders with edits.json + full file, files.txt, deleted_files.txt (empty), claim_moves.json (53 in-place
renames), symbol_additions.json {}, symbol_removals_proposed.json {} - no symbol key named an old decoration); vtable_slots.md;
trace/ (fe dumps and deltas, chk4_without_anchor.json); evidence/ (check report, link receipts base / virt1, vtgap before / after,
inventory before / after, objgate, audit logs); audits/; tools/ (vtgap.py, gapcount.py, slotmd.py, redit.py, rmfn.py,
renclaims.py, mkbatch2.py, dryrun.py, objgate2.py, mkren.py, fe.py, cc.py, audits*.sh; steps/ = the edit specs of steps 1-9);
uicmnds/UICmnds.tmpl.cpp; LESSONS_LEARNED.md, PROPOSALS.md, REMATCH_ADD.md.

## Integration (orchestrator, P)
1. Drift check: `python -I virt1/result/tools/dryrun.py virt1` must print BAD 0 (else re-derive with tools/mkbatch2.py).
2. `python -I W/tools/level2_apply_batch.py apply virt1` (33 files, 53 claim moves; no symbol additions / removals).
3. `python -I W/analysis/level2/uicmnds/sync_tmpl.py` then `build.py --check` (equal) - or copy result/uicmnds/UICmnds.tmpl.cpp.
   `commands/sync_tmpl.py --check` stays equal (Init.CPP untouched).
4. Full check (expect 17,884 exact, conflicts 0) and the standard link check (expect imgcheck exact 17,696, no_retail_address 413 /
   32,384 B, crt missing 0 / extra 12); codetwin audit EXEC_TWIN 42.
5. REMATCH_ADD.md: the building.h COUNT ANCHOR into REMATCH.md (end phase, kind 2, traced) and the DEFERRED_TO_END entry; copy
   LESSONS / PROPOSALS (rule 11 / 13); GUIDE rule: "unify a split class on the side with fewer uses; VC6 incomplete enums give
   the decoration; inline twins need inline renamed claims (W59)".
