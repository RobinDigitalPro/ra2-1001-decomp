# Initialized data, BSS and resources

The incoming baseline's first audio BSS storage is at VA 0x817fa0 versus retail 0x818de8. AudioEventsCount is 0x81849c versus 0x8192e4. Both are exactly 0x4fc after their physical BSS start. The metric's +0x2e4 section-relative offset uses a boundary with 0x218 bytes of file-backed prefix in retail and 0x60 in the build. Moving this symbol alone would break a verified relative offset.

The fast-math table object in the baseline starts at VA 0x7e98e0 and uniquely matches the contribution at retail 0x7ea104. The existing 16-byte alignment is incompatible with the target's low nibble 4. A separate assembly source experiment emits DWORD-aligned COFF. Retail's prefix between providers is 2,060 bytes versus eight alignment bytes in the baseline. Its suffix is 2,048 versus zero. Among 548 game objects and 2,912 ordinary i386 members of 22 link-line libraries, no initialized data subsection is exactly 2,060 bytes. The single subsection of 2,048 bytes contains the sine/cosine tables, with 1,270 nonzero bytes. The historic providers remain unknown. Several contributions or an interior span would escape this size test.

The placement deficit is +0x20 at detproc, +0x1024 at olsosdec, and +0xe48 at first audio BSS. Thus intervening storage reduces the deficit by 476 bytes. Eight final common symbols between retail VAs 0xb10aa0 and 0xb10abc have a stable deficit of 0x22e8, an additional 0x14a0 since the physical BSS start. The virtual extent deficit is eight bytes smaller than at these final common symbols.

| Quantity | Incoming baseline | Retail | Retail minus baseline |
|---|---:|---:|---:|
| .data virtual size | 0x35bb64 | 0x35de44 | 0x22e0 |
| .data raw size | 0x64000 | 0x65000 | 0x1000 |
| .rsrc RVA | 0x710000 | 0x712000 | 0x2000 |
| .rsrc file offset | 0x418000 | 0x419000 | 0x1000 |

All 109 resource leaves and the entire 90,112-byte section after address normalization agree. Resource placement follows the earlier data extents.

The final scan included the extra direct repack object, for 549 direct COFFs and 2,912 library members. No initialized data contribution starts or ends with the full prefix signature. Only winasm has at least 2,048 zeros at an end of a larger contribution. Six relocated operands in its line interpolation routines place TopLine, BottomLine and LineBuffer at retail 0x812da0, 0x8137a0 and 0x8141a4, retaining offsets 0, 0xa00 and 0x1404. This excludes that contribution as the suffix provider.
