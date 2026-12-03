# Round-6 state 2 text trace

The two inputs are the clean round-6 images in logicFixedA and comboA. This static scan compares each raw .text file position to the same position in the retail section. A gain matches retail only in the candidate. A loss matches only in the accepted image. Distances below are RVAs, with the .text raw extent ending at 0x385000.

| State-1 RVA span (end excluded) | Layout event | Subsequent shift of ordinary common symbols | Gains | Losses | Net |
|---|---|---:|---:|---:|---:|
| 0x1000–0xc9fa0 | Before the added Foot virtual | +0 | 142 | 25 | +117 |
| 0xc9fa0–0x1186f0 | Foot virtual inserted | +16 | 25,154 | 62,353 | -37,199 |
| 0x1186f0–0x24f210 | 112-byte Territory vector removed from init | -96 | 42,838 | 43,547 | -709 |
| 0x24f210–0x312490 | Unused_Saveload_Stub inserted | -80 | 27,163 | 25,893 | +1,270 |
| 0x312490–0x320510 | vqanoop2 inserted | -64 | 2,388 | 1,876 | +512 |
| 0x320510–0x322c80 | 112-byte Territory vector emitted by wdtmap | +48 | 1,314 | 568 | +746 |
| 0x322c80–0x385000 | 48-byte Territory scalar removed from WDTSel | +0 | 25 | 15 | +10 |
| **Whole raw section** | | | **99,024** | **134,277** | **−35,253** |

The first state-1 matching byte lost is RVA 0x156b4, in an existing relative call from AircraftClass::Do_MISSION_RETREAT at instruction RVA 0x156b3. The state-1 map resolves its callee to MapClass::operator[] at 0x145740. Moving the template body and inserting the virtual shifts that target to 0x1456e0, changing the low displacement byte from 0x88 to 0x28. The caller retained its own address.

The first sustained placement change is the 16-byte FootClass::Unknown_Virtual_4D0 at state-1 position 0xc9fa0. The previously present FootClass::Is_In_Same_Zone_As begins at 0xc9fb0 in the candidate. This single region accounts for a net loss of 37,199 text bytes. Large functions lose byte matches at their former positions. The three largest state-1 map ranges by gross losses are HoverLocomotionClass::While_Moving (3,293), HouseClass::AI_Build_Defense (3,017) and HouseClass::AI_Takeover (2,522). Attribution follows the nearest preceding map label.

The published state-2 tree has the same MegaMissionQueue definition in queue.cpp as state 1. Its template and three game starts, along with scalar removal, explain the observed ordinary-symbol shifts. The independent restored-queue trial adds 48 bytes at state-1 RVA 0xd3e40 and removes 48 at 0x21aed0. A source adjustment from 63 to 68 CountAnchorPrintCRCs enumerators preserved raw code and relocation offsets/types across 71 queue and 643 globals claims. Print_CRCs retains all 814 named relocations and an identical body. The state-1 relative source diff is queue-state1.diff.

A screen over the independent source events applied their observed aligned sizes to intervals of the existing state-1 text. It re-counted whole-section equality after modeled shifts, excluding revised relocations and new code. With the queue held fixed, the only nontrivial subset with positive predicted .text equality was the m85 template-owner split by itself (approximately +5,733). The state-2 tree plus the relocated queue predicted approximately −13,127, compared with an actual −35,253 for state 2 alone. These two estimates are hypotheses for full-link gates.
