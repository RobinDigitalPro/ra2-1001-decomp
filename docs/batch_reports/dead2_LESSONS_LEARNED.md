# dead2 lessons learned (2026-12-02)

1. **14 claimless TUs are linked from tree_cc, outside the check.** bench, bfiofile, bullettype, combuf, firewall, gamedlg,
   link, mplayer, netdlg, pkstraw, skirmish, terrtype, textbtn and LinkExtras are in no check report (no claims), yet the link
   step compiles them (manifest `cache` / `tree_cc`) and NOREF keeps every body they emit. Removing their unreached bodies
   cannot move a claim; the link check is their only gate (LNK2001 / imgcheck).
2. **Merge leftovers are the cheap twins.** level2_symbols notes `merge1: old name of the claim moved to ... as ...` mark ra2
   bodies that are retail-named but unclaimed (retail_named_unclaimed): WDTTerr Territory ctor / Set_State / Show_Highlight /
   Set_Pending / Take_Pending, WDTSel Play_Sound, m85 netdlg wide Compute_Name_CRC (ra2 NetDlg.CPP claim). Their 1.001 bodies
   are claimed under the new names; the old-name copies are W26 twins.
3. **A twin can still be the call target of a claim.** WDTSel Play_Sound is an unclaimed twin of the claimed m85 Play_SFX
   0x324a50, but the claimed Enter_Map / Leave_Map in WDTSel call Play_Sound (bound by the check to 0x724a50): removing it
   gave not_matched + 9 symbol_conflicts. reach marked it UNREACHED with a `call` referrer kind; check the referrer kinds,
   not only the reach class, before removing.
4. **Removing an unrelated body can change VC6's inline decisions in the same TU (count-type, inline budget).** Removing the
   WDTSel twins Enter_Back / Leave_Back / Show_Description (none of them calls Map::Find_Territory) made Choose_Territory
   inline Find_Territory, so the claimed out-of-line COMDAT 0x324e70 vanished (symbol_missing). Select_At (the only other
   non-inlined user) was not the cause: restoring it alone did not help. The whole-object gate (objgate.py) shows it as
   `changed Choose_Territory` + onlyA Find_Territory. WDTSel stays for the end-phase gauge.
5. **AbstractClass virtual slots run unclaimed twins.** The retail AbstractClass vtable (rtti_catalog 0x785dd8) holds the
   claimed 1.001 names (Pointer_Expired, Owner_House_Index, Owner_House, Array_Index, Is_Dead, Is_On_Floor, Is_In_Air,
   Target_Coord); m85 abstract.h still declares TibSun names, so 71 linked vtables point at the m85 abstract.cpp copies. Byte
   proof of the claims is unaffected, but the linked image runs the twin in those slots (PROPOSALS 1).
6. **The pickfix copies are link-step artefacts.** The static_name_of_other_claim bodies (apart from the `_$E` rows) are the
   69 `localize definition in private object` rows of plan.pickfix (why: size 49, same size / bytes or targets 16, pick-any
   next to a NODUPLICATES claim 4). 40 have captured_refs 0 (no code of their own object uses them); 29 are used by their own
   object (captured_refs 1-2), so for those the TU itself needs the claimed class view.
7. **Close over unclaimed referrers even for retail-named rows.** Territory::Set_State / Set_Pending were UNREACHED with
   `call` referrers; the referrers were unclaimed WDTSel bodies that stayed (inline-budget hold), so the first link gave
   LNK2001 x2. dead1's cands.py closure rule (every referrer must itself be removed) applies to retail-named twins too.
