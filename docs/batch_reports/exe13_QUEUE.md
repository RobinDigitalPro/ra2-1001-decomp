# Queue local verification

Compiler preflight used the job copy at temp/vc6/VC98/BIN/CL.EXE (SHA-256 d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c). The adjacent MSPDB60.DLL matched the original COMMON/MSDEV98/BIN copy (SHA-256 7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c). A fresh smoke compile emitted an i386 COFF object with a function symbol. Windows loader dialogs were suppressed before starting CL. The gauge was sequential and used the build's relative-path CL flags.

The candidate touched only two C++ translation units, their claim records, one external data symbol record and the REMATCH ledger. It changes no compiled objects. See REMATCH_ADD.md for the gauge, relocation offsets and per-TU checks. The integration run owns whole-image metrics, diagonal section counts, and the independent clean-build test.
