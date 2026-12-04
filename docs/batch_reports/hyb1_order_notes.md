# Native ordered link measurements

On each of two empty output directories A and B, compile the pinned commit `07536815cafb97f0c2772d7eb2ad590e50fad862` with the station's licensed VC6, UASM and Windows Python. Put the two supplemental files `hybrid_order.py` and `hybrid_crt_groups.json` in `tools/game_build` in the reproduction checkout. From its root with the approved tool paths configured, run the commands below. Each relink creates its own mode directory under the build root. The H0raw diagnostic intentionally returns LINK exit 1120 on this pin.

```powershell
$env:RA2_VC6 = '<licensed VC6 folder with VC98 and COMMON>'
$env:RA2_UASM = '<path to uasm64.exe 2.57r>'
$env:RA2_CAPSTONE = '<folder containing capstone 5.0.6>'
$env:RA2_GAME_EXE = '<local verified GAME.EXE 1.001>'
foreach ($buildName in @('A', 'B')) {
    python -I tools/game_build/build_game.py build --out $buildName --jobs 6 --res own --station-smoke
    if ($LASTEXITCODE -ne 0) { throw 'Clean build failed' }
    foreach ($mode in @('H1final', 'H0', 'H0forced', 'H0raw')) {
        python -I tools/game_build/hybrid_order.py --repo . --build "$buildName/build" --vc6 $env:RA2_VC6 --mode $mode
        if ($mode -eq 'H0raw' -and $LASTEXITCODE -eq 1120) { continue }
        if ($LASTEXITCODE -ne 0) { throw "Relink failed for $mode" }
    }
}
```

The pinned build used `R:\vc6\VC98\BIN\CL.EXE`. Its SHA-256 was `d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c`. Both adjacent and distributed MSPDB60.DLL copies hashed to `7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c`. Both logs recorded a fresh smoke.cpp compile before pool output. Station-smoke checks that the produced COFF machine field is i386. Each clean build compiled all 543 TUs, reused zero cached objects, generated 109 own resource leaves, and recorded game_exe_read_by_build=false. All 543 raw object pairs and all 543 final prepared object pairs differ solely in the four-byte COFF build timestamp. A/B match byte-for-byte at the resulting native debug image, linker map and postlink image.

## Interpreting H0

H0raw passes the untouched CL and UASM outputs to LINK, retaining the pinned response file's support inputs and adding only /ORDER. LINK reports 143 LNK2005 diagnostics, four LNK2001 for the same missing Session member name, then LNK1120. This gives no usable image or start count. H0forced retains identical source-owned objects and adds /FORCE as an explicit diagnostic. A and B produce 37 exact starts, 17,854 shifted, and 263,893 equal file-offset bytes after patches. The result carries LNK4088 and remains diagnostic. H0 additionally applies the standard C++ correctness repairs of the pinned build, keeps unsplit assembly, and obtains a normal error-free link with 37 exact starts, 17,854 shifted and 366,179 equal file-offset bytes. Neither successful comparator is the strict no-edits H0 result.

## Link edits

- 106 unique non-ASM translation-unit objects differ between compiler output and the pinned pre-order build's standard prepared objects. These repairs include 139 duplicate data-cell definition localizations across 70 TUs, 61 wrong pick-any providers across 34 TUs, one new Session.TournamentState public name, and nine fold aliases retiring ten definitions across seven TUs. Some edits share a TU. The independent support alias object with 26 table entries remains in every native response file.
- H1final promotes 3,964 private COMDAT keys across 356 objects. Two of three identically named public pick-any DebugString bodies also need unique keys for LINK to select all claims. Original intra-object relocation symbol indices remain valid.
- Twelve assembly TUs yield 59 individually orderable source PROC fragments. The thirteenth assembly source, fastmathtab.asm, supplies tables and has no claimed PROC. Relative to the standard split representation, nine first/interior fragments need changed power-of-two alignments. Twenty-seven winasm sections move into the later .text$yy subsection, following ordinary CRT code and imports. Two unclaimed C++ bodies of 48 and 64 bytes move after winasm into .text$zz. This places every source claim at the retail start without synthetic filler, library edits or original-byte reads for placement.
- 333 CRT subsection headers and their 333 matching COFF section-symbol names change to regroup 13,712 bytes (3,428 pointer slots). This affects initialization ordering separately from code-start placement. H1keys to H1 holds the private-key and ASM edits fixed and isolates the CRT change.
- H1final's ordered response contains 17,891 distinct accepted claims. LINK exits zero without warnings, and the MAP records all 17,891 at the retail RVAs. Both clean postlink files equal retail at 3,673,925 of 4,387,088 file offsets. The source/original inventory applies to the ensuing hybrid assembly. Ordinary byte equality here also counts incidental equal bytes.

The TSV lists every final retail and native linked RVA. JSON edit evidence contains names, section and symbol indices, hashes, sizes and canonical repair manifest entries. The edit evidence and measurements contain no binary payloads. The live images stay under the private temp/A and temp/B job directories.
