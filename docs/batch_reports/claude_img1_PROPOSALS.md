# img1 proposals

1. **imgcheck: end pointer + member offset (tools change, W/tools/level2_link/imgcheck.py).** Accept an extent hit as
   equivalent when the target's OWN COFF extent E (defining object: next symbol in its section) gives
   0 <= addend - E < stride and the reference is a `cmp` bound or a `mov reg, imm` start that is only dereferenced with a
   negative displacement >= -stride. Stride from the loop's `add/sub reg, imm` in GAME.EXE (tools/extent_proof.py reads both).
   Would close all 12 extent rows (11 reloc_extent_bound + _$E244). New status suggestion: equivalent_end_member.
2. **imgcheck: start pointer minus k elements.** A negative addend (S - k) whose linked address collides with another object
   is a pairing coincidence when every use is `[reg*scale + S-k]` with an index >= k by the claim's source; at least report it
   as `equivalent_negative_index` instead of reloc_unmapped (Place_Cliff, Normalize_Delay, 5 MPMATH rows).
3. **Layout (optional, rule 22):** MPMATH .bss in declaration order would make the 5 TU_5A4120 rows exact; moving
   g_NewLangFilter from LinkGlobals.cpp into wonline.cpp (MP batch) closes _$E352. Neither changes execution.
4. **Twin-body audit by pairing:** every `pair_sources >= 2` edge whose two linked targets are .text bodies of identical bytes
   (as ??B / Value, static Hex_Digit) is a second entity; a codetwin audit rule over imgcheck_split.json would find them
   automatically after each link check.
5. **Open:** Direction_Weighted_Cell_Distance's float zero (needs a float-typed unfolded load: study C2's FP constant
   shrinking for return values), and a future single-owner Clear_Saved_Campaign in src/ra2/coopcamp.cpp (inline-budget
   window; evidence in evidence/variant_trials.md).
