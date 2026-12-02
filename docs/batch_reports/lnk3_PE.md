# PE-level difference between our link and retail GAME.EXE (lnk3, 2026-12-02)

Sources: evidence/pe_compare_lnk3_plain.json and pe_compare_lnk3_folded.json (lnk3 root, both links of the tools6 standard),
evidence/pe_compare_canon_folded.json (= W/build/level2_linkcheck/build/linkcheck/pe_compare.json, canonical folded link).
`field_differences` of all three: checksum, entry, size_of_code, size_of_image, size_of_initialized_data.

## Equal to retail

Machine, section count / names / characteristics, TimeDateStamp 0x39f7c4fc, file characteristics 0x30f, linker 6.0,
image base, alignments, OS / subsystem versions and subsystem 2, stack / heap reserve and commit, loader flags,
DllCharacteristics 0, size_of_headers, relocations stripped (no .reloc), no TLS, Rich header present, overlay (272 B debug
MISC record) equal, debug record (type 4, stamp 972539132, size 272, raw-only) equal, resource section byte-identical after
rebasing (109 leaves, directory order equal), import DLL list and order equal, every DLL's import SET equal (KERNEL32 160,
USER32 96, ...), IAT size 0x5fc at the start of .rdata in both, startup table (.CRT$XCU) 3,582 entries = retail, entry
symbol `_WinMainCRTStartup` in both.

## Different

| item | ours plain / folded | retail | class | why |
|---|---|---|---|---|
| file size | 4,382,992 / 4,378,896 | 4,387,088 | layout-only | follows the raw sizes below |
| .text virtual size | 0x385aca / 0x38452a | 0x383ecd | layout-only | +7,165 B / +1,629 B. Plain link: the pick-any / static copies the folded link drops (static_name_of_other_claim 61 = 4,288 B, retail_named_unclaimed 2 = 384 B, no_retail_address 12 = 1,264 B) plus padding; folded link: placement / padding (placement is free, rule 22); the remaining unclaimed bodies (5 rows, 400 B, never executed) and the 4 near-equal bodies (ownrdraw / stats / srfcache, owned elsewhere) are inside it |
| .text raw size / size_of_code | 0x386000 / 0x385000 | 0x384000 | layout-only | rounding of the above |
| entry RVA | 0x375b50 / 0x3745b0 | 0x3713d0 | layout-only | the same library symbol at another address (code placement); the CRT startup code is VC6 LIBCMT in both |
| .rdata virtual size | 0x2cf9e | 0x2eb8e | layout-only (to be inventoried) | 7,152 B less in ours. Every claim's relocations resolve (imgcheck exact 17,734 + proven equivalents, reloc_unmapped 0, datatwin high 0), so no READ entity is missing; the delta is unreferenced or differently pooled constant data (string / float pooling, RTTI COMDAT order, alignment). Not inventoried here (PROPOSALS 4) |
| .data virtual size | 0x35bec4 | 0x35de44 | layout-only (to be inventoried) | 8,064 B less in ours (raw 0x64000 vs 0x65000); same argument as .rdata |
| .rdata / .data / .rsrc RVAs | .rdata 0x387000 / 0x386000, .data 0x3b4000 / 0x3b3000, .rsrc 0x710000 / 0x70f000 | 0x385000, 0x3b4000, 0x712000 | layout-only | follow the section sizes |
| size_of_image / size_of_initialized_data | 0x726000 / 0x725000; 0x39f000 | 0x728000; 0x3a3000 | layout-only | derived from the section sizes |
| import directory RVA | 0x3b2058 / 0x3b1058 | 0x3b1c48 | layout-only | placement inside .data/.rdata |
| import ORDER within 12 DLLs | differs | - | layout-only | the IAT is filled by name at load; code calls `[__imp_X]` slots through relocations, so slot order does not change execution |
| debug data directory | RVA 0x2c0 (in the headers) | RVA 0x385600 (in .rdata after the IAT) | layout-only | only the location of the 28-byte IMAGE_DEBUG_DIRECTORY differs (its contents and the overlay record are equal); the loader never reads it |
| CheckSum | 0x438c67 / 0x42f230 (valid for our bytes) | 0x435fbb | layout-only | computed over the file; follows every byte change |

## Execution

No PE-level item above changes what the game executes: the entry is the same CRT routine, imports resolve to the same set by
name, resources are identical, the startup initialiser table is retail's, and every claim is byte-exact or a proven
equivalent with its relocation targets checked (imgcheck). The only execution-relevant differences left in the image are
inside code that is not yet byte-exact or not proven: the 4 near-equal functions (List_Proc, Init_Control_Animation,
CachePCX, Send_Statistics_Packet; functionally equal per level2_near_equal.json) and the one EXEC_TWIN high row
(GetItem<ScoutStruct>, agent cnt1). The 4 other no_retail_address bodies are unreached.
