# Lessons

- Align raw-file coordinates, section-relative coordinates, or symbol-relative coordinates according to the question. Each answers a different question about sameness.
- A VC6 static callback can have its own aligned COMDAT and an unambiguous decorated name while still being ignored by /ORDER.
- Audit post-link hooks in vendored code before a strict replay. The documented CLI names alone do not describe the RTTI attribute transformation.
- Resource contents can all match while resource-directory RVAs and absolute file positions differ. Rebase parsed data-entry RVAs to distinguish those effects.
- A zero-filled .bss contributes to virtual size without physical file bytes. A symbol-to-symbol gap is an upper bound on the extent of the first symbol.

In this build, giving 3,960 private COMDATs unique /ORDER keys gained 798,850 absolute matching positions. Sorting public symbols alone had left 385 ignored names. Unique inline COFF names retained relocation indices. CRT target identity gives a second independent signal when function RVAs still move. The improved CRT ordering preserved the compiler's internal order within each TU.
