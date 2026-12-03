# Step 2 input for .text layout

The virtual .text extent changes from 3,686,093 to 3,687,786 bytes (+1,693). Every virtual byte belongs to one contribution per image. Addresses in the ledger are RVAs.

## Contributions by classification

| Group | Count | Retail bytes | Built bytes | Delta |
| --- | ---: | ---: | ---: | ---: |
| EXTRA | 29 | 0 | 1,913 | +1,913 |
| MISSING | 26 | 220 | 0 | -220 |
| DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 14,603 | 3,440,847 | 3,440,847 | +0 |
| AT_RETAIL_OFFSET | 19 | 832 | 832 | +0 |
| SHIFTED | 4,454 | 244,194 | 244,194 | +0 |
| REALLY_DIFFERS | 0 | 0 | 0 | +0 |

## Contributions by kind

| Group | Count | Retail bytes | Built bytes | Delta |
| --- | ---: | ---: | ---: | ---: |
| unclaimed object code | 5 | 0 | 1,200 | +1,200 |
| alignment fill | 148 | 795 | 1,352 | +557 |
| game function | 17,832 | 3,577,219 | 3,577,155 | -64 |
| library code | 717 | 87,282 | 87,294 | +12 |
| import thunk | 370 | 2,220 | 2,208 | -12 |
| assembly PROC | 59 | 18,577 | 18,577 | +0 |

## First difference in section order

Section offset 0xb. Cause: changed verified address operand: REL32 to ?AudioLevelInit@@YIXPAUAudioLevel@@H@Z; target VA 0x407030 -> 0x406860.

- Retail RVA 0x100b, file offset 0x100b, ?AudioAttribsInit@@YIXPAUAudioAttribs@@@Z + 0xb.
- Built RVA 0x100b, file offset 0x100b, ?AudioAttribsInit@@YIXPAUAudioAttribs@@@Z + 0xb.

## Linker order evidence

The order file contains 14,312 distinct names. The link log names 388 distinct ignored symbols. 13,923 matched entries have a public COMDAT key selected by the order file with no ignored-name diagnostic. 37 of these land at the retail RVA. In retail order, 13,922 adjacent pairs retain their relative order and 0 reverse it.

The linker groups input sections by output-section name and orders dollar-suffixed subsections lexically. Every measured code section with COFF provenance here is named .text. Public COMDAT keys can move within that group. Static functions and interior labels cannot be named independently in /ORDER. For ordinary non-COMDAT input sections, the object sequence on the link line and the linker's selection of archive members determine which chunks reach the output. Import thunks are generated or contributed by import-library members.

The JSON gives the response file's object and library sequence and the first physical appearance of each selected library member or import provider. The map shows final placement. A single link does not establish a general timestamped member-extraction sequence.

## Unpaired code and unknown intervals

| Class | Kind | RVA | Bytes | Owner |
| --- | --- | ---: | ---: | --- |
| EXTRA | unclaimed object code | 0xc0bb0 | 832 | ?Game_Controls_Dialog_Proc@@YGHPAUHWND__@@IIJ@Z |
| EXTRA | unclaimed object code | 0x36f640 | 160 | ??1GenericList@@UAE@XZ |
| EXTRA | unclaimed object code | 0x359d50 | 96 | ?Get_Control_Tip_Text@OwnerDraw@@YI?AVWideWstring@@PAUHWND__@@H@Z |
| EXTRA | unclaimed object code | 0x36f600 | 64 | ??1GenericNode@@UAE@XZ |
| EXTRA | unclaimed object code | 0x3695d0 | 48 | ??_G?$rc_ptr@VTerritory@WorldDominationTour@@@@UAEPAXI@Z |
| MISSING | game function | 0xc9f40 | 16 | ?Reacquire_Target@TechnoClass@@UAEXXZ |
| MISSING | game function | 0x24f0d0 | 16 | ?DebugString@@YAXPBDZZ |
| MISSING | game function | 0x27cf10 | 16 | ?Draw_Radial_Indicator@ObjectClass@@UAEXK@Z |
| MISSING | game function | 0x312360 | 16 | ?DebugString@@YAXPBDZZ |
| EXTRA | library code | 0x36f78f | 11 | ??3@YAXPAX@Z |
| MISSING | library code | 0x36d67b | 11 | ??3@YAXPAX@Z |
| EXTRA | library code | 0x377aa3 | 6 | ___threadid |
| EXTRA | library code | 0x377aa9 | 6 | ___threadhandle |
| MISSING | import thunk | 0x3750d2 | 6 | _GetCurrentThreadId@0 |
| MISSING | import thunk | 0x381a30 | 6 | _GetCurrentThread@0 |

Retail ??3@YAXPAX@Z (LIBCPMT.LIB:delop.obj) and built ??3@YAXPAX@Z (LIBCMT:delete.obj) have same public name and size in different library members.

Retail _GetCurrentThreadId@0 (KERNEL32.LIB:KERNEL32.dll) and built ___threadid (LIBCMT:tidtable.obj) have same six-byte indirect tail jump to kernel32.dll!GetCurrentThreadId; different COFF providers.

Retail _GetCurrentThread@0 (KERNEL32.LIB:KERNEL32.dll) and built ___threadhandle (LIBCMT:tidtable.obj) have same six-byte indirect tail jump to kernel32.dll!GetCurrentThread; different COFF providers.

The four retail game instances with shared_built_rva share physical space with another logical claim. The COFF-backed unclaimed list also includes a public Game_Controls_Dialog_Proc instance alongside the independently paired, same-name local definition in the other TU. A name-only claim lookup conflates those instances.

## Measured order and alignment by input kind

| Kind | Order control | Count | COFF alignment in bytes (count) |
| --- | --- | ---: | --- |
| assembly PROC | public COMDAT key | 59 | 1 (44), 4 (9), 16 (2), 256 (4) |
| game function | inside COMDAT or local symbol | 3,964 | 16 (3964) |
| game function | public COMDAT key | 13,868 | 16 (13868) |
| import thunk | import library thunk / member | 368 | unrecorded (368) |
| library code | alias of COMDAT key | 6 | 1 (6) |
| library code | inside COMDAT or local symbol | 99 | 1 (99) |
| library code | object or library member section sequence | 162 | 4 (11), 16 (151) |
| library code | public COMDAT key | 446 | 1 (446) |
| unclaimed object code | public COMDAT key | 5 | 16 (5) |

59 UASM PROCs in the prepared link inputs have a public per-PROC COMDAT key. The emitted COFF decides whether /ORDER applies. Padding already inside an input COFF extent belongs to that contribution. Boundary fill in the separate alignment category consists of observed NOP or INT3 bytes after subtracting known extents. Repeated fill is paired to nearby matched contributions for accounting.

Retail boundary fill lengths in bytes (run count): 1 (11), 2 (13), 3 (7), 4 (3), 5 (2), 6 (64), 7 (5), 8 (3), 9 (3), 10 (5), 12 (5), 13 (3), 15 (1), 18 (1), 63 (1).
Built boundary fill lengths in bytes (run count): 1 (10), 2 (14), 3 (9), 4 (2), 5 (3), 6 (63), 7 (4), 8 (4), 9 (3), 10 (6), 11 (1), 12 (3), 13 (1), 18 (1), 63 (1), 86 (1), 128 (1), 192 (2).

## Feasibility for steps 3–5

- **Step 3, read-only data.** The .rdata virtual size changes by -7,152 bytes. Restoring .text order alone cannot supply this size difference. Compare constants and strings, RTTI, import groups and inter-group alignment in the full section ledger.
- **Step 4, writable and zero-filled data.** The .data virtual size changes by -9,088 bytes. Track file-backed definitions by translation unit and compare the virtual zero-filled tail separately. Test the supplied VC6 .bss symbol-hash ordering model against measured retail anchors before changing definition order.
- **Step 5, resources and file metadata.** The .rsrc virtual-size delta is +0. The linker timestamp is 0x39f7c4fc versus retail 0x39f7c4fc. The built overlay is 272 bytes versus retail 272. The full PE ledger distinguishes the debug directory from its out-of-section MISC record. Step 5 permits the timestamp and MISC directory/record as ALLOWED_POST_LINK_PATCH. Confirm the overlay hash and keep its location in the physical comparison.
