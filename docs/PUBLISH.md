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
