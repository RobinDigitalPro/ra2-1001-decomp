# Round 7

The integrated starting point is commit 833e03896d211d3c7439369a1cfab7d74210d7bf. Moving the five math tables from LinkGlobals.cpp to a source-backed assembly unit produced 696,508 equal file bytes, up 17,465. The gain comprises 907 bytes in the retail text file range and 16,560 in initialized data, offset by two fewer matching bytes outside sections. The object receipt checker confirms all 17,891 claims with zero conflicts. The linked checker confirms 17,743 exact and no adverse per-RVA classification changes. See the final measurement table and any state folder for independent clean-build evidence.

The reported 134,277 text positions were gross losses in the previous state. There were also 99,024 gains. The full previous-state attribution and the overlapping effect of the new queue initializer are documented in TEXT_TRACE.md. The integrated baseline remains the floor for all section counts and linked classifications.

## Final result after resume

Use state3/change.diff against commit 833e03896d211d3c7439369a1cfab7d74210d7bf. State 3 combines the source-backed math tables, the WOL definitions and m85 template ownership. Two independent builds with empty object directories compiled 546 units each. Both produced SHA-256 1308b2da9be8b75f8aeecbed78417c2ca4bd1f8c612b19122d840abad84b4daf. The raw checker passed 17,891 of 17,891 with zero conflicts. The linked checker passed 17,743 exact and preserved all remaining per-RVA classifications.

State 3 matches 711,817 file bytes, up 32,774 from the pin and 14,473 from state 2. Compared with the pin it restores 10 text, four rdata and 464 data symbol positions. The first divergences remain at the previously reported offsets. The executable still differs from retail. State 2 independently passed both clean builds and the full gate at 697,344. Its patch supersedes the earlier candidate 2 checkpoint.

Candidate 3 isolates owner plus math at 710,635. It passed both function checks using a partially cached build. A separate experiment added the corrected map header to state 3 and gained 28 bytes, but downgraded six linked classifications. It was rejected.
