# GAME.EXE 1.001 hybrid verification

H1 reproduced the full 4,387,088-byte reference in two clean builds. 4,325,311 bytes (98.592%) came from identified build contributions and 61,777 from the original. Every one of the 17,891 claim bodies matches at its target RVA. The raw output of LINK placed 17,891 starts there and already matched 5,330 complete bodies before reference-coordinate relocation, data placement and donor fill.

Strict H0 (public /ORDER and untouched objects) failed with LINK exit 1120. H0 has no native PE. Its verified hybrid is a coordinate-based reconstruction from the emitted objects with zero ordering edits. It uses the canonical build's symbol and data evidence; it does not demonstrate a successful zero-edit native link. The forced diagnostic and canonical-repair controls show what the public-only order list can actually place.

See NUMBERS.md for the linker ablations, HYBRID_INVENTORY.md for provenance, and hybrid_inventory.json for exact file intervals. object_edits.json identifies edits by input. change.diff adds a separate replay mode against commit 07536815cafb97f0c2772d7eb2ad590e50fad862. The hybrid files and all reconstructed payload streams remain private. Neither executable was run.
