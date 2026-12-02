# tmpl1 proposals (2026-12-02)

1. **Last 11 BLIT_INSTANCES lines: one header decision.** The plain RLE blitters (RLEBlitTransDarken / Lucent25/50/75 /
   RemapDest / RemapXlat / Xlat <E,G> / ZRemapXlat <E,G>) keep their claimed `Blit` in the ra2 BLIT.H signature
   (`...HHHPAG2HHPBC`), while convert.cpp declares them with the m85 signature (`...HHH00HH0`), whose bodies twinfold folds
   onto the claims. If m85 rleblit / blitblit.h declared those ten classes with the BLIT.H parameter types (the retail vtable
   slots name exactly these bodies), convert.cpp would emit the claimed Blit implicitly and the ten lines (and
   BlitTransLucent50<unsigned short>, whose BlitForward convert compiles differently) could go: 22 more rows / 528 B plus
   10 fold rows. Header batch with canaries and the full check (W61 sign measurement), not an agent-side trim.

2. **BlitTrans<unsigned char> (xsurface.cpp, 32 B):** give the ra2 BLIT.H class specialization its BlitForward body inline
   (the TibSun text that m85 blitblit.h already has, `#pragma optimize("", off)` as recorded by prag1) so TU_75F270 emits
   0x3612c0 itself; then the last xsurface line goes. Header change: canaries + full check.

3. **ScoutStruct copy constructor (house.cpp GetItem<ScoutStruct>, end phase).** Retail VectorClass / DynamicVectorClass
   <ScoutStruct> vtables name 0xf6220, a memberwise (dword + byte) copy. Our ScoutStruct has no copy ctor, so GetItem
   compiles as a 2-dword copy and stays an extra; the blight claim GetItem<SubzoneConnectionStruct> at 0xf6220 is a second
   RVA of a name that owns 0xb050 (W72). Add `ScoutStruct(ScoutStruct const &)` with the final-exe count anchor (W61 already
   measured it as an addition that moves Control_Proc / WinMain / Draw_Player_List), then move 0xf6220 to house.cpp.

4. **Slot test for claims held in another TU.** Extend the W26 slot test (or level2_check name_conflicts) with: a claimed
   RVA whose retail neighbours on both sides are claims of one TU while the claim itself lives in another TU, and whose body
   has no caller / an identical twin name -> report as "probable own function of the neighbour TU". It finds Has_Event-type
   cases (dead1 removed the real function) before a removal batch.

5. **Name the remaining twinfold refusals as "not 1.001" rather than "ambiguous".** The 20 refused ctor / dtor rows of the
   kept explicit lines ("N identical claimed bodies match and nothing names one") are bodies 1.001 never had; twinfold could
   mark rows whose only emitter is an explicit `template class` line (source scan) as `explicit_instance_only`, so the fold
   report separates them from real fold candidates.

6. **Hold list for the owners:** ownrdraw.cpp `_$E80` + Get_Control_Tip_Text (lp16), wonline ArrayList<Wstring>::remove
   (count-fragile, end phase), m85 netshare Dictionary<WideWstring,bool>::keyHash (mp1), uicmnds Select_All_Combatants /
   Group_Is_Selection (only emitter of the claimed Is_Techno COMDAT 0x2ed710: ra2 UICmnds.cpp sees no inline Is_Techno; an
   inline AbstractClass::Is_Techno visible to ra2 UICmnds.cpp would let both go), LinkExtras GenericList / GenericNode
   destructors (leave with the src/ra2 list stubs), WDTSel Selection cluster + WDTTerr Set_State (dead2 hold).
