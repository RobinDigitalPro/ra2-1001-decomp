# Round 6 delivery

Two independently reproducible states advance the source-based address reconstruction from commit 511838d1328b3fc5dec1959a3f199e6ca1f5d54e. Select a state and apply its cumulative change.diff directly to that commit. Both patches passed git apply --check on the supplied checkout.

| State | Equal file bytes | .text at retail | .rdata | .data | .bss | .rsrc |
|---|---:|---:|---:|---:|---:|---:|
| Incoming | 678,911 | 3,182 | 423 | 2,596 | 0 | 0 |
| 1 — Logic initialization | 679,043 | 3,185 | 423 | 2,596 | 0 | 0 |
| 2 — cumulative, includes template owner and game bodies | 651,989 | 3,269 | 423 | 3,060 | 0 | 0 |

State 1 gives the highest whole-file byte count. State 2 is the address-convergence continuation: it gains 548 further at-retail starts over state 1, restores the three still-missing game starts and removes the extra scalar destructor. Its additional 27,054 unequal file positions are the explicit large-drop exception. In the retail .text file range, 99,024 positions gain equality while 134,277 lose it; the net text loss outweighs gains in initialized data. Both states preserve each linked classification at its original RVA. See CONVERGENCE.md and each state's NUMBERS.md for the two-build hashes and remaining boundaries.

All four clean builds compiled 545 translation units with zero cached. The full raw checker passed for each delivered state (17,891 matched, 0 symbol conflicts); each linked check reported 17,743 exact. Existing diagnostic data-twin warnings remain. All comparisons were static. The whole GAME.EXE remains different.

QUEUE.md and TEMPLATE.md describe intermediate source screens; their scratch patch filenames identify experiments. The complete deliverables for reproduction are the cumulative patches and changed files under state1 and state2. RESOURCE.md and ATL_MATH_EXTENT.md cover the other section fronts. No original executable, original resource, image, compiler object or asset is part of the deliverable.
