# tools6 lessons learned (2026-12-02)

1. **A fold must keep one linked body per retail body.** Several claimed names hold TWO retail RVAs (identical template bodies retail
   kept twice; one linked copy). The unclaimed twin is then the link's second copy of those retail bodies. Folding it onto the claim
   made imgcheck's pairing ambiguous: 6 claims went equivalent_folded_body -> reloc_unmapped (first fold run, 58 rows). The one-body
   guard (claim name with one retail RVA only) keeps those 14 twins; the clean fold gives exact +7 with no new non-exact status.
   dead2's own example (IndexClass<int,INIEntry*>::Add_Index at 0x510150) is such a second copy, not a fold.
2. **Bytes never choose a retail address.** 138 of 200 identical-body candidates are trivial bodies (`ret`, `xor eax,eax; ret`,
   empty ctors / dtors) that match 2-156 claimed bodies. Only evidence picks one: the twin's level2_symbols address, a claim's call
   site (imgcheck pairing_name_folded_body) or a retail vtable slot (vtgap GAP row). Without it: refuse.
3. **Canonical targets need a fixpoint.** Template twins call other twins (Add_Index -> Increase_Table_Size). Comparing names
   literally refuses them; assuming all rows and removing failing ones until stable (ICF-style) accepts exactly the closed groups and
   cascades a refusal to every caller of a refused twin. Relocation addends belong to the target identity (the old
   comdat_signature masks them away: `[sym+0]` vs `[sym+4]` compared equal).
4. **The COMDAT symbol of a `??_7` section is not at offset 0.** The vtable symbol sits after the COL slot (value 4). A key search
   that required value 0 found no vtable and discarded nothing; the COMDAT symbol is the first symbol of the section after its
   definition record, whatever its value.
5. **Following the linker's pick moves reachability both ways.** With discarded copies removed, 12 unproven bodies go
   REACHED_FROM_CLAIM -> UNREACHED (7 MPCooperative m85 slots, 5 VectorCursor / GetItem) AND claims reachable from the entry rise
   15,300 -> 15,326: references that bound to a discarded local `??_7` now reach the kept table, whose slots name the claims.
6. **vtgap's GAP count was mostly ??_E/??_G noise**: 1,684 of 1,736 rows (GUIDE W67). 52 real gaps remain (17 at link level).
7. **pickfix copies were kept alive only by .debug$F.** All 68 localised copies (39 with captured_refs 0, 29 after redirection) are
   referenced only by their associative .debug$F child; dropping section + child removes 5,472 B of unproven .text.
8. **Two existing outputs are not deterministic between runs**: level2_reach `graph.unresolved_sample` (tie order follows set
   iteration of library member names) and level2_crttable `crt_rows` order. Compare receipts by counts (`--compare-receipt`), not
   by file bytes; the final image sha256 is the byte check (identical with and without the new tools when no option is given).
9. **The installed W/tools/level2_isd2.py could not run**: it imported `ex` from W/tools, where no ex.py exists. The tool now takes
   `--ex DIR` (default lp14, then lp11).
10. **Line endings**: finallink.py and level2_datatwin_audit.py are LF, most W/tools files CRLF; Python `write_text` on Windows
    writes CRLF and made every diff a whole-file change. Restore each file's own EOL before delivering. In this shell, `cat <<'EOF'`
    collapsed `\\` to `\` (python stdin heredocs did not): use `chr(92)` in generated test files.
11. **The block move is visible in isd2 alone**: the job's LB_ADDSTRING arm order (lp14 CX.obj) is one 22-instruction move
    (ours 0x27f1 -> 1.001 0x2ac7), isd2 130 = 108 net + 22 counted twice; P.obj has none. Pair it with calldiff (22 vs 1).
