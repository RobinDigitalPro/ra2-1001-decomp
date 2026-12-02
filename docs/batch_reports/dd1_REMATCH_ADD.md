# dd1 REMATCH_ADD (2026-12-02): COUNT ANCHOR review, no replacement (AGENTS rules 9 / 21 / 22, GUIDE W54 / W61 / W73)

No new anchor, no removed anchor, no source change. Evidence: claude_agents/dd1/result/ANCHORS.md and trace/.

## REMATCH.md (append under the COUNT ANCHOR entries)
- **dd1 review of the 13 kind-2 anchors** in abstract.h, building.h, connect.h, firewall.h, foot.h, super.h, unit.h, house.cpp,
  mapgen.cpp, sidebar.cpp (3) and wonline.cpp (LEVEL_LEPTON_H): all supply numbers, and no real missing 1.001 declaration of
  equal cost exists in the same header, so all are KEPT.
  - Only candidate: SuperClass::Deactivate_Firestorm (0x293fe0; costs 3 in house.cpp against the anchor's 1).
  - Trace dd1 S0/S1/S2/S4.

## DEFERRED_TO_END.md (append)
- **2026-12-02 (agent dd1):**
  - Anchors reviewed: none has a natural replacement (ANCHORS.md).
  - **GetItem fold 0x4f6220:** the copy constructor in place of ScoutStruct(HouseClass *) does not compile (house.cpp 467-468
    converts through it). _house.h has no 1.006-only declaration. Still open.
  - **CCINIClass getters x5 (0x902f0):** NOT count-type. With five INIClass-scope declarations (C1 / C2 / C3, with or without
    const), the named locals and the TU total stay at 0. Extra inline temporaries and a VectorClass<char *> vtable reference
    cause the 1,448-byte register-web difference. Next step: a C2 inline trace.
  - **Super 3 extra initialisers:** resolved earlier (endD).
