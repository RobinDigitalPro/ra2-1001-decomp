# Initialized data and zero-initialized storage

The strict clone's mapped segment 3 is 32 virtual bytes shorter than the supplied reference build. The maps agree on all 9,102 segment-3 public (symbol, owner) pairs. The table gives offsets relative to the beginning of that segment.

| Contribution or anchor | Reference | Strict clone | Strict minus reference |
|---|---:|---:|---:|
| Initialized .data subgroup starts | 0x3840 | 0x3840 | 0 |
| First reordered type descriptor, VectorClass<Cell>, o00029.obj | 0x6808 | 0x6838 | +48 |
| TXT_SHADOW literal in the same object | 0x6984 | 0x697c | −8 |
| detproc.asm's _UseCMOV | 0x358b0 | 0x358a0 | −16 |
| .bss starts | 0x63f70 | 0x63f60 | −16 |
| COMMON ___mbulinfo | 0x35a760 | 0x35a750 | −16 |
| COMMON __mbcasemap | 0x35a780 | 0x35a760 | −32 |
| End of segment | 0x35bae4 | 0x35bac4 | −32 |

The initialized subgroup measures 0x60730 versus 0x60720. Descriptor permutations start in o00029.obj and also affect several later inputs. The detproc initialized COFF section requests 16-byte alignment. The earlier alignment differences settle at −16 there. The second 16 bytes arise between the two COMMON anchors. Both builds place __mbcasemap at an address divisible by 32. The .bss subgroup measures 0x2f7b74 versus 0x2f7b64. Both builds have 0x64000 bytes of file-backed segment 3. clone/docs/BUILD.md describes folder-sensitive RTTI COMDAT emission. The comparison locates the alignment effects; it does not isolate a single compiler input that caused each permutation.

The math table anchors _sin_tab, _asin_tab, _tan_tab, _atan_tab and _sqrt_tab all lie 0x4ef0 past their retail VAs in the strict clone. Their spacing already agrees. The existing dat1_ENTITIES.md identifies the retail position between the processor detection and smart-deformation assembly. LinkGlobals.cpp also supplies globals in other units' retail ranges, including zero-initialized storage. Placing the entire translation unit before smartdeform_.asm would overshoot the required start by roughly 0x1700. The previously measured g_UserInfo/Ground/CrateData/CrateWater relocations reduced imgcheck exactness in the dat1 trial. These observations favor isolating the table owner in a separate source unit in a later data-layout phase.

## An isolated pre-link trial

crt_subsections.py reads the prepared COFF objects, the selected image, the original and step2_input.json. All 3,582 compiled initializer slots resolve to unique retail slots through paired game-function addresses. The 347 nonempty .CRT$XCU input sections have one i386 DIR32 relocation per slot and zero addends. The default trial finds closed intervals of blocks whose target slots form disjoint, individually ordered retail intervals. Only two such intervals need reordering. Slot ordinals are zero-based.

| Retail slot interval | Current order | Proposed order |
|---|---|---|
| 3288–3365 | WDTSel, WDTGameOptions, wdthistory, wdtmap, wdtnet, WDTProps | WDTGameOptions, wdthistory, wdtmap, wdtnet, WDTProps, WDTSel |
| 3462–3520 | wonline, TU_72F2B0 | TU_72F2B0, wonline |

The trial renames only the COFF section name and its static section-definition symbol. Three short subsection names from .CRT$XCB through .CRT$XCD encode the desired ordering between .CRT$XCA and .CRT$XCZ. Because LINK sorts subsection suffixes and preserves input order among equal suffixes, the rest of the response file and the contents of all object sections may stay as compiled. The --mode all alternative orders every block by its earliest retail target, including blocks whose targets interleave.

| Static comparison over 3,582 pointer slots | Existing | Default trial | All blocks |
|---|---:|---:|---:|
| Slots with the correct retail target identity | 211 | 348 | 2,424 |
| Equal bytes at matching offsets within .data | 3,807 | 3,808 | 3,832 |
| Equal bytes at the clone's absolute file offsets | 3,185 | 3,188 | 3,175 |

Both modes passed the hash, slot, object layout, symbol and permutation checks against the strict build. The deltas above assume unchanged target addresses. A relink is needed to verify the resulting image. For a build trial, use --stage to emit modified objects into a fresh private directory. Overlay the staged objects on an isolated copy of the exact linker inputs. Preserve response-file order and options. After linking, compare slot order, map placements, the complete raw-byte equality count, imgcheck, CRT and section sizes. This investigation read the source, linker inputs and images and ran the analysis helper. The trial awaits a relink.

