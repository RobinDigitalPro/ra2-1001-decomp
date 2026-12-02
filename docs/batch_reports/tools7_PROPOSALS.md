# tools7 proposals (owner decisions; nothing outside tools7 was written)

1. **Install the seven tools (INSTALL.md) and make `level2_linkstd.py` the documented form of the standard link check** in
   LINKCHECK.md (`python -I W\tools\level2_linkstd.py --expect-exact N --vote`), keeping the four explicit commands as its
   definition. The integration checklist then has one command and one summary line to paste into JOURNAL / WORK_QUEUE.
2. **Treat `equivalent_end_member` and `equivalent_negative_index` like the other equivalent classes** in reports and acceptance
   (they do not change `exact`, so `--expect-exact` numbers stay valid). After installation the only open link-level row is
   Direction_Weighted_Cell_Distance (`static const float zero`, img1 REMATCH_ADD) plus the repack byte_mismatch.
3. **GUIDE line (W76 candidate):** "imgcheck proves end pointers from the retail bytes: a `cmp R, S+E+ov` loop bound with one stride
   update s (E % s == 0, ov < s) or a downward walk `mov R, S+E+ov` whose only uses are `[R+d]` inside the element below R is
   equivalent_end_member; an indexed `[i*scale + S-k]` whose identity S has one linked and one retail start is
   equivalent_negative_index. Rows that stay reloc_extent / reloc_unmapped have no such proof and need a source or layout look."
4. **Run `level2_twinfold --vote --moves FILE` whenever the fold table shows a one-body-guard refusal**; the moves file is already in
   level2_apply_batch's claim_moves.json form, so the next pair is a metadata batch (full check + link) without an agent.
5. **`--stale-keys` removal candidates as a standing audit:** after each integration that removes source definitions, a non-zero
   `removal candidates` count is the list for `symbol_removals_proposed.json` (rva2 rules; `_$S<n>` / `?$S<n>@` never block a removal).
6. **Map statics (tools follow-up):** level2_reach and imgcheck both ask game.map for providers; 4,601 data statics are missing from
   its static section. A shared helper "provider of a static = the referencing object when it defines it" (imgcheck rule b) would
   make reach's referrer kinds and unresolved names more complete; measure first (reach unresolved_externals today).
7. **Optional imgcheck follow-up:** order the negative-index rule before the end-pointer heuristics so the stronger byte proof
   classifies rows like Place_Cliff (today: same-module end pointer via rule b). Status-only change (both are equivalent classes);
   not done to keep the existing rule order unchanged.
8. **linkstd `--json` mode** for the watchdog: print summary.json instead of the line, so STATE.md / JOURNAL entries can be filled by
   a script (not done: the summary file already exists in every run folder).
