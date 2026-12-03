# Round 4 result

Use state7/change.diff on commit 0875168e0f7e2208fe0d8e4c9ff73dbe3473ce9b. Each state includes the previous round and can be applied independently. Each accepted state passed two clean build and raw-claim checks. All 17,891 raw claims match with zero conflicts. The linked exact count remains 17,743 with every baseline RVA retaining its classification.

| State | Equal file bytes | .text delta | .text | .rdata | .data | .bss | .rsrc | First misplaced offset, in section order |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| round3 | 572237 | +1629 | 2270 | 3 | 2551 | 0 | 0 | 0x580 / 0x0 / 0x19c / 0x2e4 / 0x0 |
| state1 | 572229 | +1629 | 2270 | 3 | 2568 | 0 | 0 | 0x580 / 0x0 / 0xdc8 / 0x2e4 / 0x0 |
| state2 | 574291 | +285 | 2270 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state3 | 574418 | +285 | 2273 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state4 | 575632 | +285 | 2273 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state5 | 575638 | +285 | 2273 | 71 | 2568 | 0 | 0 | 0x580 / 0x28 / 0xdc8 / 0x2e4 / 0x0 |
| state6 | 576048 | +285 | 2273 | 383 | 2568 | 0 | 0 | 0x580 / 0x600 / 0xdc8 / 0x2e4 / 0x0 |
| state7 | 579245 | +157 | 2323 | 383 | 2568 | 0 | 0 | 0x580 / 0x600 / 0xdc8 / 0x2e4 / 0x0 |

The full image still differs. The first .text placement discrepancy is AudioIDXData::Destroy at section offset +0x580. The first raw .text difference is at +0x1d6. BSS uses the virtual zero-fill tail of .data. Resource payload verification and resource RVA counts measure different properties. The complete contribution ledger for each build is in metrics.json under text_unpaired, with sizes, symbol names and RVAs. Kind totals include changes to paired contributions and fill.

Final accepted image SHA-256: 99c03b827b49e26e8d7e271d7fead074f1159f0593e45fb9805972746a1900e1. No game execution was used.

State7 gains 7,008 equal file bytes against round 3. All 383 IAT slot positions match, including DLL terminators. The remaining +157 code bytes are the net of 272 extra unclaimed code bytes, 64 missing game-function bytes, 51 fewer alignment bytes, and two offsetting 12-byte library/thunk differences. The symbol split improved the debug-directory position in a diagnostic link, but repeated links differed. See TRIALS.md. All seven patches were replayed independently on the pinned base and the resulting files checked against the delivered full-file copies.
