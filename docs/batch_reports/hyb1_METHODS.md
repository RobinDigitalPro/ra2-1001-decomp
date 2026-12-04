# Reproduce the hybrid verification

Start with Windows, the pinned checkout at 07536815cafb97f0c2772d7eb2ad590e50fad862, the station VC6 and UASM toolchains, the 1.001 reference with the SHA-256 in NUMBERS.md, the checker workspace and the matching analysis catalogue. Apply change.diff in a separate checkout with git apply. order_notes.md records the exact native setup, preflight hashes, independent build commands and object-edit controls.

For each of two empty build roots, run the clean build command in order_notes.md. Then run the command below once per build with absolute paths and a fresh private destination. Run from the checkout root. The checker workspace must contain the inputs used by the pinned level2_check.py. The analysis folder supplies functions_*.jsonl and level2/rtti_catalog.json.

```powershell
python tools/game_build/hybrid_replay.py --repo $repo --vc6 $env:RA2_VC6 --retail $env:RA2_GAME_EXE --checker $checker --analysis $analysis --build-output $cleanBuild --private-output $privateOut
python tools/game_build/hybrid_vendor_check.py --repo $repo --vc6 $env:RA2_VC6 --retail $env:RA2_GAME_EXE --links "$cleanBuild/build/H1final" --hybrid "$privateOut/H1/hybrid.private.exe" --private-work "$privateOut/vendor" --capstone $env:RA2_CAPSTONE
```

The replay creates its own H0raw and H1final subdirectories. Run the optional ablation commands in a separate build copy. The expected failing H0raw link is recorded before its object-based reconstruction. Compare inventory.json, native.json, verification.json and the private output hash between builds.

The claim gate authenticates each input object against its build receipt. In H1, entire matching native functions take precedence. Remaining code is placed using object sections, claim extents and relocation evidence. Some fixups use target coordinates inferred from matching instructions. Library members and source data are credited at identified locations. The compositor checks candidates against the reference, preserves explicit postlink fixtures and fills outstanding intervals from the original. This measures reconstructible bytes given reference layout and binding evidence. It does not predict an unknown executable from source alone.

Both vendored imgcheck runs report 17,891 exact claims and 155,658 same-address relocations. Its separate CRT/import diagnostics use the native link map, whose library contributions have different positions from those established by the compositor. Archive coverage is measured separately from named members and their relocations. Of 87,282 archive code bytes, 83,018 have a verified producer. All 370 import thunks were reproduced. Of 109 resource leaves, five match in full. Partial matches, directory records and padding bring generated resource bytes to 75,262.

The original contributes 81 postlink patch bytes, including 77 bytes in five claim bodies, four timestamp bytes and 272 bytes of debug overlay. See the machine-readable ledger for every half-open interval. Only verification metadata and the replay tools are published.
