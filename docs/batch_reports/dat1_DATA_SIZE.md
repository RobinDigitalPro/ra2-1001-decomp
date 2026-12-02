# dat1 DATA_SIZE: why the linked .rdata / .data are smaller than GAME.EXE (2026-12-02)

Inputs: GAME.EXE (read only), the canonical link (W/build/level2_linkcheck, report check_2026-12-02T203115Z) and the dat1 link.
Tool: `python -I dat1/tools/datasize.py <link build dir> <metadata> <check report> <out.json>` (RTTI / vtable scan of the retail
image, bound-anchor paired walk, bound objects shorter than their retail spacing, largest unbound spans). Raw output:
evidence/datasize_canon.json, evidence/datasize_dat1.json.

## Section sizes

| section | GAME.EXE vsize | linked vsize | difference |
|---|---:|---:|---:|
| .rdata | 0x2eb8e (191,374) | 0x2cf9e (184,222) | -7,152 |
| .data (incl. .bss) | 0x35de44 (3,530,308) | 0x35bea4 (3,522,212) | -8,096 |
| .data raw (file) | 0x65000 | 0x64000 | one 4 KB file page |

## What is NOT missing

- RTTI: 975 type descriptors (`.?AV` / `.?AU`) in GAME.EXE, 975 `??_R0` in the link, same names; 0 classes on one side only.
- Vtables: 1,192 complete object locators / vtables in GAME.EXE (COL scan), 1,192 `??_7` in the link. Slot-level equality of the
  linked vtables is checked by the standard link step (vtgap.py, 0 gaps in this run).
- Startup table: retail 3,582 `.CRT$XCU` slots, present 3,582, missing 0, extra 0 (receipt `crt`).
- Imports: same DLLs and the same number of functions per DLL (pe_compare; only the order differs).

## Where the .rdata difference sits (paired walk over 1,254 anchors bound at one retail address and defined once in the link)

| place | retail bytes more | what it is | execution effect |
|---|---:|---|---|
| library GUID block 0x79ab78-0x79c318 (between `_FMTID_SummaryInformation` and `_IID_IDirect3DHALDevice`) | ~6,030 | 6,048 B = 378 GUIDs in GAME.EXE; our link has 13 library GUIDs (208 B) from UUID.LIB / DXGUID.LIB. Retail linked GUID library members that carry many GUIDs each (other DirectX / platform SDK library build) | none: no claimed or library code references them (an unreferenced GUID is never read) |
| rest of the chain (vtables, `__real@` constants, game const tables) | net ~-3,400 / +4,500 in pairs | reordering of COMDAT vtables and float constants between objects (large +/- pairs that cancel, e.g. TU_75F270 BlitTrans -6,288 next to the GUID block +6,032; GAUGE +4,108 vs _astar2 -2,976) | none (placement is free, AGENTS rule 22) |
| after the last chain anchor (RTTI `.rdata$r`, import name tables) | ~4,500 incl. the GUIDs above | as above | none |

So about 6 KB of the 7,152 B are library GUIDs that nothing reads; the remainder is distributed layout (alignment of COMDAT
vtables and constants per object). No retail .rdata object that a claim reads lacks a linked counterpart: every claim relocation
into .rdata pairs (imgcheck: 0 reloc_unmapped, 0 reloc_mismatch).

## Where the .data difference sits

- Initialised .data (below 0x819000): the paired walk gives a net +3,624 B for retail inside the anchored chain. The largest single
  items are the string-literal pools of modules (VC6 pools literals per module in .data; ours pool differently where a TU holds
  1.006 text or unclaimed code: houstype / aitrig / ownertalk pairs of -12,7 KB / -11,7 KB / +12,2 KB that cancel) and the math
  tables (moved order only).
- .bss: per-module order is VC6's name-hash order (GUIDE W22), so the walk is dominated by reorderings (+/- 1.9 MB pairs that
  cancel). The net bss difference is ~4.4 KB.
- Bound objects whose linked extent is shorter than the retail spacing to the next bound address: 162 rows
  (evidence/datasize_*.json `bound_shorter_than_retail_spacing`). Almost all are padding / unbound neighbours (the retail spacing
  includes objects no claim reads). Execution-relevant are only reads PAST the linked extent; those are exactly the imgcheck
  extent rows, and all of them are proven (equivalent_end_member / end_pointer / negative_index with stride + loop proofs, 0
  reloc_extent left, mismatch_unexplained 0).

## Retail data that no claim reads (largest unbound spans)

evidence/datasize_*.json `largest_unbound_spans` lists the 80 largest retail .rdata / .data ranges with no bound address inside, with
the bound neighbours around them. They are read by no claimed function (a claim read would bind an address there); the only
readers can be library code (checked by name in imgcheck's library rows) or pointers inside other data. Their absence or a
smaller linked counterpart cannot change claimed execution; they matter only for byte-identical layout (optional, rule 22).

## Conclusion

No retail data object that claimed code reads is missing or short in the link (imgcheck: every claim relocation pairs, all extent
cases proven). The size difference is ~6 KB unreferenced library GUIDs in .rdata plus layout (per-module literal pooling, COMDAT
placement, .bss hash order). Not covered: a byte-level inventory of the unbound spans (which retail object each one is) - that is
layout work for the final-exe pass.
