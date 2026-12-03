# Static reproduction method

Use revision fb8e650e4e54fffcd30ee30f03281fbda4045687 and the shipped VC6 toolchain. Verify the copy of MSPDB60.DLL beside CL.EXE and compile a fresh i386 smoke object. Test each family against the cumulative accepted source. A source change can preserve the local bytes while changing selected definitions or data order at link time. Compare all raw claims and conflicts, linked classifications by RVA, start counts by section and whole-file SHA-256. Require two independently compiled empty-cache builds for each promoted state.

Replay a cumulative patch on a clean copy of the pin, then run python -I tools/game_build/build_game.py build --station-smoke --verify --jobs 5 --res original with the licensed local toolchain and canonical resource input. Use a fresh checkout for each clean run. Each candidate directory records the deepest test actually reached.
