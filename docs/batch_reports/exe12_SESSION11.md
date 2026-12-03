# SESSION interval

| Version | Left store target | Interval start | Right store target | Span |
|---|---:|---:|---:|---:|
| RA2 1.001 retail | 0xA9ECF8 | 0xA9ED00 | 0xAA0C40 | 8000 |
| RA2 1.006 retail | 0xAB71F0 | 0xAB71F8 | 0xAB9138 | 8000 |
| YR 1.001 retail | 0xB057F8 | 0xB05800 | 0xB07740 | 8000 |

RA2 1.006 witnesses come from meastes commit 137b2640e2b8460986d74ff19a8f4820514517e1, manifests/catalog/populations/rebuild-session.json, original methods 0x66E1D0 and 0x66E270. YR gibbo commit 663e2c4297f2598684b6be42ba8bb770cc2007d0 has matching witnesses at 0x696E30 and 0x696ED0. The sibling headers declare char[100][40]. Neither symbol map names an interior object.

In the 1.001 reconstruction, one definition in o00349.obj section 11 at +0x28 and zero incoming COFF relocations were found in 547 objects. The two build stores at 0x664E97 and 0x664F22 bracket [0xA9B018,0xA9BFB8), exactly 4000 bytes. A scan of all unaligned four-byte values in retail .text yields four incidental matches, none in SESSION, and zero references to the table base. The 43 .rdata values and one unaligned .data value provide no corroborated pointer. The latter crosses the adjacent integers 12345 and 170 in repeating records.

Read_Scenario_Descriptions at 0x667190 walks INI entries and FindNextFile, constructs MultiMission instances and populates a vector. Free_Scenario_Descriptions at 0x667900 iterates that vector with a four-byte pointer stride. Set_Description at 0x668250 copies 44 UTF-16 elements into an instance and terminates at +0x56. Save at 0x668AA0 and Load at 0x668AF0 serialize a 0xEC-byte options instance that includes its own ScenarioDescription[45]. Load invalidates ScenarioIndex at +4. The claim map and source contain no SessionClass::Code_Pointers. These consumers cannot establish the static array's retail bounds. All three interval extents agree. The identity of the other 4000 bytes, and where the named array starts inside the retail bracket, remain open. No storage definition was changed.
The sibling intervals are from target-derived public maps. The 1.001 figures were checked directly on local images. Sibling declarations appear in the headers without a standalone definition in their session.cpp. The YR dynamic paths are at lines 713, 716 and 971, and the RA2 1.006 paths at 1134, 1137 and 1450.
