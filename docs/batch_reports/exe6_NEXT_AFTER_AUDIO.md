# Starting point after the cumulative audio build

Use state3 for the next experiment. Commit 8fdf49980f86cb7a6260e26ce6c4ebdc3a14e47a plus state3/change.diff reproduces SHA-256 3bfe125d4195cd6394d6e789089d8a5fe7164f55b58d0e2915b621028ace4efd. The full import descriptor sequence, 383 slots including sentinels, and slot RVAs match retail in both clean builds. The IAT directory is RVA 0x385000 and length 0x5fc.

The vector constructor iterator is already correctly placed at RVA 0xaed0. The next helper, the vector destructor iterator, belongs at RVA 0xaf00. In state3 the first provider for both helpers is already o00017.obj (_astar.cpp), and the destructor iterator now stands at 0xb240. Moving it up by 0x340 requires preserving the Wstring, Subzone and vector COMDATs in the same object. The first test should compare their declaration and instantiation order and check which actual object section references the destructor iterator first. Preserve the seven Subzone vtable positions, the exact raw bodies and all three existing constructor/destructor contributions.

The cumulative result increases equal bytes by 25,771 against the pin. Correctly placed names rose from 2,323 to 2,703 in .text, 383 to 423 in .rdata, and 2,568 to 2,596 in .data. BSS and resources each still have zero named contributions at their final retail addresses.

Historical checkpoint. Use state5 and PROPOSALS.md for continuation.
