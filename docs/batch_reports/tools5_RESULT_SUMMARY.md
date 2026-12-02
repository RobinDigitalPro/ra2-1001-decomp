# tools5 result summary (Claude agent, 2026-12-02): pipeline tool upgrades + tiny-claim scan

Base (unchanged during the work, re-verified at the end): W/tools/level2_check.py dbbef2d6..., level2_build_exe.py bc626d13...,
commands/sync_tmpl.py 76f1bc7a..., tests/test_level2_build_exe.py 47e0dbb2... (evidence/base_sha256.txt).  Nothing was written to P
or W/tools; no image was run; no metadata / claim / verdict changed.  Deliverable hashes: evidence/result_sha256.txt.
Runs: ONE full check (new checker, --tree/--meta copies of P, --out tools5/chk; 03:10:07-03:13:34 UTC, 3 min 27 s) and ONE link
check (new build_exe on that report, root tools5/linkcheck, --no-keep; 03:14:10-03:15:04, 54 s), sequentially, nothing else running
(W/build/level2 untouched, last canonical report 02:51:51Z).

## Tool changes and tests

| # | change | file(s) | test | result |
|---|---|---|---|---|
| 1 | receipt `crt`: game `.CRT$XCU` entries (claimed / unclaimed) vs 16 library roots + retail slot comparison (present / missing / claimed_not_in_retail / extra, unclaimed entries listed); reports only, never fails | level2_build_exe.py, NEW level2_crttable.py (crtlist + retailcrt as JSON; staged like level2_reach) | tests/test_level2_crttable.py on my link and on the standard W link (read-only), against the installed crtlist.py + retailcrt.py | 11 + 10 PASS; receipt: `retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12); extra 12; library roots 16` = the expected 3,582 / 0 / 12 (ownrdraw held) |
| 2 | `sync_tmpl.py --check` also diffs the template and members it derives from P/src/ra2/Init.CPP against the STORED Init.tmpl.cpp / members.cpp; unified diff, exit 2 on drift | commands/sync_tmpl.py | tests/test_sync_tmpl.py (scratch copy of commands/ + uicmnds/slots.txt) | 6 PASS: current W copies have no drift (exit 0); template drift and members drift each exit 2 naming the file; the old script misses the same drift (exit 0) |
| 3 | check lock: `<objects dir>/.level2_check.lock` held by level2_check while it compiles + reports and by level2_build_exe around the snapshot; live -> exit 3 (build_exe: optional finite `--lock-wait`); stale (pid gone / pid reused, by process creation time) reported, cleared only with `--clear-stale-lock` (recorded in report / receipt); unreadable never cleared | NEW level2_lock.py, level2_check.py, level2_build_exe.py | tests/test_level2_lock.py (unit + `--check` + `--build-exe`) | 27 PASS (incl. real level2_check refused in 0.1 s before any compile; stale lock refused then cleared with the flag; build_exe receipt names the holder; `--lock-wait` waited for a holder that ended); the link check receipt: `check_lock.taken`, `released` |
| 4 | `include_closure_sha256` per unit (level2_datatwin_audit Closure.key over the files read BEFORE the compile; same key manifest.py / the datatwin audit compute) | level2_check.py | test_level2_check_tree.py check 4 + the link check | key = manifest key for every tested TU; link check manifest: 500 units origin `check` by closure key, `stale_check` 0, 45 TUs compiled (not in the report), after_manifest [] |
| 5 | `--tree DIR --meta DIR` (require `--out`; `--out` may not be (inside) W/build/level2 or the reports folder); report records `tree`, `meta` (file hashes); GAME.EXE always P | level2_check.py | tests/test_level2_check_tree.py subset (7 guards, old vs new on 3 TUs incl. asm, tree vs P) + `--full` on the full check | subset 21 PASS; FULL: old canonical report check_2026-12-02T025151Z (old tool, P) vs new tool on the scratch tree: **all 17,884 function rows identical**, matched 17,884/17,884; the only differences: utc, library_json (META path), units' command (tree path), object_sha256 (COFF TimeDateStamp), WDTSel.cpp warning output (path only), added include_closure_sha256 x500, tree, meta (evidence/test_level2_check_tree_full.txt) |
| 5b | default behaviour unchanged | level2_check.py | old and new checker on the same 3 TUs with the same --out | reports differ only in utc, object_sha256 (timestamp) and the added include_closure_sha256; objects equal except bytes 4..7 |
| 6 | outdated tools3 build test fixed: loads ../level2_build_exe.py when installed (or --tool); the obsolete "legacy counts = installed tool" check replaced by self-consistency (same bodies / bytes, same library part), `--frozen` fixture of the named standard link, and receipt == recomputed unclaimed_code | tests/test_level2_build_exe.py + tests/test_fixtures/build_exe_linkcheck_2026-12-02T025556Z.json | on W/build/level2_linkcheck (report 025151Z), with the installed tool and with mine | 16 PASS each (evidence/test_level2_build_exe_fixed.txt); the old test failed with FileNotFoundError before any check |
| 7 | tiny-claim scan | NEW level2_tinyclaims.py | result/tiny_claims.md | see below |

Link check of the new pipeline (evidence/receipt_tools5_linkcheck.json, linkcheck.log): exit 0, LINK rc 0 (LNK4037 x391 only), imgcheck
exact **17,676** (= the standard link check of 02:55Z), mismatch_unexplained [], images_left [], manifest_cache_guard.after_manifest [],
check.scratch true, crt as above, check_lock taken/released.  Final sha256 0e298d2d... differs from the standard 80fc31f9... by
LAYOUT only (LESSONS 1).  The tools4 unit tests run against the new build_exe: 29 PASS, 1 FAIL = its frozen expectation
"exact in (17659, 17660)" (now 17,676; evidence/test_tools4_units_on_tools5.txt) - not a regression (PROPOSALS 5).

## Tiny-claim scan (result/tiny_claims.md, tiny_claims_rows.json, tiny_claims_proposals.json)

1,073 tiny claims (retail body without 0x90 padding <= 7 bytes).  Startup-only (initialiser named as a function): **0** (all 19
startup-referenced tiny claims are `_$E`).  **One misnamed claim: 0xd4040** in isotile.cpp as ObjectClass::Visual_Character - its
only retail reference is TiberianSunClassFactory vtable slot 4 = **LockServer** (`xor eax,eax; ret 8`); TU_4D2270.cpp already defines
`?LockServer@TiberianSunClassFactory@@UAGJH@Z` with the identical 16 bytes (checked in the full-check object); a side scan of all
17,884 claims finds no other vtable-class mismatch.  169 tiny claims have no reference at all (unused API kept by the link; names
rest on source evidence), of which 0x27cf10 smudge.cpp `ObjectClass::Draw_Radial_Indicator` is an unreferenced second copy (the
referenced one is 0x1b2f0).  No metadata changed.

## Deliverables (tools5/result/)
tools/ (level2_check.py, level2_build_exe.py, level2_lock.py, level2_crttable.py, level2_tinyclaims.py, sync_tmpl.py, tests/ with 5 tests
+ 1 fixture, INSTALL.md), tiny_claims.md, tiny_claims_rows.json, tiny_claims_proposals.json, RESULT_SUMMARY.md, LESSONS_LEARNED.md,
PROPOSALS.md.  Evidence in tools5/evidence; scratch/ (28 MB P copy), chk/ (50 MB), linkcheck/ (53 MB, no image), work/ may be
deleted after review.
