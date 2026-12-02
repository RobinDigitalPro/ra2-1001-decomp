# tools5 lessons learned (2026-12-02)

1. **VC6's COMDAT emission order depends on where the tree lies, not only on the source.**  The full check of an exact copy of
   P/src in tools5/scratch matched 17,884/17,884 with identical function rows, but _astar2.cpp and display.cpp emitted their template
   RTTI COMDATs (`??_R0/R1/R2/R3/R4` of VectorClass<BombClass*> vs <TechnoClass*>, DynamicVectorClass<Cell> ...) in another order.  The
   link then places 1,156 .rdata and 6,148 .data symbols differently (.data +0x20 alignment) and the final image sha256 differs
   (0e298d2d... vs 80fc31f9...), while imgcheck exact (17,676) and every claim are equal.  Two compiles from the same location are
   identical except the COFF TimeDateStamp; compiling with cwd = tree root and RELATIVE source / include paths still reorders
   (work/reltest), so it is not the command-line string.  Rule: compare a scratch-tree link with the canonical one by imgcheck
   counts / claim results, never by final sha256 (tools4's "same image" held only because one TU came from the scratch tree).
   Placement is free under rule 22, so this is not a correctness problem.
2. Objects compiled from two locations also differ in the `.file` symbol (the source path) and therefore in every later symbol
   index; compare objects by section bytes + relocation target NAMES + symbols without `.file` (test_level2_check_tree obj_view).
3. The report's `size` is the compiled COMDAT section size including VC6's 0x90 padding to 16 bytes (a `ret` claim has size 16);
   "body < 8 bytes" must strip the trailing 0x90 first (2 claims < 8 by size, 1,073 by stripped body).
4. A raw E8/E9 byte scan for callers needs instruction-boundary proof: 534 hits fell outside every Ghidra functions_*.jsonl range;
   adding function_map.json ranges and a bounded linear sweep from the preceding range end decided all of them (221 real
   references, the rest bytes inside other instructions).
5. Byte proof cannot tell two generic bodies apart: 0xd4040 `xor eax,eax; ret 8` passed as ObjectClass::Visual_Character although
   its only reference is IClassFactory::LockServer's vtable slot.  A cheap cross-check is the vtable class: a member claim whose RVA
   appears only in vtables of classes that do not derive from its class (rtti_catalog hierarchy) - 1 hit in all 17,884 claims.
6. `sync_tmpl.py --check` could never see drift: it derives the template from P and verifies that regenerating gives P, which is
   true by construction.  The stored generator inputs must be compared with the derived ones explicitly.
7. A test that compares "the new function" with "the installed tool" turns invalid the moment the new tool is installed (tools3
   check 2).  Use frozen values of a named run or self-consistency, and let tests find the tool beside them or in `..`.
8. `python -I` does not put the script's folder on sys.path (3.10): a tool that imports a sibling module (level2_lock) must insert
   its own folder explicitly; level2_check does so lazily in main(), so modules that import level2_check (manifest.py) are not
   affected.
9. chk.py copies that call level2_check.main() with a patched `open` will, after installation, take the W/build/level2 lock (main()
   locks the folder it would write) and record include closure keys of P (the datatwin Closure reads files with its own open).  Both
   are on the safe side (a lock conflict is visible; a P key that differs from the tree key only forces a recompile), but the copies
   should be retired in favour of `--tree / --meta / --out`.
