# Verified starting point and calibration

The pinned build produced 4,378,896 bytes. Its SHA-256 is e195791363da9253d8925a91308fb9f6d2c862e086c967b376954d84edde0a40. Retail has 4,387,088 bytes. The two approved post-link metadata operations reproduce the timestamp and 272-byte MISC overlay. The original resource tree has 109 verified leaves.

At absolute file offsets 250,584 bytes match. EXEDIFF_BASELINE.md and exediff.json describe every range, including ranges with uncertain ownership. Step 2 input lists the link contributions separately. The section-relative scores use a different origin from the absolute file score.

- The .text virtual excess of 1,693 bytes consists of 1,200 extra code bytes, 557 fill bytes, minus 64 bytes of folded claims, plus 12 CRT bytes and minus 12 thunk bytes.
- The .rdata virtual deficit of 7,152 bytes partitions between anchors as +3,440, −6,032, −4,536 and −24 bytes from the IAT end through the first GUID anchor, Direct3DHAL, the validated RTTI base array and the import descriptor. The tail has no length change. These intervals alone do not identify their contents.
- The .data virtual deficit is 9,088 bytes including 4,096 raw bytes and 4,992 virtual-only bytes. Relative to the supplied reference the extra 32 bytes split equally between initialized alignment and COMMON alignment.
- The licensed SDK archive trial identified 182 GUIDs and recovered 2,912 bytes of .rdata virtual extent. The first CRT subsection trial put 2,424 of 3,582 initializer identities in the correct slots, up from 211. All 17,740 exact claims survived both pilots. CRT_DIAGNOSTIC.md records the six-byte raw-score loss in that first CRT trial.

These calibrations establish that object and archive ordering affect the final image even with fixed game function bodies.
