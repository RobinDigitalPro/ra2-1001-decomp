# Red Alert 2 1.001: a readable, byte-matching C++ reconstruction

This project reconstructs the source code of **Command & Conquer: Red Alert 2, GAME.EXE 1.001** as readable C++ (plus the original's hand-written assembly modules). The source compiles back to the same machine code with Microsoft Visual C++ 6.0 (code generator `c2.dll` 12.00.8168, `/O2 /Ob2 /Gr /GR /DNDEBUG /Gy`).

**No game data and no executable are included.** You need your own legally owned copy of Red Alert 2 for any comparison or later build.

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
| Complete GAME.EXE built from this repository | 17,891 functions byte-identical at their original address in the linked image; 99.6% of the whole file identical to the original from this repository alone with our own resources, 99.92% with your own original resources (all but 3,387 bytes of data), every other one proven equivalent; startup table and imports equal to the original |

- A function counts as **matched** only when every byte outside relocations equals the original and every relocation is bound to the right target.
- **NEAR_EQUAL** functions differ only in register choice, instruction order or encoding. They are listed separately and do not count as matched.

## All source, finished and unfinished

The repository contains all our source, including functions that are **not byte-identical yet**. Only the functions listed in `metadata/level2_functions.json` are verified matches; everything else is work in progress. See `docs/WORK_IN_PROGRESS.md`.

## Layout

- `src/m85/`: the main C++ tree. It is adapted from mischa85/RedAlert2 (RA2 1.006) and reworked function by function to 1.001; their README and licence are kept there.
- `src/ra2/`: our own translation units for code not covered by that tree. `src/ra2/unnamed/TU_<address>.cpp` holds units whose original file name is unknown.
- `src/m85/src/asm/`: the original assembly modules, reassembled byte-identically with UASM.
- `src/recovered/` and `src/platform/`: an earlier, separate level-1 behavioural recovery (bounded, tested paths) and its test runtime. Not part of the readable byte-matching source.
- `metadata/level2_functions.json`: every claim (RVA, mangled symbol, translation unit).
- `metadata/level2_symbols.json`: the bound symbol map (symbol to original address, with evidence).
- `tools/`: our level-2 matching and checking tools (see `tools/README.md`).
- `docs/`:
  - `GUIDE.md`: the matching guide with the VC6 rules we use;
  - `compare/`: annotated comparisons of our code against community solutions;
  - `lessons/`: method studies;
  - `LINKCHECK_*.md`: the whole-executable link check;
  - `REMATCH.md` and `DEFERRED_TO_END.md`: open quality and end-phase items;
  - `SOURCES_CREDITS.md`: every source used.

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

    copy tools/game_build/build_config.example.json to tools/game_build/build_config.json and set your toolchain paths
    python -I tools/game_build/build_game.py build

The result is `out/GAME.EXE` with a receipt (`out/receipt.json`). Never commit or share `out/`. The build never runs the image.

**Resources.** The build chooses its resources with `--res` (or `resources` in the config file):

- `auto` (default): if you configure your own GAME.EXE 1.001 and its sha256 matches, the build takes the original resources
  from it (dialogs, icons, cursor, menu and version information). Otherwise it uses ours.
- `own`: our own resource script `src/res/ra2_1001.rc`, with the same layout and function as the original. The icons and cursor
  are our own drawings. The texts are our own playful versions of the original labels, for example "OK-ish" and "Nah, Nope.".
- `original`: always the resources of your GAME.EXE; the build stops with a clear message when none is configured.

The build prints which resources it used. Resources taken from your GAME.EXE stay inside `out/`.

**Verify.** With your GAME.EXE, `python -I tools/game_build/build_game.py build --verify --game-exe <path>` compares the result
with it. On 2026-12-02, 17,735 of 17,888 claimed functions were byte-identical in the linked image with either resource mode.
152 more were proven equivalent, and one differs only in an explained repack operand address. With the original resources, the resource section and the debug record are identical
as well. The remaining differences are layout only: section sizes, addresses, the import order and the checksum.

Details, options and measured times: `docs/BUILD.md`.

Red Alert 2 is a trademark of Electronic Arts. This is an unofficial, non-commercial preservation and research project.
