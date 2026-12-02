# endE lessons learned (2026-12-02)

1. **Count the startup table per section.** reach's `crt_table` roots include every `.CRT$X*` piece, also the 16 LIBCMT markers
   and CRT initialisers (`___xc_a` .. `___xt_z`, `___initstdio`, `__rmtmp`, ...). Retail's 3,582 is the `.CRT$XCU` game table
   only. Compare `.CRT$XCU` entries slot by slot with the retail table (tools/retailcrt.py): that showed 12 real extras and one
   MISSING slot, not 27 extras.
2. **An empty initializer can hide as a named empty function.** 0x608340 was claimed as `Planning_Empty` (1.006 m85: "does
   nothing, first of the planning module"); it is byte-identical (`ret`), so the claim matched, but its only reference is a
   startup slot. A return-only function whose only reference is a `.CRT$XCU` slot is a `_$E` of an object with an empty
   constructor (here Point2D: "Default constructor does nothing by design"). Check `ret`-only claims for callers.
3. **A comment like "runs no initializer" is a hypothesis.** m85 declared PlanningMouseDown as a constructor-less PlanningPoint
   because no initializer writes 0xa76728; an empty initializer writes nothing either.
4. **Dropping headers beats dropping bits.** RA2_GEO_DROP with all twelve bits kept the includes and broke Control_Proc by
   3,396 B; not including geoconst1.h / geoconst2.h at all left Control_Proc exact, and only the globals.h LEVEL_LEPTON_H drop
   needed a 6-number anchor at its own place. Try the natural "the module never included it" form first.
5. **Guard a near-equal function by its compiled bytes, not by its text alone.** tools/fncmp.py compares bytes and relocation
   names of one function in two objects; List_Proc stayed byte-identical through a -76 C1 shift (only `$L` label names moved).
6. **A member operator in a shared ra2 header is not automatically count-type.** Adding Coord's member `==` / `!=` to every ra2
   TU (and removing two TUs' free operators) moved no claim in 93 TUs; measure before assuming the opt-in is needed.
7. The canonical W generator template can lag P (Init.tmpl.cpp line 648 `Copy_From` vs P `Blit_From`); `sync_tmpl.py --check`
   does not see it because it derives the template from the source. Diff the derived template against the canonical one.
