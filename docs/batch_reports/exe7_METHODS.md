# Round 6 methods

Compile each _logic.cpp source form with the pinned VC6 compiler after the i386 smoke test. Sort procedure symbols by COFF section number. Compare each symbol's raw section and every relocation by offset, kind and target name. A correct order and unchanged function bodies justify an independent full-tree build. They do not predict the final selected copies of other COMDATs.

For resources, traverse all named and numeric IMAGE_RESOURCE_DIRECTORY entries in both images. Check each leaf path, payload position relative to its section, size, code page, reserved field and payload hash. In private memory, subtract the section RVA from each IMAGE_RESOURCE_DATA_ENTRY address and compare the entire raw sections including directory metadata and padding.

Validation used the repository game_build station smoke, clean build with --verify --jobs 4 --res original, the pinned Level 2 checker on the SHA-verified linked-input objects, and per-RVA imgcheck comparisons. Original resources were confined to private build folders. In each of two fresh clones per state, compare SHA-256 of out/GAME.EXE. Run check_resources.py BUILD_EXE RETAIL_EXE for the normalized resource comparison. These commands require the project's original private input kit.
