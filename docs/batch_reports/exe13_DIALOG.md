# Wonline method placement

The recommended patch is `change.diff` against b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5. SHA-256 is da1f86b47a9a895cb86ba426086797c136d15c64a2b8328f77c145db5622a242. The agent checkout contains the same change.

The two OwnerDraw base classes in wonline.cpp follow the include for ownrdraw.h. The translation-unit-local derived class declaration and its three ordinary member definitions precede Spaces_To_Underscores. Controlled_Dialog remains declared with Ask_Locale, its first caller in this file. The patch changes neither the member implementations nor any count anchor.

## Isolated VC6 measurements

All 396 emitted functions have the same raw section bytes as in the paired build of the pinned source. All 367 claims owned by this TU match the original executable after masking relocations. All 367 also retain the baseline relocation offsets, types and target identities after resolving function-local COFF labels by containing function and within-function offset. VC6 renumbers such labels in 16 functions.

The constructor, destructor, Is_Cancelled and Spaces_To_Underscores move to COFF sections 207, 221, 223 and 225, respectively. Their baseline sections were 492, 496, 468 and 207. The compiler-generated scalar deleting destructor also moves, from 494 to 219. Link-time retention and exact section starts require the parent image measurements.

The first emitted user of the vtable changes from Ask_Locale to the ordinary constructor. The table changes from section 466 to 217 and retains all six relocation targets, including the complete-object locator preceding the address point. Connect_To_Server retains both direct destructor calls at offsets 0x726 and 0x7ea. Login_Wonline retains both direct WOL_Wait_Callback calls (0x3c8 and 0x40d) and no call to the derived destructor. Their raw function sizes remain 2,192 and 1,728 bytes.

The initial direct-placement patch is retained as `direct-placement.diff`. It caused nine mismatching non-relocation bytes in Draw_Player_List at 0x334590, offsets 0x10a2 and 0x10a4 through 0x10ab. VC6 reversed the order of two independent stack reloads. Keeping the original inline override changed the emitted order to constructor, override, deleting destructor, destructor, Spaces_To_Underscores and retained that mismatch. Placing both class declarations by their respective includes fixed Draw_Player_List but changed Pick_Lobby. With the helper declaration left by first use that variant changed OnChannelJoin. The recommended variant keeps the derived class next to its method definitions and removes both regressions.

Compilation used the job's vc6/VC98/BIN/CL.EXE and the project's flags. Its adjacent MSPDB60.DLL matched the supplied original (SHA-256 7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c). A fresh smoke object verified i386 before the screening runs. These are isolated object measurements. The parent runs the full link, per-RVA classification, claim conflict and two-clean-build gates.
