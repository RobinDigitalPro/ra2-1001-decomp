# Publishing the public repo (RobinDigitalPro/ra2-1001-decomp)

Local clone: W/publish_repo/ra2-level2. It has NO local git identity. The global gitconfig holds the user's private name and e-mail,
so a plain `git commit` publishes them. This happened once: c42d040 on 2026-11-30, rewritten as 8dec56e on 2026-12-01 at the user's
request.

## Only route: W/tools/level2_publish.py
1. `python -I W/tools/level2_publish.py copy <batch files.txt> metadata/level2_functions.json metadata/level2_symbols.json docs/level2/GUIDE.md ...`
   - copies P files into the clone and matches each file's line endings to HEAD (P is CRLF, the repo is mostly LF); new files get LF;
   - docs/level2/X goes to docs/X;
   - binaries and assets are refused.
2. Write the commit message to a file. No Co-Authored-By line and no tool or model attribution: one team, RobinDigitalPro is the only author and contributor (user 2026-12-02); the tool refuses such messages.
3. `python -I W/tools/level2_publish.py commit <message file>`: commits with the noreply identity and prints author | committer.
4. `python -I W/tools/level2_publish.py push`: lists every unpushed commit with its identity and refuses if any is not the noreply
   identity; otherwise pushes and confirms nothing is left unpushed.

## What is published
- src (m85, ra2, recovered, platform, mix);
- metadata;
- curated docs (GUIDE, REMATCH, DEFERRED_TO_END, NOT_BYTE_EQUAL, END_PHASE_PLAN, ...);
- tools.

Never GAME.EXE, original bytes or assets. STATE.md, WORK_QUEUE.md and JOURNAL.md stay private.

## Deleted files
`python -I W/tools/level2_publish.py remove <batch deleted_files.txt>` removes files that a batch deleted in P (it refuses when the file still exists in P). Order: copy, remove, commit, push.

## One team (2026-12-02)

The project is one team: published material says "we", and RobinDigitalPro is the only author and contributor (2026-12-02).
- `level2_publish.py copy` publishes neutral names (batch_reports/x / x -> x, tools/x -> tools/x) and runs the
  reviewed phrase table on docs and tool comments (code unchanged, quoted third-party text untouched). Approved line rewrites:
  `--manual W/tools/level2_publish_manual.json` (pass it on every copy / neutralize-tree run).
- `copy` refuses the private files (STATE.md, WORK_QUEUE.md, JOURNAL.md) and the publish tool itself. They were published by mistake
  on 2026-12-02 and removed from the tree in 7031b03; older commits still contain them (history decision pending with the user).
- `check-neutral` lists remaining mentions; allowed: machine paths of the working folders and third-party text.
  Open: 45 prose notes in metadata/level2_symbols.json (to be neutralised in P with a backup and a full check).
- Commit messages: no co-author line, no tool or model names (the tool refuses them). Author and committer RobinDigitalPro only.
- Migration of the existing clone: `neutralize-tree --apply --renames-only --drop-private`, commit, then `--apply --text-only`, commit
  (done 2026-12-02: 7031b03, 854e629). Tool by agent pub1 (backup W/analysis/level2/backups/level2_publish.before_pub1.py).

## History rewrite (2026-12-02, user: "Yes, rewrite history")
- Done on a fresh `git clone --no-local` copy with `git filter-branch`: `--msg-filter` W/analysis/level2/history_rewrite/msgfix.py
  (drops every Co-Authored-By line, runs the PHRASES table; 149 subjects made neutral) and `--index-filter` removing docs/STATE.md,
  docs/WORK_QUEUE.md, docs/JOURNAL.md and tools/level2_publish.py from every commit (JOURNAL held the Windows user path).
- Verified before pushing: 0 trailers, 0 names in messages, final tree identical to the old HEAD, 209 commits, every author and
  committer RobinDigitalPro noreply, dates unchanged, no private file and no user path in any commit.
- Force-pushed with `--force-with-lease=main:0773f26` (old HEAD) -> new HEAD 373972d; the local clone was reset to origin/main.
- Backup of the old history: W/analysis/level2/backups/history_rewrite_20261202/ra2-level2_before_rewrite.bundle (verified).
  Old -> new hash map: docs/level2/history_rewrite_map_20261202.txt (internal). Older docs and issue comments that name old hashes
  point to commits GitHub no longer lists on main.
