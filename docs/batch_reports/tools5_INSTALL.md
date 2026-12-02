# tools5 installation (Claude agent tools5, 2026-12-02)

Paths: W = D:\CodexTemp\RedAlert2Temp, R = W\analysis\level2\claude_agents\tools5\result\tools.  Nothing below touches P.
Install while no full check / link check runs (the new lock makes that visible afterwards).

## 0. Base check (the copies were made from these; if one differs, merge instead of copying)

| installed file | sha256 at tools5 start |
|---|---|
| W\tools\level2_check.py | dbbef2d62f0e1bebd43f25f867d91382a1d6b9ff1832670616772889e37f0751 |
| W\tools\level2_build_exe.py | bc626d132c923336a7d67bdf9e48dc0222846333f30102fd4e619900481f232c |
| W\analysis\level2\commands\sync_tmpl.py | 76f1bc7a04a531b33c12468e00bf4a5545bf7768c69e350585ab5513c6698b11 |
| W\tools\tests\test_level2_build_exe.py | 47e0dbb2a6514771f7b939661aa8cdf8b4fee9bb584264d4571999a9778230b3 |

Unchanged and only read: W\tools\level2_reach.py 47ff4852..., level2_datatwin_audit.py cdcaaa15..., level2_crtlist.py f524a392...,
level2_retailcrt.py 5b01a168..., level2_link\manifest.py 40bf25e0... (evidence\base_sha256.txt).

## 1. Backups (PowerShell)

    $W = 'D:\CodexTemp\RedAlert2Temp'
    Copy-Item "$W\tools\level2_check.py"                   "$W\tools\level2_check.py.bak_tools5"
    Copy-Item "$W\tools\level2_build_exe.py"               "$W\tools\level2_build_exe.py.bak_tools5"
    Copy-Item "$W\analysis\level2\commands\sync_tmpl.py"   "$W\analysis\level2\commands\sync_tmpl.py.bak_tools5"
    Copy-Item "$W\tools\tests\test_level2_build_exe.py"    "$W\tools\tests\test_level2_build_exe.py.bak_tools5"

## 2. Copy

    $R = "$W\analysis\level2\claude_agents\tools5\result\tools"
    Copy-Item "$R\level2_check.py", "$R\level2_build_exe.py", "$R\level2_lock.py", "$R\level2_crttable.py", "$R\level2_tinyclaims.py" "$W\tools\"
    Copy-Item "$R\sync_tmpl.py" "$W\analysis\level2\commands\sync_tmpl.py"
    Copy-Item "$R\tests\test_level2_lock.py", "$R\tests\test_level2_check_tree.py", "$R\tests\test_level2_crttable.py", "$R\tests\test_sync_tmpl.py", "$R\tests\test_level2_build_exe.py" "$W\tools\tests\"
    Copy-Item "$R\tests\test_fixtures\build_exe_linkcheck_2026-12-02T025556Z.json" "$W\tools\tests\test_fixtures\"

| file | sha256 (tools5) | what |
|---|---|---|
| level2_check.py | 7d76ff4b4bddeff7a6291c6b4e724455a0c7aef953c9b7c7cbf121ed8c5a2a99 | --tree / --meta / --clear-stale-lock, lock, include_closure_sha256 |
| level2_build_exe.py | 3c96bc00df3f8ff7c23dde9aa946986bd0ff23d50a30d1dfbb89c4dc9f6ecf2d | snapshot lock (--lock-wait, --clear-stale-lock), receipt `crt` |
| level2_lock.py (new) | 119e7ab9ac74d43859d2ed3949a78645d8a4c02db4a6a6fd120155fb7d8b0e3d | shared lock module + CLI status / clear-stale |
| level2_crttable.py (new) | c23dd95f6bd4880343e4f0294eae2cc5ec303d99cd38ca7e89b29116255ea189 | crtlist + retailcrt as one JSON record (staged by build_exe) |
| level2_tinyclaims.py (new) | c3ffee22f96ce686872518e0f04180befbb94d2830737f7a1001aa3a39e52817 | tiny-claim reference scan (read-only) |
| sync_tmpl.py | 9058f4c0a1de0b18eaf8b3a89c2929fce0b32522c28010c95a3dae55f9a93c97 | --check also diffs stored Init.tmpl.cpp / members.cpp (exit 2) |
| tests\* | | see RESULT_SUMMARY.md |

(Recompute with `sha256sum` before copying; RESULT_SUMMARY.md lists the final hashes.)

## 3. After installing (all read-only or scratch; no image is run)

    cd $W\tools\tests
    python -I test_level2_lock.py <scratch> --check --build-exe
    python -I test_level2_check_tree.py <scratch> --tree <a P copy> --meta <a P/metadata copy> --old-tool $W\tools\level2_check.py.bak_tools5
    python -I test_level2_build_exe.py $W\build\level2_linkcheck\build\linkcheck $W\build\level2_linkcheck\build\linkcheck\reach\reach.json --receipt $W\build\level2_linkcheck\out\receipt.json
        (add --frozen test_fixtures\build_exe_linkcheck_2026-12-02T025556Z.json only while that link is the one in the folder)
    python -I test_sync_tmpl.py <scratch> --commands <folder holding the .bak_tools5 copy renamed to sync_tmpl.py>   (or without --commands: test 5 is skipped)
    python -I test_level2_crttable.py <link dir> P\metadata\level2_functions.json <scratch> --expect 3582,0,12

Then the next standard full check writes `include_closure_sha256` per unit (manifest.py and the datatwin audit use it instead of
the mtime fallback) and the next standard link check receipt carries `check_lock` and `crt` (expected while ownrdraw is held:
`retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12); extra 12; library roots 16`; after the
endE_own integration: extra 0, game entries 3582).

## 4. Documentation (proposed text)

- LINKCHECK.md "Link check for agents": the full check of the scratch tree is now
  `python -I D:\CodexTemp\RedAlert2Temp\tools\level2_check.py --tree <scratch tree> --meta <scratch metadata> --out <own dir>\chk`
  and the link check takes `--report <own dir>\chk\check_<utc>.json` (objects in `<own dir>\chk\obj`, found automatically).
  chk.py copies are retired.  A check or snapshot refused with "live lock" means someone else uses that objects folder: wait;
  "stale lock" means a crashed run: check that nothing runs, then rerun with `--clear-stale-lock`.
- GUIDE (one rule): W64 below (RESULT_SUMMARY / LESSONS 1).
- INTEGRATION CHECKLIST: after an Init.CPP integration `sync_tmpl.py --check` must exit 0 (2 = stored template / members lag P).

## 5. Rollback

Copy each `.bak_tools5` back over its file and delete W\tools\level2_lock.py, level2_crttable.py, level2_tinyclaims.py and the five
new tests.  Reports written by the new checker stay readable by the old tools (only added fields); a leftover
W\build\level2\.level2_check.lock (only after a crash) is ignored by the old tools and can be deleted by hand.
