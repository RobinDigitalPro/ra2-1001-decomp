# Cumulative trials and selection

| Image | .text | .rdata | .data | .bss | .rsrc | Equal bytes |
|---|---:|---:|---:|---:|---:|---:|
| Round 12 | 3508 | 427 | 3985 | 0 | 0 | 713512 |
| state1 | 3510 | 427 | 3985 | 0 | 0 | 714407 |
| state2 | 3542 | 427 | 3985 | 0 | 0 | 715221 |
| state3 | 3568 | 427 | 4011 | 0 | 0 | 715609 |
| defer | 3508 | 427 | 3985 | 0 | 0 | 713481 |
| geo13 | 3568 | 427 | 4011 | 0 | 0 | 715609 |
| atlRetry13 | 3542 | 435 | 3532 | 0 | 0 | 705587 |

State1 and state2 correspond to screening candidates cand1 and cand2. State3 corresponds to cand3. cand4 is the ATL provider experiment on state2: the Map RTTI prefix returns to its retail slot and the earliest .rdata displacement moves from +0x948 to +0xa70. Eight more .rdata starts match, but 453 initialized-data starts are lost, a net loss of 445 relative to state2. The linker map moves GUID_ATLVer30 from VA 0x7b85a8 to 0x7e6bf8, 64 bytes above the retail witness. A first ATL launch encountered a log-file sharing error before compiling; atlRetry13 is its measured rerun. cand5 is the isolated Map destructor trial against the pin. It had zero net address gains.

The Infantry and InfantryType late GeoZero definitions put CellDiagonal first and GeoZero last. This moves the first wrong CRT slot to +0x1378 (initializer RVA 0x11e5f0 in ra2/Ion.cpp). The adjacent initializer at 0x11e600 is owned by m85/src/ion.cpp. Their consumers span both translation units; reordering a complete object would disturb surrounding slots. Each accepted step improved on its immediate predecessor.
