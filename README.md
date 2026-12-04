# Red Alert 2 1.001: a readable, byte-matching C++ reconstruction

This project reconstructs the source code of **Command & Conquer: Red Alert 2, GAME.EXE 1.001** as readable C++ (plus the original's hand-written assembly modules). The source compiles back to the same machine code with Microsoft Visual C++ 6.0 (code generator `c2.dll` 12.00.8168, `/O2 /Ob2 /Gr /GR /DNDEBUG /Gy`).

**No game data and no executable are included.** The authored-resource build works with the documented toolchain alone. Use your own legally owned 1.001 copy for original resources and direct image comparison.

## Baseline: an old 1.001 repack

Our target binary is the GAME.EXE of an **old repack of Red Alert 2 1.001**, not a clean retail install. That repack contains no-CD patches. We reconstruct the whole executable as it is, so those patches are reconstructed as well, clearly labelled as repack deltas (for example the disk checks `Get_Disk_ID`/`Force_Available` and `VolumeCheck`). The rest of the code is the 1.001 game code. A retail 1.001 GAME.EXE differs from ours only in those patched places.

## Status (2026-12-02)

| Measure | Value |
|---|---|
| Byte-identical functions (claims) | 17,891: every function of GAME.EXE |
| Share of `.text` compiled from our own source | 97.76 % |
| The rest of `.text` | identified VC6 library code and import thunks |
| Game logic not yet byte-identical | none |
| Functionally equivalent near misses (`metadata/level2_near_equal.json`) | none |
| Matched with a documented repack patch (`metadata/level2_repack_patches.json`) | 5 |
| Identical empty bodies placed by source order (`metadata/level2_order_placed.json`) | 28 |
| Complete GAME.EXE built from this repository | **byte-identical to the original 1.001 GAME.EXE (same SHA-256)** when built with your own original resources; with our own resources only the content of our own texts and art differs (same size and placement) and therefore the header checksum |

- A function counts as **matched** only when every byte outside relocations equals the original and every relocation is bound to the right target.
- **NEAR_EQUAL** functions differ only in register choice, instruction order or encoding. They are listed separately and do not count as matched.

## All source, finished and unfinished

The repository contains all our source, including functions that are **not byte-identical yet**. Only the functions listed in `metadata/level2_functions.json` are verified matches; everything else is work in progress.

## Layout

- `src/m85/` holds files from mischa85/RedAlert2 at commit `0132d217210700383427f6953722ca6cd133f8a1`. Its README and licence preserve the attribution for the adopted code.
- `src/game/` holds our 1.001 source, including modified upstream code. Start with the named module for the feature you want to inspect. A derivation note identifies the original upstream file in adapted sources.
- `src/game/include/` contains project headers. `src/game/unnamed/` groups units whose original names are unknown. The address in a filename identifies an entry point.
- `src/game/data/` contains the retail data definitions and the labelled assembly fallback. `src/game/res/` contains the resource script, project-authored strings and the resource manifest.
- `src/game/asm/` holds the assembly modules.
- Two source files cover each of 28 modules. For example, `super.cpp` uses the game headers and `super_extended.cpp` uses the reconstructed declarations in `src/game/include/reconstructed/`. Open the path in a claim to find its definition. The header comment in each file identifies its companion and lists its claims.
- `metadata/level2_functions.json` maps each verified entry point and symbol to its source. `metadata/link/` holds the placement and link tables.
- `tools/game_build/build_game.py` builds and verifies the image. See `docs/BUILD.md` for the toolchain and resource options, and `docs/SOURCES_CREDITS.md` for source provenance.

## Licence

GPL-3.0-or-later (see `LICENSE.md`), including the additional terms Electronic Arts attached to its released Command & Conquer source code. Parts adopted from other projects keep their licence headers and are credited in `docs/SOURCES_CREDITS.md`.

## Credits

This work stands on the shoulders of the community. Thank you to:

- **mischa85/RedAlert2** (RA2 1.006), the base of `src/m85`;
- **gibbo101/ra2-decomp** (Yuri's Revenge 1.001), many function bodies and techniques;
- **meastes/redalert2-decomp** (RA2 1.006), function forms and VC6 matching notes;
- **OpenTS-Developers/TibSun**, **Vinifera-Developers/TSpp**, **r-melvin/gagarin**;
- **Electronic Arts**, for releasing the C&C, Red Alert and Renegade sources.

Reference-only projects (logic, never code): OpenRA, VERA20K and omarelarab/ra2-engine. Details are in `docs/SOURCES_CREDITS.md`.

## Building from source

You can build the complete GAME.EXE from this repository with your own licensed Visual C++ 6.0 (code generator `c2.dll`
12.00.8168), UASM 2.57r and Python 3.9 or later. A copy of the game is not needed to build.

Configure your toolchain paths as described in [Build configuration](docs/BUILD.md#configure).

    python -I tools/game_build/build_game.py build

The result is `out/GAME.EXE` with a receipt (`out/receipt.json`). Never commit or share `out/`. The build never runs the image.

**Resources.** The build chooses its resources with `--res` (or `resources` in the config file):

- `auto` (default): if you configure your own GAME.EXE 1.001 and its sha256 matches, the build takes the original resources
  from it (dialogs, icons, cursor, menu and version information). Otherwise it uses ours.
- `own`: our own resource script `src/game/res/ra2_1001.rc`, with the same layout and function as the original. The icons and cursor
  are our own drawings. The texts are our own playful versions of the original labels, for example "OK-ish" and "Nah, Nope.".
- `original`: always the resources of your GAME.EXE; the build stops with a clear message when none is configured.

The build prints which resources it used. Resources taken from your GAME.EXE stay inside `out/`.

**Verify.** With your GAME.EXE, `python -I tools/game_build/build_game.py build --res original --verify --game-exe <path>`
builds an executable that is byte-identical to the original 1.001 GAME.EXE: SHA-256
`7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e`, 4,387,088 bytes. Nothing is copied from your file except
the resources you choose to take from it; the header checksum comes out of the build itself. All 17,891 functions and the whole
code section come from source. 358 bytes of data (116 small records with no proven source owner and no direct reference) are
kept as labelled assembly data in `src/game/data/retail_residual_data.asm`; see `docs/BUILD.md`. With our own
resources only the content of our texts and art differs, plus the checksum over it.

Details, options and measured times: `docs/BUILD.md`.

Red Alert 2 is a trademark of Electronic Arts. This is an unofficial, non-commercial preservation and research project.
