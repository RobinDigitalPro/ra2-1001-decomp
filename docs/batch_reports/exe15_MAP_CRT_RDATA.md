# Map, CRT and read-only input order

## Inputs

The offline comparison pairs the supplied 1.001 reference with the preceding job's cleanGeoA/out/GAME.EXE, its numbered COFF inputs, linker map and source claims. Addresses below are preferred VAs. The COFF section numbers are one-based. The current job source is the baseline for the Ion trial.

## Map and Mouse

- o00024, m85/src/_map.cpp, supplies both Map helpers, the two interface pointer helpers, seven intervening COMDATs and both Mouse vtables. Its two .CRT$XCU DIR32 operands, offsets 0 and 4, name _$E81 and _$E88. The corresponding .data+0x154 slots in both images point at 0x40d060. At +0x158 retail points at 0x40d0d0 and cleanGeoA at 0x40d1a0. Map still precedes the pointer in the registration table.
- The Map helpers occupy sections 19 and 21. Sections 53 through 65, every second section, implement Put_Place_Back, the BuildType destructor, Init_IO, AddRef, Release, Get_Mouse_Shape and the Mouse scalar deleting destructor. Sections 67 and 69 hold the pointer helpers. The Map exit has both vtable stores, the BuildType and timer teardown and the final Radar destructor. The pointer initializer names its own shutdown label, the pointer and atexit.
- Complete Sidebar vtables in o00024 (section 51) and o00249, m85/src/mouse.cpp (section 78), each have a DIR32 at +0x14, equivalently +0x10 from the public vtable address. It references the weak ??_EMouseClass vector-deleting name. Its auxiliary symbol record points to ??_GMouseClass with search characteristic 2 in each object. Both local scalar COMDATs occupy 112 bytes and have raw-section SHA-256 0c38f8930902eb3ffb1711ec46bfaffde4c7b3422536540f2012e1a04c327b9f. All seven relocation triples match, including both vtable operands, four teardown calls and operator delete. Their selected map addresses coincide at 0x40d130. The retail vtable slot contains 0x40d160.
- The complete INoticeSink RTTI pointer starts at retail .rdata+0x948, cleanGeoA +0x9b8. Its value is 0x79d9f8 and 0x79d840, respectively. Then the +4 slot selects TabClass::Unknown_Virtual_0 (0x697660/0x697750, o00382), +8 is the Sidebar complete-object locator (0x79db78/0x79d9c0), +0xc selects GScreenClass::QueryInterface (0x4dff80/0x4dffa0, o00178), and +0x10 selects AddRef (0x40d100 in both). The scalar slot is at +0x1c from the INoticeSink prefix. The getter at +0xac contains 0x40d150/0x40d120. These relocated slots show the two table identities and their internal order independently of raw address alignment.
- Selecting o00249 for the scalar alone leaves the interface initializer in o00024. The duplicate body provides no evidence for a new local C++ arrangement. The previously rejected standalone getter trial displaced the scalar further and cost four linked exact functions. Retain the current Map sources pending a demonstrated local emission order.

## Current GUID records

All sixteen 16-byte WOLAPI IDs occupy one 256-byte run in each image. The run is unique in each .rdata, SHA-256 99b072f53020a07b1e355e489b9b383c6194d23679cedbbe4bdbd712f539df31. Its retail VA is 0x79a410 and cleanGeoA VA is 0x799b50. Every individual GUID also occurs once. The clean map assigns all to o00462, m85/src/wonline.cpp. This resolves the five unmatched GUIDs reported in round 7: IID_IChat2, IID_IChat2Event, LIBID_WOLAPILib, CLSID_RTPatcher and CLSID_Chat2 at retail 0x79a490, a4a0, a4b0, a4c0 and a500 (all prefixed 0x79).

Immediately following in retail, seven ATL IDs form another unique run, 112 bytes, SHA-256 a89b5f5d1e03e8b3b7b4174fda10886ea3636baaf5dacc3c0113069b2cadd330. It starts at retail 0x79a510 and cleanGeoA 0x785948, exactly at the early divergent read-only prefix. The seven each match once individually. In order they are IID_IDocHostUIHandlerDispatch, IID_IInternalConnection, IID_IAxWinAmbientDispatch, IID_IAxWinHostWindow, IID_IRegistrar, CLSID_Registrar and LIBID_ATLLib. The clean map attributes those to o00024 and both Mouse RTTI pointers follow. In retail the WOL dialog's RTTI pointer instead follows the seventh GUID at 0x79a580. In cleanGeoA this pointer follows the WOLAPI IDs at 0x799c50, and its vtable is supplied by o00462. The earlier WOL supplier experiment moved GUID_ATLVer30 along with the seven read-only GUIDs. Its initialized-data losses leave no basis for accepting that standalone edit.

## Ion initializer pair

| .data offset | Retail target | Current target and numbered supplier |
| --- | --- | --- |
| 0x1374 | 0x51e5c0, preceding initializer | 0x51e6a0, o00192 _$E175 |
| 0x1378 | 0x51e5f0, CELL_NONE | 0x51e6d0, o00192 _$E178 COORD_NONE |
| 0x137c | 0x51e600, COORD_NONE | 0x51ec60, o00193 _$E2 CELL_NONE |
| 0x1380 | 0x51e620, zero rectangle | 0x51ec70, o00193 _$E18 |
| 0x1384 | 0x51e640, Coords | 0x51ec90, o00193 _$E21 |

o00192 is the m85 Ion source, o00193 the RA2 Ion source. The COORD_NONE initializer writes the same Coord symbol via three DIR32 references at +3/+8/+0xd. Its two non-initializer consumers are Lightning_Bolt and Lightning_Strike, both in the former TU. The latter TU initializes CELL_NONE and uses it from its storm functions and Coords initializer. The screening patch moves only the shared definition of the Coord into the latter TU immediately following CELL_NONE and retains both original readers. This predicts both CRT slots point to their correct semantic targets. The moved symbol may change BSS order, absolute function order and linked classifications. A full-image gate is necessary.


## Two-TU object validation

The parent compiled the source trial. Comparing those two raw objects against cleanGeoA proved that the moved initializer is now _$E5 in RA2 Ion. Eight later RA2 generated helper labels moved up by three, including their vector shutdown functions. The supplementary metadata patch contains all nine claim changes. The m85 CRT contribution fell from eleven entries to ten and RA2's rose from six to seven. RA2's first three CRT targets are now _$E2, _$E5 and _$E21, supplying CELL_NONE, COORD_NONE and zero rectangle in retail order.

All named ordinary functions in both objects retained every raw section byte. The only differences in their relocation names, after mapping the shared coordinate, were four compiler-local labels in Lightning_Strike. The pairs point to exactly the same offsets in its same 944-byte text body (924, 916, 632 and 637). All generated helper pairs were uniquely associated by raw bytes and target-normalized relocation triples, including the three guarded exit functions. This validates the source and claim relationship at the object level. The parent owns the whole-image gate.
