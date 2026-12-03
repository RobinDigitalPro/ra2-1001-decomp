# Map pointer pair

Candidate cand2 moves one inline body, MouseClass::Get_Mouse_Shape, below the ATL global in the Map translation unit. Every translation unit uses the same class definition and getter body. Outside the Map translation unit, the header includes the getter body after the class declaration. The local object retained all named function bodies and named relocations compared with the pin. The Map initializer still precedes the pointer initializer in .CRT.

The whole-image link map confirmed the predicted RVAs of all eleven nearby functions.

| Function | Retail RVA | Pin RVA | Candidate RVA |
|---|---:|---:|---:|
| Map initializer | 0xd060 | 0xd060 | 0xd060 |
| Map exit | 0xd080 | 0xd080 | 0xd080 |
| Pointer initializer | 0xd0d0 | 0xd1a0 | 0xd190 |
| Pointer exit | 0xd0f0 | 0xd1c0 | 0xd1b0 |
| GScreenClass::AddRef | 0xd100 | 0xd100 | 0xd100 |
| GScreenClass::Release | 0xd110 | 0xd110 | 0xd110 |
| DisplayClass::Put_Place_Back | 0xd120 | 0xd0d0 | 0xd0d0 |
| BuildType destructor | 0xd130 | 0xd0e0 | 0xd0e0 |
| ScrollClass::Init_IO | 0xd140 | 0xd0f0 | 0xd0f0 |
| MouseClass::Get_Mouse_Shape | 0xd150 | 0xd120 | 0xd1c0 |
| MouseClass scalar deleting destructor | 0xd160 | 0xd130 | 0xd120 |

The pointer pair remains 0xc0 late. The gain comes from moving the 16-byte getter past both helpers. Raw checking covered all 17,891 claims, including all 8,148 in the 122 affected translation units. Five known failures recur in queue.cpp, sidebar.cpp and wonline.cpp. Equal file bytes fell by 20 and linked exact claims fell by four. cand2/NUMBERS.md identifies every regression. The trial stopped at this gate.

The private VC6 compiler and adjacent MSPDB60.DLL matched their originals (SHA-256 `d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c` and `7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c`). A fresh i386 COFF smoke object was verified before the build. Only compiler, linker and analysis tools ran.
