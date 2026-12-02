# tmpl1 lessons learned (2026-12-02)

1. **Retail is linked /OPT:NOREF, so an unreferenced linked template body means "some object EMITTED it", not "something
   calls it".** 362 of the 366 no-address rows had no referrer at all (reach `{}`); the question is always which line of
   which TU made VC6 emit the COMDAT. For template members the answer was an explicit `template class X<T>;` line in all
   but four cases. VC6 emits every member (ctors, dtor, operators, unused helpers) for such a line; 1.001 evidently used
   implicit instantiation, which emits only what the TU references plus all virtuals of a class whose vtable it emits.

2. **Before keeping an explicit instantiation "for its claims", list which OTHER linked objects define each claimed member**
   (tools/tinv.py: `others` per member). Nearly every claimed member already had an implicit copy in the TU that really uses
   it (convert.cpp for 137 blitter members, wdtsel / bullet / planmgr / techno / UICmnds for the rest). Moving the claim
   there and dropping the line kept every claim exact. extra2 had searched for identical copies "in the retail module TU"
   but did not try m85 convert.cpp, which is that module for 0x85fa0..0x8d710.

3. **A claim kept alive only by an explicit instantiation is often the wrong name for an identical body (W72 / icf pair).**
   For each claimed member with no implicit emitter, look at the retail call sites (tools/callers.py: E8/E9 and DIR32 scan)
   and at the claimed caller's relocation at that site (tools/relocs.py): 0x232430 is `_com_ptr_t<IPiggyback>::_AddRef`
   (reinf / super / unit), 0x252310 is `operator->` (savever Load), 0x2a1ea0 is `Point2D::operator-=` (tactical),
   0x31fb10 is the `VectorCursor<TRect<int>>` assignment (wdtmap). These were twinfold rows; renaming the claim removes the
   fold row and the twin-name body.

4. **A no-caller claim in the middle of a TU's source-order run is probably that TU's own small function.** 0x309620
   (16 B, no caller) sits between voc.cpp Voc_Type and Voc_Event_Name; the m85 header comment gives Has_Event at
   1.006 Voc_Event_Name - 0x10, and the body tests `Event` (+0). dead1 had removed `VocClass::Has_Event` as unreached
   because the identical `_com_ptr_t<IStream>::operator bool` held the claim. W26's slot test (an extra that fills a retail
   slot between two claims of its own object) would have caught it: run it on bodies whose claim lives in ANOTHER TU too.

5. **VC6 facts re-measured:** an explicit member instantiation (`template void C<T>::Blit(...) const;`) of a non-inline,
   out-of-class template member emits nothing (BLIT_INSTANCES trial: symbol_missing), so a class line cannot be trimmed to
   one member. Marking an out-of-line `.cpp` member definition `inline` removes its out-of-line copy when every call is
   expanded, with no claim change (progress.cpp Get_Current_Progress(int)).

6. **A different signature of the same class in two headers (ra2 BLIT.H vs m85 blitblit.h) produces two vtables, two
   Blit bodies and claims split between TUs.** Retail vtable slots (rtti_catalog `classes[].vtables[].slots`, tools/rlevt.py)
   tell which signature 1.001 had per class: the RLE*Alpha* classes use the m85 signature (convert.cpp), the plain RLE ones
   the BLIT.H signature. The 18 BLIT.H-signature Alpha Blits (6,960 B) were vtable-referenced extras (class a).

7. **Removing explicit instantiations also removed two retail-absent imports.** savever's `_com_ptr_t<IStream>` instance
   pulled CLSIDFromProgID / GetActiveObject (#35) in through CreateInstance / GetActiveObject; with implicit instances only
   the import sets equal retail (pe_compare imports equal_sets true).
