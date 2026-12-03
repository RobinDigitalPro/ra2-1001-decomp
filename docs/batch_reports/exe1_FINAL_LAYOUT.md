# Whole-file comparison

1,056,183 bytes equal at absolute file offsets (24.0748%). 3,330,905 differ across 194,031 ranges.

| Section | Retail raw | Built raw | Equal raw | Equal % | First difference (section offset) |
|---|---:|---:|---:|---:|---|
| headers | 4096 | 4096 | 3946 | 96.338 | 0x80 |
| .text | 3686400 | 3690496 | 906148 | 24.554 | 0x1d6 |
| .rdata | 192512 | 188416 | 66862 | 34.731 | 0x0 |
| .data | 413696 | 409600 | 43929 | 10.619 | 0xdc8 |
| .rsrc | 90112 | 90112 | 89994 | 99.869 | 0xe59 |
| overlay | 272 | 272 | 272 | 100.000 | equal |

## Retail ownership of differing absolute-file positions

| Section | Owner type | Contribution comparison | Differing file bytes |
|---|---|---|---:|
| .text | game function | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 2495810 |
| .text | game function | SHIFTED | 178019 |
| .data | string literal | SHIFTED | 110620 |
| .data | data symbol interval | SHIFTED | 100163 |
| .data | data symbol interval | UNRESOLVED | 94937 |
| .text | library code | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 73550 |
| .rsrc | resource payload | SHIFTED | 46875 |
| .data | RTTI type descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 39881 |
| .rdata | vtable | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 31874 |
| .rdata | unassigned interval | UNRESOLVED | 20972 |
| .data | unassigned interval | UNRESOLVED | 15925 |
| .text | assembly PROC | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 12893 |
| .rdata | RTTI base descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11889 |
| .text | library code | SHIFTED | 11836 |
| .rdata | RTTI complete object locator | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 10692 |
| .rdata | RTTI base class array | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7153 |
| .rdata | RTTI class hierarchy | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 6765 |
| .rdata | vtable | SHIFTED | 5924 |
| .rdata | import hint/name | SHIFTED | 5521 |
| .text | assembly PROC | SHIFTED | 5121 |

## Built ownership of differing absolute-file positions

| Section | Owner type | Contribution comparison | Differing file bytes |
|---|---|---|---:|
| .text | game function | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 2497263 |
| .text | game function | SHIFTED | 176561 |
| .data | string literal | SHIFTED | 110962 |
| .data | data symbol interval | SHIFTED | 100202 |
| .data | data symbol interval | UNRESOLVED | 93201 |
| .text | library code | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 73575 |
| .rsrc | resource payload | SHIFTED | 47597 |
| .data | RTTI type descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 39730 |
| .rdata | vtable | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 32491 |
| .data | unassigned interval | UNRESOLVED | 14717 |
| .text | assembly PROC | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 12866 |
| .text | library code | SHIFTED | 11828 |
| .rdata | RTTI base descriptor | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11588 |
| .rdata | unassigned interval | UNRESOLVED | 11373 |
| .rdata | RTTI complete object locator | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 11270 |
| .rdata | data symbol interval | UNRESOLVED | 10761 |
| .rdata | RTTI base class array | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 7017 |
| .rdata | RTTI class hierarchy | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 5996 |
| .rdata | vtable | SHIFTED | 5822 |
| .rdata | import hint/name | SHIFTED | 5517 |

## Contribution counts and byte totals

Code uses matched pairs. Other sections are partitioned separately on each side. Virtual zero-fill has no file bytes.

| Section | Side | Class | Count | Bytes |
|---|---|---|---:|---:|
| .text | retail | AT_RETAIL_OFFSET | 1303 pairs | 70,834 |
| .text | built | AT_RETAIL_OFFSET | 1303 pairs | 70,834 |
| .text | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 14289 pairs | 3,405,011 |
| .text | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 14289 pairs | 3,405,011 |
| .text | retail | MISSING | 26 pairs | 220 |
| .text | built | MISSING | 26 pairs | 0 |
| .text | retail | SHIFTED | 3484 pairs | 210,028 |
| .text | built | SHIFTED | 3484 pairs | 210,028 |
| .text | retail | EXTRA | 29 pairs | 0 |
| .text | built | EXTRA | 29 pairs | 2,057 |
| .text | retail | REALLY_DIFFERS | 0 pairs | 0 |
| .text | built | REALLY_DIFFERS | 0 pairs | 0 |
| .rdata | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 6,639 | 121,724 |
| .rdata | retail | SHIFTED | 1,705 | 28,151 |
| .rdata | retail | UNRESOLVED | 2,608 | 37,976 |
| .rdata | retail | MISSING | 219 | 3,504 |
| .rdata | retail | REALLY_DIFFERS | 2 | 1,157 |
| .rdata | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 6,638 | 121,696 |
| .rdata | built | SHIFTED | 1,705 | 28,151 |
| .rdata | built | UNRESOLVED | 2,666 | 37,268 |
| .rdata | built | REALLY_DIFFERS | 2 | 1,301 |
| .data | retail | AT_RETAIL_OFFSET | 1,169 | 4,341 |
| .data | retail | SHIFTED | 7,080 | 222,536 |
| .data | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 3,567 | 52,736 |
| .data | retail | UNRESOLVED | 6,285 | 134,083 |
| .data | built | AT_RETAIL_OFFSET | 1,169 | 4,341 |
| .data | built | SHIFTED | 7,080 | 222,536 |
| .data | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 3,567 | 52,736 |
| .data | built | UNRESOLVED | 6,521 | 129,987 |
| .rsrc | retail | SHIFTED | 519 | 88,368 |
| .rsrc | retail | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 109 | 1,744 |
| .rsrc | built | SHIFTED | 519 | 88,368 |
| .rsrc | built | DIFFERS_ONLY_BY_SHIFTED_ADDRESSES | 109 | 1,744 |
| overlay | retail | SHIFTED | 1 | 272 |
| overlay | built | SHIFTED | 1 | 272 |

## Virtual sizes and first divergences

| Section | Retail | Built | Change | First differing owners |
|---|---:|---:|---:|---|
| .text | 3,686,093 | 3,687,930 | +1,837 | First changed operand at RVA 0x100b targets moved data. |
| .rdata | 191,374 | 187,134 | -4,240 | IAT:advapi32.dll!RegQueryInfoKeyA / IAT:advapi32.dll!RegQueryValueExA |
| .data | 3,530,308 | 3,521,220 | -9,088 | CRT initializer 0xb59a0 #0 / CRT initializer 0xb5b70 #0 |
| .rsrc | 86,064 | 86,064 | +0 | rsrc descriptor:/1/6/1033 / rsrc descriptor:/1/6/1033 |

The code size ledger below partitions the full virtual size difference.

- game function: -64 bytes.
- unclaimed object code: +1,200 bytes.
- library code: +12 bytes.
- import thunk: -12 bytes.
- alignment fill: +701 bytes.

Header field differences and evidence appear individually under header_fields. The policy label ALLOWED_POST_LINK_PATCH covers the PE timestamp and MISC directory/record. The 272-byte record is verified by SHA-256 on both sides. File offsets of the records follow section layout.
