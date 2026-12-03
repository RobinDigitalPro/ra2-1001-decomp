# Round 12 template ordering in GLOBALS

The unconditional source patch is `change.diff` (also named `shared.diff`). Both files apply to b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5. No claim moves or deleted files are required. The raw experiment used the queue ownership of the pinned head. A combined state with queue ownership restored needs an independent whole-image gate.

## What retail emits

There are three consecutive groups of claimed vector methods. Each group visits the specializations in the same order. Earlier linked copies of some specializations explain absences from this GLOBALS interval.

| Retail first–last start | Count | Members within each specialization |
|---|---:|---|
| 0xd4070–0xd4fd0 | 124 | Dynamic Clear, Dynamic pointer-ID, Vector GetItem |
| 0xd4fe0–0xdb290 | 292 | Vector equality, Resize, Clear, value-ID, pointer-ID, Dynamic Resize and value-ID |
| 0xdb2c0–0xdcc60 | 83 | Vector deleting destructor, Dynamic deleting destructor |

The existing m85 sibling supplies all three relevant member forms. See `src/m85/include/vector.h` at lines 190, 506 and 606. The Dynamic Clear body appears in the class. The Vector destructor and Dynamic constructor appear outside the class. The unconditional patch expresses those same forms once in the shared RA2 header.

The first-use order also matters. The first seven visible specializations are Tag, Building, Super, AITriggerType, BuildingLight, Particle and Team, followed by ThemeControl. Trigger precedes TriggerType and Tube precedes ParticleSystem. The added declarations refer to the real globals and preserve their original definition order. The exact historical arrangement of include files remains unknown. These extern declarations reconstruct the observed first-use sequence.

## Raw experiments

VC6 flags were `-nologo -c -O2 -Ob2 -Gr -GR -DNDEBUG -Gy` with the project include directory. COFF section number orders the emitted definitions. Matching ordinal counts compare only the 499 claims in the interval above to those same raw symbols. They measure ordering before the linker. The section RVA counts and equal-file-byte gate require a full link.

| Trial | Correct ordinals / 499 |
|---|---:|
| Unchanged GLOBALS | 0 |
| First declarations and in-class Dynamic Clear | 124 |
| Also move Vector destructor out of class | 124 |
| Instead move Dynamic constructor out of class | 125 |
| Move both constructor and destructor out of class | 499 |

The final GLOBALS object has the same 699 code-symbol names as the baseline. All 699 function bodies, relocation offsets, relocation types and target names match, including all 643 claims. All 237 public .bss and .data symbol offsets and section extents agree.

All 38 RA2 C/C++ translation units whose include closures reach the changed header were compiled, covering 1,694 claims in the metadata. Their candidate machine bytes match the prior accepted clean build. For 19 claims, 146 references to compiler-local labels acquired new generated names. Every affected reference retains the same target offset in the same enclosing function and the same relocation type and operand position. The other 1,675 claims preserve the raw relocation names as well. This is a raw comparison. The full-job matcher and image gates determine eligibility for acceptance.

The early `conditional-diagnostic.diff` scoped the member definitions to GLOBALS. It introduces different class-definition tokens across translation units, which the C++ one-definition rule does not generally permit. Use the unconditional patch for the source proposal. The existing project maintains separate m85 and RA2 header reconstructions. The unconditional patch introduces no additional variant.

## Preflight and cleanup

The agent used its private copy of VC6 CL.EXE with SHA-256 d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c. MSPDB60.DLL beside it matched the COMMON/MSDEV98/BIN original, SHA-256 7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c. Before the trials a new i386 COFF object with symbol `?test@@YIHH@Z` was produced with this compiler. Error mode 0x8003 was inherited by compiler processes. All compiler jobs ended. The raw objects and tool copies are confined to the private temp area. No image was executed, and the published source patch contains no game bytes.
