# House destructor ownership

At commit `6a8e0646b74029373d3ed4095f4f4aff2ea05df0`, adding `inline` to the ordinary destructor declaration preserved all 345 House object-level function comparisons and left the entire linked .text section identical to the matched control. Suppressing vtable emission experimentally removed the helper and broke 18 of those comparisons. Both constructor definitions stayed in the original file and object throughout. The House experiment produced no candidate.

## Which virtual table references the helper

In the pinned object, the no-init constructor, normal constructor and ordinary destructor each contain seven DIR32 relocations to House vtables. The first targets the IPersistStream table. Its operand offsets are +0x1fc, +0x7c4 and +0x0b, respectively. The other six tables belong to IRTTITypeInfo, INoticeSink, INoticeSource, IHouse, IPublicHouse and IConnectionPointContainer.

Only the IPersistStream table refers to the deleting-destructor family. Its public symbol is four bytes into COFF section 144. The relocation at section offset 0x24, or slot +0x20 from the vtable address, refers to weak external `??_EHouseClass@@UAEPAXI@Z`. Its COFF auxiliary record has search type 2 and fallback index 390, the scalar deleting destructor `??_GHouseClass@@UAEPAXI@Z`. The no-init constructor is in section 60, the emitted scalar helper in 152, and the normal constructor in 154.

Reading the same operand in both retail constructors gives vtable VA 0x78dde0. Slot +0x20 stores VA 0x4f60a0. In the round-8 accepted image, both constructor operands give VA 0x78d628, and its slot stores VA 0x4e0f10. This verifies the actual linked target independently of the COFF fallback.

## Matched direct-link screen

| Symbol | Retail RVA | Round-8 accepted | Direct control | Inline declaration |
|---|---:|---:|---:|---:|
| No-init constructor | 0xe0d10 | 0xe0cd0 | 0xe0cd0 | 0xe0cd0 |
| Normal constructor | 0xe0f50 | 0xe0f30 | 0xe0f30 | 0xe0f30 |
| Fetch_Heap_ID | 0xf6090 | 0xf60b0 | 0xf60b0 | 0xf60b0 |
| Scalar deleting destructor | 0xf60a0 | 0xe0f10 | 0xe0f10 | 0xe0f10 |
| RGBClass::Set(unsigned char, unsigned char, unsigned char) | 0xf60c0 | 0xeb680 | 0xeb680 | 0xeb680 |

The header trial changed `virtual ~HouseClass(void) override;` to `virtual inline ~HouseClass(void) override;`. It retained the original ordinary destructor definition and both constructor definitions in their original positions. LINK marked the ordinary destructor inline at its unchanged RVA 0xe2730. The emitted scalar helper stayed in COFF section 152. The direct links used the round-8 cleanA8 response order and staged inputs, replacing only the House slot. Both received the previous round's House-only aliases for CELL_NONE and COORD_NONE. The 345 local comparisons used the original names and checked function bytes and relocation types, offsets and targets against the accepted object.

Each direct link had 522,120 equal .text bytes across 3,686,093 comparable retail bytes. Their complete 3,686,154-byte .text sections had the same SHA-256, `8ff36e6238036da95c95da2569a4e5633a4683d41217c22be70a31634e8001fa`. These counts describe the direct section screen only.

## Vtable-suppression control and stop

Adding `__declspec(novtable)` to the HouseClass definition in the isolated header removed all seven House vtable definitions and all fourteen vfptr relocations in the two constructor bodies. The no-init constructor shrank from 576 to 528 bytes, first differing at +0x1fa. The normal constructor shrank from 3,872 to 3,824 bytes, first differing at +0x7c1. The ordinary destructor first differed at +0x4. The scalar helper and fourteen COM adjustment thunks disappeared from the House object. That left 327/345 exact local comparisons. The experiment stopped at this object regression. No full-image gate or clean pair was run.

The prior four-definition split remains the negative control. A fresh source experiment would need a way to defer the IPersistStream table's scalar fallback while preserving the original seven stores in each constructor and the interface adjustment thunks. The current probes distinguish the fallback relocation from its constructor owners.

The compiler was the reservation's `temp/vc6/VC98/BIN/CL.EXE`, SHA-256 `d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c`. The adjacent MSPDB60.DLL matched the supplied COMMON/MSDEV98/BIN copy, SHA-256 `7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c`. Each compile invocation followed a fresh i386 smoke-object check at the identical compiler path with Windows loader dialogs suppressed. All tools exited. The linked images were inspected as files.
