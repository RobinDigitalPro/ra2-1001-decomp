# tmpl1 REMATCH / DEFERRED additions (2026-12-02)

- REMOVED explicit instantiations (no rematch; every claim of the 11 touched TUs stays exact, every symbol both objects
  share is byte/relocation identical, objgate changed 0): movies.cpp 4 lines, vqa.cpp 1, savever.cpp `_com_ptr_t<IStream>`,
  ra2 WDTSel.cpp 6, blight.cpp TPoint3D<int>, missile.cpp TVelocity3D<double>, wdtconflict.cpp VectorCursor<rc_ptr<GameOption>>,
  xsurface.cpp BlitPlain<uchar/ushort> + BlitTrans<ushort>, templates/BLIT_INSTANCES.cpp 70 of 81 lines. Markers
  `// level-2 1.001: REMOVED `<line>` - tmpl1: ...`, line counts kept.
- KEPT explicit instantiations (each with its reason in the source): xsurface.cpp `template class BlitTrans<unsigned char>;`
  (claimed 0x3612c0 BlitForward; TU_75F270's BLIT.H specialization only declares it; ctor / dtor 32 B extra);
  BLIT_INSTANCES.cpp 11 lines (BLIT.H-signature RLE Blit claims, BlitTransLucent50<ushort>::BlitForward; 22 ctor / dtor rows,
  528 B extra). See PROPOSALS 1-2.
- RESTORED `VocClass::Has_Event` (voc.cpp, removed by dead1) as the claim 0x309620 (label `level-2 1.001: RESTORED by tmpl1`).
- `inline` added to the out-of-line definition of `ProgressScreenClass::Get_Current_Progress(int) const` (progress.cpp):
  1.001 has no out-of-line copy; claims unchanged. Rework note: a non-VC6 build may drop the keyword freely.
- Claim renames (identical bodies, the name the callers use): 0x232430 IPiggyback _AddRef (reinf), 0x252310 IStream
  operator-> (savever), 0x2a1ea0 Point2D::operator-= (tactical), 0x31fb10 VectorCursor<TRect<int>>::operator= (wdtmap),
  0x309620 VocClass::Has_Event (voc). Six twinfold rows become unnecessary (fold table 43 -> 37 at regeneration).
- DEFERRED_TO_END (count-type, end phase): house.cpp `VectorClass<ScoutStruct>::GetItem` stays an extra until ScoutStruct
  gets its memberwise copy ctor (W61 addition; needs the final-exe anchor); then claim 0xf6220 moves from blight
  GetItem<SubzoneConnectionStruct> to house GetItem<ScoutStruct>.
