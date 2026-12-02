# dat1 result summary (agent, 2026-12-02): LinkGlobals / LinkExtras data into their 1.001 modules; .rdata / .data inventory

Scratch only: dat1/orig = P src + P/metadata level2_*.json copied 2026-12-02T20:40:10Z, dat1/base = working tree. Nothing written to
P, W/tools, W/build/level2 or AIStation. Not touched: m85 ownrdraw.cpp, stats.cpp, queue.cpp, mono.h, tube.h, velocity.h, queue.h
(mono.cpp was edited: its own extern lines only). Compiles / links sequential; no image kept or run. Time about 230 minutes.

## What changed (batch_all: 34 files, 0 claim moves, 3 symbol additions + 3 removals)

1. **225 LinkGlobals entities now live in their owning module** (ENTITIES.md has every row: owner, evidence, form).
   Owner = the module whose bound retail data brackets the address (tools/owners.py: claim bindings + symbol keys, anchors defined
   by one linked object), checked against the module-order gap and the meastes 1.001 tree (tools/commdefs.py). 167 were moved by
   rewriting the owner's own column-0 `extern` line into the definition (line count kept, initialiser added for .data), 55 appended
   as one labelled line at the end of the owner TU, 3 unified with an existing definition (item 3). Owners: wonline.cpp 122 (incl. the 9 wolapi GUIDs and the .data block
   0x7e6b64..0x7e6bb4), _mixfile.cpp 20, init.cpp 13, mono.cpp 12, const.cpp 7, windlg.cpp 5, radar.cpp 6, startup.cpp 3,
   mainloop.cpp 3, logic.cpp 3, scenario 2, aircraft 2, NullDlg 2, TU_68FB10 (stlscore) 2, wsproto 2, and one each in _rules,
   _zbuffer, audevent, bittext, building, Conquer, mission, movie, movies, palette, PIXELFX, rawfile, session, sidebar, techno (2),
   wspipx, wspudp.
2. **Readable source forms** where the code proves them: const.cpp tables sized by ARMOR_COUNT / CRATE_COUNT / LAND_COUNT /
   SPEED_COUNT, `CrateAnims[CRATE_COUNT] = {ANIM_NONE, ...}`; `_zbuffer.cpp` `ZGradients[ZGRAD_COUNT]` one row per ZGradientType;
   logic.cpp `unsigned Detail::MinFrameRate = 15;` (meastes form).
3. **Data twin removed: ExceptionReturnStack / Address / Frame.** m85 except.cpp already defined them (`unsigned int`, except.h,
   meastes); LinkGlobals held `void *` copies that ra2 Conquer.CPP's WinMain asm WROTE while except.cpp's handler reads the other
   copy. Conquer.CPP's three extern lines now declare `unsigned int` (byte-neutral; all claims exact); symbol keys `...@@3PAXA` ->
   `...@@3IA` (symbol_additions / symbol_removals_proposed; the new key stays at the same address).
4. **LinkExtras.cpp:** 11 unused globals removed (no object of the link references them: CoopScoreFlag, OptionsString, ObserverMode,
   LobbyDialogFlag, g_MaxPlayers, ProbeDelay, RouterType, Mangler*, ObserverHouse). Kept, provably link-only: GameControlsShown
   (unclaimed gamedlg code), g_WDTServerPort / GameHostName / g_WDTServerHost (only the near-equal Send_Statistics_Packet), the
   GenericNode / GenericList destructors.
5. **Not moved (62 lines stay in LinkGlobals, each with its reason in ENTITIES.md):** 28 ownrdraw.cpp globals (file held by an
   external job), DebugTime (queue.cpp, agent pcr1), 5 math tables (asm data module without a TU), 4 layout-held (g_UserInfo,
   Ground, CrateData, CrateWater: owner proven, but moving them costs imgcheck exactness, see below), 22 with an unproven owner
   or an owner module without a TU, IID_IDirectDraw4 (library GUID).

## Verification

- Full check `level2_check --tree base --meta base/metadata --out chk`: chk/check_2026-12-02T211024Z.json **17,889 / 17,889
  matched, conflicts 0**, name_conflicts 6 (= canonical), vtable_class_conflicts 0, data twin warnings 14 (= canonical).
- Link check `level2_linkstd.py --root dat1/linkcheck --tag dat1 --tree base --meta base/metadata --report <that report>
  --compare-receipt <canonical plain receipt copy> --vote --expect-exact 17736`: LINK rc 0, LNK2001 0, mismatch_unexplained 0,
  images_left 0, after_manifest 0; **imgcheck exact 17,738 (canonical 17,736)**; exit 5 only because exact is above the expected
  value. no_retail_address 4 (unchanged), crt retail 3582 / present 3582 / missing 0 / extra 0. Receipts: evidence/receipt_dat1_*.json.

| | canonical | dat1 |
|---|---:|---:|
| imgcheck exact | 17,736 | **17,738** (Do_Destruction, Draw_Radial_Ellipse: end pointer now lands on the moved building.cpp neighbour) |
| equivalent_end_member / end_pointer / same_object / header_constant / negative_index | 12 / 56 / 23 / 55 / 6 | 11 / 55 / 23 / 55 / 6 |
| datacheck value_error / reloc_mismatch | 0 / 0 | **0 / 0** (exact 15,793, padding 6: building `_facing_bits` now padded by its new neighbour) |
| datatwin high (DATA_TWIN / SPLIT_STATIC / CONST_COPY) | 0 | **0** (OK 6,099, OVERLAP_CHECK 55, NAME_PAIR 1 = canonical) |
| LinkGlobals definitions | 287 | 62 |
| LinkExtras data definitions | 15 | 4 |

- Measured alternative (link3 vs link4): also moving g_UserInfo (wonline) and Ground / CrateData / CrateWater (const.cpp) keeps all
  claims exact but gives imgcheck exact 17,734 (Handle_User_Leave, OnChannelJoin -> equivalent_end_member, OnUserList ->
  equivalent_end_pointer: their loop bound g_UserInfo+0x960 reaches another neighbour; const.cpp `_$E32` -> equivalent_header_constant).
  Execution is equal (proven classes); they are held for the end-phase layout pass.
- Dry run against current P: `python -I result/tools/dryrun.py` -> BAD 0 (34 files, 3 symbol additions, 3 removals).

## Task 2 / 3

- DATA_SIZE.md: RTTI (975 / 975) and vtables (1,192 / 1,192) are complete; ~6 KB of the .rdata difference is a block of 378 library
  GUIDs (UUID / DXGUID) that nothing reads (we link 13); the rest is layout (literal pooling, COMDAT placement, .bss hash order).
  No claim-read retail object is missing or short (imgcheck pairs every relocation; extent cases all proven).
- The 4 no_retail_address bodies were NOT changed: Get_Control_Tip_Text is in ownrdraw.cpp (held); ??_G rc_ptr<Territory> (WDTSel)
  and ~GenericNode / ~GenericList (LinkExtras) need the W26 / W66 closure work (the m85 objects of 22 TUs reference
  `??_GGenericList`); not started for lack of time.

## Integration (orchestrator)
1. `python -I result/tools/dryrun.py` (BAD 0); 2. `python -I W/tools/level2_apply_batch.py apply dat1`;
3. full check (17,889) and `level2_linkstd.py --expect-exact 17738 --vote`; datacheck / datatwin audit;
4. copy ENTITIES / DATA_SIZE / LESSONS / PROPOSALS / REMATCH_ADD to docs/level2.
