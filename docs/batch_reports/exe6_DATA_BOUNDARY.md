# Initialized data before the audio device

Static comparison of the accepted state3 build, SHA-256 `3bfe125d4195cd6394d6e789089d8a5fe7164f55b58d0e2915b621028ace4efd`, with retail and the supplied VC6 library identifies the last two retail initialized inputs. The checker reads the images and original objects and emits measurements.

| Boundary or member | Retail VA | State3 VA | Extent |
|---|---:|---:|---:|
| LIBCMT getch.obj, _EnhancedKeys | 0x818a98 | 0x816150 | 0x344 |
| Interior _NormalKeys | 0x818b10 | 0x8161c8 | offset 0x78 |
| Interior _chbuf | 0x818dd8 | 0x816490 | offset 0x340 |
| LIBCMT initcon.obj, __coninpfh | 0x818de0 | 0x816dd4 | 4 |
| Same object, __confh | 0x818de4 | 0x816dd8 | 4 |
| AudioDataStruct, first regular BSS input | 0x818de8 | 0x817f90 | 0xa0 |
| First byte beyond the PE file-backed .data | 0x819000 | 0x818000 | |

The complete relocation-free 0x344-byte .data section of stock getch.obj occurs exactly once in each image. Its alignment is 8. Retail has a zero DWORD after the keyboard table. The two subsequent DWORDs match the complete 8-byte, 4-aligned initcon.obj .data. The retail references in __getch_lk and ___initconin/___initconout identify these globals. The state3 map independently names the two handles. Their positions in the stock archive follow their retail order. The source-controlled game already pulls both members into state3. Copying these tables or handles into a game source file would duplicate 844 bytes of stock storage. Moving the existing inputs changes their placement while preserving their total initialized payload. Their placement explains the different occupants at the tail and supplies no missing storage for the 3,672-byte gap.

The static pointer at VA 0x7b78f8 resolves to the first audio-device BSS object in both images. Its owner contributes 0xac bytes of regular BSS in state3. The four-byte aligned gap before the next audio-events translation unit is consistent with the earlier 27-anchor test. At the two raw ends, the device already begins **before** the boundary, by 536 bytes in retail and 112 in state3. The independent physical accounting is -4096 + 424 = -3672. An audio-local declaration order change cannot alter the start address of its first member.

For the earliest physical extent probe, scan 4-byte words of initialized .data from +0x3840 through +0x45a7, before the state3 ATL GUID. With pairs of apparent in-image pointers excluded, the sole different word is +0x429c, retail 1, state3 0. It follows the last DirectSound literal and precedes the first _astar type descriptor at +0x42a0 in both images. No literal pointer to that DWORD occurs anywhere in the retail file. The DirectSound object ends with its pooled literal, _alpha.cpp and abstract.cpp have no initialized contributions, and the next named input is _astar.cpp. The following descriptor starts at the same address on both sides. The word alone supplies neither an owner nor evidence for an added source global or a change to the following extent. This scan does not identify pointer identity, and excludes the earlier CRT initializer subgroups.

The first named initialized type-layout mismatch in this window’s successor lies at +0x45a8. State3 puts ATLVer30 there, and retail places the INoticeSink descriptor there. That ownership test is independent of the four-byte word at +0x429c. The initialized-data extent causing the remaining absolute BSS displacement remains open.

Reproduce with `python -I check_audio_boundary.py PATH_TO_combinedAudioA PATH_TO_RETAIL_EXE PATH_TO_VC6`. No compiler, linker, or target executable was started for this inspection.
