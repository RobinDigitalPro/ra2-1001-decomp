# Map initialization and local code order

The public round-6 state places the Map initializer and exit destructor at their retail RVAs, 0xd060 and 0xd080. It emits seven ordinary inline COMDATs (six 16-byte bodies and a 112-byte scalar deleting destructor) before the CComPtr initializer and exit destructor. This moves the pointer pair from retail RVAs 0xd0d0/0xd0f0 to 0xd1a0/0xd1c0. The whole region ends at 0xd1d0 in both images.

## Relocation evidence

The four matched bodies have identical bytes outside the operands identified by actual COFF relocations, including alignment. The Map constructor call targets 0x59be10 in retail and 0x59bf20 in the baseline. Both register Map's destructor at 0x40d080. The pointer initializer registers 0x40d0f0 in retail and 0x40d1c0 in the baseline. Both pointer bodies refer to the same global, 0x81a7f0 in retail and 0x8199e0 in the baseline. The initializer calls target atexit at 0x76e2ca in retail and 0x76fc7a in the baseline. Map and its vtables also have displaced addresses. The offset-by-offset audit, including all ten operands in the Map exit destructor and CRT registration order, is in map-relocations.json. This establishes an order mismatch independently of the global and constructor address shifts.

## Guarded source candidate

screenrefs contains two source files. A macro limited to the Map translation unit defers the definitions of GScreenClass::AddRef and Release until ScrollClass has been defined. Other translation units keep their original definitions. The compiled object has exactly the same named functions and the same raw bytes and target-named relocations in every function as the baseline. Its CRT array still registers Map first and the pointer second. Two additional starts are predicted at their retail RVAs, AddRef at 0xd100 and Release at 0xd110. The pointer pair is still 208 bytes late. The parent job runs the image-level gates and clean builds.

## Source and linker diagnostics

- Reversing the global declarations places the virtuals after both pairs but reverses CRT initialization. Defining the five short virtual methods after the pointer removes 80 bytes from the gap. A late out-of-class definition of the implicit SidebarClass::StripClass::BuildType destructor removes another 16. The scalar deleting Mouse destructor still occupies the 112-byte gap.
- Removing MouseClass's explicit virtual destructor drops the two vtable stores from the Map exit destructor. Importing the complete class or its destructor declaration also changes instruction and relocation forms.
- Keeping the five late virtuals, placing the late BuildType destructor in retail order, and using a code segment around the MouseClass definition moves only the scalar deleting Mouse destructor to .text$Mouse. This yields the intended regular .text order for the four private bodies and first six methods, with identical function bodies, relocations and CRT array. A minimal VC6 link showed that this distinct subsection follows ordinary .text from subsequent objects, so the scalar would leave the local region. A section merge into .text likewise groups the whole named input section. Neither is a shippable local placement fix.
- Explicit registration helper definitions before and after the Map declaration, early ATL includes and template static storage variations did not interleave the four private functions as needed. Archive extraction changed the chosen inline provider but moved the remaining library object's functions behind explicitly listed objects in the minimal linker test.

## Separate compiler diagnostic

For a single private experiment, the compiler's ordinary optimization flags were expanded to -Og -Oi -Ot -Oy -Ob2 -Gs -GF and function-level packaging omitted. The stock VC6 -O2 implies packaging, and this compiler's -Gy- spelling did not disable it. The four compiler-generated functions then shared COFF section 19 at offsets 0x00, 0x20, 0x70 and 0x90. All four raw byte ranges, including padding, and all target-named relocations matched the baseline. The CRT array remained [_$E81, _$E88] and the normal seven virtual COMDATs followed. This explains the target sequence without implying that the full original compiler invocation is known. The flag change falls outside this job's layout rules and is excluded from the source candidate.

All experiments used the private VC6 copy, a hash-verified adjacent MSPDB60.DLL, a fresh i386 smoke object and suppressed loader dialogs. No reconstructed, original or fixture executable was run.


## Uniform source candidate and sidebar correction

screenrefs_unified.diff is the preferred source form. It passes git apply --check against the job's pinned source and includes the four complete files under screenrefs_unified/. Every translation unit sees the same GScreenClass definition and the same out-of-class inline methods. The Map unit includes the shared definitions after scroll.h. The previously described guarded source was an intermediate experiment whose class-definition tokens differed across translation units.

Eight map-related translation units were checked. Without the sidebar correction, Reposition_Sidebar retained its length and callbacks but swapped the TacticalRect.X/Width loads at +0x12/+0x18, swapped the RadarButton.Height/Y loads at +0xd8/+0xde, and interchanged the LEA base/index at +0xe4. Its source already calibrates VC6 symbol allocation with zero-code COUNT ANCHOR locals. Counts 45 and 46 restored all five bytes with the original C++ expressions. The patch uses 45. Comparing the complete sidebar object then found identical raw code and relocation targets for all 163 named functions after resolving compiler-renumbered local labels by their destination. The remaining seven sampled objects showed no body/relocation changes under the same comparison. The target Map object preserves the guarded experiment's code order. Compiler output was checked for the 45-anchor source and the delivered patch adds a comment-only clarification of the count.

The parent linked the intermediate guarded source. It reached 3,187 retail .text starts (+2) and 678,975 equal bytes (−68 versus the 679,043 baseline). It fails the equal-byte gate alone. The corrected uniform version has object evidence and has not undergone a full link or two clean builds as part of this delegated phase. Its full-image results are not inferred from the intermediate build.

The finite sidebar sweep had begun before the station checkpoint and has exited. No private CL.EXE or LINK.EXE remained. No shared source, caches or tools were modified. Compiler outputs and fixtures remain in the assigned temp workspace. The deliverable contains source and text diagnostics only.
