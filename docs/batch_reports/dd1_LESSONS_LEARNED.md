# Lessons learned (dd1, 2026-12-02)

1. **Know the sign before searching.** All 13 in-scope COUNT ANCHORs supply numbers. W73's remedy is to remove a 1.006-only
   declaration from the same header, and that only absorbs ADDITIONS. It can never replace an anchor that supplies numbers. Such
   an anchor can only go when a real declaration we lack adds the same count in the same header.
2. **Find "real declarations we lack" mechanically.** List the claimed `?m@Class@@` members whose name is missing from the m85
   header that defines Class (tools/missall.py: 102 over all headers). Only super.h among the anchor headers has one
   (SuperClass::Deactivate_Firestorm 0x293fe0). Most of the 102 are ra2-tree classes and are material for future additions.
3. **C1 cost depends on the name, not only on the declaration.**
   - A member declaration costs 2 numbers when its name is new in the TU.
   - It costs 3 when another class already used the name (Deactivate_Firestorm after HouseClass's: the overload record of W61).
   - So the same declaration can cost 2 in one includer and 3 in another, depending on include order, and per-header balance
     must account for it.
   - Parameter names in a declaration cost 0.
   - An anonymous one-enumerator enum costs 2.
4. **Not every "count-type" label is count-type.** In the coopcamp CCINIClass getters, every named local and the TU total stayed
   equal under three placements. The difference comes from extra inline temporaries and one more inlined VectorClass<char *>
   constructor, caused by declaring the callees in the base class. Check the fe delta of the named locals first: zero there means
   the cause is a lowering or inlining change, and no anchor or reserve can fix it.
5. **Test a one-for-one swap for compile and use before measuring it.** ScoutStruct(HouseClass *) looked unused, because no text
   names it, but `ScoutNodes.Add(Houses[index])` converts through it. Before treating a declaration as dead, compile without it
   (implicit conversions, default arguments and placement new use declarations without naming them).
