# Round 14 data extent

The preferred image base is 0x400000. All ranges end exclusively. Static checks used retail SHA-256 `7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e`.

## Fast-math borders

| Neutral symbol | Retail RVA | Immediate left neighbor | Immediate right neighbor | Initialized values |
|---|---|---|---|---|
| Global_7E98F8 | [0x3e98f8, 0x3ea104) | End of detproc's 24-byte initialized contribution, beginning with UseCMOV at VA 0x7e98e0 | sin_tab at VA 0x7ea104 | One DWORD equal to 1 and 514 DWORDs equal to 0. Total 2,060 bytes. |
| Global_810144 | [0x410144, 0x410944) | End of the five fast-math tables and their two declared zero trailer DWORDs | olsosdec's wCODECIndexTab at VA 0x810944, followed by wCODECStepTab | 512 initialized DWORDs equal to 0. Total 2,048 bytes. |

The detproc and olsosdec anchors each match their entire reconstructed relocation-free contributions at those addresses. The latter is 210 bytes long. The lookup tables including their two declared trailer DWORDs match the complete 155,712-byte OpenTS-derived contribution with SHA-256 `7e72fdf8ae722fca69d552c23f7e4665220ff3932d907431b415e8cb4580362a`. The two border declarations reside beside the table solely to preserve the measured order. Their source owners and purpose remain open. Replace each neutral name when a real owner is established.

A new unaligned numeric scan finds one .text and four .data hits into the prefix and eight .text and three .rsrc hits into the suffix. Neither span has any .rdata hit or numeric hit to its base. The relocation and instruction checks in exe10_DATA9 identify the nine text hits as indexed-store encodings and relative calls. The four data hits are consecutive sqrt coefficients at VAs 0x80fe70 through 0x80fe7c. The .rsrc hits are in dialog resources. No confirmed consumer or original declaration identifies either range. The existing full-contribution scan of 549 direct COFFs and 2,912 library members reports no owner, including after testing winasm's mapped data ranges.

The candidate reproduces the four-byte table input section alignment used in mathKeepTrial8. That trial's object has a paragraph-aligned empty .text. Its next isoasm input has an empty .data aligned to four bytes, and olsosdec's .data is also aligned to four. No alignment gap is required between these inputs. The object acquires 4,108 initialized bytes, with a potential eight-byte saving from the incoming paragraph alignment after the 24-byte detproc contribution. Later link alignment and section rounding are separate measurements.

## SESSION interval

A fresh static read of the retail stores confirms that the QWORD store at VA 0x664dd7 targets 0xa9ecf8, and the next TU's COORD_NONE store at VA 0x664e62 targets 0xaa0c40. This fixes a zero-filled bracket [0xa9ed00, 0xaa0c40) of exactly 8,000 bytes. Both the SESSION source and header declare one char[100][40]. In the rebuilt object its first byte follows CellSlopeAngle immediately. exe12_SESSION11 records the same total bracket in RA2 1.006 and YR 1.001, and the same narrow declaration in their headers.

The new static scan reproduces the four incidental .text values, 43 .rdata values and one .data value into the 8,000-byte interval. None points to its base. The text hits at VAs 0x4d3fa0, 0x5b9556, 0x63f955 and 0x74e857 were decoded in exe11_SESSION10 as overlapping immediates and relative calls. The .data value starts between adjacent initialized integers at 0x7cd8fe. The named array has no incoming COFF relocation from the inspected game objects. A first-half or second-half assignment of that array produces the same two retail stores. Inserting a named neutral allocation at 0x69ed00 or 0x69fca0 RVA would therefore assert an unproven interior boundary. The 4,000-byte residual remains unassigned pending a symbol, an interior consumer, or explicit authority for a layout hypothesis.

## Other ledger entries

exe10_DATA9 and exe9_DATA8 track object displacement between const, GLOBALS, queue, radar and CRT commons. Corresponding retail and rebuilt globals already account for part of those movements. The first audio BSS storage and AudioEventsCount have the same physical separation (0x4fc) in both images. The reported +0x2e4 offset is relative to the metric's page boundary. Neither difference supplies a new independently bracketed missing allocation.
