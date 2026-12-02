# dd1 result summary (Claude agent, 2026-12-02): natural replacements for the COUNT ANCHORs; count-type items of DEFERRED_TO_END

Scratch only: dd1/base = copy of P src + P/metadata level2_*.json (2026-12-02, base/COPIED_UTC.txt); dd1/tree = base plus one
trial variant at a time (restored to base afterwards). Nothing was written to P, W/tools, W/build/level2 or Codex/AIStation;
m85/src/ownrdraw.cpp and the multiplayer family were not touched. Compiles and checks ran one at a time; no image was kept or run.

## Outcome
- **Part A: 0 of 13 in-scope anchors replaced; all kept unchanged.** Every anchor supplies numbers (+1 ... +25), so a natural
  replacement must be a real declaration that adds the same count in the same header. The only real 1.001 member missing from an
  anchor header is SuperClass::Deactivate_Firestorm (super.h; claimed 0x293fe0 in ra2 Super.CPP, TibSun / gibbo form). It costs
  3 numbers in house.cpp, because the name already exists through HouseClass, and the super.h anchor is 1. TibSun forms give 2 per
  item (anonymous ANIMATION_STAGES enum, unused TibSun non-virtuals) and carry no 1.001 evidence. Per anchor: ANCHORS.md.
- **Measured C1 cost rules** (fe traces, trace/fe_delta_h_S*.txt):
  - parameter names in a declaration cost 0;
  - a member declaration whose name already exists in the TU costs 3, against 2 for a fresh name;
  - an anonymous enum with one enumerator costs 2.
- **Part B:**
  - **GetItem fold 0x4f6220:** still open. The one-for-one swap (copy constructor for the TibSun ScoutStruct(HouseClass *)
    constructor) does not compile: house.cpp 467-468 converts through it. _house.h has no 1.006-only declaration.
  - **CCINIClass getters x5 (coopcamp 0x902f0):** shown NOT to be count-type. Three placements (C1, C2, C3, with and without
    const) all leave every named local and the TU total at 0. Each adds 2 unnamed locals, 9 temporaries and a
    VectorClass<char *> vtable reference (one more inline expansion) and gives the same 1,448-byte difference. The trigger is the
    class scope of the callee declarations. Still open.
  - **Super 3 extra initialisers:** already resolved by endD.

## Verification (scratch tree = base; dd1 delivers no source or metadata change)
- **Full check:** `level2_check --tree base --meta base/metadata --out chk_base`, report
  chk_base/check_2026-12-02T121010Z.json. 17,887 of 17,887 matched, symbol_conflicts 0, vtable_class_conflicts 0,
  name_conflicts 8.
- **Link check:** `level2_build_exe build --root dd1\linkcheck --tag dd1 --tree base --meta base\metadata --report <full check>
  --no-keep`; receipt D:\CodexTemp\RedAlert2Temp\analysis\level2\claude_agents\dd1\linkcheck\out\receipt.json.
  - exit 0, LINK rc 0, LNK2001 0, LNK2005 0, check.scratch true.
  - imgcheck exact 17,712, mismatch_unexplained 0, name_check_failures 0.
  - images_left [], after_manifest [].
  - crt: retail 3582 / present 3582 / missing 0; game entries 3594 (claimed 3582, unclaimed 12 = ownrdraw); extra 12; library
    roots 16.
- **Datacheck:** `level2_datacheck --report <full check> --root base --build dd1\dc_build --out dd1\datacheck.json`.
  value_error 0, reloc_mismatch 0, exact 15,817 (padding 5, reloc_unmapped 1,897, repack 2, layout 1).
- **Dry run:** `python -I result/tools/dryrun.py` gives BAD 0. The batch is empty, and all 13 reviewed anchor lines are unchanged
  in P.

## Integration (orchestrator)
There is nothing to apply:
- batch_all/files.txt is empty, claim_moves {}, no new claims.
- Add REMATCH_ADD.md to REMATCH.md and DEFERRED_TO_END.md (anchors reviewed, kept; GetItem / coopcamp findings).
- Add the GUIDE line from PROPOSALS.md.
