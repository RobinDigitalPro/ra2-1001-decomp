# endC lessons learned (2026-12-02)

1. **A rename can take a number away.** INoticeSource::Unknown_Virtual_0 -> Set_Notice is -1 in Print_CRCs, not +1: the old name was an
   overload pair with INoticeSink's Unknown_Virtual_0(int, int), and the pair itself costs a C1 number. A negative delta is the easy
   case: a same-place `enum X { };` (1 number) restores it. Measure the sign with fe.py before planning a one-for-one rename (W42).
2. **An addition cannot be anchored back.** A new declaration (ScoutStruct copy constructor +2, CCINIClass const getters +17 and a new C2
   symbol) only adds numbers; a COUNT ANCHOR only adds numbers too. The only levers are another removal at the same place or moving the
   victims into a good window with an existing anchor (sidebar 6 -> 4 fixed Reposition_Sidebar, but other TUs then move).
3. **Header changes need the full check, not the canaries.** The copy constructor passed queue / house / sidebar canaries (with the
   adjusted sidebar anchor) but moved Control_Proc, WinMain and Draw_Player_List. The full check of this tree takes about 3 minutes,
   so run it for any header edit before believing a canary gauge.
4. **Gauge scripts must count every verdict.** level2_check writes symbol_missing / compile_failed rows without a "tu" key; a gauge that
   filters by tu (endB var.py) reports "bad 0" for a claim whose symbol vanished or a TU that did not compile. endC var.py now counts
   them; the beacon move looked exact for that reason until the full check.
5. **A ra2 typedef decides the decoration.** ra2 `CoordStruct` is `typedef Coord`, so a ra2 member taking CoordStruct decorates as VCoord,
   exactly as the m85 name; a claim symbol must be read from the object, not built by hand.
6. **_$E renames from candidates: use the shift.** atexit stubs of different objects are byte-identical with relocations masked, so a
   renumbered claim can have 2-4 candidate helpers. Taking the candidate on the uniform shift of the unambiguous ones (-3 here) and
   then letting the check verify every binding was exact in all three TUs (sidebar 20, mapgen 10, TU_6166B0 12 renames).
7. **One owner by moving the smaller side.** progress' zero rectangle had 7 m85 readers and 1 ra2 reader plus the ra2 initialiser:
   moving the ra2 reader (to its m85 twin, out of line) and the initialiser claim (to the m85 `_$E4`) needed no anchor. Beacon was the
   mirror case (1 m85 reader) but its ra2 twin is not byte-identical, and the inlining caller (Place) pins the ra2 body text.
8. Killing a background job through the tool does not stop its child shell chain; a stopped compile chain makes the next audit report
   "compile failed" with empty output. Let audit chains finish, or start them only when nothing else needs to be stopped.
