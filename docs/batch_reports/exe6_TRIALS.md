# Measurements of individual candidates

| Build | Equal file bytes | Virtual text delta | At retail (.text / .rdata / .data / .bss / .rsrc) |
|---|---:|---:|---|
| listonlymeasure | 579,368 | -3 | 2323 / 383 / 2568 / 0 / 0 |
| nodes | 579,379 | -67 | 2323 / 383 / 2568 / 0 / 0 |
| debugA | 580,456 | +157 | 2323 / 397 / 2568 / 0 / 0 |
| eventlistB | 579,364 | -3 | 2323 / 383 / 2581 / 0 / 0 |
| audioStructClean | 580,289 | -3 | 2323 / 397 / 2576 / 0 / 0 |
| astar1 | 603,847 | -3 | 2690 / 423 / 2591 / 0 / 0 |
| stableC | 580,547 | -3 | 2323 / 397 / 2581 / 0 / 0 |
| layerOrderA | 605,829 | -3 | 2713 / 423 / 2596 / 0 / 0 |
| iteratorA | 605,865 | -3 | 2713 / 423 / 2596 / 0 / 0 |
| slot308A | 641,105 | -3 | 3287 / 423 / 2596 / 0 / 0 |
| smudgeOnlyA | 678,911 | -3 | 3182 / 423 / 2596 / 0 / 0 |
| bodiesScreen | 565,054 | +61 | 2774 / 423 / 2596 / 0 / 0 |
| bodiesNodesScreen | 565,081 | -3 | 2774 / 423 / 2596 / 0 / 0 |
| logicDtorScreen | 361,085 | +61 | 519 / 423 / 2596 / 0 / 0 |
| logicInlineScreen | 678,866 | -3 | 3182 / 423 / 2596 / 0 / 0 |

GenericList reduced the text length discrepancy from +157 to -3. Inlining GenericNode too crossed the target by 67 bytes.

EventClass corrects thirteen initializer locations. Expanding AudioAttribs to its evidenced extent restores all 27 local audio-event offsets. Absolute BSS still requires earlier placed data.

The independent queue ownership screen corrected 961 extra data positions but lost 126 text positions and regressed Print_CRCs at RVA 0x221b90. The queue change was excluded.

Seven consecutive Subzone vector vtable entries identified the earlier _astar module as the provider. A secondary map probe tests why another seven GUIDs precede MouseClass. Each screen needs its own full acceptance gate before inclusion.

The four restored bodies together recover the missing 64 game-function bytes, but reduce original .text placements from 3,182 to 2,774. The isolated FootClass slot 308 gains 105 text placements and loses 37,806 equal bytes. It is an alternative, not part of state5. The inline LogicClass destructor trial has the same section placement counts as state5, loses 45 equal bytes and reduces exact linked functions by two. The out-of-line form loses substantially more. Both fail acceptance.
