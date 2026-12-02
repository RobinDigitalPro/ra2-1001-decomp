# Method

Use the supplied P as the baseline, the pinned headers, and VC6 12.00.8168. Verify CL.EXE, C1XX.DLL, C2.DLL and the adjacent MSPDB60.DLL against the kit. Confirm a fresh i386 smoke object before building the two sources. COMPILE_COMMAND.txt records the paths and switches. The compiler uses the kit VC98/INCLUDE and VC98/ATL/INCLUDE directories.

Review the corresponding gibbo101 source at e2e29f90183a608c04dbc6a2911e304f61110641 and meastes source at 228048368ef96ed0aca943d2dbd3d45c2d6f65a8. Test localized substitutions, combine successful changes, then rebuild and compare the entire translation unit. Pair executable sections by function symbol. Compare all raw bytes, relocation offsets, COFF types and targets. Compare private branch labels by owning function and destination offset. Check the external symbol sets of both edited translation units and the data payloads separately.
