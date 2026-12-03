# Whole-file comparison

250,584 bytes equal at absolute file offsets (5.7119%). 4,136,504 differ across 177,551 ranges.

| Section | Retail raw | Built raw | Equal raw | Equal % | First difference (section offset) |
|---|---:|---:|---:|---:|---|
| headers | 4096 | 4096 | 3941 | 96.216 | 0x80 |
| .text | 3686400 | 3690496 | 111775 | 3.029 | 0xb |
| .rdata | 192512 | 184320 | 60886 | 31.627 | 0x0 |
| .data | 413696 | 409600 | 36715 | 8.875 | 0x4 |
| .rsrc | 90112 | 90112 | 89993 | 99.868 | 0xe59 |
| overlay | 272 | 272 | 272 | 100.000 | equal |

## Retail ownership of differing absolute-file positions

| Section | Owner type | Contribution comparison | Differing file bytes |
|---|---|---|---:|
| .text | game function | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 3248213 |
| .text | game function | SHIFTED | 219637 |
| .data | string literal | SHIFTED | 110838 |
| .data | data symbol interval | SHIFTED | 99077 |
| .data | data symbol interval | UNRESOLVED | 93310 |
| .text | library code | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 73536 |
| .rsrc | resource payload | SHIFTED | 48525 |
| .data | RTTI type descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 40210 |
| .rdata | vtable | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 38176 |
| .rdata | unassigned interval | UNRESOLVED | 21671 |
| .data | unassigned interval | UNRESOLVED | 16359 |
| .text | assembly PROC | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 13007 |
| .rdata | RTTI base descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 12368 |
| .text | library code | SHIFTED | 11801 |
| .rdata | RTTI complete object locator | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11197 |
| .data | CRT initializer slot | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11168 |
| .rdata | RTTI base class array | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7258 |
| .rdata | RTTI class hierarchy | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 6387 |
| .rdata | GUID block slot | MISSING | 5727 |
| .rdata | import hint/name | SHIFTED | 5551 |

## Built ownership of differing absolute-file positions

| Section | Owner type | Contribution comparison | Differing file bytes |
|---|---|---|---:|
| .text | game function | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 3248445 |
| .text | game function | SHIFTED | 219377 |
| .data | string literal | SHIFTED | 111213 |
| .data | data symbol interval | SHIFTED | 99088 |
| .data | data symbol interval | UNRESOLVED | 93025 |
| .text | library code | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 73498 |
| .rsrc | resource payload | SHIFTED | 48238 |
| .data | RTTI type descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 40327 |
| .rdata | vtable | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 38705 |
| .data | unassigned interval | UNRESOLVED | 14858 |
| .text | assembly PROC | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 13045 |
| .rdata | RTTI base descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 12639 |
| .text | library code | SHIFTED | 11819 |
| .rdata | RTTI complete object locator | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11207 |
| .data | CRT initializer slot | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11143 |
| .rdata | unassigned interval | UNRESOLVED | 10986 |
| .rdata | data symbol interval | UNRESOLVED | 10657 |
| .rdata | RTTI base class array | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7218 |
| .rdata | RTTI class hierarchy | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 6698 |
| .rdata | import hint/name | SHIFTED | 5520 |

## Contribution counts and byte totals

Code uses matched pairs. Other sections are partitioned separately on each side. Virtual zero-fill has no file bytes.

| Section | Side | Class | Count | Bytes |
|---|---|---|---:|---:|
| .text | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 14603 pairs | 3,440,847 |
| .text | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 14603 pairs | 3,440,847 |
| .text | retail | AT_RETAIL_OFFSET | 19 pairs | 832 |
| .text | built | AT_RETAIL_OFFSET | 19 pairs | 832 |
| .text | retail | SHIFTED | 4454 pairs | 244,194 |
| .text | built | SHIFTED | 4454 pairs | 244,194 |
| .text | retail | MISSING | 26 pairs | 220 |
| .text | built | MISSING | 26 pairs | 0 |
| .text | retail | EXTRA | 29 pairs | 0 |
| .text | built | EXTRA | 29 pairs | 1,913 |
| .text | retail | REALLY_DIFFERS | 0 pairs | 0 |
| .text | built | REALLY_DIFFERS | 0 pairs | 0 |
| .rdata | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7,095 | 129,448 |
| .rdata | retail | SHIFTED | 1,074 | 17,627 |
| .rdata | retail | UNRESOLVED | 2,604 | 38,248 |
| .rdata | retail | MISSING | 377 | 6,032 |
| .rdata | retail | REALLY_DIFFERS | 2 | 1,157 |
| .rdata | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7,094 | 129,420 |
| .rdata | built | SHIFTED | 1,074 | 17,627 |
| .rdata | built | UNRESOLVED | 2,659 | 37,156 |
| .rdata | built | REALLY_DIFFERS | 2 | 117 |
| .data | retail | SHIFTED | 7,074 | 222,517 |
| .data | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 4,556 | 56,692 |
| .data | retail | UNRESOLVED | 6,471 | 134,487 |
| .data | built | SHIFTED | 7,074 | 222,517 |
| .data | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 4,556 | 56,692 |
| .data | built | UNRESOLVED | 6,707 | 130,391 |
| .rsrc | retail | SHIFTED | 519 | 88,368 |
| .rsrc | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 109 | 1,744 |
| .rsrc | built | SHIFTED | 519 | 88,368 |
| .rsrc | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 109 | 1,744 |
| overlay | retail | SHIFTED | 1 | 272 |
| overlay | built | SHIFTED | 1 | 272 |

## Virtual sizes and first divergences

| Section | Retail | Built | Change | First differing owners |
|---|---:|---:|---:|---|
| .text | 3,686,093 | 3,687,786 | +1,693 | First changed operand at RVA 0x100b targets moved data. |
| .rdata | 191,374 | 184,222 | -7,152 | IAT:advapi32.dll!RegQueryInfoKeyA / IAT:advapi32.dll!RegQueryValueExA |
| .data | 3,530,308 | 3,521,220 | -9,088 | CRT initializer 0x3ce0 #0 / CRT initializer 0x24c40 #0 |
| .rsrc | 86,064 | 86,064 | +0 | rsrc descriptor:/1/6/1033 / rsrc descriptor:/1/6/1033 |

The code size ledger below partitions the full virtual size difference.

- game function: -64 bytes.
- unclaimed object code: +1,200 bytes.
- library code: +12 bytes.
- import thunk: -12 bytes.
- alignment fill: +557 bytes.

Header field differences and evidence appear individually under header_fields. The policy label ALLOWED_POST_LINK_PATCH covers the PE timestamp and MISC directory/record. The 272-byte record is verified by SHA-256 on both sides. File offsets of the records follow section layout.
