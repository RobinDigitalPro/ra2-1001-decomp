# End-phase step 2 study: missing definitions (Claude agent link3, 2026-11-30)

Study only. No source was edited for this. Data: `result/step2_globals.json` (one row per symbol). Tools: `study/step2.py` (read-only), `study/mkglobals.py`.

**Headline:** 768 unresolved data symbols (654 globals, 114 GUIDs) after link3's name batches. For 393 of them the owning TU is already
indicated: 223 by retail data order and 170 because exactly one referencing TU lies in the module span. The 114 GUIDs sit in eight
contiguous `.rdata` clusters. Community sources define 99 of the GUIDs and 236 symbols in total. Proposed first batch: the 220
zero-initialised `.bss` globals whose owner is fixed by retail order.

## Input and method
- Strict link `link3/build/b17` after link3 batches 9-17 (LNK2001 3448). This is the same set the later batches see, because batches 18-29 rename only code.
- Retail section of each address, from the `RA2Original/GAME.EXE` section table: `.rdata` 0x785000-0x7b3b8e; `.data` initialised up to 0x819000; `.bss` (the uninitialised tail of `.data`) up to 0xb11e44. The PE base relocations show whether a retail word is a pointer.
- **Owner by retail order:** the nearest defined, non-COMDAT data symbols below and above the address, taken from the current objects (link3 baseobj/objcur, bound through level2_symbols). When both belong to one TU, that TU is the owner. A module's `.data` and `.bss` contributions are contiguous. The anchor TU order in `.data`/`.bss` follows the `.text` module order (lowest claimed RVA), with only 17 inversions in 561 steps.
- **Span:** when the two anchors belong to different TUs, the candidates are the TUs between them in module order. `one_referencing_tu_in_span` means exactly one of those candidates references the symbol.
- **Community:** a column-0, non-extern definition (or `DEFINE_GUID` / `IID x =`) of the same plain name in the src or include folders of mischa85, gibbo101 or meastes. The checkouts were only read.
- **Initializer:** the first 4 retail bytes, zero or not, and whether a base relocation exists there. `dynamic_initializer_tus` lists the `_$E` functions whose relocations reach the symbol.

## Numbers
| class | count |
|---|---|
| data `.bss` | 547 |
| data `.data` (61 with non-zero retail bytes; no base-relocated pointers) | 65 |
| data `.rdata` | 25 |
| data without a level2_symbols address | 17 |
| GUID `.rdata` (8 clusters, 0x78ca70-0x79c568) | 111 |
| GUID without an address | 3 |
| owner by retail order | 223 |
| exactly one referencing TU in the span | 170 |
| span ambiguous | 341 |
| no anchor / no address | 14 / 20 |
| community-defined (meastes 235, mischa85 100, gibbo101 44) | 236 |
| reached by a dynamic initializer (`_$E`) | 5 |

Owners with the most symbols: m85 wonline.cpp 142, ra2 TU_4D2270 43, m85 ownrdraw.cpp 32, m85 init.cpp 25, m85 _script.cpp 10. The rest have 8 or fewer each.

## Proposed batch order
1. **S2-1 `.bss` with an owner by retail order (220).** Add zero-initialised definitions (`Type Name;`) in the owner TU, in retail address order.
   - These add no code, but a new global can still shift counts in count-sensitive claims. The wonline typedef in batch 17 showed this. Gate every TU with the checker.
   - Start with the small owners. Do wonline (142) and ownrdraw (32) last. ownrdraw must stay clear of List_Proc counts.
2. **S2-2 GUIDs (114).**
   - Values come from the 16 retail bytes and are cross-checked against the community `DEFINE_GUID`s (99 found).
   - The eight contiguous clusters suggest one or a few GUID-defining modules (an INITGUID TU per interface family). Place each cluster in the TU at that `.rdata` position.
3. **S2-3 `.bss` with exactly one referencing TU in the span (109).** Same form as S2-1. Confirm each one in a link map before accepting.
4. **S2-4 initialised `.data` (65).** Initializers come from the retail bytes. None is a base-relocated pointer, so all are plain values. Use the community initializer where one exists.
5. **S2-5 `.rdata` (25) and the ambiguous `.bss` spans (211).**
   - Decide the module boundary inside each span by a placement experiment: link with a candidate split and compare the map offsets (final1 layout.py).
   - Small spans first.
6. **S2-6, investigate (34 symbols).** In `proposed_batch`, 24 of them carry S2-6; the 3 address-less GUIDs are filed under S2-2 and the 7 anchorless `.rdata` symbols under S2-5.
   - 20 symbols have no level2_symbols address: 3 GUIDs (`CLSID_TeleportLocomotionClass`, `IID_ILocomotion`, `IID_IPiggyback`) and 17 globals, mostly WOL/lobby (`g_PlayerReady`, `g_ConnectionStatus`, `FirewallHelper`, `GameHostName`, ...). Many look like m85 (1.006) names. They need an address binding or a name fix first, not a definition.
   - 14 have no anchor:
     - Seven sit at the start of `.rdata` (0x785a70-0x785cf4: `Keys`, `Theaters`, `TheaterSuffixes`, `DefaultLightAngle`/`DefaultCameraAngle`). `SourceName` is unresolved under two decorations at one address (`QBQBD` const and `PAPBD`): that is a data name pair to unify, like the code pairs.
     - Seven sit at the end of `.bss` (0xb102bc-0xb10ab8: packet-loss reporting flags, `_kickmessage`, `FadeLevel`/`FadeInverse`), past the last defined anchor.

## Caveats
- Ownership by order assumes that the retail data order follows the object order. The 17 inversions (out of 561) show this is not exact everywhere.
- An anchor can itself be a misattributed definition. Check the listed below/above anchors before you add a definition.
- The community match is by plain name only. It is a lead, not proof of type, initializer or owner.
- The study used the objects of the current tree, so later batches that move data definitions change the anchors. Rerun `study/step2.py` after each step-2 batch.
