# Link check (level2_build_exe.py, tools4 2026-12-01)

## Standard link check (P, after an integration's full check)

One command since tools7 (2026-12-02); it runs exactly the four commands below (plain link with --compare-receipt to the previous
canonical receipt, vtgap, twinfold, folded link) and prints one summary line; it refuses to start on a live lock:

    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_linkstd.py --expect-exact <N> --vote

`--vote` adds the one-body-guard claim-move vote (level2_twinfold --vote). imgcheck classes since tools7: equivalent_end_member
(proven end pointer + member offset) and equivalent_negative_index (`[i*scale + S-k]`) are equivalent classes like the others;
`LEVEL2_IMGCHECK_RULES=pre-tools7` restores the old classification.

Since tools6 (2026-12-02) the standard is a plain link, then the fold table regenerated from it, then the link with the three
link steps (twin folding, dead pickfix copies dropped, reach through the linker's kept COMDAT) compared with the plain receipt:

    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_build_exe.py build --root D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck --tag linkcheck --no-keep --compare-receipt <previous canonical receipt copy>
    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_link\scripts\vtgap.py "D:\OneDrive - RDI\Coding\RedAlert2\metadata" D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck\build\linkcheck\objects <tmp>\vtgap.json --alias D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck\work\tools\link_aliases.json
    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_twinfold.py D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck\build\linkcheck --vtgap <tmp>\vtgap.json --out D:\CodexTemp\RedAlert2Temp\tools\level2_link\link_folds.json --md <tmp>\folds.md
    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_build_exe.py build --root D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck --tag linkcheck --no-keep --fold D:\CodexTemp\RedAlert2Temp\tools\level2_link\link_folds.json --pickfix-drop --reach-comdat kept --compare-receipt <plain receipt copy>

Review folds.md (rows and refusals) before the second link; finallink re-proves every fold row at every link (bytes, addends,
targets, one-body guard) and refuses a stale row (receipt `fold.refused`). `--expect-exact N` exits 5 when imgcheck exact != N.
First measured 2026-12-02 (report check_2026-12-02T112114Z): plain 17,702 exact; with the steps 17,708 exact, 43 folds,
68 pickfix copies dropped, no_retail_address 374, image 4,407,568 bytes, crt unchanged.

The plain link alone (old standard):

    python -I D:\CodexTemp\RedAlert2Temp\tools\level2_build_exe.py build --root D:\CodexTemp\RedAlert2Temp\build\level2_linkcheck --tag linkcheck --no-keep

Unchanged by tools4: tree P, metadata P/metadata, newest full report in W/analysis/level2/reports, objects of W/build/level2.
Pass: exit 0 (the tool already stops on LINK rc != 0, LNK2001, LNK2005 or a manifest-guard problem), and in out/receipt.json
`imgcheck.mismatch_unexplained == []`, `images_left == []`, `manifest_cache_guard.after_manifest == []`.
`--audit-cache <twin-audit build dir>` is safe again: repack_nocd.asm can no longer enter the manifest (see below).

## Link check for agents (paragraph for the briefs)

> **Full check of your scratch tree (tools5, 2026-12-02; chk.py copies are retired).**
>
>     python -I D:\CodexTemp\RedAlert2Temp\tools\level2_check.py --tree <your scratch tree> --meta <your scratch metadata> --out <your agent dir>\chk
>
> Objects go to `<out>\obj`; W/build/level2 is never touched. Count EVERY verdict row (symbol_missing / compile_failed carry no
> "tu"). A run refused with "live lock" means another check uses that objects folder: wait. "stale lock" means a crashed run:
> make sure nothing runs, then rerun with `--clear-stale-lock`. Compare scratch links with the canonical one by imgcheck counts
> and claim results, never by final sha256 (a tree in another folder reorders VC6's template RTTI COMDATs).
>
> **Link check of your batch.** After your full check of your own scratch tree (a full check, not a TU subset: the snapshot
> takes the objects of the report, every other TU is recompiled), run once, sequentially, with your own root (no spaces):
>
>     python -I D:\CodexTemp\RedAlert2Temp\tools\level2_build_exe.py build --root <your agent dir>\linkcheck --tag <batch>
>         --tree <your scratch tree> --meta <your scratch metadata folder> --report <your full check report> --no-keep
>
> `--meta` is the folder holding your level2_functions / symbols / near_equal / library / import_thunks / repack_patches json
> (claim moves applied); omit it only when your batch leaves P/metadata unchanged. A report outside W/analysis/level2/reports is
> read as a scratch report: its objects come from `<report dir>\obj` (level2_check `--out DIR`) or `<report dir>` (chk.py);
> `--check-objects DIR` names another folder. Do not patch a copy of the tool for this any more.
> Pass: exit 0, receipt (`<root>\out\receipt.json`) `check.scratch == true`, `imgcheck.mismatch_unexplained == []`,
> `images_left == []`, `manifest_cache_guard.after_manifest == []`; report LINK rc, LNK2001 / LNK2005 counts, imgcheck exact and
> the receipt path and the receipt's `crt` line (startup table vs retail: present / missing / extra). `--no-keep` is mandatory for agents: no image stays on disk, and no image is ever run. Keep `--root` your own:
> a warm root reuses its tree_cc cache (about 1 min), a cold root recompiles every TU your report does not cover.
> Do not start it while a full check is writing W/build/level2 (or your own check folder): the tool now stops early when an asm
> object no longer matches the report. Run your check at least one second after your last source edit (the manifest trusts a
> report only for files older than its whole-second utc; otherwise that TU is recompiled, which is still correct but slower).

Measured (tools4, report check_2026-12-01T220521Z, nothing else running): cold root 71 s (manifest 31 s, 45 TUs compiled),
warm 55-58 s (manifest 21-23 s, link 22-23 s, imgcheck 6 s, reach 3-4 s).

## What tools4 changed

- `--meta DIR` (default P/metadata) for the tool itself and, as FL_META, for the staged finallink / imgcheck / level2_reach.
- `--report` outside W/analysis/level2/reports: finallink runs through a generated `tool/fl_scratch.py` (REPORTS / CHECKOBJ of
  the scratch check; finallink.py itself unchanged); manifest `--ref-root` defaults to `--tree`. `--check-objects`, `--ref-root`
  override. The snapshot still verifies every object sha256 against the report.
- `--skip-snapshot` re-snapshots when build/objects.json was made from another report.
- The build stops after the snapshot when an .asm TU has no verified check object (before: LNK2001 x50 after minutes).
- repack_nocd.asm (assembled by the tool in step 2b) is excluded from the manifest (`work/tools/link_exclude_build.json`).
- Manifest cache guard: before the manifest, poisoned build/tree_cc/cache.json entries (excluded / link-step TU, .asm TU, TU not in
  the tree, missing or sha-mismatched object) are dropped after a backup; after the manifest, a link-step / excluded TU, a TU listed
  twice or an .asm unit not from the check stops the build before LINK and drops that cache entry.
