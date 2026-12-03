# Round 7 source and COFF findings

The three independent candidate patches are `geo.diff`, `wol16.diff` and `math_asm.diff`. Each applies directly to the integrated round-6 source. The full-image acceptance gate belongs to the central trial records. Object-level equivalence below was measured before linking.

## Infantry startup order

The round-6 plan resolves retail .data CRT slot 1180 to Infantry's CellDiagonal constructor. Infantry occupies slots 1180–1192 and InfantryType occupies 1193–1205. In both groups, GeoZero belongs last. Only those two translation units select late GeoZero. The original filter still suppresses the definition when a translation unit drops it.

Under the job's VC6 options this changes 13 initializer symbol labels per translation unit. All 113 Infantry function claims and all 60 InfantryType claims have the original code bytes, relocation offsets, types and target symbol names. The 147 unaffected labels remain identical. Each of the 26 initializer renamings has one matching function signature, and its retail RVA is unchanged. The patch also updates the corresponding manifest entries. The old and new names, with RVAs, appear in `infantry-claims.json` and `infatype-claims.json`.

## WOLAPI 1.3 records

The locally supplied WOLAPI.DLL contains a 23-entry MSFT v1.3 type directory. For each type with a GUID, the type kind distinguishes interface IDs from class IDs. The type library header independently supplies its name and library GUID. Exactly 16 of those IDs occur in retail .rdata. Each occurs once, with consecutive 16-byte starts from 0x79a410 through 0x79a500. The immediately following seven GUIDs are tracked in the separate ATL investigation.

| Retail start | Record | Retail start | Record |
|---|---|---|---|
| 0x79a410 | IID_IRTPatcher | 0x79a490 | IID_IChat2 |
| 0x79a420 | IID_IRTPatcherEvent | 0x79a4a0 | IID_IChat2Event |
| 0x79a430 | IID_IChat | 0x79a4b0 | LIBID_WOLAPILib |
| 0x79a440 | IID_IChatEvent | 0x79a4c0 | CLSID_RTPatcher |
| 0x79a450 | IID_IDownload | 0x79a4d0 | CLSID_Chat |
| 0x79a460 | IID_IDownloadEvent | 0x79a4e0 | CLSID_Download |
| 0x79a470 | IID_INetUtil | 0x79a4f0 | CLSID_NetUtil |
| 0x79a480 | IID_INetUtilEvent | 0x79a500 | CLSID_Chat2 |

The five previously unidentified interior records start at 0x79a490, 0x79a4a0, 0x79a4b0, 0x79a4c0 and 0x79a500. The first two patcher interfaces also have no .rdata occurrence in the integrated round-6 image. The sixteen-record trial retains the original early declarations and places initialized definitions in the proven order at the end of wonline.cpp. This establishes one workable source provider. The type library does not identify the historical game's translation unit.

All 367 claimed WOL functions have identical raw code. Their relocation offsets and kinds match. All targets retain their names, except compiler-generated local labels whose VC6 numbering increases by seven and whose COFF sections and offsets are identical. The new COFF contribution contains sixteen consecutive definitions at offsets 0 through 240. In an earlier trial, full inline declarations changed one instruction sequence at RVA 0x34cb20. The end-of-unit version avoids the change. A separate fourteen-record end-of-unit variant omits the two patcher interfaces and preserves the 367 functions as well.

## Fast-math table provider and extent

OpenTS publishes a Tiberian Sun assembly translation unit that names the five tables in retail order. Its complete initialized data occupies 155,712 bytes and matches retail [0x7ea104, 0x810144) byte for byte. The labels start at offsets 0, 40,976, 57,376, 73,776 and 90,168. After the 16,384 sqrt coefficients the source explicitly declares two zero DWORDs. The full emitted range has SHA-256 `7e72fdf8ae722fca69d552c23f7e4665220ff3932d907431b415e8cb4580362a`. Git blob `a5f6ff183aa44892a2c6411c650640a444dfb7c2`. [Published assembly source](https://github.com/OpenTS-Developers/TibSun/blob/main/code/fastmathtab.asm)

The assembly trial is generated using the project's own LinkGlobals.cpp literals, including the C++ rule for zero-initializing the unlisted tail of an array. It adds precisely the two documented trailer words. UASM produces one data contribution with the stated digest, zero relocations and the five expected external symbols. The existing build's assembly-processing functions return the raw 156,188-byte object unchanged for this source. Module rank 3582700 places the new assembly object between detproc and isoasm, a trial order inferred from the source module names. The historical RA2 object and link line have not been recovered.

The 2,060 bytes immediately before sin_tab and the remaining 2,048 zero bytes at [0x810144, 0x810944) still lack an identified source provider. The former span starts with the DWORD 1. The source declares nothing before the first table. Within retail .rdata there are no 32-bit values pointing into either previously investigated span. Retail .data contains only four such numeric values, all inside sqrt_tab coefficients. Round 6 verified all nine apparent .text occurrences against COFF relocations and found no confirming DIR32. The source evidence resolves eight of the earlier 4,116 bytes.

## Standalone verification

With Python 3, run `python -I -B check_wol_math.py WOLAPI.DLL GAME.EXE --published-asm fastmathtab-upstream.asm`. The arguments are the operator's local reference binaries and an independently obtained copy of the published OpenTS source (git blob above). Omit the optional argument to verify the WOL directory and address scans alone. The program checks input digests before comparison. The table generator takes the integrated source file and a destination assembly filename as its two positional arguments. It reads no reference image.

VC6 target tests used the private VC98/BIN/CL.EXE (SHA-256 `d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c`). The original and private colocated MSPDB60.DLL both hashed to `7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c`. A fresh tiny smoke object passed the i386 COFF check before target compilation. All inspection of the original and candidate images was static.

