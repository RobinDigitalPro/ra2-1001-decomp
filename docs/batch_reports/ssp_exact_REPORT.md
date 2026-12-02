# Send_Statistics_Packet

**Result: byte-exact at original placement.** The 5,051-byte body now matches at RVA 0x28e3f0. isd2 is zero. All 25 peers and 371 relocation records are unchanged. METRICS.md documents the independent binding checks and retail-layout replay. No whole-game link was run.

The only source changes are two explicitly labelled conversions of one-bit flags to unsigned packet bytes, using ordinary C++ with both branches assigning the result. No shared headers were modified. Delivery source SHA-256: 63018bb21e7bf1c18fa3beb3a0fe422fb1f629c16667fd51558a237a4fb21315.

Files: stats.cpp, COMPILE.txt, METRICS.md, METHODS.md, LESSONS_LEARNED.md and PROPOSALS.md.
