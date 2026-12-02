# tools5 proposals (2026-12-02)

1. **Install** (result/tools/INSTALL.md: backups `.bak_tools5`, copies, post-install tests).  After installation the standard full
   check writes include_closure_sha256 (the manifest and the datatwin audit stop using the mtime fallback for that report), and
   the standard link check receipt carries `check_lock` and `crt`.  Put the LINKCHECK.md agent paragraph update in the briefs
   (`level2_check --tree --meta --out` + `level2_build_exe --report <out>\check_<utc>.json`); retire the chk.py copies (LESSONS 9).
2. **Fix claim 0xd4040** (tiny_claims_proposals.json 1, small batch): rename / move the claim from isotile.cpp
   `?Visual_Character@ObjectClass@@UBE?AW4VisualType@@_NPBVHouseClass@@@Z` to src/ra2/unnamed/TU_4D2270.cpp
   `?LockServer@TiberianSunClassFactory@@UAGJH@Z` (the full-check object already defines it with the identical bytes).  Then the
   full check, vtcheck / codetwin audit for vtable 0x78daa4 and the link check.  ObjectClass::Visual_Character keeps 0x23d20.
3. **Label 0x27cf10** (smudge.cpp ObjectClass::Draw_Radial_Indicator, unreferenced second copy; the referenced copy is 0x1b2f0) with
   an "identical body, name not proven by a reference" evidence label (rule 14 style), and review the names of the two virtual
   members without any vtable reference (DiskSwap::Request_Disk 0x98530, PlayerCountGameOption::Get_Status 0x31d530).
4. **Vtable-class diagnostic in level2_check** (like name_conflicts, status unchanged): a member claim whose RVA appears only in
   catalogued vtables of classes that do not derive from its class (work/vtclass_all.py, 1 hit today).  Catches generic-body
   misnames that byte proof cannot (LESSONS 5).
5. **tools4 test**: replace its frozen `exact in (17659, 17660)` with an `--expect-exact N` option (it is the only failing check of
   that test against the new tool, evidence/test_tools4_units_on_tools5.txt).
6. **Link-check pass criteria**: once endE_own (ownrdraw) is integrated, expect `crt.retail_missing == 0 and crt.extra == 0` in the
   receipt and add it to the integration checklist (today it only reports: extra 12 = the held ownrdraw initialisers).
7. **Scratch-link comparison**: since a scratch tree reorders RTTI COMDATs (LESSONS 1), give level2_build_exe a `--compare-receipt R`
   that reports imgcheck status / linked_code_by_proof / crt differences against a reference receipt instead of agents comparing
   final sha256.  Optionally investigate what in VC6 makes the order location-dependent (heap addresses from path lengths?) - only
   if layout identity of scratch links ever matters (rule 22: placement is free).
8. Not adopted here: making level2_check refuse when a chk.py-style monkey-patch is detected - retiring the copies is simpler.
