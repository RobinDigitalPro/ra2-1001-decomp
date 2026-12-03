# Verification method

The baseline is a detached checkout of 9b9dc81de559f034786e2a0eea9d8d83b84254ea. A clean rebuild compiled 547 translation units with zero cached objects. The resulting SHA-256 matches the canonical integrated round-14 image. The raw verifier read the exact compiler objects identified by the build receipts. The linked verifier compared individual RVAs. Both images were inspected as files.

The module plan was recomputed against that replay. The documented address gains in FAMILY_SCREEN are estimates for preserving spans and reordering definitions. A source change can also alter caller code, CRT order and data contributions. Whole-image counts determine acceptance.

For each family we recorded its current supplier and source order. Isolated COFF comparisons checked symbol presence, size, bytes outside relocations, relocation positions and targets where available. A concrete missing or changed claim ends that family. A locally successful probe proceeds to a linked screen against the latest accepted state. Rejected patches never become subsequent parents. Independently prepared patches are cumulative in each delivered state.

The final build gate counts distinct paired starts by section, checks all 17,891 raw claims and their conflicts, compares every linked function classification with its parent and audits the object edits. The audit resolves sequential object filenames to their source translation units before comparing edit rows. This distinguishes build-order renumbering from new edits. An accepted state additionally requires two builds from empty object caches with the same image hash. Equal file bytes are diagnostic.

To replay a state, check out the pin above, apply its change.diff, and run tools/game_build/build_game.py build --station-smoke --verify --jobs 5 --res original with the canonical private VC6, assembler and reference-image inputs. Each independent replay needs a fresh output directory. make_module_plan.py documents its input switches in MODULE_PLAN.md. rank_families.py reads the resulting module_plan.json.
