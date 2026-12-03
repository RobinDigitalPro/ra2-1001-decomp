# Verification method

The reference is the published commit 833e03896d211d3c7439369a1cfab7d74210d7bf. Its known image SHA-256 is 60bd2dd51b82acba59e7875da9453294cab1046dd798e2ef7632a1b5f9070d67. The retail image supplies the comparison input. The builds and measurements run offline without launching either image.

1. Compile with the pinned VC6 kit after its loader and i386 smoke test. Keep source variants and build outputs in separate trees. Compare function bytes, relocation bindings and initializer references at object level before an expensive link.
2. Build through the pinned project's normal build and verification entry point. Measure whole-file byte equality, every section's symbol placement and the linked per-RVA classification against the integrated reference. Account for gains and losses at positions independently of raw function matching.
3. For a proposed state, check the exact compiled objects named in the build receipt using the pinned full matcher. Require all 17,891 claims exact and zero conflicts. Rebuild independently from clean inputs and compare the complete image SHA-256.
4. Require the whole-file number and each of the five section counts to stay at least as high as the last accepted state. Record any rejected trial and its evidence. Per-section gains alone do not qualify a state.

For each promoted state the two clean directories reported 0 cached units and produced the same image digest. The pinned raw checker read the actual linked object receipts. Per-RVA linked classifications, whole-file equal bytes, and per-section retail starts were checked against the pin and the preceding accepted state. Section byte gains use the retail file ranges.
