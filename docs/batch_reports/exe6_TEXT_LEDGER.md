# Remaining text length in the GenericList experiment

The remaining signed difference is −3 bytes. It is the sum of −64 bytes of unpaired game functions, +112 bytes of extra emitted bodies, +12 bytes of library bodies, −12 bytes of import thunks and −51 bytes of alignment. Matching the length alone would leave these discrepancies unresolved.

| Missing retail claim | Retail RVA | Source owner |
|---|---:|---|
| TechnoClass::Reacquire_Target | 0xc9f40 | src/m85/src/foot.cpp |
| ObjectClass::Draw_Radial_Indicator | 0x27cf10 | src/m85/src/smudge.cpp |
| DebugString | 0x24f0d0 | src/m85/src/saveload.cpp |
| DebugString | 0x312360 | src/m85/src/vqa.cpp |

The link map has one selected public symbol for each of the three names. The two empty virtual methods are defined inline in techno.h and object.h. DebugString is an inline empty variadic function in release mode. All four entries pass the raw function claim check. Their additional physical retail starts therefore need a contribution-level explanation.

Of the +112 bytes, 64 belong to GenericNode and 48 to the scalar deleting destructor of rc_ptr<WorldDominationTour::Territory> emitted by src/ra2/WDTSel.cpp. The vector deleting destructor for this type selects the init.cpp object. Both GetCurrentThreadId and GetCurrentThread exist in the generated image. The two missing retail thunk positions are 0x3750d2 and 0x381a30. The ledger also pairs two extra six-byte accessors with LIBCMT tidtable.obj. Import count, sequence and addresses were checked directly against the import descriptors.

After correcting the first audio module on its own, the next displaced code contribution is the vector destructor iterator at retail RVA 0xaf00. Its raw claim is associated with aircraft.cpp. In the pinned link map the selected object for that public symbol is o00024.obj (_map.cpp). Trace the first actual emitting unit, its array lifetimes and COMDAT selection before changing any claim.

## Physical owner checks after state4

The earlier table lists the pinned claims. Four distinct retail starts have stronger source evidence.

| Retail RVA | Candidate owner | Evidence |
|---|---|---|
| 0xc9f40 | FootClass::Unknown_Virtual_4D0 | Three related retail vtables reference this start at slot 308. TechnoClass::Reacquire_Target occupies slot 240. The pinned alias merges two different virtual methods. |
| 0x24f0d0 | Unused_Saveload_Stub | The upstream source defines an empty standalone function immediately after Get_Savefile_Info. The pinned removal comment occupies the same source position. The upstream function name is descriptive. |
| 0x27cf10 | SmudgeClass::Disown | The upstream definition lies between Mark and Read_INI. Restoring it puts 469 additional code contributions at retail relative to state4. |
| 0x312360 | vqanoop2 | The empty upstream function lies between vqanoop1 and vqanoop3. A removal comment occupies that position in the pin. |

The three nonvirtual functions have no identified retail callers. Their identity is inferred from source order and calling convention. The virtual method has independent slot evidence.
