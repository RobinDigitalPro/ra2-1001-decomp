# Address convergence

The uniform GScreenClass header with localized calibration passed. It matches 711,835 whole-file bytes (+18) and 3,197 .text starts. Raw claims 17,891/17,891, no conflicts. Linked exact 17,743, no per-RVA classification regression. The independent clean builds have SHA-256 77dc9db20bd6f7295974fff74861ace3c463b18296163d8f336b6b250c76f722.

The first text divergence remains the pointer initializer at section offset +0xc0d0. Its retail initializer registers 0x40d0f0. The uniform build places that destructor at 0x40d1c0. The preceding Map initializer and destructor still match their retail start addresses.

The initialized-data and BSS work localized upstream deficits without establishing a provider. The BSS physical front lies 3,656 bytes early. Resource placement is 8,192 bytes early virtually and 4,096 bytes early on disk. All 109 leaves match. See DATA8.md for the two distinct BSS boundary conventions.
