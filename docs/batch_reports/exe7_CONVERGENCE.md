# Address convergence

The first displaced .text contribution moved from +0xbab0 to +0xc0d0, a 1,568-byte advance through the ordered contribution ledger. The first arbitrary raw byte difference remains earlier, because operands reference parts of the image that still move. At the new boundary _map.obj emits the GScreenClass AddRef at the retail start of the second global initializer. That initializer and its atexit routine are physically present later in the same object.

State 2 gains 87 text and 464 initialized-data contributions relative to the incoming state. Relative to state 1 it gains 84 text and 464 data placements; the other three section counts stay equal. The combined source changes recover the vector destructor in wdtmap and separate three previously shared game starts. SmudgeClass::Disown had already been recovered. The vector destructor still lies 48 bytes early in the provider trial. The game-function ledger and the PE byte count measure different aspects of convergence.

The exact-position file-byte trade-off from state 1 to 2, measured against the retail file ranges, is -35,253 in .text, +271 in .rdata and +7,929 in .data. The remaining one-byte difference in the net comes from outside those ranges. The earlier initializer ownership experiment gained 961 data positions but lost 126 text positions and is excluded.

The first .rdata, .data, .bss and .rsrc divergences remain unchanged across both states. The resource bytes are independently accounted for after normalizing section RVAs. The unassigned math intervals and the WOL records remain open research items.
