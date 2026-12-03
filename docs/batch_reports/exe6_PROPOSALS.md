# Remaining experiments after state5

1. At .text +0xbab0 compare the initializer and deleting destructor contribution owners across the layer and logic translation units. Two destructor declaration forms failed. Determine the physical contribution crossing this boundary before changing source again.
2. Trace the first independent initializer ordering change at .data +0x1138. Moving MegaMissionQueue restored 961 data placements but changed Print_CRCs. Compare the original and trial relocation targets and both independent instruction pairs in that function before revisiting queue ownership.
3. At .rdata +0x948 identify the first object that originally supplied the seven ATL GUIDs. Require the four exact map initializers and their named relocation targets in a new provider trial. See MAP_PROBE.md.
4. Trace the earlier initialized-data extent causing the BSS displacement. Local audio offsets already match. Locate the stock keyboard table object by map identity and section extent, as described in DATA_BOUNDARY.md.
5. The four missing game functions have candidate owners. Check the extra WDTSel scalar deleting destructor against the original template instantiations and init.cpp vector deleting destructor before combining more source changes. Recheck all section and per-function gates, including the 383 import slots.
