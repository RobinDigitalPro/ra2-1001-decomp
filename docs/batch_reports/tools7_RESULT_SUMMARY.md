# tools7 result summary (2026-12-02, 13:05-13:45 UTC)

Six tool items from the img1 / rva2 / mp1 / tools6 proposals. Everything is in `W\analysis\level2\claude_agents\tools7`; nothing was
written to P, W/tools, W/build/level2 or anything Codex / AIStation. The tools are delivered as full files in `result\tools\` with
an LF-normalised `.diff` each (level2_linkstd.py is new), tests in `result\tests\` (`run_all.py`: 6 files, 90 checks, all pass,
`receipts\tests_run_all.txt`), install steps in `INSTALL.md`.

Links: all in MY root `tools7\linkcheck` (tag t7), sequential, report check_2026-12-02T131633Z, P tree / P metadata, the standard
steps (plain, vtgap, twinfold, `--fold --pickfix-drop --reach-comdat kept`). The canonical root was in use by the orchestrator at
13:15-13:22Z, so item 6 was run in my own root, not in W/build/level2_linkcheck. The check-object lock of W/build/level2 was live
13:09-13:20Z (full check); my first link started 13:23:53Z after it was free. Four linkstd runs, each ~2 min:

| run | tools | result |
|---|---|---|
| before 13:23Z | W/tools (installed) | exact 17,718; byte-identical status / linked-code / crt / image size to the canonical receipt of 13:22Z |
| after 13:26Z | patched imgcheck / reach / crttable staged (`--stage-from`), `--vote` | first measurement (superseded by "final") |
| pre-tools7 13:29Z | patched, `LEVEL2_IMGCHECK_RULES=pre-tools7` | imgcheck.json identical to the canonical one (only the `build` path differs) |
| final 13:31Z | patched (final files), `--vote` | the numbers below; `--expect-exact 17718` ok |

## Item 1 - imgcheck classification rules (default changes; `LEVEL2_IMGCHECK_RULES=pre-tools7` = old output, proven identical)

| status | before | after |
|---|---:|---:|
| exact | 17,718 | 17,718 |
| equivalent_header_constant / end_pointer / folded_body | 68 / 55 / 3 | 68 / 55 / 3 |
| equivalent_end_pointer_same_object | 21 | **23** (rule b: `_$E352`, Place_Cliff) |
| reloc_extent_bound / reloc_extent | 11 / 1 | **0 / 0** |
| equivalent_end_member (new, rule a) | - | **12** |
| equivalent_negative_index (new, rule a) | - | **6** |
| reloc_unmapped | 9 | **1** (Direction_Weighted_Cell_Distance: the real open `static const float zero` copy) |
| byte_mismatch | 1 | 1 (repack Force_Available) |

20 rows moved, every one of them a row img1 proved by hand (`receipts\imgcheck_before_after.json`: rows, proofs, relocation
evidence deltas). Proofs come from the retail claim bytes decoded with the portable capstone:
- (a) end pointer + member offset: 11 `cmp R, S+E+ov` loop bounds (stride from the loop's single `add R, s`, backward `jl`; E % s
  == 0; ov < s: VoxelRGBColors 3/1, Ground 0x24/4, TabButton 0x60/0x24 and 0x54, text_sounds 8/4, TheirFrameSync 0x18/4) and the
  `_$E244` downward walk (`mov esi, SyncStates+0x33f34`, `sub esi, 0x33c`, only use `[esi-0x33c]`, 256 elements).
- (a) `a[i-1]`: symbol-relative pairing (one linked and one retail start per identity, no other identity there) with an indexed
  operand: Normalize_Delay `[edx*4 + _adjust-0x20]`, XMP_Prepare_Modulus `[edx*4 + divisor-4]`, XMP_Mod_Mult `lea [edi*4 + scratch-4]`;
  4 more MPMATH claims whose `modulus_bits+0` / `modulus_shift+0` collide with those (14 edge proofs).
- (b) the claim's own object provides 4,601 statics the map does not list; only `_$E352` and Place_Cliff changed class (the
  same-module end-pointer rule now sees their provider). Place_Cliff's edge would also pass the negative-index rule.
- (c) one claimed name with several retail RVAs: 0 rows on the current link (rva2 moved those claims); unit-tested.

## Item 2 - level2_twinfold `--vote` / `--moves FILE` (off by default)
Without `--vote` the table, md and stdout are byte-identical to the installed tool (checked on the t7 build). On the tools6 base
link (`tools6\linkcheck\build\base`, the 14 one-body-guard refusals) the vote gives **14 ready claim moves, 0 undecided, identical
to rva2's hand-made `batch_all\claim_moves.json`** (`receipts\twinfold_vote_tools6base*.md/json`). On the current link: 0 refusals,
"0 ready claim moves, 0 undecided". Finding: the decisive call sites are in claims imgcheck lists as equivalent_folded_body (they
call the twin), so only byte_mismatch / absent claims are excluded from the vote.

## Item 3 - level2_datatwin_audit `--stale-keys` + referenced_by / compiler_history / removal_candidate
Every existing field, row and count is unchanged (checked with and without `--stale-keys`); one extra summary line. Current P:
37 STALE_KEY rows, all referenced (TU_4D2270 retail-order definitions, _script.cpp, `*_i.c` GUIDs, `??_R0` CommBufferClass) -
0 removal candidates. With rva2's start symbols (`rva2\work\level2_symbols.start.json`) on the current tree: 194 rows -> 157
removal candidates = **all 149 keys rva2 removed** + the 8 ra2 static keys whose definitions mp1 later removed; `_$S58` / `_$S64`
(defined in vqa.cpp / WorldDom.cpp) and four `?$S<n>@` guards are compiler history (`receipts\datatwin_stale_refs.json`).

## Item 4 - deterministic report order
level2_reach `unresolved_sample` sorted by (count desc, name); level2_crttable `crt_rows` by (section, object, section index,
offset, target). Two runs are byte-identical; against the installed tools only the order changed (reach: ties such as
`___no_lead_zeros` / `___unguarded_readlc_active` 20 swapped; crt: the `.CRT$XCA` library row now first) and every other field is
equal (`receipts\report_order.json`). The receipt counts of the final link are unchanged.

## Item 5 - gendefs.py skips names a compiled object defines (default changes; `--no-skip-compiled` = old output)
`--defined-by` (plan.json / objects folder / check report; default the canonical link plan, else the report), `--generated-tu`
(default LinkGlobals.cpp, LinkExtras.cpp). On link7's dataplan (base_cf) with the current report: 13 names skipped, among them
`?g_NewLangFilter@@3HA` (mp1), GameSpeedNames, Difficulty_Labels, BitFont::Instance, the Int<64> statics and the Debug* globals
(`receipts\gendefs_before_after_LinkGlobals.diff`). `--no-skip-compiled` gives byte-identical .cpp and gendefs.json. `--check` against
P LinkGlobals.cpp: 0 differ. LinkGlobals.cpp was not regenerated.

## Item 6 - W/tools/level2_linkstd.py (new)
One command for the LINKCHECK.md standard check: plain link (`--compare-receipt` a copy of the previous receipt), vtgap, twinfold
(`--vote` optional), folded link (`--compare-receipt` the plain copy, `--expect-exact N`), one summary line + `summary.json` in
`<root>\out\linkstd_<utc>`. It calls the existing tools only, refuses (exit 3) on a live / stale / unknown check-object lock and
holds its own root lock. Canonical root default writes the fold table to W/tools/level2_link/link_folds.json as documented; an
agent root keeps it in its run folder. Measured: before run = canonical receipt; four runs 2:09 / 2:06 / 2:03 / 2:21 min (cold root first).
Summary of the final run:
`linkstd: exact 17718 (byte_mismatch 1, equivalent_end_member 12, equivalent_end_pointer 55, equivalent_end_pointer_same_object 23,
equivalent_folded_body 3, equivalent_header_constant 68, equivalent_negative_index 6, reloc_unmapped 1) | folds 28 folded / 0 refused
/ 31 retired | pickfix dropped 63 | no_retail_address 38 | image 4,382,992 bytes | crt retail 3582 / present 3582 / missing 0; ... |
LINK rc 0, mismatch_unexplained 0, images_left 0, after_manifest 0 | expect_exact ok`

## Not done / limits
- The index lower bound of `a[i-1]` (i >= k) is not proven by imgcheck; identical claim bytes run the same guard in both images
  (stated in the docstring and in each proof row).
- Rule (b)'s counter is large (4,601 statics without a map row): worth a look at why the map's static section omits them.
- No link was run in W/build/level2_linkcheck; no image kept or run (`--no-keep`, images_left [] in every receipt).
