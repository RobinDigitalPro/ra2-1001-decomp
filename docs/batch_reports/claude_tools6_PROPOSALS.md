# tools6 proposals (owner decisions; nothing outside tools6 was written)

1. **Adopt the three link steps in the standard link check** after the install check (INSTALL.md 3): `--fold
   W/tools/level2_link/link_folds.json --pickfix-drop --reach-comdat kept`, plus `--compare-receipt <previous canonical receipt>`
   and `--expect-exact N` in the integration checklist. All three are rule-22 link steps (no kept body changes); measured on the
   current report: exact 17,696 -> 17,703, linked unproven bodies -112 (9,952 B), REACHED_FROM_CLAIM 68 -> 35. Regenerate the fold
   table (vtgap + level2_twinfold, ~20 s) after integrations that touch templates or split modules; finallink refuses stale rows.
2. **Claim the 14 one-body-guard twins at the second retail RVA** (metadata batch, full check): e.g. IndexClass<int,INIEntry*>::Add_Index,
   Increase_Table_Size (INISection, ObjectClass), Dictionary<Wstring,unsigned> keyHash / expand / getPointer, ArrayList<unsigned>
   growVector, ArrayList<Wstring> shrinkVector, VectorClass<TeamTypeClass const*>::operator=, Dictionary<HWND,..>::keyHash, the
   IFlyControl _com_ptr_t _Release / operator==, IndexClass<INIEntry> ctor, DistributionObject<AITriggerTypeClass> ??_E. Each claimed
   name holds two retail RVAs while the link has one body plus this twin; moving the claim of the second RVA to the twin's name makes
   both retail bodies exact and separate (the bytes are already identical). List: `result/receipts/link_folds_20261202.json`
   refused rows starting with "one-body guard".
3. **imgcheck: one claimed name, two retail RVAs.** A linked target whose two retail pair targets carry the SAME claimed name is
   consistent, not reloc_unmapped (it is the case of proposal 2 before the claim move). Cheap rule; would turn the remaining
   pairing-ambiguity rows into a named class.
4. **Static twins (163, report only).** Module-local `_$E` / static copies with a claimed body's bytes (`_$E153` / `_$E162` / `_$E177`
   are the 3 remaining imgcheck equivalent_folded_body targets) cannot be folded by an alias. Feed `statics` of the fold table into
   dead2 PROPOSALS 5 (merge-leftover sweep) for source removal.
5. **Deterministic reports**: sort level2_reach `unresolved_sample` ties by name and level2_crttable `crt_rows` by (section, offset),
   so two receipts of one link compare by bytes too (one-line changes each; not done here to keep default outputs unchanged).
6. **STALE_KEY review** (`level2_datatwin_audit.py --stale-keys`): 194 data keys no claim binding uses by name - 101 unbound
   (89 .bss, 10 .rdata e.g. unused `??_R0` type descriptors) and 93 other_name pairs (e.g. `?AllowModeToggle@@3_NA` beside the bound
   `?Debug_IngameModeChange@@3_NA`, `?ArmorNames@@3PAPBDA` beside `?ArmorName@@3QBQBDB`, `??_C@_08GAME?4FNT@` beside the compiler's
   string name). Resolve the pairs with the invented-name rule (one name per address) through `symbol_updates.json` /
   `symbol_removals_proposed.json` (both now in level2_apply_batch).
7. **Make vtgap evidence part of level2_twinfold** (run the slot comparison inline instead of a separate vtgap call) once the table
   becomes standard; and give vtgap a `--fold` table so folded slots count as agree at link level (15 link-level gap targets in 17
   slots today, 14 of them folded by the table).
8. **GetItem<ScoutStruct> (vtgap GAP, refused fold)**: retail's DynamicVectorClass<ScoutStruct> slot 6 is 0x4f6220
   (VectorClass<SubzoneConnectionStruct>::GetItem); our ScoutStruct GetItem has different bytes, so it is a source-side layout / size
   question (endC GetItem fold), not a link step.
9. **level2_isd2 `--moves` in every List_Proc report** (Codex follow-ups included): print isd2, isd2_net, moves and calldiff together,
   so a size gain bought by a block move (GUIDE W69) is flagged automatically.
10. **GUIDE line** (one rule): "Fold only with one linked body per retail body: a claimed name with two retail RVAs keeps its
    unclaimed twin (claim it at the second RVA instead); bytes alone never choose among identical claimed bodies - use the twin's
    retail address, a claim call site or a retail vtable slot (level2_twinfold)."
