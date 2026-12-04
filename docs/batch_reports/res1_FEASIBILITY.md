# Can source reproduce the retail starts?

There are two separate requirements. A compilation unit must emit the intended bodies and helpers. The linker must also place that unit at the right address, with the right sizes and alignments before it. Direct E8 calls constrain code generation. They do not uniquely identify which definitions shared a compilation unit.

|Family|Source definitions identified|Runs in retail order|Minimum definitions outside a simple two-group arrangement|Earlier fixed-span address projection|
|---|---:|---:|---:|---|
|NetShare|108|33|25|All 138 mapped starts 224 bytes late|
|MPCoop|42|11|6|One isolated start exact. Of the other 99, 98 are 96 bytes early and one 496 late|
|WDTSel|31|11|9|One isolated start 80 bytes early. Of the other 68, 63 are 32 early, four 16 late and one 22,112 late|
|NetDlg2|28|15|9|All 45 mapped starts 224 bytes late|
|UICmnds|68|11|7|All 85 mapped starts 208 bytes late|

Columns 2–4 use the matched file-level definitions in prev_exe18/cand*/evidence.json. Count alternations in increasing retail RVA. For the minimum, try every division and both orders of the two source files, then count the fewest definitions on the wrong side. Run analysis/order.py against prev_exe18 to reproduce. This measures a restriction of the two-group model. It does not imply the original used 33 object files.

The last column is a separate fixed-span simulation on the older module_plan.json (source cbf5dd44, file SHA-256 295e27558d733297467d5dba9ac64af6ab37afc6bbbd4432a8cf5d873c2d4fa9). Sort its 19,078 mapped rows by built RVA and partition contiguous rows belonging to the family. Preserve each run head and each row's distance to the following mapped start, sort the rows in each run by retail RVA, then accumulate those spans. Sorting alone yields zero net additional starts for these five families. Unmapped gaps travel with the preceding row. For three families a common upstream correction would align all measured rows **if** sorting were achievable and providers and spans remained fixed. MPCoop and WDTSel need additional internal explanation. These are conditional projections on one snapshot. They must be recomputed after any build change.

**Effort and priority.** NetShare gives the strongest diagnostic of an unwanted inline, with 37 verified external sibling E8 sites on the previous separate-object control. NetDlg2 and UICmnds also warrant checking the family head before moving definitions. MPCoop and WDTSel need provider and span reconciliation first. Earlier exact local moves of 6, 1, 2, 2 and 9 definitions respectively for NetShare, MPCoop, WDTSel, NetDlg2 and UICmnds yielded zero new whole-image starts.

**Destructors.** On the same older projection, reordering rows gives Abstract 30→58 and AbsType 13→21. Recovering a destructor by itself earns neither increment. Abstract's prior broad merge retained both forms and 58/58 local claims but caused 31 conflicts and lost 511 starts. AbsType retained the ordinary form and 21/21 claims after removing an unclaimed vector constructor provider, with zero start gain. DSurface's prior source move shifted the destructor 48 bytes toward its target, leaving a 144-byte gap and six conflicts. House has a demonstrated gain of two starts from a separate accepted experiment. The large House idealized projection and the older five-family figures cannot be added to that result.

The two reconstructed NetShare bodies now satisfy a stronger layout property. Retail VAs are 0x5bea40 and 0x5beaf0 (separation 0xb0). Previously the linked callee was at 0x5c40d0 after its caller at 0x5c1e50. In clean A they are at 0x5c1e50 and 0x5c1f00, respectively, in the same object. Both miss their absolute target by precisely +0x3410, but their order and relative spacing are now correct. This makes the remaining upstream address error directly testable on the current accepted-parent baseline.
