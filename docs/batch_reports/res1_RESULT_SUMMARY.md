# RESULT SUMMARY - res1: own resources, equal in size and function (2026-12-02)

## Outcome

- There is now an own resource source that compiles with the portable VC6 `RC.EXE` to a .res matching retail leaf for leaf.
- All 109 of 109 leaves have the same type, id, language and byte size: 80,390 bytes in total, and the .res file itself is
  83,976 bytes, as retail.
- Every byte outside the text and pixel payloads is identical to retail.
- After VC6 LINK, the `.rsrc` section is 86,064 bytes like retail and identical when rebased, except inside those payloads.
- All texts, palettes and pixels are our own. None of our 1,015 non-empty texts equals any retail text.
- A build from the repository therefore no longer needs GAME.EXE for its resources.

## Deliverables (res1/result/)

| path | what |
|---|---|
| res/ra2_1001.rc | the resource source: 96 dialogs (53 DIALOG, 43 DIALOGEX, 1,394 controls), menu 160, VERSIONINFO 1, ICON groups 93 / 160 / 161 / 162, CURSOR group 104 |
| res/ra2_1001_text.h | our own neutral texts as macros, each the retail UTF-16 length |
| res/art/*.ico, pointer.cur | our own generated artwork (5 files) |
| manifest.json | neutral manifest: per leaf type, id, lang, size and skeleton sha256, with no retail content |
| tools/res_lib.py | parsers (.res, PE resources, DIALOG / DIALOGEX, menu, version) and the functional skeleton / payload spans |
| tools/res_build.py | RC.EXE build in a temporary copy: `--res-dir`, `--out`, optional `--local-text` |
| tools/res_verify.py | per-leaf verification against GAME.EXE (`--game`) or against the manifest (`--manifest`); writes the manifest |
| tools/res_linkcheck.py | links a resource-only DLL with VC6 LINK and compares the rebased `.rsrc` with GAME.EXE |
| tools/res_make_art.py | deterministic artwork generator |
| tools/res_derive_rc.py | how the .rc was derived (structure only); `--labels-header` writes the local CSF-key header (D3) |
| VERIFY.md | results and the 109-row per-leaf table |
| DECISIONS.md | the kept fields with evidence, and borderline items B1-B3 with recommendations |
| LESSONS_LEARNED.md, PROPOSALS.md | lessons and proposals |

## How to use (after integration into P/src/res and W/tools)

```
python -I res_build.py  --res-dir P/src/res --out <build>/rsrc/own.res
python -I res_verify.py --res <build>/rsrc/own.res --manifest P/src/res/manifest.json      # no GAME.EXE needed
python -I res_verify.py --res <build>/rsrc/own.res --game P/RA2Original/GAME.EXE           # full check when available
python -I res_linkcheck.py --res <build>/rsrc/own.res --game GAME.EXE --work <build>/rsrc/linkcheck
```

## Not done / limits

- level2_build_exe.py still extracts the .res from GAME.EXE. Switching it is a W/tools change outside this brief
  (PROPOSALS 1).
- With the neutral texts the UI shows `MISSING:'...'` for the 906 CSF-label controls. This is borderline B2: the user
  decides whether the label keys may be committed. Meanwhile the local route restores them.
- The full GAME.EXE was not linked with the own .res. The resource-only DLL proves LINK / CVTRES acceptance and the section
  layout.
- Nothing was run, and nothing was written to P, W/tools, the repo or AIStation. Time used is about 75 minutes of the 180
  allowed.
