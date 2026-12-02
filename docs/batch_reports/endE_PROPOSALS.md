# endE proposals (2026-12-02)

1. **Integrate endE**: `python -I W/tools/level2_apply_batch.py apply endE`, copy result/generator/Init.tmpl.cpp into
   W/analysis/level2/commands and run `sync_tmpl.py --check`, then the full check (17,884 exact, conflicts 0, data twins 22) and
   the link check (crt_table 3,598 = 3,582 + 16 library). Tell the job (at its next List_Proc delivery) that ownrdraw.cpp's
   C1 numbering moved; recompile its List_Proc text once in the new TU and compare with tools/fncmp.py before integrating.
2. **Make the startup-table count a receipt field**: level2_build_exe / level2_reach could report `.CRT$XCU` game entries
   separately from library roots, plus retailcrt.py's slot comparison (missing / extra), so "3,582 / 3,582, 0 missing, 0 extra"
   is checked on every link check (tools/crtlist.py + tools/retailcrt.py are ready to install with usage docstrings).
3. **Audit `ret`-only and other trivially small claims for callers**: any claimed function whose only reference is a startup slot
   is an initializer (see Planning_Empty). A scan of claims whose retail body is `c3` or `33c0c3` against the reference index
   would find others with wrong names (none were found in the startup table now, but non-startup cases are possible).
4. **Other geometry-header copies**: the same "never included" form may remove remaining CONST_COPY rows (datatwin 17) where a
   module includes geoconst1.h / geoconst2.h only for constants it never reads; check each module's retail initialiser list
   first (W29: copies that claims read stay).
5. Refresh W/analysis/level2/commands/Init.tmpl.cpp from P at every Init.CPP integration (the canonical template was behind P
   at line 648), or make sync_tmpl.py --check also diff the derived template against the stored one.
