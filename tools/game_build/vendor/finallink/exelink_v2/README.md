# P9 whole-image link check, iteration 2

The tool measures placements in a private diagnostic PE built with the VC6 linker. Source functions are compiled afresh. Synthetic contributions reserve uncovered intervals in the ordered text section. External references without definitions receive placeholders. Use the map and the analysis results for source recovery. The image is unsuitable for gameplay tests.

## Reproduce

Requirements are PowerShell, Python 3.10 or later, the verified project tree with its two level-2 metadata files, the retained function map, the baseline image, VC6, and the supplied UASM 2.57r executable. Use a fresh writable build directory. Existing toolchains and game sources are inputs.

```powershell
$kit = 'D:\NetworkShare\AIWorkstation\execution\ra2_recovery\kit'
$python = 'C:\Users\robin\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe'
.\run.ps1 -Project $project -Uasm $uasm -Build $freshBuild -Vc6 "$kit/vc6" `
    -Original "$kit/orig/GAME.EXE" -FunctionMap "$kit/meta/function_map.json" -Python $python
```

Set `$project` to the extracted root containing `src` and `metadata`, `$uasm` to the supplied assembler, and `$freshBuild` to the new private build directory. For this job, the server verified the six input files against its manifest. The published artifacts contain no game image, compiled objects or source tree.

## Read the output

- `compile/objects.json` lists each translation unit, object path, diagnostics and return code. Assembly uses `-q -coff -Zg -X` and per-PROC section splitting. The driver requires compilation success before linking.
- `link/plan.json` records each claim and ordered slot. `link/link.rsp` and `link/link.log` contain the actual invocation and diagnostics. `link/link_result.json` records the options and return code. `link/stub.map` and `link/stub.exe` are private build artifacts.
- `map/mapcheck.json` preserves the order and identity of the submitted claims. A placed claim needs its own map address and expected provider. An exact RVA measures placement under the supplied order. A verified masked byte extent can still contain unresolved relocation targets.
- `verify_map.py` independently reconstructs each attributed address from the segment offset in the MAP and the corresponding PE section RVA. It checks all attributed addresses, signed deltas and input indices.
- `map/repeated_claims.json` lists full-size matching compiled emissions for symbols claimed twice by one TU, neighboring claims, known relocation-target conflicts, and directly observed calls from byte-checked singleton caller sections. Identical emission bytes or nearby claims alone cannot establish the ownership of a retail copy.
- `map/layout_analysis.md` identifies each measured change of displacement, unresolved starts and candidate gaps. It distinguishes byte-level matches from the weaker evidence of size, name and source order.

The upstream reference is gibbo101/ra2-decomp, commit 308c005. Its MIT notice is included in LICENSE. The file-level review and the provenance of the assembler are in ../REVIEW.md.

To stage supplied inputs, run prepare_inputs.py with --source-zip, --uasm and a fresh --destination. Pass the resulting project directory and uasm64.exe to run.ps1 with -Project and -Uasm. Supply a fresh directory with -Build. The link directory contains retired_copies.json and per_object_pins.json. The map directory contains the placement and repeated-claim evidence.
