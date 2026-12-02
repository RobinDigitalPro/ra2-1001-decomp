# lnk3 rows (2026-12-02): the 13 no_retail_address bodies and the 13 EXEC_TWIN groups

Canonical input: folded link of W/build/level2_linkcheck (unclaimed_code.json, 13 rows / 1,616 B) and codetwin audit
audit_20261202T145135.json (EXEC_TWIN 13 groups / 15 rows). After lnk3 (own root, folded link): no_retail_address 5 / 400 B,
EXEC_TWIN 1 (the cnt1 row). Classes as tmpl1 CLASSES.md: (a) vtable-referenced, (b) emitted only by an explicit
instantiation / explicit specialization / unreached root, (c) claimed body under another name.

## 1. no_retail_address (13 -> 5)

| name | TU | B | class | cause | decision |
|---|---|---:|---|---|---|
| `??0?$BlitTransLucent50@G@@QAE@PBGG@Z` | ra2 templates/BLIT_INSTANCES.cpp | 32 | b | ctor of the last `template class BlitTransLucent50<unsigned short>;` line, kept only because its optimize-off asm BlitForward specialization (claim 0x86e60) lived in that file | REMOVED: the specialization text moved to m85 blitblit.h after the TibSun asm block; m85 convert.cpp (owner of the class's other claims 0x86ec0 / 0x8c870, retail neighbours of 0x86e60) now emits identical bytes (sha1 acac642c23 both); line removed; claim 0x86e60 moved to convert.cpp. blitblit.h includers (convert, xsurface, blit, draw, dsurface, statbtn, techno, unit: 754 claims) unchanged |
| `??1?$BlitTransLucent50@G@@UAE@XZ` | same | 16 | b | dtor of the same line | REMOVED with the line |
| `?GetItem@?$VectorClass@UScoutStruct@@@@UBE?AUScoutStruct@@H@Z` | m85 house.cpp | 32 | a | retail VectorClass / DynamicVectorClass<ScoutStruct> slot names 0xf6220 (claimed as blight GetItem<SubzoneConnectionStruct>), body differs (no memberwise ScoutStruct copy ctor) | not touched (agent cnt1 owns house.cpp / _house.h) |
| `??_G?$rc_ptr@VTerritory@WorldDominationTour@@@@UAEPAXI@Z` | ra2 WDTSel.cpp | 48 | b | split module: the ra2 half constructs rc_ptr<Territory> inline (Selection ctor, Update_Hover, Leave_Map), so it emits the vtable and, lacking any array delete, the scalar ??_G; its ??_7 names ??_E as a weak external, which resolves to the strong m85 wdtsel.cpp ??_E (claim 0x320500). Never executed | kept: removable only by merging the split wdtsel module (or a delete[] the ra2 half does not have). PROPOSALS 2 |
| `?keyHash@?$Dictionary@VWideWstring@@_N@@AAEIABVWideWstring@@@Z` | m85 netshare.cpp | 32 | b | non-inline explicit specialization at the TU end, added by batch 25 to "preserve" a body; nothing references it (shrink / expand / inserts inline keyHash) and retail has no such body | REMOVED: netshare 78/78 exact without it (the batch-25 sibling-byte effect no longer exists) |
| `?Get_Control_Tip_Text@OwnerDraw@@YI?AVWideWstring@@PAUHWND__@@H@Z` | m85 ownrdraw.cpp | 96 | b | unreached ownrdraw body | not touched (agent ow1 owns the file) |
| `?Group_Is_Selection@@YI_NH@Z` | m85 uicmnds.cpp | 128 | b | unreached 1.006 twin of the claimed ra2 Group_Is_All_Selected 0x2ea7f0 | REMOVED (W26) |
| `?Select_All_Combatants@@YIX_N@Z` | m85 uicmnds.cpp | 736 | b | unreached 1.006 twin of the claimed ra2 Combatant_Select_Command; only emitter of the AbstractClass::Is_Techno COMDAT claimed at 0x2ed710 | REMOVED with its helpers Collect_Owned_Visible / Has_Unselected_Combatants (static inline) and Is_Owned_Active (fold twin of the claimed ra2 Is_Own_Active, referenced only here); 0x2ed710 claim moved to the ra2 body the claimed caller emits (section 2). uicmnds + UICmnds 85/85 exact |
| `?remove@?$ArrayList@VWstring@@@@QAEDAAVWstring@@H@Z` | m85 wonline.cpp | 240 | b | non-inline explicit specialization "retain the existing ... removal body"; nothing references it (removeHead / removeTail inline it), no retail body | REMOVED: wonline 367/367 exact |
| `??0?$BlitTrans@E@@QAE@XZ` | m85 xsurface.cpp | 16 | b | ctor of `template class BlitTrans<unsigned char>;`, kept as the only emitter of BlitForward 0x3612c0 | REMOVED: the line goes; BlitForward is now defined in ra2 unnamed/TU_75F270.cpp (owner of the BLIT.H class specialization, its vtable, ??_G 0x361330 and BlitBackward 0x361370), with Westwood's own TibSun inline-asm text under the original optimize-off pragma pair; claim 0x3612c0 moved there. (An explicit MEMBER instantiation in xsurface does not emit the body in VC6: symbol_missing) |
| `??1?$BlitTrans@E@@UAE@XZ` | m85 xsurface.cpp | 16 | b | dtor of the same line | REMOVED with the line |
| `??1GenericNode@@UAE@XZ` | ra2 LinkExtras.cpp | 64 | b | link-closure body: only the unclaimed ra2 stub ??_G copies (coopcamp, MPCoop, Multiplayer, Restate, SendFile, WDTSel, WOLPersonaInformation) call it; those copies are dropped by --pickfix-drop, so in the folded link nothing reaches it | kept: needs the 7 ra2 stubs to declare inline dtors (count-sensitive) or a link step that drops closure bodies whose referrers were dropped. PROPOSALS 3 |
| `??1GenericList@@UAE@XZ` | ra2 LinkExtras.cpp | 160 | b | as above | kept, as above |

Remaining 5 rows (400 B): every one is UNREACHED in the folded link except GetItem<ScoutStruct> (cnt1), so none is executed.

## 2. EXEC_TWIN groups (13 -> 1)

| retail (VA) | caller (vtable / claim) | linked twin | claimed as | cause | fix |
|---|---|---|---|---|---|
| 0x4de8b0 / 0x4de8c0 | ??_7 VectorCursor<GraphicMenuItem*> (grphmenu.cpp) | VectorCursor<GraphicMenuItem*> ++ / -- | grphmsct.cpp VectorCursor<unsigned> ++ / -- | a ROTATED name chain: five identical `++` / `--` bodies, each claim carried the name of the NEXT instance; every body lies inside its own module's retail range (0xde8b0 between grphmenu claims, 0xdfd50 after grphmsct's, 0x31bab0 in wdtcampaign's, 0x31cef0 in wdtconflict's, 0x320490 in wdtmap's) and the retail vtable of each instance names exactly that body | claims rotated (10 moves): 0xde8b0/c0 -> grphmenu GraphicMenuItem*, 0xdfd50/60 -> grphmsct unsigned, 0x31bab0/c0 -> wdtcampaign rc_ptr<Conflict>, 0x31cef0/f00 -> wdtconflict rc_ptr<GameOption>, 0x320490/a0 -> wdtmap TRect<int>; rc_ptr<Territory> keeps its one claim 0x324ff0/5000 (ra2 WDTSel; the second RVA was the rotation's end, W72) |
| 0x4dfd50 / 0x4dfd60 | ??_7 VectorCursor<unsigned> (grphmsct.cpp) | VectorCursor<unsigned> | wdtcampaign rc_ptr<Conflict> | same chain | as above |
| 0x71bab0 / 0x71bac0 | ??_7 VectorCursor<rc_ptr<Conflict>> | rc_ptr<Conflict> | wdtconflict rc_ptr<GameOption> | same chain | as above |
| 0x71cef0 / 0x71cf00 | ??_7 VectorCursor<rc_ptr<GameOption>> | rc_ptr<GameOption> | wdtmap TRect<int> | same chain | as above |
| 0x720490 / 0x7204a0 | ??_7 VectorCursor<TRect<int>> | TRect<int> | m85 wdtsel rc_ptr<Territory> (2nd RVA of that name) | same chain | as above |
| 0x5ae500 | ??_7 VectorClass<MSSfxEntry*> (mschoice.cpp, the linker's pick) | GetItem | ra2 WDTSel `Fetch` | split-class virtual name: ra2 WDTSel's file-local VectorClass named slot 6 `Fetch`; 0x1ae500 lies between mschoice claims | ra2 WDTSel slot renamed `GetItem` (W67: the side with fewer uses, 1 line); claim moved to mschoice.cpp GetItem; WDTSel + mschoice 124/124 exact |
| 0x6ed710 | claim Combatant_Select_Command (ra2 UICmnds) | free `Is_Techno(ObjectClass const *)` (inline, emitted out of line by the claimed caller) | m85 uicmnds AbstractClass::Is_Techno (emitted only by the unreached Select_All_Combatants) | split module, two views of one inline | claim moved to the body the claimed caller emits; the m85 emitters removed (section 1). Name: the ra2 stand-in decoration; AbstractClass::Is_Techno stays the probable 1.001 name (REMATCH_ADD) |
| 0x4f6220 | ??_7 (Dynamic)VectorClass<ScoutStruct> (house.cpp) | GetItem<ScoutStruct> | blight GetItem<SubzoneConnectionStruct> | body differs (copy ctor) | not touched (cnt1) |

All 13 groups were same-bytes (risk low) except ScoutStruct; the fold table had carried 5 of them as link-step folds
(GraphicMenuItem ++/--, GetItem MSSfx, Is_Techno, Is_Owned_Active). The regenerated table drops those: 14 -> 9 folds.
Audit vs canonical: NEW 0, RECLASS 0, NEW_CALLER 0, GONE 18, MOVED_PICK 4 (the `??_E` rc_ptr<WDTTerritory / Conflict /
GameOption / Territory> pick moved wdtcampaign.cpp -> init.cpp, both copies identical, EXEC_XTU low): wdtcampaign's link
position followed its lowest claim, which was the misnamed 0xdfd50; with the rotation it links at its own place (o00441).
