# dead2 result summary (Claude agent, 2026-12-02): linked code that retail does not have

Scratch only: dead2/base = fresh copy of P src + P/metadata level2_*.json (all 500 check units equal the source hashes of
check_2026-12-02T040038Z; base full check chk_base: 17,884 matched). dead2/tree = working tree, tree/meta = unchanged metadata
copy. Nothing written to P or W/tools; no image kept or run (--no-keep, images_left []). Compiles sequential. Drift check
before delivery: the 22 touched files and every P/metadata level2_*.json still equal base.

## Inventory (task 1): result/linked_extra.md
All 607 unproven linked bodies of the P link (501 no_retail_address, 84 static_name_of_other_claim, 17 retail_named_unclaimed,
1 _static, 4 near_equal) with TU, size, reach class / referrer kinds and cause (tools/inventory.py). Largest causes:
explicit_template 368 rows / 30.4 KB (claimed siblings, VC6 cannot trim), pickfix_copy 70 / 5.5 KB (link-step localised COMDAT
copies), plain_unreached 61 / 9.2 KB, virtual_slot 42 / 2.7 KB (m85 TibSun virtual names: the linked vtables run unclaimed
twins, e.g. AbstractClass 10 virtuals from 71 vtables), template_member 26, twin_of_claim 21 / 1.7 KB (second copies of
icf_fold name pairs), _$E initialisers 15. The 17 retail_named_unclaimed are explained one by one (merge leftovers, icf_fold
pairs, one near miss Show_State).

## Removed (task 2): result/batch_all, 22 files, 46 bodies, 6,496 B (link: -6,544 B incl. one pickfix copy)
Labels `// level-2 1.001: REMOVED <name> - dead2: ...`, line counts kept (`#line` lines untouched).
- 14 claimless linked TUs (not in the check, compiled by the link step): bench Step / Value, bfiofile Cache, bullettype 6
  (From_Name, Name_From, Coord_Fixup, Detach, Fetch_RTTI, Fetch_Object_Size), combuf Add_Delay, firewall 4 (Clear,
  Read_Settings, Rank_A, Rank_B), gamedlg Dialog / Set, link copy ctor, mplayer Surrender_Dialog, netdlg both
  Compute_Name_CRC (narrow TibSun form; wide form = twin of claim 0x5b6c30 in ra2 NetDlg.CPP), pkstraw 2 key lengths,
  skirmish Skirmish_Player_Combo_ID / Skirmish_Is_Computer, terrtype 4, textbtn ctor + Draw_Background + Draw_Text (its vtable
  and inline Set_Style leave with the ctor).
- Claimed TUs: beacon Remove_Beacon; m85 netshare Lobby_Update_Dialog, Is_Observer_Slot_Occupied, Is_Seated_Entry,
  Combo_Selected_Data; ipxmgr Send_Global_Message_To_Name; nullmgr Detect_Port; tooltip Process / Get_Count; house
  Fetch_Factory(RTTIType) (TibSun one-argument form); ra2 netshare Select_Random_Map; BitText Free_Font; ra2 WDTTerr merge
  leftovers Territory ctor (0x7257a0 twin), Show_Highlight (0x725ce0), Take_Pending (0x725d60).
- Tried and reverted (REMATCH_ADD): WDTSel Enter_Back / Leave_Back / Show_Description / Select_At (inline-budget count-type:
  claimed COMDAT Map::Find_Territory 0x324e70 vanished), WDTSel Play_Sound (claimed Enter_Map / Leave_Map call it:
  not_matched x2 + 9 symbol_conflicts), WDTTerr Set_State / Set_Pending (called by the kept WDTSel bodies: LNK2001 x2).
- No claim moves, no symbol additions, no deleted files, no header edit (no canaries / wonline re-gauge needed; wonline.cpp,
  ownrdraw.cpp and near-equal functions untouched). symbol_removals_proposed.json: 4 old names whose body left and that no
  linked object references (Compute_Name_CRC wide `YIIPBG`, Territory ctor Wstring form, Show_Highlight, Take_Pending).

## Verification
- Full check tree (level2_check --tree tree --meta tree/meta --out chk3, check_2026-12-02T043919Z, 3.5 min): 17,884 rows, all
  `matched` (0 not_matched / symbol_missing / compile_failed), symbol_conflicts 0, library-name failures 0,
  vtable_class_conflicts 0, name_conflicts 14 (= base), data twins 16 (= base).
- Whole-object gate (tools/objgate.py, base vs tree objects, 22 TUs): claims 571, bad 0, changed 0, onlyB 0, onlyA 32 (the
  removed bodies, their strings, DebugString / _?com_ids local copies, WDTTerr's ReferenceCounted vtable/RTTI/??_G).
- Link check (level2_build_exe --root dead2\linkcheck --tag dead2 --no-keep, 47 s): exit 0, LINK rc 0, LNK2001 0, LNK2005 0
  (LNK4037 391), check.scratch true, imgcheck exact 17,696 (= P), mismatch_unexplained [], images_left [], after_manifest [].
  crt: retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12); extra 12; library roots 16.
  Receipt: result/evidence/linkcheck_dead2_receipt.json (P before: linkcheck_before_P_receipt.json).

| linked_code_by_proof | P before (bodies / bytes) | dead2 after |
|---|---|---|
| no_retail_address | 501 / 42,912 | 458 / 37,200 |
| static_name_of_other_claim | 84 / 6,000 | 83 / 5,968 |
| retail_named_unclaimed | 17 / 3,744 | 13 / 2,944 |
| no_retail_address_static | 1 / 48 | 1 / 48 |
| near_equal | 4 / 21,680 | 4 / 21,680 |
| claim | 17,861 / 3,574,592 | 17,861 / 3,574,592 |
| reach UNREACHED | 498 / 46,304 | 450 / 39,760 |
| claims reachable from entry | 15,284 | 15,284 |
| final image size | 4,432,144 | 4,423,952 (-8,192) |

- Audits: codetwin --compare base: NEW 0, RECLASS 0, MOVED_PICK 0, NEW_CALLER 0, GONE 0, high 1 (= base); aliases: 2 link_aliases
  entries become unreferenced (MultiMission ctor / Set_Description char forms, used only by the removed ra2 Select_Random_Map
  path) - harmless, the tool owner may drop them. datacheck: value_error 0, reloc_mismatch 0. datatwin: high 0 (DATA_TWIN 2, SPLIT_STATIC 0, CONST_COPY 0).

## Integration steps (orchestrator, P)
1. Drift check: the 22 files of result/batch_all/files.txt must still equal dead2/base (else re-derive with tools/mkbatch.py).
2. Apply result/batch_all with level2_apply_patch (backups) - per-file edits.json [[old, new]] (LF text) or the full files.
3. Full check (17,884 exact) and the standard link check; expect no_retail_address 458 / 37,200 B, retail_named_unclaimed 13,
   imgcheck exact 17,696, crt missing 0 / extra 12.
4. Optional: apply symbol_removals_proposed.json (4 level2_symbols old names) after a check confirms no binding uses them.
5. Copy LESSONS_LEARNED / PROPOSALS / REMATCH_ADD into docs/level2 (rule 11/13); add the WDTSel / WDTTerr hold to
   DEFERRED_TO_END.md; name the claimless linked TUs (PROPOSALS 4) in WORK_QUEUE.md.

Time: about 165 min against 150 (one failed link from the WDTTerr closure and the four audits).
