# Round 11 trials

| Source state | Same-offset bytes | Change | .text starts at retail | Linked exact | Changed non-exact RVA classes |
|---|---:|---:|---:|---:|---:|
| Canonical | 766873 | +0 | 3197 | 17743 | 0 |
| crates | 766755 | -118 | 3197 | 17743 | 0 |
| world | 766873 | +0 | 3197 | 17743 | 0 |
| predicate | 767315 | +442 | 3218 | 17743 | 0 |
| wdt2 | 766997 | +124 | 3197 | 17742 | 1 |

world produced the identical SHA-256 as the canonical input. There is no separate state to adopt. wdt initially failed to compile because the WDTState interface appeared later than the new use. wdt2 moves its existing guarded include before the moved definition. crates is cand1. predicate is the isolated WOnline ordering change. Section counts and classifications are independently tested; a higher total alone is insufficient.
