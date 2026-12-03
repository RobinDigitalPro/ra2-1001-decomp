# Reproduction

Use the job's pinned source f1ea667bbd88221d5270f2115ed1e669beda19e1. Apply each cumulative change.diff independently. Use the existing VC6 compiler profile, station smoke harness, original-resource mode and verify option. Point RA2_VC6, RA2_GAME_EXE, RA2_UASM and RA2_CAPSTONE at the locally provisioned tools and input. The image is read as data.

For each clean build create a separate source tree and an empty output tree. Run the repository's tools/game_build/build_game.py build --station-smoke --verify --jobs 5 --res original. Check the log for zero cached units, compare SHA-256 across builds, run the independent 17,891-claim verifier, compare classifications by retail RVA, then compare the whole-file equal-byte total and all five section-start counts. An object-level or direct-link success alone is a diagnostic.

Queue calibration compares every claimed function in the TU to the incoming verified object, first by body then by relocation position and type. Validate the final image independently to catch target or ownership differences. The paired source experiments, exact inputs and first changed instructions are recorded in TRIALS.md and MAP8.md.
