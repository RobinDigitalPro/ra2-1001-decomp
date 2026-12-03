## Queue ownership and CountAnchorPrintCRCs (round 12)

At commit b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5, queue.cpp defined the global queue. With that definition, its established counts were 61 enumerators in CountAnchorPrintCRCs and seven immediately before the Print_CRCs definition. Moving the definition beside DoList in TU_4D2270 restores the 48-byte initializer at retail RVA 0xd3e00 to its original translation unit. Historical commit dd90268 removed the prior definition there under the alias MirrorEventQueue.

The trace below varies only the existing named enum after the Print_CRCs prototype. The separate seven-enumerator window immediately before the function body stays fixed. All top-level includes preceding the moved declaration are identical between the two probes. This isolates the ownership change within the established pcr1 window. W54 documents the VC6 counter period of 64, and W67 documents that a named enum with N enumerators supplies N+1 C1 numbers. No front-end debugger trace was captured in this run.

| Ordered probe after moving the definition | Spread_Units_Around_Cell, RVA 0x220ac0 (3,056 bytes) | Print_CRCs, RVA 0x221b90 (11,232 bytes) | Queue claims with exact instruction bytes |
|---|---|---|---:|
| 61 enumerators | Four differences at +0x290, +0x292, +0x294, +0x296 | Eight at +0x9a9, +0x9ab, +0x9ad, +0x9af, +0xd90, +0xd92, +0xd94, +0xd96 | 68/70 |
| 66 enumerators | Exact | Exact | 70/70 |

Select 66 enumerators, a five-number increase. The end-phase label identifies this window in queue.cpp. Re-gauge it after further declarations change before either function. This two-point test establishes a working size on this revision. It does not characterize all equivalent residues.

The owning object's initializer emits four DIR32 references to the queue at offsets +0x1, +0x16, +0x1c and +0x22. Subtracting each raw COFF addend from its retail operand gives VA 0xa1e260. The same calculation gives that base for all 32 references in Execute_DoList (0x21fff0), four in Update_Event_Destination (0x220a50) and 13 in Spread_Units_Around_Cell (0x220ac0). The surviving decorated name now has a data evidence record in level2_symbols.json. The preceding round-8 queue candidate lacked this external-data record and left these three claims unresolved.

The pinned Level 2 matcher verified all 714 claims of the changed translation units (70 queue and 644 globals), with zero symbol conflicts and zero unverified library-name bindings. The whole-image gates determine whether the candidate is accepted.
