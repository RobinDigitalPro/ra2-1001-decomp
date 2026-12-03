# Round 2 delivery

Apply state1/change.diff to commit 8ffc16d2. The accepted change integrates the strict link profile, isolates VC6 from checkout paths and newline conventions, and reunites the BitText definitions in their retail order. Six claim owners moved. The number of retail runs attributed to the BitText pair fell from eight to one. Across the map, 787 runs remain for 498 translation units, with 100 units split over multiple runs.

| Acceptance measure | Station step 4 | Round 2 state 1 |
|---|---:|---:|
| Equal file bytes at absolute offsets | 571,651 | 572,163 |
| Linked functions byte-exact | 17,743 | 17,743 |
| Full object-level claims exact | 17,891 | 17,891 |
| Conflicting symbols | 0 | 0 |

Both independent empty-cache compiles produced SHA-256 ac612546391488eac022b1bfae71ae3b4f42dcaebcc619dfa561a27abd32459c. The linked status of every claim was preserved. The image is 4,096 bytes shorter than retail. Of 4,387,088 reference positions, 3,814,925 still differ, including missing bytes. See state1/NUMBERS.md for the two full-check receipts.

## What changed the image

The earlier two station builds had identical source and metadata inputs, the same response and resource inputs, and a zero checksum. Changing only the compiler working directory changed raw object output. Relative input and output arguments alone did not remove the difference. Of 545 objects compared, 448 matched after ignoring COFF timestamps. Another 79 had the same sections in a different order, and 18 differed in RTTI hierarchy flags. No mapped code symbol moved in the compared builds. Data address changes affected instruction operands, with 10,150 different bytes in .text, 5,587 in .rdata and 138,149 in .data between the two builds.

The build driver now uses a fixed compiler-visible path, normalizes staged source newlines, and controls the child process environment. The private compiler view uses a mutex and checks whether R: is already occupied before assigning it. The optional station smoke check compiled an i386 object before the parallel work. The strict profile keeps the native LINK checksum, disables R3 rewriting, and restricts post-link work to the repack table, timestamp and debug MISC record.

The 512-byte gain measures the complete change against station step 4. The P measurement of 572,769 is 606 higher than our accepted build. No matched-profile P object receipt or second machine was available to establish which differences produced that historical digest. A clean rebuild on P with the delivered patch is the next independent cross-machine test.

## Remaining module work

WDTSel recovers 68 of its 69 consolidated claims. Its missing scalar deleting destructor belongs near the WDTConflict range. The two candidate modules emitted the vector form. The other major twins need compatible declarations before their implementations can share a translation unit. Two genuine object-order changes improved local initializer order but reduced whole-image equality. See TRIALS.md for the values and the end-of-round prelink measurements.

The four full-check inputs matched the prior W inputs by SHA-256. No image was executed. Delivery contains the cumulative patch, full changed sources and metadata, deletion and owner manifests, measurements and reports.

The delivered patch was replayed from the pinned commit on a third clean checkout with LF sources. All 544 TUs compiled without cache hits and the resulting image matched both earlier builds byte for byte. Datacheck preserved 15,846 exact definitions and found zero value errors and zero relocation mismatches.
