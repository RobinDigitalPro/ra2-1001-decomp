# final2: whole-exe status of the current tree (end phase, AGENTS rule 22), 2026-11-30

Study only. No source was edited and nothing was written to P. Every linked image was deleted right after it was measured, and
none was run.

## Input
- Source: a fresh copy of P `src/ra2` and `src/m85`, in `final2/base/src`, plus P `metadata/level2_*.json` in `final2/meta`.
- Objects: the newest full check, `check_2026-11-30T202050Z.json`.
  - It has 507 units: 494 C++ TUs and 13 asm TUs.
  - It holds 17,866 claims totalling 3,547,908 bytes.
  - Every unit's source sha256 equals the current P file, and no P source is newer than the report.
- 34 claimless TUs that are present in P but absent from the check: compiled separately from the copy into `build/claimless`, using the checker's flags.
- Tools:
  - `final2/tool` is a copy of `merge3/tool`, including `finallink.py` with `FL_META`, `noorder.py` and `layout.py`.
  - `final2/scripts` holds new scripts: `classify.py`, `unres.py`, `ccless.py`, `claimless_eval.py`, `bytecmp.py`, `xcu.py` and `mkmeasure.py`.
- All numbers are in `result/measurements.json`.

## 1. Strict link

| link | LNK2001 refs | distinct | LNK2005 |
|---|---:|---:|---:|
| check-report objects (507), cellfix (the convention merge1-4 used) | **2,137** | **992** | **0** |
| same, without cellfix | 2,137 | 992 | 142 (CELL_NONE 71 + COORD_NONE 71; 72 modules define both) |
| + the 22 claimless TUs that resolve something | 2,063 | 955 | 27 (twin definitions) |
| + all 34 claimless TUs | 2,065 | 953 | 33 |

The breakdown below is for the 2,137 references, by kind. `final2/scripts/classify.py` produces it. There are no imports, no CRT or library names and no vtable or RTTI names among them.

| kind | distinct | refs | notes |
|---|---:|---:|---|
| missing data definition (retail address, no definition) | 499 | 1,271 | .bss 408, .data 62, .rdata 29. Top: Rule 107, Frame 84, MouseCursor 44, TacticalRect 40, Keyboard 32 |
| code with no retail address | 142 | 332 | 54 are placeholder virtuals (MultiplayerGameMode Virtual_NN 53, TechnoClass 1), 158 refs. GadgetClass 5 (in claimless m85 gadget.cpp) |
| code name pair (the retail RVA is claimed under another name) | 193 | 234 | 42 differ only in signature or decoration (ShapeButtonClass, ConnectionClass::Send_Packet, AbstractTypeClass::operator==, ...) |
| GUIDs (.rdata) | 102 | 218 | IID_IUnknown 13; the locomotion CLSIDs |
| data name pair (the address is defined under another name) | 39 | 63 | SwizzleManager/Swizzler, BlitFormat/RedRight, Map VMapClass/VMouseClass, ... |
| data with no retail address | 17 | 19 | m85 WOL/lobby names (ObserverMode, g_WDT*, GameHostName, ...) |

The claimless TUs resolve 54 distinct names (117 refs): code pairs 30, code with no address 20, data 4. They also bring in 17 new unresolved names. The largest are m85 gadget.cpp (40 refs), shapebtn.cpp (13), gdlgsupp.cpp (12) and connect.cpp (8).

### Why merge3 measured 2087/978 and merge4 2099/986
The link manifest is built from the full-check report. That report lists only TUs that still own at least one claim.
- **merge3** (2087/978): its manifest still held m85 `mapsel.cpp` and `shapebtn.cpp`. Its moves had left both files without claims, but the objects stayed in its manifest.
- **merge4 base** (2099/986): the P check after merge3 dropped both TUs, so their objects left the link.
  - Their unclaimed definitions became unresolved: 7 ShapeButtonClass names (13 refs) and Map_Select_Advance (1 ref), so +14 refs and +8 distinct.
  - Their own unresolved references (Get_ID and NormalDrawer) went away with them: -2 refs.
  - Net: 2087 + 14 - 2 = 2099, and 978 + 8 = 986.
- **Now** (2137/992): m85 `gadget.cpp` has the same problem. merge4 batch 4 left it claimless, and its own measurement (2097) still had the object. 6 GadgetClass names (40 refs) are now unresolved.

No source regression explains the difference; it comes from how the manifest is built. The proposal is to build the link manifest from the source tree rather than from the check report (see PROPOSALS 1).

## 2. Whole-exe agreement (diagnostic links, `--pickfix`, cellfix)

### Claims at their exact retail address
| link | exact | exact via another object's copy | displaced | notes |
|---|---:|---:|---:|---|
| natural (unclaimed intervals left empty) | 1,284 | 59 | 16,523 | 42 delta transitions; the first is at 0x284e0: a 16-byte unclaimed interval (missing function or fill) |
| reserved (retail-byte stubs in 106 gaps, 2,262 B) | **10,010** | 295 | 7,561 | 4 transitions (table below) |
| object order (no /ORDER; noorder.py) | 8 | 340 | | local pairs at retail spacing **15,173 / 17,020**; 224 of 506 objects fully spaced (same as merge4) |

The four reserved-link transitions:
1. 0x1f1f00, +16. The near-equal List_Proc body is 14,544 B against the 14,528 B retail interval. This shifts **7,483 claims** (+32 via another object's copy), every claim from Scroll_Bar_Proc up to the asm tail.
   - With a retail-sized List_Proc, the reserved link would have about 17,525 claims exact.
   - final1's 17,012 predates the 2026-11-30 List_Proc integration.
2. 0x36aa8d, +3. The asm slot `__ftol` is 61 B, but the linked image puts the next fragment 64 B later (UASM fragment alignment).
3. 0x36ac10, +1. Gap 0x36ac08, 8 B against 9 B.
4. winasm's 27 tail claims sit about 235 KB late, because the extra .text pushes the CRT and the asm tail.

In the reserved link, 8,062 claims sit at their exact RVA:
- **3,063** of them are byte-identical: 201,858 of 3,547,908 claim bytes, 5.7%.
- The other **4,999** differ only in operands. Every differing byte lies in an absolute-address or rel32 operand: the data placement (0 data symbols at their retail offset) and the +16 shift.

### Bytes at their exact retail RVA (reserved link)
| region | bytes | equal | non-zero retail bytes equal |
|---|---:|---:|---:|
| headers (0x0-0x1000) | 4,096 | 3,795 (92.7%) | 67 / 300 (22%) |
| .text game [0x1000, 0x36ceb2) | 3,587,762 | 1,932,338 (53.9%) | 1,641,803 / 3,126,872 (52.5%) |
| - in claim slots | 3,537,820 | 1,902,136 | |
| - in near-equal slots (10) | 47,232 | 28,610 | |
| - in gap stubs (retail bytes) / named unclaimed | 2,262 / 448 | 1,201 / 391 | |
| .text import thunks (370) | 2,220 | 33 | 14 / 1,844 |
| .text library / CRT (714 functions) | 96,111 | 1,825 | 847 / 85,980 (1.0%) |
| .rdata IAT | 1,532 | 76 | 4 / 1,071 |
| .rdata import directory | 320 | 11 | 0 / 134 |
| .rdata other | 189,522 | 10,062 | 689 / 102,742 (0.7%) |
| .data initialised (incl. .CRT) | 413,696 | 28,432 | 1,273 / 334,909 (0.4%) |
| .bss (zero tail of .data) | 3,116,612 | 3,068,082 (zeros only) | n/a |
| .rsrc | 86,064 | 0 (section missing; zeros coincide) | 0 / 36,270 |

In the natural link (empty gaps), .text game agrees on 278,378 B (7.8%) and 471 claims are byte-identical (23,459 B). Every other section is as in the reserved link.

### Sections and data placement (reserved link)
| | retail | linked | difference |
|---|---|---|---|
| .text vsize | 0x383ecd | 0x3bd82c | **+235,871 B**: 1,324 unordered tail functions, 244,124 B (top: m85 netshare 15.1 K, BLIT_INSTANCES 14.1 K, convert 11.7 K, netdlg2 11.2 K, m85 coopcamp 10.0 K, WDTSel 8.5 K, m85 mpcoop 8.4 K, modemgst 8.2 K, ra2 netshare 7.2 K, ModemHst + modemhst 7.1 K each). winasm.asm (9.1 K) is in this tail too; retail also places it after the CRT |
| .rdata vsize | 0x2eb8e | 0x2c750 | -9,278 B. IAT (.idata$5) 0x604 against 0x5fc: 2 extra slots. Retail has a debug directory (dir 6, 0x385600, 0x1c); the linked image has none |
| .data vsize | 0x35de44 | 0x33d244 | -134,144 B |
| .CRT$XCU entries | 3,582 | 3,713 | **+133 dynamic initializers in 56 TUs**, 1 short (ownrdraw +12, TU_436920 +8; worlddom, event, ion, infantry, TU_670C60, scenario +7 each; ra2 Ion and sidebar +6 each) |
| .rsrc | 0x15030 | absent | |
| data symbols at their retail section offset | | **0** | .bss 579 displaced; .data 570 displaced + 685 absent; .rdata 28 displaced + 132 absent. The first .rdata displacement is at offset 1784 (`__real@8@4000800...`, animtype) |
| library functions (714) | | 0 exact | 711 placed, 610/710 consecutive pairs at retail spacing (674 in ascending order) |
| import thunks (370) | | 0 exact | 303/369 pairs at retail spacing (344 ascending) |

## 3. Claims and code that are not byte-identical
- Near-equal functions (10, `level2_near_equal.json`):

  | function | RVA | diff (bytes) |
  |---|---|---:|
  | List_Proc | 0x1ee640 | 74 by isd, 10,503 positional; size +16 |
  | Draw_Tile | 0x12a490 | 129 |
  | Init_Control_Animation | 0x1e04d0 | 96 |
  | Exit_Object | 0x402b0 | 10 |
  | CachePCX | 0x281d00 | 9 |
  | BulletClass::AI | 0x5f380 | 6 |
  | Send_Statistics_Packet | 0x28e3f0 | 2 |
  | Draw_Ellipse | 0x360000 | 2 |
  | Create_Game_Channel | 0x339df0 | 1 |
  | OnUserList | 0x34e040 | 1 |

  Only List_Proc changes the size. The others cost only their own bytes.
- The game region [0x1000, 0x36ceb2) is 98.6% claim slots and 1.3% near-equal slots. Only 2,262 B (106 gaps) and 448 B (2 named unclaimed bodies) remain.
- Repack patch table: 4 entries, 14 bytes, in CheckProtectedData 0x917f0 and GetCDClass::GetCDClass 0xd2010.
