# Build verification

The pinned starting image has 4,378,896 bytes and SHA-256 e195791363da9253d8925a91308fb9f6d2c862e086c967b376954d84edde0a40. The retail target has 4,387,088 bytes and SHA-256 7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e. The verified build uses original resources, the authorized repack table, retail timestamp and debug MISC directory plus 272-byte record. It retains the LINK checksum. An earlier diagnostic omitted the overlay, accounting for its 272-byte shorter length. The historical driver console string 'debug record omit' referred to a command-line default overridden by the strict wrapper. The receipt and measured overlay confirm inclusion.

The initial and final imgcheck totals were identical across all 17,891 claims.

| Class | Count |
|---|---:|
| exact | 17,740 |
| equivalent_header_constant | 55 |
| equivalent_end_pointer | 55 |
| byte_mismatch | 1 |
| equivalent_end_member | 11 |
| equivalent_end_pointer_same_object | 23 |
| equivalent_negative_index | 6 |

One explained repack operand mismatch remains. The step reports compare every stage. All 109 resource leaves and the final approved overlay verified.
