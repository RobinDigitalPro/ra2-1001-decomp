# Building GAME.EXE 1.001 from this repository

This repository holds everything the build needs except the toolchain:

- the source (`src/`), including our own resource script (`src/game/res/`);
- the claim metadata (`metadata/`);
- the link tables and the facts the link steps need (`metadata/link/`);
- the build tool (`tools/game_build/`).

A copy of GAME.EXE is **not** needed to build. If you have your own GAME.EXE 1.001, the build can take its resources (dialogs,
icons, cursor, menu, version information) from it, and you can verify the result against it.

The build needs no MIX archives or installed game assets. Never commit `out/`: it holds the built executable and, with original resources, a
resource file derived from your GAME.EXE. The build never runs the image.

## Assembly data fallback

The 1.001 retail layout places 115 labelled assembly records (358 bytes) from the reconstruction's data inventory.
These source literals were transcribed from the personal reference image. Their offsets and values are known.
The original C++ declarations and the reachability of potential indirect reads remain unresolved. Record 117 is
generated separately by the existing COFF alignment rule. See `metadata/link/retail_residual_data.json` for the
record IDs and placement. Building with authored resources needs no reference image.

The default retail checksum is computed from the selected resources before the Westwood stamp and repack.
With original resources it reproduces the stored retail checksum. Authored resources change that sum to
`0x436f37`, leaving two differing checksum bytes in addition to the 14,850 resource-content bytes.

## Toolchain

You need your own copies of these tools. They are not included in the repository and must not be redistributed.

| Tool | Version | Needed for |
|---|---|---|
| Microsoft Visual C++ 6.0 Professional | code generator `c2.dll` **12.00.8168** (RTM). SP3 front ends are compatible; the `c2.dll` of SP4 or later is not. | compiling, LINK, LIB, CVTRES, RC |
| UASM | 2.57r (`uasm64.exe`, https://github.com/Terraspace/UASM/releases/tag/v2.57r) | the assembly modules, including the labelled residual data |
| Python | 3.9 or later, standard library only | the build tool |
| capstone (Python package) | 5.0.6 | optional; three rules of the verification |

`tools/game_build/toolchain.json` lists the sha256 of every required file: CL.EXE, C1.DLL, C1XX.DLL, C2.DLL, LINK.EXE, LIB.EXE,
CVTRES.EXE, MSPDB60.DLL, RC.EXE, RCDLL.DLL and the 20 libraries the link uses. The build stops when one of them differs.
`--no-toolchain-check` overrides the check, and the receipt records that. The VC6 header folders are compared as advisory digests.

The `vc6` folder must contain `VC98/` (BIN, INCLUDE, LIB, ATL/INCLUDE) and `COMMON/MSDEV98/BIN` (MSPDB60.DLL, RC.EXE) as on the
VC6 CD. The VC6 CD stores six standard headers under 8.3 names. Setup installs them as `algorithm`, `functional`, `stdexcept`,
`streambuf`, `strstream` and `exception`. A copy extracted without running setup needs those names added in `VC98/INCLUDE`.

## Configure

Create `tools/game_build/build_config.json` with your local paths, for example:

```json
{
 "vc6": "C:/toolchains/vc6",
 "uasm": "C:/toolchains/uasm-2.57r/uasm64.exe",
 "capstone": "C:/toolchains/capstone-5.0.6",
 "game_exe": "",
 "resources": "auto"
}
```

The local configuration file is not
committed. You can use environment variables instead; they override the file. `--res` and `--game-exe` on the command line
override both.

| Key | Environment variable | Meaning |
|---|---|---|
| `vc6` | `RA2_VC6` | folder holding `VC98/` and `COMMON/` |
| `uasm` | `RA2_UASM` | `uasm64.exe` |
| `capstone` | `RA2_CAPSTONE` | folder holding the `capstone` package (optional) |
| `game_exe` | `RA2_GAME_EXE` | your own GAME.EXE 1.001 (optional): original resources and the verification |
| `resources` | `RA2_RESOURCES` | `auto` (default), `own`, `original` or `none`; see "Resources" below |

Check the toolchain with `python -I tools/game_build/build_game.py toolchain`.

## Build

From the repository root:

    python -I tools/game_build/build_game.py build

The default layout is `retail`. Choose a mode according to the input you intend to use.

| Mode | Example after `build` | Input and output |
|---|---|---|
| Approved A + B | `--res own` | A prepares private order keys, assembly contributions and CRT subsections for VC6 LINK. B places compiler and library contributions, resolves operands, and constructs imports, resources and PE layout from the generated build and coordinate tables. A personal GAME.EXE is optional for verification. |
| A + B + C | `--fill-from-original --game-exe X:/personal/GAME.EXE --out X:/private/build` | Explicit opt-in checks the personal image SHA-256 and copies each remaining differing byte within the inventory. The receipt counts actual replacements per category. Choose an output folder outside the repository. |
| Legacy LINK | `--layout link --res own` | Reproduces the previous native LINK placement and its image postprocessing. Use this mode to compare older receipts. |

The result is `out/GAME.EXE`, plus `out/game.map` and `out/receipt.json`. The receipt holds the input hashes, the steps and their
timings, the resource mode and every link-step row. The build runs these steps:

1. **Resources: decide the mode.** The build prints the mode and the reason before it compiles, for example
   `resources: own (auto: GAME.EXE not configured)`. A configuration problem stops the build here, with exit code 3.
2. **Compile.** The build locates the project modules under `src/game/` and the unmodified upstream units under
   `src/m85/`. VC6 uses `-O2 -Ob2 -Gr -GR -DNDEBUG -Gy`. Each unit uses the header lookup and preprocessor definitions
   associated with its declaration set. Assembly modules use UASM with `-q -coff -Zg -X`. The build splits assembly
   procedures into sections before linking.
   `tools/game_build/source_layout.py` selects source files and their include directories. Each metadata key and linker rank identifies a physical file. Each file in a split module has its own compile command and object. For VC6, the build stages source and include paths
   and object filenames in a temporary R: view with the baseline spelling. VC6 can change COFF section order
   when a path changes. Edit the public source tree. The temporary view is regenerated from it. When staging the 56 split sources, the build removes the introductory module note through the first blank line. This preserves historical source positions for VC6.
   Objects are cached under `out/build/obj`, keyed by the flags, the toolchain and the hashes of each unit's include closure.
   `--clean` rebuilds everything. Use `--jobs N` for parallel compiles.
3. **Resources: build them** (see "Resources") into `out/build/rsrc/resources.res`. Every one of the 109 resource leaves must
   match `src/game/res/manifest.json`. The build prints which resources it used.
4. **Link.** A strict VC6 LINK of every object with LIBCMT, LIBCPMT, COMSUPP, OLDNAMES, the import libraries, UUID and DXGUID, and
   a generated `binkw32.lib`. The retail layout adds `/ORDER`. Both layouts use these steps:
   - one owner of `CELL_NONE` / `COORD_NONE`;
   - retired differing pick-any COMDAT copies;
   - the label, alias and twin-fold tables, with every fold re-proved;
   - the RTTI `??_R3` attribute dwords.
5. **Link steps on the image.** These are recorded in the receipt:
   - the Westwood build-stamp check;
   - the repack patch table: `--repack apply` (the default) gives the shipped repack; `--repack omit` gives the clean 1.001;
   - the split-symbols debug record: `--dbg-misc table|synth|omit` (see "Debug record");
   - the header TimeDateStamp: `--timestamp retail|link|0xHEX`;
   - the CheckSum: `--checksum pre-repack` (default), `link`, `compute`, `retail` or `zero`. The `compute` option uses the final bytes.

We measured these times on 2026-12-02, on 8 logical CPUs with 4 jobs:

| Run | Time | Steps |
|---|---|---|
| cold build | 72-88 s | compile about 45-69 s for 545 units, link about 17 s, resources and link steps about 1 s |
| warm build | 18-20 s | all objects cached |
| verification | about 9 s | |

Earlier native builds differed across folders. VC6 orders some RTTI COMDAT sections differently when the working-directory path
changes, and objects carry their compile time. The claim results are the same in every folder. Compare builds by the imgcheck
counts, not by sha256. (Two fresh clones at paths of the same length gave the same sha256.)

## Resources

`--res` (or `resources` in the config) takes one of these values:

| Mode | What is linked |
|---|---|
| `auto` (default) | Retail layout always uses `own`. Legacy LINK uses `original` when the configured image has the pinned hash and `own` otherwise. |
| `own` | our own resources: `src/game/res/ra2_1001.rc`, compiled with RC.EXE. Needs no GAME.EXE. |
| `original` | Both layouts compile the project RC script with local original text and image content, including the version strings. |
| `none` | Legacy LINK only. Omits the `.rsrc` section for diagnostics. |

**Original resources** use 1,015 text slots and local artwork from the SHA-256-verified personal image. RC compiles the authored script and LINK builds the directory, groups, records and alignment. The local input supplies the original wording, palettes and pixel planes needed for the original resource hash. Generated files live under the private output directory. With the verified 1.001 reference, all 109 leaves and all 90,112 raw section bytes match. Own mode preserves all resource IDs, lengths, structure and alignment. Its authored content differs in 11,550 text bytes and 3,300 artwork bytes.

**Our own resources** have the same layout and function as the original ones, with our own content:

- `src/game/res/ra2_1001.rc` keeps every functional fact: resource types, ids and language, every dialog and control id, class, style,
  extended style, help id, the geometry, the font slot, the control count and order, the menu ids and flags, and the fixed
  version numbers. The game code finds, creates and lays out its dialogs by these facts. The geometry is kept because the game
  draws its interface over these rectangles.
- Every caption, control, menu and version text comes from `src/game/res/ra2_1001_text.json`. The table is keyed by neutral slot ids
  (dialog id, control index, control id, menu id) and holds our own playful wording in the spirit of each slot, for example
  "OK-ish" or "Nah, Nope.". `tools/game_build/res_text.py` pads each text with spaces, or trims it, to the length of its slot, so
  every leaf keeps its original size. The version strings are our own neutral values.
- The icons and the cursor are drawn by formula by `tools/game_build/res_make_art.py`: our own pictures with the original image
  formats, sizes and cursor hotspot.
- The build writes the generated header and art into `out/build/rsrc/own_src/`, never into `src/game/res/`.
- Every leaf is checked against `src/game/res/manifest.json`: type, id, language, byte size and the sha256 of its functional skeleton.
  The manifest holds numbers only, no text or pixels.

Most dialog texts of the game are string-table label names that the game looks up in its language file when it shows a dialog.
Our texts are not label names, so with our own resources the game shows each of them as a missing label with our text. With
`original` resources the dialogs show the localised texts from your game files.

## Debug record

`--dbg-misc table` (the default) appends the 272-byte split-symbols record (IMAGE_DEBUG_MISC) that the original carries after its
sections, rebuilt from `metadata/link/pe_facts.json`. The table holds file-name facts only: data type 1, the name `tsun.dbg`, and
the 7-byte remnant `SUN.exe` that the original linker left at offset 21. No code, art or text content. `synth` writes the name
only (7 bytes differ from the original); `omit` leaves the record out.

## Reading the retail build receipt

Approved step A records the order argument, order-line count, edit counts and individual edits under `object_order`. Inspect the entries for private COMDAT keys, CRT subsection renames, assembly placement, common C++ entries, duplicate publics and deferred unclaimed contributions.

Approved step B records claim starts, code and data placement, header layout, and bytes written and changed under `retail_layout`. Coordinate-indexed operands are counted separately from operands resolved by symbol. The donor record identifies optional step C and its category counts. With a verified personal reference, `verify.category_comparison` records the size and actual difference count of every historical category plus the area outside that inventory.

## Verify against your GAME.EXE (optional)

    python -I tools/game_build/build_game.py build --verify --game-exe <path to your GAME.EXE>

You can also run `... verify --game-exe <path>` after a build. The verification runs these checks:

- it checks the GAME.EXE identity (sha256 `7fe00ee3...`, the 1.001 repack baseline);
- it re-derives the three fact tables in `metadata/link/` from your GAME.EXE and compares them;
- it compares the PE structure (`out/pe_compare.json`: header fields, sections, imports, resources, entry point, debug record,
  overlay);
- it checks the resources:
  - `original`: every leaf and the whole `.rsrc` section, rebased, are identical;
  - `own`: all 109 leaves have the same type, id, language, size and skeleton; every byte outside the text and pixel payloads is
    identical; every payload differs; and none of our texts equals an original text;
- it runs imgcheck on every claim in the final image (`out/imgcheck.json`). The claim criterion is byte-identical code with
  relocations masked and every operand resolving to the same symbol, wherever it is placed. The resources do not affect it.

In the legacy link layout with `--repack apply`, one byte mismatch is expected and explained: `Force_Available` addresses the linked link-step dword where
GAME.EXE has 0x00B11EE0. The verification fails on any other mismatch, on a fact-table difference and on a resource check that
fails.

Historical link-layout measurements on 2026-12-02 on fresh clones, with either resource mode: 17,735 of 17,888 claims exact, 152 proven equivalent, and the
one explained repack operand above. With `original` resources the `.rsrc` section and the debug record are byte-identical to the original. The remaining PE
differences are layout only: the CheckSum, the entry RVA (the same `_WinMainCRTStartup`), three size fields, the section sizes,
the import name order inside 12 of the 15 DLLs and the directory RVAs.

## Refresh the fact tables (maintainers)

    python -I tools/game_build/build_game.py tables --game-exe <GAME.EXE> --out <dir>

This writes `pe_facts.json`, `rtti_chd_retail.json` and `binkw32_import_hints.json`, which hold only numbers and names. The files under `tools/game_build/vendor/` come from the link pipeline. See `vendor/VENDORED.json` for their origins. Preserve local source-path and link-order changes when refreshing them.

The build checks the generated resource leaves against `src/game/res/manifest.json` before linking.

### Checking code after retail placement

The native LINK map describes the intermediate image. In retail layout the verifier generates a separate code map for the final image. It uses placed VC6 archive section origins and COFF public offsets, and the same named import-thunk placements as the composer. Aliases move with their native address and provider. The verifier then compares instructions, relocation targets and import names in the final file at those coordinates. The original LINK map remains available for review. The previous map paired native addresses with the composed image and misclassified correct library code.

For the unnamed XSurface module it restores the original relative spelling of two header includes in the temporary view. Section placement depends on the order in which VC6 emits sections, even when instruction bytes match.
