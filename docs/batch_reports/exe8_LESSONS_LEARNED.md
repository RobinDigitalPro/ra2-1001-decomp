# Lessons from round 7

- Count lost and gained positions separately. An unchanged caller can lose exact displacement bytes because its callee moved.
- Check every previously exact function after adding global definitions. The first WOL declaration form changed one claimed function. Declarations near use and definitions at the end of the source preserve local code generation in the revised trial.
- Fixing the source provider need not fix the adjacent address range. The upstream fast-math source accounts for the two final DWORDs. It leaves 2,060 bytes immediately before the tables and 2,048 after the trailer unexplained.
- On VC6, file layout reflects the order in which the compiler emits inline functions and generated destructors. Keep class definitions identical across translation units when experimenting with delayed inline definitions. Check actual machine code and named relocation targets again after moving even byte-neutral declarations.

The m85 owner and WOL edits can coexist in wonline.cpp. With the math provider present, adding WOL to the owner build gained 1182 equal bytes and four rdata placements. The corrected map header nevertheless changed linked classifications outside the sidebar object. A local object check cannot certify the linked image.
