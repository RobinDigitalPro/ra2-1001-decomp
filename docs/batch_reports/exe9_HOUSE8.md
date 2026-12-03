# House translation-unit boundary

**Rejected for integration.** With function-level linking enabled, a source split moves the scalar deleting destructor from the constructor block to a separate object. It preserves all 345 local claims. The closest placement tested puts the helper 0x220 bytes after its retail RVA, but costs 39,667 equal .text bytes against its matched control. The normal and no-init constructors move with the helper.

## Object evidence

The control is commit f1ea667bbd88221d5270f2115ed1e669beda19e1. All variants use its m85 profile, including /Gy. Each comparison checks function bytes and the position, type and destination of each relocation against the pinned compiled House object. Compiler-generated local labels are identified by their owner and offset, including the contents of anonymous data sections where needed.

| Definitions in the new translation unit | Exact local claims | First difference or effect |
|---|---:|---|
| Ordinary destructor only | 345/345 | Both objects emit the scalar deleting destructor. LINK selects the original owner when it comes first. |
| No-init constructor only | 345/345 | Both objects emit the helper. Putting the companion first also moves the no-init constructor ahead of the initializers. |
| Both House constructors | 344/345 | The normal constructor changes at function offset 0x13f. |
| Both constructors and ordinary destructor | 344/345 | Same first change. |
| Both constructors, ordinary destructor and HouseStaticClass default constructor | 345/345 | The companion alone emits the scalar deleting destructor. |

At retail RVA 0xe0f50 plus 0x13f, the control uses a store of EBX to [EBP+0x118]. The broken split instead takes that member's address into EDI, passes it through ECX and calls HouseStaticClass::HouseStaticClass, with the target relocation at function offset 0x148. Moving the member constructor into the companion restores inlining and all 345 comparisons.

In the control COFF object, the no-init constructor, deleting destructor, normal constructor and ordinary destructor occupy sections 60, 152, 154 and 196. In the exported companion those four occupy sections 6, 98, 100 and 104. In the main object Can_Make_Money, RGBClass::Set and Fetch_Heap_ID now occupy 60, 383 and 681. The companion owns 50 of the pinned House claims. The patch changes their metadata accordingly.

## Direct-link screen

The screen uses the pinned LINK response order and the previous job's cached staged link inputs. It replaces the House slot with newly compiled, unmodified objects. Inserting an unmodified House control exposed a pre-existing LNK2005 collision against wolstart on CELL_NONE and COORD_NONE. For the matched screen only, two preprocessor definitions give the original House module's copies the unique identifiers HouseModuleCellNone and HouseModuleCoordNone. The unsplit and split screen receive identical aliases. The exported patch preserves the original identifiers for comparison to the pinned source. Recompiling the final exported sources with the two screen-only aliases reproduced the reported candidate addresses and byte count.

| Input order | No-init RVA | Normal ctor RVA | Scalar deleting dtor RVA | Fetch_Heap_ID RVA | Equal .text bytes |
|---|---:|---:|---:|---:|---:|
| Retail reference | 0xe0d10 | 0xe0f50 | 0xf60a0 | 0xf6090 | — |
| Cached pinned LINK control | 0xe0cd0 | 0xe0f30 | 0xe0f10 | 0xf60b0 | 522,106 |
| Source control with aliases | 0xe0cd0 | 0xe0f30 | 0xe0f10 | 0xf60b0 | 522,107 |
| Main then ordinary destructor alone | 0xe0cd0 | 0xe0f30 | 0xe0f10 | 0xf5b30 | 482,383 |
| Main then no-init alone | 0xf8180 | 0xe0cd0 | 0xe1bf0 | 0xf5e70 | 482,593 |
| No-init alone then main | 0xe0a40 | 0xe1ac0 | 0xe0c80 | 0xf6c40 | 482,131 |
| Main then four-definition companion | 0xf6080 | 0xf62e0 | 0xf62c0 | 0xf4990 | 482,440 |
| Four-definition companion then main | 0xe0a40 | 0xe0ca0 | 0xe0c80 | 0xf6cd0 | 482,307 |

The byte counts compare equal RVAs within the common on-disk, initialized extent of .text. Both images start that section at RVA 0x1000. The comparison covers 3,686,093 bytes. The local candidate's 0xf62c0 helper is closer to its retail address, but the normal constructor moves from 0x20 before its target to 0x15390 after it. Neither object order recovers the retail adjacency of Fetch_Heap_ID, the scalar deleting destructor and RGBClass::Set. The whole-image acceptance and repeatability gates were not run for this rejected diagnostic.

## Reproduction and follow-up

Apply house-boundary.diff against the stated commit for the four-definition split. The patch includes both source files and the metadata move. house-claim-moves.json lists all 50 moves. The patch passed reverse application against the compiled working tree. For the direct-link screen, prepend the two House-only alias definitions to house.cpp, compile both House sources through build_game.compile_one using the normal profile, and substitute them for the old House slot in the pinned response. Keep the four-definition object immediately after the original House slot for the 482,440 figure. Preserve cached inputs when reproducing this screen. It does not certify the full build pipeline.

The compiler used was the private copy of VC98/BIN/CL.EXE, SHA-256 d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c. The adjacent MSPDB60.DLL matched the original COMMON/MSDEV98/BIN copy, SHA-256 7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c. Each compilation batch first produced a fresh i386 smoke object using that exact compiler. The launcher suppressed modal loader dialogs. All compiler and linker calls ran synchronously and exited. The direct links used LINK.EXE SHA-256 08d3a4c9701c8f6c871b2c48bd74d07422aa1f86e5d9a4ddb2c9bd6a88b857e7. No image was executed.

For the next source experiment, identify which virtual-table emission site makes VC6 emit the scalar deleting destructor in the constructor object. Splitting constructor bodies out together proves ownership can change. Keeping the constructors in their retail neighborhood while deferring just the helper requires a more selective change of ownership.

