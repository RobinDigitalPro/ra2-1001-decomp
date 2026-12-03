# Game functions and WDTSel provider, state 5

The reference is the previous accepted state 5, represented by the smudgeOnlyA build. Original addresses below are RVAs unless prefixed with VA. This is diagnostic evidence. No accepted source or claims are changed.

## Four historical missing starts

| Retail RVA | State 5 | Evidence |
| --- | --- | --- |
| 0xc9f40 | Shared under TechnoClass::Reacquire_Target | Three retail virtual tables point to this start at slot 308. AircraftClass, FootClass and UnitClass slots have VAs 0x78612c, 0x78c2a0 and 0x798c88. Reacquire_Target is slot 240. A distinct FootClass virtual stub fits the evidence. |
| 0x24f0d0 | Shared under DebugString | Empty aligned start in the saveload unit. Unused_Saveload_Stub is inferred from source order. No direct reference was identified in the previous scan. |
| 0x27cf10 | Separate | State 5 already provides SmudgeClass::Disown. Preserve that accepted body. |
| 0x312360 | Shared under DebugString | Empty aligned start in the vqa unit. vqanoop2 is inferred from neighboring source order. No direct reference was identified in the previous scan. |

Earlier four-body and GenericNode combined screens both placed 2,774 .text functions at retail RVAs. They are historical, on a different starting revision. State 5 places 3,182 in .text and matches 678,911 image bytes.

## Territory deleting destructor

State 5 has 16 providers of the 112-byte vector deleting destructor for rc_ptr<WorldDominationTour::Territory>. Their m85 object stems are init, mapgen, mplayer, netshare, wdtcampaign, wdtconflict, wdthistory, wdtmap, wdtnet, wdtsel, wdtstate, wdtterr, wdtvoice, wolstart, wonline and worlddom. Each defines the pointer vtable. Its function slot relocates against the vector destructor. Linker choice puts the vector in m85/init at 0x1186f0.

The separate ra2/WDTSel object alone emits a 48-byte scalar body. Its vector name is a weak external (COFF class 105, search mode 2) with the scalar as fallback. The object vtable names the vector. The direct relocation naming the scalar is in .debug$F. The linked scalar starts at 0x322c80.

The retail vector starts at 0x320500. Object m85_wdtmap has adjacent COMDAT sections 380, 382, 384, 386 and 388 in the same order as five consecutive retail starts at 0x3204b0, 0x320500, 0x320570, 0x3205c0 and 0x320610. They are respectively the VectorClass container destructor for Territory pointers, the rc_ptr vector destructor, the DynamicVectorClass container destructor, and the two corresponding container destructors for AnimationPalette pointers. The 112-byte vector body has zero differing bytes outside its six relocation operands. Offsets +0x25 and +0x4c address the pointer vtable at VA 0x79a10c, whose function slot points back to VA 0x720500. Offsets +0x2a and +0x51 call the rc_ptr_base destructor at VA 0x630ab0. Offsets +0x39 and +0x5c call operator delete at VA 0x76d67b. This supports m85/wdtmap as the physical owner independently of the current logical claim naming m85/wdtsel.

## New VC6 source screens

The original and adjacent MSPDB60.DLL have SHA-256 7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c. The tested CL.EXE SHA-256 is d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c. The smoke compilation produced a fresh 311-byte i386 object. Loader dialogs were suppressed. No game image was executed.

* Replace the private VectorClass block in ra2/WDTSel.cpp with the existing ra2/VECTOR.H. Both Territory and Conflict switch from scalar to vector. Defined public symbols increase from 50 to 59. This also changes the MSSfxEntry pointer-vector constructor's parameter decoration and emits extra vector methods.
* Keep the private declarations and insert only the stock VectorClass::Resize template definition immediately before VectorClass::Clear. Both deleting destructors switch from scalar to vector. Public symbol count increases from 50 to 53. Other additions are the VC6 array construction and destruction iterators and Resize for MSSfxEntry pointers.
* Restore the upstream explicit full rc_ptr<Territory> template instantiation. The scalar remains and ten other bodies are emitted. An extern template declaration and explicit instantiation of VectorClass::Clear alone leave the original symbol set unchanged.
* Remove the body of m85 Map::Find_Territory from wdtnet.h. init, wdtmap and wdtsel continue to emit vector forms, and wdtsel loses its own Find_Territory definition. This does not isolate a provider.

Run inventory.py with the state-5 checkout, and retail.py with the checkout and separately supplied original GAME.EXE. Both scripts perform read-only static inspection and use the checkout's existing vendor/coffmatch.py. All reproducibility inputs remain external to this report.

The Map interface was then isolated at source level. Move the complete Map declaration and the Selection::Region_At inline definition out of the broad wdtnet.h and import them in wdtmap.cpp and wdtsel.cpp. Thirteen m85 objects lose exactly the premature Territory vector definition and retain all their other public definitions. Three retain it naturally, in linker order wdtmap, wdtsel, wdtterr. In ra2/WDTSel.cpp, specializing the unmodified stock Resize algorithm for Territory alone preserves the claimed Conflict scalar and MSSfxEntry constructor. It also emits the usual two array iterator helpers and Resize for Territory. The incumbent map already has that Resize symbol, in the earlier wdtmap object.

## Cached full-image screens against state 5

The shared VECTOR.H screen linked, but it had 17,740 exact. Claimed Conflict scalar at 0x31c880 and unsigned MSSfxEntry constructor at 0x325080 disappeared. The DiskSwap mismatch at 0x983a0 already exists in state 5. The contribution analyzer stopped because a claimed symbol was absent. No acceptance measurements were inferred for that run.

The Map split, narrowly specialized Resize and three named body restorations were then built together. The vector linked at 0x3204d0 in m85/wdtmap (o00444), 48 bytes before its retail start. The 48-byte extra scalar disappeared. The game-function ledger showed zero size difference with 3,577,219 bytes on either side. The three historical missing game starts were paired. GenericNode remained extra. SHA-256 d0e09bf95f88e1b895af2c575e7d6a3e916501bcd3a1ce40ef3df2b33992aab1. Equal bytes 651,848. At retail 3,266 .text, 423 .rdata, 3,060 .data, 0 .bss and 0 .rsrc. Two previously exact wonline bodies regressed, Pick_Lobby at 0x3384e0 and OnGameStart at 0x34e810, four nonrelocation bytes each. Imgcheck was 17,741 exact; reject this combination. The two screen diffs are relative to the accepted state 5.

The declaration-order correction exposed the full Map interface at its original source position for wdtmap, wdtsel and wonline. Other consumers get a forward declaration. This preserves the source-level symbol order in wonline. Apply item5-provider-order-screen.diff and item5-bodies-screen.diff together against state 5. The pair passed git apply --check there. Include the new src/m85/include/wdtmap_local.h when exporting.

The corrected cached screen passed the full raw checker, 17,891 matched and zero symbol conflicts. Imgcheck had 17,743 exact and identical per-RVA status for all claims. Canonical verification passed. SHA-256 93041314eec8107257e99acfd8b05cb78d856fcc8481a0a9c65f376ccf3a839a. Equal bytes 651,852 (-27,059). At-retail counts are 3,266 .text (+84), 423 .rdata, 3,060 .data (+464), 0 .bss and 0 .rsrc. Of the 230 text starts regained and 146 lost, 220 gains and 144 losses lie in retail RVAs 0xc0000 through 0xfffff. Raw section-relative equality changes by -35,253 bytes in .text, +257 in .rdata and +7,936 in .data. On the game-function ledger both sides have 3,577,219 bytes. GenericNode remains extra. The vector remains 48 bytes before its retail start. First divergences are unchanged from state 5. The size of misplaced functions accounts for how byte equality can fall while the number of correctly placed starts rises.

This is a candidate screen, using the existing canonical object cache and fresh compiler smoke. Acceptance still requires two independent matching clean builds against the final cumulative tree. The new header is part of the diff. No runtime game process was started. Reproduction uses the private original image and compiler kit; neither is included in the output.
