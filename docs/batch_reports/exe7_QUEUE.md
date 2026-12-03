# Queue ownership and Print_CRCs

Tested against the state 5 smudgeOnlyA checkout. Keep the patch as a rejected standalone trial. It repairs the ordered data contributions and retains every linked claim, but costs 126 .text contributions at their retail addresses.

| Linked metric | State 5 | Trial |
|---|---:|---:|
| Exact claims | 17,743 | 17,743 |
| At retail, .text | 3,182 | 3,056 |
| At retail, .rdata | 423 | 423 |
| At retail, .data | 2,596 | 3,557 |
| At retail, .bss and .rsrc | 0 each | 0 each |
| Equal file bytes | 678,911 | 628,721 |
| First displaced .data contribution | +0x1138 | +0x1274 |

No claim changed status by RVA. Trial executable SHA-256 is `5c297f723c800d18b02021ba2c2840e94fc23359dd7eec8a39b4c151014d6fba`. Of the 146 .text contributions that lost their retail placements, 144 have retail RVAs between 0xd0000 and 0xfffff. Twenty other contributions gained their retail placements. All 166 moved forward 0x30 bytes relative to state 5.

## Source and compiler evidence

Moving MegaMissionQueue's definition from queue.cpp to TU_4D2270.cpp puts its initializer in CRT slot 1101, between DoList and MapTags, from former slot 2206 (indices start at zero after the first table entry). Its 48-byte constructor and four relocations to MegaMissionQueue are identical across the move. The constructor now links at 0xd3e40. Retail is 0xd3e00, with the same +0x40 displacement already present at DoList.

In the ownership-only trial, Print_CRCs retained its 11,232-byte length and all 814 relocation triples. Two adjacent instruction pairs reversed order. At function offset +0x9a8 retail loads EBX before EAX, and at +0xb9e retail loads EDI before EAX. These stack loads account for all eight differing bytes. Testing 1 through 65 enumerators in the existing queue.cpp numbering anchor yielded two sizes that preserved the complete function and its named relocations, 21 and 50. The patch uses 50, five more than the baseline. The 71 queue claims and 643 globals claims retained their raw COFF bytes and relocation offsets and types after updating the claim symbols.

The next .data mismatch is CRT slot 1180 at +0x1274. Retail has the infantry.cpp CellDiagonal initializer (0xfe950). The trial puts the same translation unit's GeoZero initializer there (retail RVA 0xfeb20), followed by CellDiagonal at +0x1278. The GeoZero constructor has four relocations to the local GeoZero. The infatype.cpp GeoZero initializer at retail RVA 0x108f50 exhibits the same early placement relative to its game-constant initializers.

## Reproduction scope

queue-anchor.diff applies to smudgeOnlyA with git apply --ignore-space-change. The private VC6 CL.EXE SHA-256 was d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c. The adjacent MSPDB60.DLL matched the original COMMON/MSDEV98/BIN copy (7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c). A fresh probe produced an i386 object. Both changed translation units were rebuilt and the baseline link inputs were hash-checked before relinking and verifying. Testing stopped at standalone rejection, before a clean-build pair or whole-project raw COFF gate. All executable inspection was static.
