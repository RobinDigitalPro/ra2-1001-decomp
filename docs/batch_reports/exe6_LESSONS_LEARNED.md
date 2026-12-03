# Findings from round 5

* Moving the existing GenericList destructor into its using translation units removes 160 bytes from the linked image. Inlining GenericNode as well removes a further 64, crossing the desired text length. A small net length difference can conceal much larger missing and extra contributions.
* Reproducible MSVC linker flags alone do not ensure reproducible split debug output. Absolute temporary and library paths affect the CodeView size and then the image checksum. Use fixed logical paths and test physically different checkout lengths.
* The position of a vtable and the addresses stored in it can be recovered independently. Seven consecutive retail pointers identified the Subzone vector's earlier emitting translation unit. This is stronger evidence than the choice of a provider in metadata.
* The preceding audio-device BSS plus its linker alignment ends where expected relative to the audio-event BSS. All 27 internal offsets can match while every address still differs by the same amount. An extra zero-filled buffer would disguise this distinction.
* Moving an initializer can correct hundreds of data slots while breaking an exact function in its former owner. Always compare linked instruction status by RVA and count at-retail entries separately for each section.

* Empty functions with the same machine code can pass raw verification under the wrong name. Check upstream neighbors and retail vtable slots. Slot 308 and slot 240 give independent identities even where both implementations return immediately.
