# Audio contribution order

Against canonical commit 8fdf49980f86cb7a6260e26ce6c4ebdc3a14e47a, the seven-file audio-candidate.diff advances the first misplaced .text start from +0x580 to +0x9f00. Nine AudioIDXData methods and four file overrides reach their retail addresses. The next mismatch is the vector destructor iterator at retail RVA 0xaf00, linked at 0xcce0.

## Source changes

VC6 emitted GetEntry and Create, then four virtual overrides, then Destroy through ClearCurrentSample. The overrides occupy 160 bytes. In audbag.cpp their inline definitions now follow ClearCurrentSample. All translation units see the same definitions of the three file classes. RawFileClass::RawFileClass and Is_Open moved inside the class and three private base aliases were removed. The CCFileClass implementation spells out CDFileClass where its alias was used. This compensated the seven compiler-generated symbol IDs introduced by moving the three other inline definitions outside their class. Five raw code regressions observed in the previous trial disappear.

Including rawfile.h directly before audbag.h recovers the original FileClass, RawFileClass, BufferIOFileClass, CDFileClass, CCFileClass RTTI order in audbag.obj. wdtcampaign.cpp uses CDFileClass and now includes cdfile.h directly. This restores Campaign RTTI at RVA 0x3e4f30. Both changes were tested with the canonical compiler arguments and R: path. Absolute-path screen builds alone gave inconsistent descriptor order. No claim moves or changes in function ownership were required.

## Rejected trial

The six-file trial retaining the previous include order had 580,251 equal bytes, 2,336 text starts, 383 rdata starts and 2,562 data starts. The five audio descriptors rotated and Campaign moved by 224 bytes. Raw claims and linked classifications passed. The six-file patch and its metrics carry the base- prefix.

## Verified seven-file result

Standalone image SHA-256 9a297122a7466220db6a6fb6adc669ba7fc1c1d9bd387505a379a3a20236079e. The corrected incremental link and a separate 545-TU clean build produced the same hash. The main runner owns the independent clean pair for the cumulative state.

580,344 equal bytes, up 1,099. At-retail starts are .text 2,336 (+13), .rdata 383, .data 2,568, .bss 0, .rsrc 0. No individual at-retail start was lost. All 17,891 raw claims matched with zero conflicts. The linked checker reports 17,743 exact and identical per-RVA classifications to state 7.

All 15 first-object bodies, four direct callers and three startup bodies in audio-final-callers.json have identical object bytes and complete relocation triples (offset, decorated target, type). Eight code relocations reference a target in the set. The scan found 168 rdata and 217 debug references. The linked check found nine changed bytes in AudioCacheLoadItem, two in AudioEventTypeAddSample, zero in Audio_Init and two in Audio_Shutdown, all linker fixups. WinMain (10,080 bytes), Prog_End (2,352) and Emergency_Exit (208) are byte-identical in the linked image. audio-callers.json contains the initial callgraph and the earlier uncompensated header trial. audio-final-callers.json and audio-linked-callers.json contain the final comparisons.

The private compiler smoke produced an i386 object after validating adjacent MSPDB60.DLL. Only static object matching, linking and image inspection were performed.
