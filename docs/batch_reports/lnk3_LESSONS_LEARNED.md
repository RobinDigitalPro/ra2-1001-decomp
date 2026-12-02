# lnk3 lessons learned (2026-12-02)

1. **Identical template bodies can be claimed under a rotated name chain.** Five VectorCursor `++` / `--` pairs were each
   claimed one instance too far (the last name had two RVAs). Byte proof cannot see it (W64 / W72); the retail vtable slot of
   each instance and the module address range do: a claim whose RVA sits inside another module's run of claims, and whose
   name has a second RVA, is the end of a chain - walk it through the vtables and rotate every link at once. Proposed GUIDE
   rule (W80 candidate): "EXEC_TWIN rows whose twin is itself claimed elsewhere (`def_claimed_at`) form a chain; follow
   slot -> claim -> slot until a name has two RVAs, and move all claims of the chain in one batch."
2. **Object link order follows the lowest claim of each TU.** Fixing a misnamed claim moved wdtcampaign.cpp from object 189
   to 441, which changed the linker's pick of four identical `??_E` COMDATs (codetwin MOVED_PICK 4, low risk). A misnamed
   claim can therefore also distort pick-any choices elsewhere; expect MOVED_PICK rows after such a fix and verify `same`.
3. **Explicit specializations written to "preserve" a body are dead code once nothing calls them.** keyHash<WideWstring,bool>
   (batch 25) and ArrayList<Wstring>::remove(T&, int) were non-inline full specializations with no referrer and no retail
   body; removal left their TUs exact. Before keeping such a body, ask the link (no_retail_address + reach UNREACHED).
4. **VC6 does not emit an inline member through an explicit MEMBER instantiation** (`template void BlitTrans<unsigned
   char>::BlitForward(...) const;` -> symbol_missing). To emit one member without the class's ctor / dtor, define it in the
   TU that owns the class (vtable owner) or give the implicit instance the specialization through its header.
5. **A header specialization can be count-neutral.** Adding the BlitTransLucent50<unsigned short> asm specialization to m85
   blitblit.h kept all 754 claims of its 9 includers exact (techno.cpp and unit.cpp included). Measure, do not assume (W63).
6. **mkresult with nearby edits**: the widened context of one change block can overlap the next; merge overlapping blocks
   before emitting edits.json (lnk3 tools/mkresult.py).
