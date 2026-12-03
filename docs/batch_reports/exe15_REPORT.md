# Round 14 result

Use state1 for the requested address-convergence gate. Two independent builds compiled all 547 translation units from empty caches and produced SHA-256 ede4d4d5a860441cab450da16a70ccbc0edab16ea26ec6d833efdd74bccb59a1. The raw verifier matched all 17,891 claims with zero symbol conflicts. The linked verifier retained 17,743 exact functions and every previous per-RVA classification. The object-edit audit found zero additional rows. The raw verifier also reports six second-declaration diagnostics and 14 data-twin warnings. The gate counts these separately from symbol conflicts.

The Ion source change puts CELL_NONE and COORD_NONE in original initialization order. Two independently identified CRT slots at .data+0x1378 and +0x137c now agree, moving the first divergent slot to +0x14a8. Starts at original addresses rose from 8,006 to 8,008. All other section start counts held. The external coordinate's metadata binding is supported by three initializer operands and two consuming functions. See MAP_CRT_RDATA.md and state1/change.diff.

The fast-math border changes supply 4,108 initialized bytes before linker alignment. The virtual .data deficit fell from 0x2260 to 0x1260 and .rsrc moved from RVA 0x710000 to 0x711000. Retail .rsrc starts at 0x712000. The file-backed .data section grew to 0x66000 versus retail 0x65000. Equal file bytes fell from 715,609 to 695,151. This trade-off reproduces in both clean builds. Whole-image identity remains open.

REMATCH_ADD.md documents the independent evidence for the borders and why SESSION's residual 4,000-byte position remains unresolved. MAP_CRT_RDATA.md identifies both Mouse destructor providers, the first divergent read-only contributions and the registering Ion objects. TEXT_CAUSES.md reranks the accepted build.

MODULE_PLAN.md and module_plan.json describe the pinned input before these changes. They partition the retail text, record current suppliers and alternative COMDAT providers, and distinguish observed ownership from inferred source boundaries. FAMILY_SCREEN.md estimates which families to test after replaying state1. Projected gains are simulation results. PROPOSALS.md gives the next trial and its evaluation point.

Each candidate and the accepted state include their own cumulative patch, complete changed files, deleted-files list, claim moves and measurements. Apply only state1/change.diff on the pinned input to reproduce the accepted result. All image checks were static.
