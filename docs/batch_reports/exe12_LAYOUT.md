# Round 11 source and layout evidence

## Crate storage

Retail const origin 0x839148. Ground is at +0x88, tilt +0x238, bridge +0x250 and LEVEL +0x260. Two independent consumers establish the element types and the boundary. Rules writes qwords at 0x64468a, steps eight bytes at 0x64468d and compares the cursor to 0x839448 at 0x644691. Its flag writes at 0x644624 and 0x64463f index bytes separately. Save pushes 0x98 bytes for Data at 0x64ec74 and 0x13 for Water at 0x64ec8a. Load mirrors those sizes at 0x64efcd and 0x64efe3. The crate consumer independently reads a flag at 0x476c18 and a qword at 0x476c80.

Prediction for a single const contribution: Data at +0x268, Water at +0x300, rectangle at +0x318. Build const base 0x838388 predicts Data 0x8385f0 and Water 0x838688. The round-10 baseline has Data at 0xb0e358 and Water at 0xb0d9e0. Trial crates uses explicitly zero-initialized arrays after Ground. Consumer evidence establishes required size and use, but does not establish how VC6/Link selected the physical section.

## Wonline to WorldDom

| Anchor | Retail VA | Baseline VA | Difference |
|---|---:|---:|---:|
| GUI:Default before Wonline | 0x7e6b58 | 0x7e6bc0 | +0x68 |
| WorldDom faction strings | 0x7e8acc | 0x7e8b18 | +0x4c |
| Faction dialog RTTI name | 0x7e8af0 | 0x7e8b40 | +0x50 |
| WDTChoice.ini | 0x7e8bac | 0x7e8bfc | +0x50 |

Wonline shortens the incoming displacement by 28 bytes. Alignment adds four at RTTI. A retail late literal tail spanning 0x7e8a80..0x7e8acc is emitted earlier at 0x7e86e0..0x7e872c. The WorldDom tooltip/path and PCX groups exchange 0x54 and 0x30 bytes with zero net extent. Trial world relocates the inline constructor definition after the dialog proc. Static forecast +3 equal bytes; all twelve references to the six literals contribute zero net to that prediction. Trial wdt moves the complete OnWDTState function after Startup_Chat. Two coincident anchors (WOL:Locale and TXT_APIWRONGVERSION) bracket the start. Retail emits its three literals at 0x7e7150, 0x7e7178 and 0x7e71a4, baseline at 0x7e7624, 0x7e764c, 0x7e7678. Rotation predicts +115 local data matches and +2 matches across 69 references before compiler side effects.
