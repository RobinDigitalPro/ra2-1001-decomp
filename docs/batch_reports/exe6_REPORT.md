# Round 5 result

Latest independently verified state: state5. Target SHA-256 is 7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e. Built SHA-256 is 887e9fedbf4521f5f802c838f105da810d5aab5804776341b464ad1af31984db.

| Build | Equal file bytes | Virtual text delta | At retail (.text / .rdata / .data / .bss / .rsrc) |
|---|---:|---:|---|
| pin | 579,245 | +157 | 2323 / 383 / 2568 / 0 / 0 |
| state5 | 678,911 | -3 | 3182 / 423 / 2596 / 0 / 0 |

The original and rebuilt executables still differ. The measurements compare files without executing them. Raw exactness concerns individual compiler outputs. Whole-image equality also requires the correct addresses, initialized data, libraries, section extents and linker records.

For reproduction, use the cumulative patch from the selected state on commit 8fdf49980f86cb7a6260e26ce6c4ebdc3a14e47a. See METHODS.md and the state’s NUMBERS.md.
