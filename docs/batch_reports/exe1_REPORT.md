# Layout results for RA2 1.001

All builds used commit 8ffc16d207f324c7a0f8c3233e94a90fb7a4c02e. The verified source and linker-input changes are cumulative. Apply step4/refined/change.diff directly to the pinned commit for the strongest result. Use METHODS.md for the compiler and final-image profile.

| Stage | Equal at absolute file offsets | Equal .text | Equal .rdata | Equal .data |
|---|---:|---:|---:|---:|
| Baseline | 250,584 | 111,775 | 60,886 | 36,715 |
| 3 public callback keys | 253,656 | 114,858 | 60,873 | 36,740 |
| 182 SDK GUIDs | 257,322 | 114,889 | 65,472 | 36,735 |
| CRT ordering | 257,333 | 114,889 | 65,472 | 36,746 |
| 3,960 private order keys | 1,056,183 | 906,148 | 66,862 | 43,929 |

The final image has 1,056,183 matching absolute positions out of 4,387,088 (24.0748%). It is 4,382,992 bytes long. The retail image is 4,096 bytes longer. Section comparisons use offsets relative to their own section. The expected retail initializer occupies the matching ordinal in 2,464 of 3,582 slots, up from 211. Matched eligible public key pairs at their retail RVA increased from 37 to 3,474. Ignored order names decreased from 388 to zero.

A clean checkout with the published cumulative diff, a fresh link and the 545 original compiler outputs produced the same SHA-256, fc92d6bda5c6c04cfb619d7d96a22bd291ce82bcf771e4c4e4a0d3c625602c18. Both build_game verifications passed. All 557 object files, including 12 intermediate assembly objects, matched by name and SHA-256 across baseline, final, and replay. No game TU changed, so the changed-TU level2_check set is empty. The full 17,891-claim imgcheck ran at every stage. All 17,740 exact claims survived. The identities and classes of the other 151 claims stayed identical.

STEP1.md documents the baseline and both calibration links. EXEDIFF_BASELINE.md reports the initial comparison; step4/refined/FINAL_LAYOUT.md reports the final one. The final .text divergence is at section offset 0x1d6. Unknown ownership remains explicitly recorded. The image was never executed. No runtime or behavioral test is claimed.
