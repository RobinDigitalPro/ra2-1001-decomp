# lnk3 REMATCH.md additions (2026-12-02)

- **0x2ed710 Is_Techno (claim moved m85 uicmnds.cpp -> ra2 UICmnds.cpp).** The claim symbol is now the ra2 stand-in
  `?Is_Techno@@YI_NPBVObjectClass@@@Z` (inline free function emitted out of line by the claimed Combatant_Select_Command).
  Bytes are identical to the former `AbstractClass::Is_Techno() const` claim; rename to the member once ra2 ABSTRACT.H has
  the flag field (lnk3 PROPOSALS 5).
- **0x3612c0 BlitTrans<unsigned char>::BlitForward (claim moved m85 xsurface.cpp -> ra2 unnamed/TU_75F270.cpp).** Westwood's
  TibSun inline-asm text under the original `#pragma optimize("", off/on)` pair (ORIGINAL COMPILE PROPERTY), defined as an
  ordinary member of the BLIT.H class specialization. No steering.
- **0x86e60 BlitTransLucent50<unsigned short>::BlitForward (claim moved BLIT_INSTANCES.cpp -> m85 convert.cpp).** The inline
  asm specialization moved into m85 blitblit.h (after the TibSun asm block); BLIT_INSTANCES.cpp now emits no code (claimless).
- **Ten VectorCursor `++` / `--` claims rotated** (0xde8b0/c0, 0xdfd50/60, 0x31bab0/c0, 0x31cef0/f00, 0x320490/a0) to the
  instance whose retail vtable names each body; no source change.
- **Removed dead bodies:** m85 netshare `template<> Dictionary<WideWstring,bool>::keyHash` and m85 wonline
  `template<> ArrayList<Wstring>::remove(Wstring &, int)` (unreferenced, no retail body); m85 uicmnds Group_Is_Selection,
  Select_All_Combatants, Is_Owned_Active, Collect_Owned_Visible, Has_Unselected_Combatants (unreached 1.006 twins, W26).
  Labelled `// level-2 1.001: REMOVED ... lnk3`. No count anchors added or removed.
- ra2 WDTSel.cpp: file-local VectorClass slot 6 renamed `Fetch` -> `GetItem` (labelled), matching m85 vector.h.
