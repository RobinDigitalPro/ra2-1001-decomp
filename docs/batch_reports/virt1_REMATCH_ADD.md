# virt1 REMATCH / DEFERRED_TO_END additions (2026-12-02)

## REMATCH.md (end-phase constructs)

- **COUNT ANCHOR (kind 2, end phase, rule 22) - m85 include/building.h, class BuildingClass, line 417:**
  `enum CountAnchorVirt1 { VIRT1_ANCHOR_01, ..., VIRT1_ANCHOR_24 };` - 25 C1 symbol numbers (tag + 24 enumerators) in place of the
  six removed BuildingClass in-class overrides Is_In_Team, Is_In_Same_Zone_As, Get_Z_Gradient, Is_Allowed_To_Leave_Map,
  Advance_Waypoint_Path, Draw_Action_Line(bool, int). 1.001 has no such overrides: the retail TechnoClass and BuildingClass
  vtables share 0x4537A0 / 0x4537B0 / 0x4537C0 / 0x4537F0 / 0x453800 / 0x453830 (TechnoClass's own techno.h inlines, claimed now as
  ?Is_In_Team@TechnoClass@@UBE_NXZ ... in building.cpp). Trace (virt1/result/trace): fe q_base -> q_rm = -25 for all 244
  Print_CRCs locals and 125 globals after building.h; q_a25 (anchor) = 0 everywhere. Without it Print_CRCs 0x221b90,
  Spread_Units_Around_Cell 0x220ac0, SelectClass::Action 0x2761a0, Reposition_Sidebar 0x2770d0 and WinMain 0x283970 (+84 symbol
  conflicts) move (trace/chk4_without_anchor.json). Natural forms tried / rejected: keeping the overrides (the slot then runs
  the BuildingClass body in the Building vtable only and the TechnoClass vtable keeps an unclaimed techno.h copy); moving
  techno.h's out-of-class definitions into building.h (shifts techno.h-only includers, does not supply 25). Replace when the final
  exe build re-gauges building.h.
- **Incomplete-enum declarations (VC6 extension, not steering):** ra2 ABSTRACT.H `enum HousesType; enum RTTIType;`, ra2 ABSTYPE.H
  `enum TheaterType;` give the ra2 stub view the m85 decorations of Owner / Fetch_RTTI / Init_Theater. Count-neutral in this tree
  (full check); a non-VC6 build needs the full enum definitions (m85 defines.h) instead.
- **m85 multiplayer.h owner names (no anchor needed):** slots 14 / 17 / 27 / 40 renamed one-for-one to the ra2 owner names with the
  owner's parameter types (Fill_Combo(HWND, DVC<int> const &, int), Virtual_17, Assign_Start_Positions(bool), Create_Teams(DVC &));
  full check exact including wonline / netshare / scenario.
- **inline definitions for decoration twins (W59):** ra2 Super.CPP `inline SuperClass::Fetch_RTTI / Fetch_Object_Size`, ra2
  AbsType.cpp `inline AbstractTypeClass::Init_Theater` - the claimed bodies are pick-any COMDATs like the m85 header copies
  (codetwin EXEC_XTU low = same bytes). One definition per function is restored when the m85 header inlines become declarations
  (count-type in m85, W50) or the ra2 stubs are merged.

## DEFERRED_TO_END.md

- 2026-12-02 (agent virt1): one name per vtable slot for AbstractClass (10 slots + SuperClass Detach / Fetch_RTTI /
  Fetch_Object_Size + 5 ra2 type classes), AbstractTypeClass slot 24, MSEngine slot 1, TechnoClass slots 156 / 169 / 177 / 189 /
  194 / 243 (BuildingClass COUNT ANCHOR above) and the Surface / XSurface / BSurface / DSurface slots 7, 13-16, 19, 20, 23-26, 28, 29, 34, 35 (the ra2 vtable copies of slots 8 /
  17 / 18 now name the claimed m85 Draw_Ellipse / Plot_Line / Draw_Dashed_Line and their 3.3 KB of unreached ra2 twins left):
  and MultiplayerGameMode slots 14 / 17 / 27 / 40 (m85 multiplayer.h takes the owner's ra2 names): 602 link-level vtable slots now
  reach the claimed body (vtable_slots.md). Left: FreeForAll / MultiplayerGameMode slot 15 (byte-identical m85 twin; the ra2
  views and the claimed MPCooperative override / netshare callers disagree on its parameters - PROPOSALS 1), the unexecuted m85
  mpcoop.cpp twins (PROPOSALS 2) and 16 template icf slots (link-step folding, dead2 PROPOSALS 2).
