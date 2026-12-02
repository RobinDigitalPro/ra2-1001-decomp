# cnt1 REMATCH / DEFERRED additions (2026-12-02)

## REMATCH.md
- 2026-12-02 (agent cnt1): **GetItem fold 0x4f6220 RESOLVED.** m85 _house.h gets 1.001's member-wise
  `ScoutStruct(ScoutStruct const &that) : House(that.House) { IsScouted = that.IsScouted; }` (gibbo101 ra2-decomp and
  meastes _house.h form, as AngerStruct). house.cpp's VectorClass<ScoutStruct>::GetItem is then byte-identical to 0x4f6220,
  which lies between house.cpp's ScoutStruct template members; claim 0xf6220 moves from blight
  GetItem<SubzoneConnectionStruct> (now the folded twin) to house GetItem<ScoutStruct>. The copy constructor adds 2 C1
  numbers in every house.h includer (W54; fe traces cnt1/result/TRACE/GetItem_fold_0x4f6220.md). The victims Control_Proc
  0x1e6550, Reposition_Sidebar 0x2770d0 and Draw_Player_List 0x334590 are kept by the three existing 6-number COUNT ANCHORs
  that stand before house.h: sidebar.cpp CountAnchorGeoZero, wonline.cpp and ownrdraw.cpp CountAnchorLevelLeptonH, now 4
  each (labels extended). Every symbol from _house.h on keeps its old number. A positive anchor in _house.h (k = 1..16)
  does not work. Full check 17,887 / 17,887, conflicts 0; link check exit 0.
  - Replace the end-phase entries "m85 _house.h ScoutStruct copy constructor" (Final-exe list) and the DEFERRED
    "GetItem fold" items: done.
- 2026-12-02 (agent cnt1): CachePCX 0x281d00 and Send_Statistics_Packet 0x28e3f0 traced and still near-equal (see DEFERRED).

## DEFERRED_TO_END.md
- 2026-12-02 (agent cnt1): **GetItem fold 0x4f6220 RESOLVED** (REMATCH cnt1). The CountAnchorGeoZero (sidebar) and the
  two CountAnchorLevelLeptonH (wonline, ownrdraw) are now 4 numbers: 6 for the dropped header static minus 2 for the
  ScoutStruct copy constructor.
- **SurfaceCacheClass::CachePCX 0x281d00 (9 B): SPLIT type, not count-type.** The two bytes are the R27 reload order at
  the end of the bpp == 2 arm (`RELOAD _bpp#41:eax`, `RELOAD _this#59:ebx`, ascending piece id). Both pieces come from split 0
  (|S| = 6) after pop 14: the LIFO free list held 4 ids (41, 47, 48, 49), three unnamed pieces took 49 / 48 / 47, bpp took
  41 and this a fresh 59. 1.001's order needs this's new piece below bpp's: two more ids freed before 41 or two fewer pieces
  created before bpp in that split. 14 more forms flat or worse (gibbo's remove(Wstring) specialization, gibbo's getPointer,
  local forms). Not a kind-2 candidate (C1 shifts move this and bpp together).
- **Send_Statistics_Packet 0x28e3f0 (2 B): operand-width narrowing in C2's IL simplifier, not count-type.** At colouring
  site 1 already reads a separate byte-view symbol #940 of Special (cls 7, created after the front end), and site 2 reads
  Special as a dword with a dword shr. Flat under 16-256 code-free temporaries, 8-64 dead locals, the field-split cap (20 of
  578) and address exposure of Special (diagnostic call). No kind-1 or kind-2 lever found; kind 3 (`volatile`) stays
  rejected. Next step: trace the creator of #940 in C2.DLL (study task).
