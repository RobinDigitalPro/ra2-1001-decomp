# Hybrid byte inventory

| H1 category | File bytes | Runs | File share |
|---|---|---|---|
| generated/code.asm.at_linked_start | 11,279 | 233 | 0.2571% |
| generated/code.cpp.at_linked_start | 2,603,039 | 151,981 | 59.3341% |
| generated/code.native_exact_body | 374,125 | 2,415 | 8.5279% |
| generated/code.relocation_indexed_target.at_linked_start | 94,148 | 23,537 | 2.1460% |
| generated/code.relocation_verified_target.at_linked_start | 513,128 | 126,321 | 11.6963% |
| generated/data.crt_initializers | 14,384 | 2 | 0.3279% |
| generated/data.floats | 8 | 1 | 0.0002% |
| generated/data.guids | 16 | 1 | 0.0004% |
| generated/data.rtti | 42,388 | 877 | 0.9662% |
| generated/data.strings | 114,586 | 4,764 | 2.6119% |
| generated/data.unknown | 219,162 | 250 | 4.9956% |
| generated/headers.linker | 3,924 | 13 | 0.0894% |
| generated/imports.thunk_iat_fixup | 1,480 | 370 | 0.0337% |
| generated/imports.thunk_instruction | 740 | 370 | 0.0169% |
| generated/library.vc6_object | 73,462 | 3,355 | 1.6745% |
| generated/library.vc6_resolved_relocation | 9,556 | 2,263 | 0.2178% |
| generated/rdata.floats | 1,716 | 89 | 0.0391% |
| generated/rdata.guids | 4,640 | 48 | 0.1058% |
| generated/rdata.imports | 9,346 | 193 | 0.2130% |
| generated/rdata.linker_padding | 1,138 | 1 | 0.0259% |
| generated/rdata.rtti | 78,409 | 3,156 | 1.7873% |
| generated/rdata.strings | 2,805 | 153 | 0.0639% |
| generated/rdata.unknown | 24,906 | 271 | 0.5677% |
| generated/rdata.vtables | 51,664 | 1,233 | 1.1776% |
| generated/rsrc.linker_directory | 5,416 | 1 | 0.1235% |
| generated/rsrc.linker_padding | 4,306 | 67 | 0.0982% |
| generated/rsrc.source_leaf | 65,540 | 12,344 | 1.4939% |
| original/data.crt_initializers | 8 | 1 | 0.0002% |
| original/data.strings | 700 | 74 | 0.0160% |
| original/data.unknown | 22,440 | 5,752 | 0.5115% |
| original/debug.misc | 272 | 1 | 0.0062% |
| original/headers.timestamp | 4 | 1 | 0.0001% |
| original/headers.unknown | 168 | 11 | 0.0038% |
| original/library.vc6 | 4,264 | 1,064 | 0.0972% |
| original/postlink.repack | 81 | 12 | 0.0018% |
| original/rdata.imports | 2 | 1 | 0.0000% |
| original/rdata.rtti | 234 | 38 | 0.0053% |
| original/rdata.strings | 94 | 9 | 0.0021% |
| original/rdata.unknown | 15,854 | 2,490 | 0.3614% |
| original/rdata.vtables | 1,704 | 425 | 0.0388% |
| original/rsrc.source_leaf | 14,850 | 12,278 | 0.3385% |
| original/text.file_alignment | 307 | 1 | 0.0070% |
| original/text.possible_alignment | 791 | 110 | 0.0180% |
| original/text.unclassified_gap | 4 | 4 | 0.0001% |

Every byte has exactly one owner. hybrid_inventory.json gives every offset and length in both modes. Unknown is a provenance classification. An absent category has zero identified bytes. Source includes C++ objects, assembler, VC6 libraries, source resources and identified linker output. Target-indexed relocations use coordinate evidence derived from the reference. A byte credited to the compositor can be regenerated given that metadata.

| Donor category | Bytes | Share of file | Cause and next experiment |
|---|---|---|---|
| original/data.unknown | 22,440 | 0.5115% | No uniquely matched source extent or relocation at this position. Identify the owning data symbol, size and referenced targets. |
| original/rdata.unknown | 15,854 | 0.3614% | No uniquely matched source extent or relocation at this position. Identify the owning data symbol, size and referenced targets. |
| original/rsrc.source_leaf | 14,850 | 0.3385% | Current RC assets or directory/alignment output differs. Compare the affected resource ID, source asset and emitted RC layout. |
| original/library.vc6 | 4,264 | 0.0972% | No independently resolved matching archive relocation at these positions. Identify the private CRT data or code target by symbol and section before recomputing the operand. |
| original/rdata.vtables | 1,704 | 0.0388% | Class metadata or pointer slot lacks a unique matching producer. Reconcile class hierarchy, COMDAT selection, target and relocation. |
| original/text.possible_alignment | 791 | 0.0180% | Fill pattern or section boundary lacks a verified producing contribution. Replay the original section alignment and fill policy at these offsets. |
| original/data.strings | 700 | 0.0160% | Unmatched string pool bytes. Identify the original symbol, encoding, literal and pooling order. |
| original/text.file_alignment | 307 | 0.0070% | Fill pattern or section boundary lacks a verified producing contribution. Replay the original section alignment and fill policy at these offsets. |
| original/debug.misc | 272 | 0.0062% | Original MISC debug payload. Reproduce the original debug-name record and link layout, or retain the explicit fixture. |
| original/rdata.rtti | 234 | 0.0053% | Class metadata or pointer slot lacks a unique matching producer. Reconcile class hierarchy, COMDAT selection, target and relocation. |
| original/headers.unknown | 168 | 0.0038% | Current LINK header field or toolchain signature differs. Compare the complete field, linker inputs and original option set. |
| original/rdata.strings | 94 | 0.0021% | Unmatched string pool bytes. Identify the original symbol, encoding, literal and pooling order. |
| original/postlink.repack | 81 | 0.0018% | Pinned post-link table overlay. Recover the generating post-link transform, then validate each interval. |
| original/data.crt_initializers | 8 | 0.0002% | Outstanding initializer or sentinel bytes. Prove the slot from a named CRT entry and link-order rule. |
| original/headers.timestamp | 4 | 0.0001% | Pinned original build time. Keep this explicit four-byte fixture or choose a reproducible build timestamp. |
| original/text.unclassified_gap | 4 | 0.0001% | No claimed function or anchored library contribution covers the interval. Identify the producer in the map and isolate stub versus alignment. |
| original/rdata.imports | 2 | 0.0000% | Import metadata bytes do not yet match. Resolve by DLL and import identity, hint and layout. |

## Ordering edits

| Recorded category | Count | Purpose |
|---|---|---|
| private | 3964 | Give a private COMDAT a public key accepted by LINK /ORDER. |
| crt | 333 | Order initializer subsection contributions independently of their containing objects. |
| common_cpp | 106 | Canonical non-ordering C++ correctness repairs, counted separately from order edits. |
| duplicate_public | 2 | Distinguish duplicate public keys to keep physically distinct functions. |
| deferred_unclaimed | 2 | See object_edits.json for the touched fields and placement rationale. |
| asm | 12 | Convert assembler contributions to individually orderable COFF COMDATs. Count refers to objects; inspect the itemized section list. |
| asm_placement | 36 | Match assembler input alignment or assign to a named output subsection for physical ordering. |

| LINK experiment | Exit | Order lines | Starts at target | Edits |
|---|---|---|---|---|
| H0 | 0 | 13866 | 37 | common_cpp=106 |
| H0forced | 0 | 13866 | 37 | none |
| H0raw | 1120 | 13866 | 0 | none |
| H1 | 0 | 17889 | 11980 | private=3964, crt=333, common_cpp=106, asm=12 |
| H1asm | 0 | 13925 | 37 | common_cpp=106, asm=12 |
| H1final | 0 | 17891 | 17891 | private=3964, crt=333, common_cpp=106, duplicate_public=2, deferred_unclaimed=2, asm=12, asm_placement=36 |
| H1full | 0 | 17891 | 17836 | private=3964, crt=333, common_cpp=106, duplicate_public=2, asm=12 |
| H1keys | 0 | 17889 | 11980 | private=3964, common_cpp=106, asm=12 |
| H1placed | 0 | 17891 | 17864 | private=3964, crt=333, common_cpp=106, duplicate_public=2, asm=12, asm_placement=36 |
