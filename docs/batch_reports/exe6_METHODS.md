# Round 5 verification

Start from commit `8fdf49980f86cb7a6260e26ce6c4ebdc3a14e47a`. Apply just the cumulative patch from the selected state. Use the pinned VC6 toolchain and the repository's `tools/game_build/build_game.py build --station-smoke --verify --jobs 4 --res original` with the original input provided locally. The DLL next to the invoked CL is checked against COMMON/MSDEV98/BIN, and an i386 smoke object is checked before compiling the game. Compare clean builds in separate checkouts, including different physical path lengths for the debug change.

For each candidate, compare identical byte positions, virtual section sizes, and the number of named contributions at their original RVA in each section. Track local BSS offsets separately from absolute addresses. Check the COFF claims against W's function map and the original file, and compare linked classifications per RVA. Exact raw functions can still have misplaced runtime addresses. Inspect the map to identify which object supplied a symbol before changing its declaration. Changes to package paths or command order require relinking, even when the object files are identical.

Compare original and built data using section mappings and independently located symbols. For C++ initializers, compare instructions and named relocation targets before moving their symbol claims. Test each proposed owner change both locally and with the global per-section gates. Never run either image.

Distinguish identical empty function bodies using virtual slot, call convention and neighboring source declarations. For independent small layout changes, forecast which downstream addresses cross the target for each subset, then verify promising subsets with a private link. Forecasts alone cannot qualify a state.
