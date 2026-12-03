# Reproduction and measurement

Use the pinned source commit and apply one cumulative change.diff. Use the same hash-checked VC6 kit, assembler, reference executable, original-resource configuration and canonical source path view as the round 3 baseline. For each of two new output directories run the repository's tools/game_build/build_game.py build --station-smoke --verify --jobs 4 --res original. The smoke check verifies the adjacent compiler DLL and new i386 object before the pool runs. Compare image SHA-256. Run the independent round verifier verify_claims.py for each build with its repository, authorized reference W, private retail image, VC6 root and a fresh receipt directory.

Run tools/measure.py with the exediff tool directory, built repository and authorized reference image as arguments. The script compares whole-file bytes and counts unique retail contribution starts whose unique mapped peers have the same RVA. Unassigned intervals are excluded from the owner count. Compare imgcheck statuses by RVA, in addition to the aggregate. Compare per-section counts against the preceding accepted state. A private re-link screens expensive import-order hypotheses before clean builds.

The baseline and each state carry a full text_unpaired ledger and signed text_kinds byte balance. Section-relative offset, absolute RVA, file offset and raw equality are distinct measures.

## Import order and debug directory

Use tools/import_order.py with the desired order, supplied order and observed order as three JSON mappings from DLL name to import names. Include ordinal imports in the same list. Validate per-DLL sequence, global DLL sequence and the actual RVA of each import and terminator independently on the clean linked images. Source-controlled /INCLUDE settings are part of the cumulative state patch.

In an isolated link on the same VC6 kit, /DEBUG /DEBUGTYPE:CV /PDB:NONE produced three debug records at .rdata+0x600. REBASE -b 0x400000 -a -x symbols tsun.exe produced a separate .dbg and reduced the PE directory to one MISC record at that RVA. Omitting -a preserved the FPO record, leaving two entries. REBASE returned zero and printed an ambiguous diagnostic in both cases. Read back the PE directory, overlay extent and actual generated symbol file. The LINK/REBASE experiment used disposable files and did not execute any generated image.
