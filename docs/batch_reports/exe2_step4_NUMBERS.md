Step 4 uses n40ckA and n40ckB with 571,651 equal file bytes (+321,227 vs pin), 17,743 exact linked functions and 3,815,437 different file bytes.

Cumulative source/layout experiments: dominant object order without /ORDER, Abstract, Connect, guid, crt_swap

- n40ckA image SHA-256 67b8964e95c43176e2f2c98cba3770742a02ba342c572e6d0033d7df99a2003d; full checker report SHA-256 454d97a389984c3ebd1fdf25ac87af48ace21d59efbf1868fcc760539fe40e9a.

- n40ckB image SHA-256 67b8964e95c43176e2f2c98cba3770742a02ba342c572e6d0033d7df99a2003d; full checker report SHA-256 c9e205db3d8b5c3590063121ba5241825a03e917b55dcec534d5e9478768e417.

Both full checks matched 17,891/17,891 with zero conflicts. The checker separately reports six second-declaration diagnostics and 14 data-twin addresses. No linked class regressed. No claim ownership changes.

Linked classes

- exact = 17,743
- equivalent_header_constant = 54
- equivalent_end_pointer = 53
- byte_mismatch = 1
- equivalent_end_member = 11
- equivalent_end_pointer_same_object = 23
- equivalent_negative_index = 6

Equal bytes in corresponding section comparisons (different coordinate system from absolute file offsets)

- headers = 3,946
- .text = 414,048
- .rdata = 66,037
- .data = 51,754
- .rsrc = 89,994
- overlay = 272
