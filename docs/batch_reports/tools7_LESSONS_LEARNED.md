# tools7 lessons learned (2026-12-02)

1. **Decode the retail claim body, not a window around the site.** img1's extent_proof context (disassembly from site - 24) showed
   garbage for the score.cpp rows (`ljmp`, `sbb`); a linear sweep from the claim start with capstone's `imm_offset` / `disp_offset`
   finds the exact operand field of every relocation site. Claim bytes are identical in both images outside relocations, so one
   decoding is valid for both.
2. **A proof rule needs a fallback switch that reproduces the old output bit for bit.** `LEVEL2_IMGCHECK_RULES=pre-tools7` gave an
   imgcheck.json identical to the canonical one (only `build` differs); that is the cheapest regression check for a classifier change
   and it also documents what the rule changed (exactly 20 rows, the 20 img1 proved by hand).
3. **The twin's call sites live in non-exact claims.** A claim that calls the twin pairs "identical body under another retail name",
   i.e. imgcheck says equivalent_folded_body. Excluding every non-exact claim from the call-site vote dropped exactly the decisive
   votes (6 of 14 decided); excluding only byte_mismatch / absent (where offsets may shift) gives 14 of 14, identical to rva2.
4. **Validate a reference test against a known decision set.** Running the new `--stale-keys` fields with rva2's START symbols on
   today's tree reproduced all 149 rva2 removals as candidates and found the 8 ra2 statics that mp1 removed from source afterwards.
   On today's P symbols the same test gives 0 candidates: the cleanup is complete, which a single current run could not show.
5. **Generated outputs must not count as their own evidence.** gendefs' "a compiled object defines this name" must exclude the
   objects of LinkGlobals.cpp / LinkExtras.cpp themselves, otherwise every generated name looks compiled. The default exclusion is by
   TU basename (plan / report) or object file stem (plain folder).
6. **Counter.most_common keeps insertion order for ties**; with linked inputs whose order varies per link, that makes report bytes
   differ between two links of one state. Sort ties by name at the output, never rely on dict order of a graph walk.
7. **A rule that fixes a provider lookup can move rows into an EXISTING class.** Rule (b) (static provider from the claim's object)
   moved Place_Cliff into equivalent_end_pointer_same_object before the new negative-index rule saw it; both explanations hold.
   Report which rule classified a row (relocations_by_evidence) rather than assuming the newest rule did.
8. **The map's static section omits most data statics** (4,601 statics resolved only through the claim's object); any tool that
   asks the map for a static's provider should fall back to the referencing object.
9. **Own root, staged tools, one command.** `level2_linkstd.py --root <own> --stage-from <dir>` ran the full standard check with
   patched tools in ~2 min per run on a warm root without touching W/tools or the canonical root; the before run reproduced the
   canonical receipt exactly, which makes it a usable baseline for every tool test.
