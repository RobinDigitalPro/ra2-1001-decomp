# End phase plan: a byte-exact linked GAME.EXE (AGENTS rule 22, started 2026-11-30)

## First whole-tree link (Claude agent final1, 2026-11-30; tools W/analysis/level2/claude_agents/final1/tool: finallink.py, transitions.py,
## layout.py, gaps.py, exelink_v2/; measurements docs/level2/compare/final_link_final1_20261130.json)
- 685 objects (13 asm TUs built with UASM), LIBCMT, LIBCPMT, COMSUPP, OLDNAMES, 14 VC6 import libs, a generated binkw32.lib.
- Strict link: 156 LNK2005 (only CELL_NONE / COORD_NONE) and 4,925 LNK2001 references to 1,704 symbols: 761 names call a claimed
  function under ANOTHER name (704 RVAs; e.g. Fast_Sqrt vs fastmath::sqrt, BufferIOFileClass int vs long); 168 names with no retail
  address; 770 globals and 103 GUIDs defined in no TU.
- Diagnostic link (aliases for renamed calls, retail-byte stubs for gaps, 61 differing pick-any copies retired): 17,012 claims at their
  exact address + 751 through another object's same-size copy; 102 displaced (all in the asm tail). Delta transitions: 63 with gaps empty
  (40 missing code, 11 pick-any copies, 11 asm alignment, 1 repeated name), 10 with gaps reserved.
- Sections: .text 459 KB too large (3,324 extra functions: VECTOR_INSTANCES 85 KB, BLIT_INSTANCES 21 KB, m85 + ra2 netshare copies, ...);
  CRT / import-thunk order differs 152 times; .rdata / .data: 0 data symbols at their retail offset yet; .rsrc missing.
- CELL_NONE / COORD_NONE fix measured: one external owner (wolstart.cpp), static copies elsewhere -> LNK2005 156 -> 0; 49 of 51 (48 of
  50) per-module copies at their retail address; aircraft.cpp needs its own copy.

## Work steps (in order)
1. Names: unify the 761 caller names onto the claimed names (end-phase name unification; alias pairs in compare/twin_alias_pairs_20261129.json).
2. Missing definitions: globals TUs in retail order for the 770 globals and 103 GUIDs; the 168 names without a retail address.
3. Copies: give repeated template copies distinct instantiations; make the 61 differing inline copies identical to the claimed copy;
   drop the 3,324 extra functions (dead twin copies, instance files) so .text has the retail size.
4. Assembly: fix UASM vs MASM segment alignment for the 13 asm TUs.
5. Order: object order matching the retail CRT and import-thunk order (152 changes).
6. Data: .rdata / .data layout (data symbols at their retail offsets).
7. .rsrc: rebuild (no game assets in a repo; resources only as needed for a local byte compare).
8. Count anchors (agent anchor1) for the final-exe list in DEFERRED_TO_END.md; then the remaining near-equal functions (List_Proc etc.).
9. Apply the repack patch table (metadata/level2_repack_patches.json) and compare the whole file with RA2Original/GAME.EXE (never run it).
Lessons: a real link shows names as the first problem; VC6 LIB rejects raw short import objects (patch the short members of a .def-built
library); /OPT:REF cannot be judged until every reference resolves (it dropped 2,988 claims).

## Count anchors (agent anchor1, 2026-11-30)
- Closed: Reposition_Sidebar (30 dead initialised locals, fragile window).
- Not anchor-closable (measured): OnUserList (two induction temps in one 32-ID chunk; local anchors move both), Create_Game_Channel (needs about +96 IDs; 3+ anchors break +0x4a2, 4+ cut an inline), Exit_Object (needs about 420 more IDs), Send_Statistics_Packet / BulletClass::AI / CachePCX / Draw_Ellipse / Draw_Tile (flat: not ID ties), Init_Control_Animation (anchors cost inline budget). For OnUserList and Create_Game_Channel look for a construct that adds temporaries without code; otherwise matched-asm fallback at the very end (asm-fallback policy, reported separately).
- Lessons: check relocation addends before believing a 0 (gauges now must check them); anchor position and source operand order both matter; even unused locals shift count-sensitive functions later in the TU; anchors cost front-end units (inline budget).

## Step 1 progress (agent link1, 2026-11-30)
- Names: strict-link LNK2001 4925 -> 3874 with three caller-side batches in 32 src/ra2 files (claims unchanged): fastmath (Fast_Sqrt / Fast_Sin / Fast_Arcsin / Table_Sin / Table_Cos -> fastmath::sqrt / tan / atan / sin / cos; the claimed bodies 0xba190 / 0xba220 compute tan and atan), FileClass Read/Write/Seek/Size long -> int (m85, gibbo, meastes, OpenTS), five dialog helpers -> OwnerDraw:: names (RTTI). Applied 2026-11-30 with a backup (W/analysis/level2/backups/link1_batch_all).
- Next name batches by caller references: ra2 CharStringClass / WideStringClass -> Wstring / WideWstring (142), Fetch_String -> StringTable::LoadString (66), CCINIClass -> INIClass members (52), session.cpp names (41). Proposal: a caller-vs-claim name check in level2_check.
- CELL_NONE / COORD_NONE: no pure C++ source fix (header order breaks the RECT_NONE initializers; VC6 ignores a static after an extern): use the link-step localisation (final1) or per-module names (data1).
- 2026-11-30: applying link1's batch_all to P gave 4 claims symbol_missing (0x2f730, 0x2f980, 0x2fb90, 0x2fc80: definitions whose decorated names change with the FileClass long -> int rename). P was restored from the backup (W/analysis/level2/backups/link1_batch_all). Next: rename those 4 claims (new decorated names from the object, W13) in the same step as the edit, then re-apply (script: Claude scratchpad apply_link1.py; CRLF-aware).
- 2026-11-30: link1 name batches applied to P together with 4 BufferIOFileClass claim renames (long J -> int H); full check 17,866/17,866.
- 2026-11-30: Claude agent link2 started for name batches 4-8 (Wstring/WideWstring, Fetch_String, CCINIClass, session, RawFileClass date/time) and a standalone caller-vs-claim name check (namecheck.py); brief W/analysis/level2/claude_agents/link2/BRIEF.md.
- 2026-11-30: link2 batches 4-8 applied to P (59 src files + new src/ra2/STRTABLE.H, 44 claim renames, 89 added symbol keys, W Init generator edits); full check 17,866/17,866; strict-link LNK2001 3874 -> 3557 per the agent (backup W/analysis/level2/backups/link2_batch_all). Remaining: MPCoop.cpp dedupe, next name pairs (WORK_QUEUE), coopcamp 5 CCINIClass refs (count-type).
- 2026-11-30: link3 batches 9-29 applied to P (66 src files, 2 claim moves MPCoop -> m85 mpcoop.cpp, 30 claim renames, 12 symbol keys added, 101 CharStringClass/WideStringClass keys dropped, W Init generator files); full check 17,866/17,866; strict-link LNK2001 3557 -> 3324, LNK2005 0 per the agent (backup W/analysis/level2/backups/link3_batch_all). Step-2 study: compare/step2_missing_definitions_study_20261130.md.
- 2026-11-30: data2 step-2 batches 1-2 applied to P (28 .bss definitions in m85 _mixfile/_voxel/dsurface/_script and ra2 TU_4D2270 GLOBALS, map offsets 28/28 vs retail; 2 symbol keys Unk1Surface/Unk2Surface); full check 17,866/17,866; strict-link LNK2001 3324 -> 2891 per the agent (backup W/analysis/level2/backups/data2_batch_all). 194 S2-1 rows left out (46 name pairs, 13 wrong offset, 29 fields, 97 wonline/ownrdraw not attempted); GUIDs: values for all 114, owners unproven, 12 are library GUIDs.
- 2026-11-30: data3 batches 1-5 applied to P (34 src/include files incl. globals.h/super.h, 2 claim renames, +20/-41 symbol keys, W Init generator files); full check 17,866/17,866; strict-link LNK2001 2891 -> 2754, LNK2005 0 per the agent (backup W/analysis/level2/backups/data3_batch_all).
- 2026-11-30 user: hash-slot names allowed (AGENTS rule 22): data4 may name unnamed U-region globals by bucket after testing real candidates.
- 2026-11-30: link4 batches 1-16 applied to P (47 files, 16 claim renames, +243/-288 symbol keys, W Init generator files); full check 17,866/17,866; strict-link LNK2001 2754 -> 2345 (distinct 1024), LNK2005 0 per the agent (backup W/analysis/level2/backups/link4_batch_all; a first attempt stopped on a plan-format error and was restored).
- 2026-11-30: data4 batches 1-7 applied to P (122 files: GLOBALS tie/sizes/definitions, header statics with real TS names (LEVEL_LEPTON_H, BRIDGE_LEPTON_HEIGHT, CELL_NONE, COORD_NONE, RECT_NONE) and 8+7 labelled hash-slot names, wonline Z run 25 definitions; +10/-7 symbol keys); full check 17,866/17,866; strict-link LNK2001 2345 -> 2245 (991 distinct), LNK2005 0 per the agent (backup W/analysis/level2/backups/data4_batch_all).
- 2026-11-30: link5 batches 1-12 applied to P (43 files: POINT.H/RECT.H/COORD.H to TPoint2D/TRect/Cell/Coord with typedefs, 13 twin definitions removed, Power slots, signature pairs; 57 claim renames, +119/-109 symbol keys, Init generator); full check 17,866/17,866; strict-link LNK2001 2245 -> 2119 (891 distinct), LNK2005 0 per the agent (backup W/analysis/level2/backups/link5_batch_all).
- 2026-11-30: step 3 started (agent extra1): 4,759 extras classified; batches 1-3 applied to P (96 uncalled extras removed from 38 files, 31 KB; 4 stale data keys LobbyText1-4); full check 17,866/17,866; strict-link LNK2001 2119 -> 2098 (876 distinct), LNK2005 0 per the agent (backup W/analysis/level2/backups/extra1_batch_all). Plan: claude_agents/extra1/result/PLAN.md (batch_reports/claude_extra1_PLAN.md).
- 2026-11-30: extra2 applied to P (34 files; FACTORY_INSTANCES.cpp deleted; 2,194 claim moves incl. 91 renames; W generators retired/guarded); full check 17,866/17,866; strict-link LNK2001 2098 -> 2088, LNK2005 0; natural .text -104,448 B; object-order claim pairs at retail spacing 13,809 -> 14,894 per the agent (backup W/analysis/level2/backups/extra2_batch_all).
- 2026-11-30: extra3 applied to P (266 files; VECTOR_INSTANCES.cpp deleted; 457 claim moves/renames incl. 329 renumbered _$E; geometry header statics only where retail has them: 1,214 initialisers / 48 KB removed); full check 17,866/17,866; strict-link LNK2001 2088, LNK2005 0, cellfix duplicates 156 -> 100 per the agent (backup W/analysis/level2/backups/extra3_batch_all). Next (step 5): merge split m85/ra2 module pairs.
- 2026-11-30: step 5 started (agent merge1): 98 split modules merged (97 files deleted, 1,404 claim moves, 29 symbol aliases); full check 17,866/17,866; strict-link LNK2001 2088, LNK2005 0 (cellfix 100 -> 115); objects 682 -> 585; object-order pairs 14,940 -> 14,977 per the agent (backup W/analysis/level2/backups/merge1_batch_all).
- 2026-11-30: merge2 applied to P (52 files changed, 40 ra2 TUs deleted, 565 claim moves, 19 stale symbol keys dropped); full check 17,866/17,866; strict-link LNK2001 2084 (975 distinct), LNK2005 0; object-order pairs 14,977 -> 15,016; objects with claims 585 -> 543 per the agent (backup W/analysis/level2/backups/merge2_batch_all).
- 2026-11-30: merge3 applied to P (155 files, 30 ra2 TUs deleted, 811 claim moves, guard-name rename ?$S37@ -> ?$S40@); full check 17,866/17,866; strict-link LNK2001 2087, LNK2005 0; object-order pairs 15,016 -> 15,153; objects 543 -> 512 per the agent (backup W/analysis/level2/backups/merge3_batch_all).
- 2026-11-30: merge4 applied to P (27 files, 4 deleted, 95 claim moves, 3 same-address symbol renames; 2 symbol keys' evidence 'claim' -> 'function_start'); uicmnds generator guarded (--check equal); full check 17,866/17,866; object-order pairs 15,153 -> 15,173, objects 512 -> 506; strict LNK2001 2097 (986 distinct), LNK2005 0 per the agent (backup W/analysis/level2/backups/merge4_batch_all).

## Status measurement 2026-11-30 (Claude agent final2; compare/final2_STATUS_20261130.md, compare/final2_NEXT_STEPS_20261130.md)
- Strict link (507 objects, cellfix): LNK2001 2,137 (992 distinct), LNK2005 0 (142 without cellfix: 72 modules define CELL_NONE and COORD_NONE).
  Breakdown (distinct / refs): missing data 499 / 1,271 (.bss 408, .data 62, .rdata 29); code without retail address 142 / 332 (54 placeholder
  virtuals); code name pairs 193 / 234; GUIDs 102 / 218; data pairs 39 / 63; data without address 17 / 19. No imports, CRT or vtables.
- merge3 2087 -> merge4 2099 -> 2137: the link manifest lists only TUs that still own a claim; claimless TUs (mapsel, shapebtn, gadget) left the link.
  Not a source regression. Step 0: build the link list from all source files.
- Reserved diagnostic link: 10,010 claims at their exact retail address (3,063 byte-identical, 202 KB; 4,999 differ only in operands). List_Proc
  being 16 bytes long displaces 7,483 claims (a retail-sized List_Proc would give ~17,525). Object-order link: 15,173 of 17,020 neighbour pairs at
  retail spacing. Non-zero retail bytes at their address: .text 52.5%, CRT/library 1%, thunks 14/1,844, .rdata 0.7%, .data 0.4%, .rsrc 0 (missing),
  headers 67/300. .text is 235,871 B too large; .data has 133 extra dynamic initialisers in 56 files.
- Next (runs): 0 manifest 0.25; 1 unresolved names 4-6; 2 .text to retail size 2-3; 3 List_Proc size (Codex); 4 detproc.asm alignment 0.5;
  5 CRT / thunk order 1; 6 data layout 3-6; 7 .rsrc 0.5; 8 count anchors / near-equal 2-3 + decisions; 9 repack patches + header stamp + compare 0.25.
- User decisions needed (steps 8 and 9): CELL_NONE / COORD_NONE (documented link-step localisation vs per-module names); TimeDateStamp / CheckSum
  as a "link stamp" entry in the patch table.

## Priority change (user, 2026-11-30: byte equality mainly for game code; patch where needed, game code 100% faithful) - AGENTS rule 22
- Priority 1: game code. Every game function byte-exact (relocation-masked, checked operand targets) in faithful C++: the remaining near-equal functions
  (List_Proc, Draw_Tile 129, Init_Control_Animation 96, Show_State 12, Exit_Object 10, CachePCX 9, BulletClass::AI 6, Send_Statistics_Packet 2,
  Draw_Ellipse 2, Create_Game_Channel 1, OnUserList 1, ... per NOT_BYTE_EQUAL.md) and the unclaimed game-code gaps; count anchors allowed (labelled).
- Priority 2: a linkable whole-exe build (names / missing definitions, link list) as the vehicle for the final count anchors.
- Non-game parts may use documented, labelled patches or link-step tools instead of source reconstruction: PE TimeDateStamp (Westwood link time
  2000-10-26 05:45:32 UTC) and CheckSum (0x435fbb is Westwood's /RELEASE checksum of the unpatched 1.001: it matches neither the current file nor the file
  with our 4 known repack patches reverted, so the repack changed more bytes than tabled - investigate, it may touch game code), section layout,
  CRT / library order, thunks, .rsrc, data placement, CELL_NONE / COORD_NONE link duplicates (pure C++ form preferred if cheap: remove the 1.006 extern
  declarations so each module's const has internal linkage, as in the original).
- Refinement (user, 2026-11-30: placement is free, effective execution must be equal): the GOAL is (1) every game function byte-exact under the claim
  criterion (relocation-masked, operands to the same symbols), wherever placed, and (2) a complete, linkable build whose execution equals 1.001.
  Steps 2 (.text to retail size), 4 (asm alignment), 5 (CRT / thunk order), 6 (data layout order) and order-only merges are no longer goals; keep only
  what a linkable, correctly behaving build needs (resolved names, missing definitions, real 1.006-only extras removed, repack behaviour).
  New order: (a) near-equal game functions to byte-exact (count anchors on final TU state), (b) unclaimed game-code gaps, (c) link6 + remaining unresolved
  names / definitions until the strict link resolves, (d) repack behaviour complete (header checksum shows more repack changes than tabled), (e) build.
- User confirmation 2026-11-30: shifted but byte-exact game logic with equal behaviour is the accepted end result; the whole-file identical layout is not pursued further.
- 2026-11-30: link6 applied to P (53 files, 17 new TUs, 34 claim moves, 35 data symbol keys); full check 17,866/17,866; strict link with all game TUs: 2065 / 953 distinct + 33 LNK2005 -> 1014 / 695 distinct, LNK2005 8 (978 / 682 with UUID / DXGUID) per the agent (backup W/analysis/level2/backups/link6_batch_all).
- 2026-11-30: link7 applied (see WORK_QUEUE); first linked image (reserved diagnostic link, never run): 17,447 of 17,868 claims exact with placement free; remaining classes are link-step / module-boundary items, no game-code byte difference found. Strict link still 93 distinct unresolved names with the alias table.
- 2026-12-01 MILESTONE (agent link10): the strict link RESOLVES: 0 unresolved names (with the 45-entry alias table), 0 LNK2005, LINK returns 0. First strict image (scratch, measured, deleted, never run): 17,557 of 17,881 claims exact with placement free; 181 equivalent header-constant copies; 7 cellfix-owner initialisers (effectively equivalent); 131 split statics (91 targets: TabClass / SidebarClass statics, vox AuxStreamHold / SpeechLists, SentCommandCount, BridgeSideFacings, RadiusTable, function-local statics); 5 pick-any COMDAT byte mismatches (??_GBitText, ??_GReferenceCounted, ??_GSuperClass, ??_GTerritory, DynamicVectorClass<MSAnim*>::ID). Image 4,415,488 bytes (retail 4,387,088), .text 0x3a1d8a (retail 0x383ecd). Known behaviour differences: Online_Session_State split copy (WOL code vs Session.TournamentState), link-step definitions in LinkExtras (GameHostName, g_WDTServerHost, MPPlayers, IPX NAT closure bodies). Facts: batch_reports/claude_link10_image_facts.txt.
- 2026-12-01 (agent tools2) image with the standard strict link (W53): 17,561 exact; equivalent 267 (header constants 182, end pointers 57 + 21, cellfix owner copies 7); reloc_extent 7 (REAL: fastmath _atan_tab / _tan_tab declared 4 bytes shorter than retail, queue SyncStates+0x33f34 lands in SyncRandomNumber); reloc_extent_bound 14 (loop bounds past a shorter linked table: score text_sounds, TabButton, VoxelRGBColors, fastmath, Ground, TheirFrameSync); reloc_unmapped 32 (duplicated constants / tables / GUIDs / strings, TU_5A4120 _modulus_*, 2 code twins); byte_mismatch 0, reloc_mismatch 0. RTTI: 24 ??_R3 attribute dwords patched; 5 WOL event-sink base names (IChatEvent vs WOL::IChatEvent) differ. Image 4,407,296 bytes (retail 4,387,088). Online_Session_State is one retail field via a link label (85 refs in 37 claims proven).
- 2026-12-01 RESOLVED item (d) (agent repack1, compare/repack_diff_20261201.md): the complete repack difference set is 14 regions / 96 bytes; reverting them gives exactly the header CheckSum 0x435fbb. Game code changed by the repack beyond the 4 tabled patches: DiskSwap::Get_Disk_ID 0x981c0 (14 bytes), DiskSwap::Force_Available 0x983d4 (31 bytes, uses a dword at VA 0xB11EE0 in .data slack), VolumeCheck 0x309ca8.. (17 bytes in 5 places), literal "%c:\\" at 0x3bd334 overwritten by ".\\". No non-game repack edits (imports, sections, resources intact). Westwood's own post-link build stamp (BuildNumber / BuildDate at 0x3c39a0 / 0x3c39e0, build 233, 2000-10-25 22:46:04) and the 272-byte split-symbols overlay are genuine retail bytes, not repack.
