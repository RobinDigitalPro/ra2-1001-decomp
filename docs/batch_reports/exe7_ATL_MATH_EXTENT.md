# ATL ownership and the initialized extent before audio BSS

The reference build is round-5 state5, SHA-256 `887e9fedbf4521f5f802c838f105da810d5aab5804776341b464ad1af31984db`. All addresses below are preferred image VAs. The comparison reads the PE files, VC6 library, numbered COFF objects, source, plan and linker maps offline.

## Seven ATL GUIDs

In state5, the first divergent read-only group begins at section offset `+0x948`. The LINK map names `o00024.obj` from `_map.cpp` as the provider of all seven GUIDs. Each 16-byte value and their entire 112-byte sequence have one match in retail read-only data, at `0x79a510..0x79a57f`.

| Retail | Evidence around the sequence |
|---|---|
| 0x79a430–0x79a48f | Six service and event interface IDs, in Chat, Download, NetUtil order. The state5 map identifies all six in `o00462.obj` from `wonline.cpp`. |
| 0x79a490–0x79a4cf | Four further 16-byte records, each absent from state5 read-only data. |
| 0x79a4d0–0x79a4ff | Three identifiable service class IDs, in Chat, Download, NetUtil order. The same WOL object supplies them in state5. |
| 0x79a500–0x79a50f | A fifth 16-byte record absent from state5 read-only data. |
| 0x79a510–0x79a57f | `IID_IDocHostUIHandlerDispatch`, `IID_IInternalConnection`, `IID_IAxWinAmbientDispatch`, `IID_IAxWinHostWindow`, `IID_IRegistrar`, `CLSID_Registrar`, `LIBID_ATLLib`. |
| 0x79a580–0x79a597 | RTTI pointer followed by the `SimpleWonlineDialogControl` vtable. Its deleting destructor at 0x74a870 and `Is_Cancelled` at 0x730bb0 resolve to `wonline.cpp`. Three intervening base methods resolve to `ownrdraw.cpp`. |

The archived round-5 source experiment removes the ATL dependency from `_map.cpp`. LINK then attributes the seven GUIDs to `wonline.cpp` at `0x799b70..0x799bdf`, in retail order. The same translation unit already supplies the neighboring WOL RTTI. These two observations identify the WOL object as the best supported original provider. The retail image alone cannot recover the physical source filename or the original inclusion route for its MIDL definitions. Current WOL source comments identify `wolapi_i.c` as the origin of the service IDs.

Initialized `GUID_ATLVer30` independently occurs at 0x7e6bb8 in retail, 0x7b85a8 in state5 and 0x7e6bf8 in the repaired probe. The probe still places it 64 bytes above retail. Its four `_map.cpp` functions match all non-relocation bytes in retail and all 18 named relocation bindings. The verifier checks the Map constructor and destructor, both MouseClass base vtables, member destruction, the owned interface pointer, the two generated shutdown labels and atexit. The earlier probe lost 25 initialized-data placements and 3,509 equal bytes against its state2 starting point. The probe supplies ownership evidence only. Future source experiments should identify the five unrepresented WOL records and establish the WOL RTTI and initialized-data ordering before retesting the per-section gate.

## Initialized extent before BSS

| Anchor | State5 | Retail | Retail minus state5 |
|---|---:|---:|---:|
| `_UseCMOV` in detproc.asm | 0x7e98c0 | 0x7e98e0 | +32 |
| `type_info` descriptor in LIBCMT:typinfo.obj | 0x816090 | 0x816f10 | +3,712 |
| First audio-device BSS object, via the pointer at 0x7b78f8 | 0x817f90 | 0x818de8 | +3,672 |

The span from `type_info` to audio BSS is 0x1f00 in state5 and 0x1ed8 in retail. CRT and COM ordering after this anchor accounts for a net **−40 bytes**. Four other CRT type descriptors corroborate the +3,712 displacement near its start. The earlier initialized span from `detproc.asm` to `type_info` accounts for a net **+3,680 bytes**. Together with the +32 already present at `_UseCMOV`, the accounting is 32 + 3,680 − 40 = 3,672.

The stock keyboard member is `LIBCMT:getch.obj`, identified by the map entry for `__getch_lk`. Its complete relocation-free .data is 0x344 bytes and occurs exactly once in each image, at 0x816150 in state5 and 0x818a98 in retail. Stock COFF symbols place `_EnhancedKeys`, `_NormalKeys` and `_chbuf` at offsets 0, 0x78 and 0x340. The mapped `LIBCMT:initcon.obj` input holds the two console handles in 8 bytes at 0x816dd4 in state5 and 0x818de0 in retail. Retail's handles end at the BSS boundary. This confirms the earlier round-5 keyboard finding on the accepted state5 image.

### Two specific spans in the earlier interval

The complete relocation-free .data sections of `detproc.asm` and `olsosdec.asm` are unique in both images. They are 24 and 210 bytes long. In state5, the sections touch at 0x7e98d8. Retail places the five fast-math lookup tables between them. The identical 155,704-byte sequence occurs once in each .data section.

| Table | State5 | Retail |
|---|---:|---:|
| sin_tab | 0x7f0014 | 0x7ea104 |
| asin_tab | 0x7fa024 | 0x7f4114 |
| tan_tab | 0x7fe034 | 0x7f8124 |
| atan_tab | 0x802044 | 0x7fc134 |
| sqrt_tab | 0x80604c | 0x80013c |
| End, exclusive | 0x81604c | 0x81013c |

Retail has **2,060 bytes** between the end of detproc and the beginning of sin_tab, in `[0x7e98f8, 0x7ea104)`. Its first DWORD has value 1 and the rest are zero. Retail also has **2,056 zero bytes** between the end of sqrt_tab and the beginning of olsosdec, in `[0x81013c, 0x810944)`. Together these spans occupy **4,116 bytes**. Once their sizes and the common table payload have been accounted for, the rest of the detproc-to-type_info interval is 436 bytes shorter in retail. This is a net figure across the interval, with no object-level assignment for that residual.

All nine apparent absolute-address hits into the two spans in retail .text fail the corresponding COFF DIR32 relocation check. This leaves their source ownership unresolved. Relative and computed access remain possible. State5 maps all five tables to the late `LinkGlobals.cpp` object, while `fastmath.cpp` names a separate assembly table source. A source-order experiment could move the existing definitions to a dedicated provider in the assembly group and compare the physical placements. Assigning either adjacent span to that provider still requires source or object evidence.

## Reproduction

Run `python -I -B check_atl_math_extent.py STATE5_REPO RETAIL_EXE VC6_DIR [REPAIRED_MAP_PROBE_REPO]`. Each repo argument refers to a tree with its existing numbered objects and LINK map in `out/`. The last argument enables checks against the archived repaired map experiment. The script checks image hashes and reports addresses, lengths and relocation results without exporting image contents.

Both branches of the verifier were exercised on the supplied inputs. This phase produced static evidence and a verifier. No compiler, linker, or target executable was started and no state change was proposed for acceptance.
