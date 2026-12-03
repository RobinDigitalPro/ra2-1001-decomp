# Structural family results

The starts column counts distinct paired starts across all sections. An em dash means the candidate failed its object check before linking.

| Family | Bundle | Result | Change in starts | Raw exact | Symbol conflicts | Linked exact |
|---|---|---|---:|---:|---:|---:|
| bitfont | cand1 | failed | -513 | 17887 | 316 | 17740 |
| gadget | cand2 | failed | +0 | 17891 | 0 | 17743 |
| event | cand3 | failed | -21 | 17880 | 445 | 17732 |
| egos | state1 | accepted | +21 | 17891 | 0 | 17743 |
| bfiofile | cand4 | failed | +0 | 17891 | 0 | 17743 |
| campscor | state2 | accepted | +1 | 17891 | 0 | 17743 |
| beacon | cand5 | failed | — | — | — | — |
| abstract | cand6 | failed | — | — | — | — |
| abstype | cand7 | failed | — | — | — | — |
| coopcamp | cand8 | failed | — | — | — | — |
| dropship | cand9 | failed | -434 | 17891 | 0 | 17744 |
| netshare | cand10 | failed | — | — | — | — |

## Evidence

- **bitfont**. .text -49 starts; .data -464 starts. 4 RVAs acquired changed nonexact classifications. The edit audit found new entries in pickfix, labels, folds.
- **gadget**. Every section retained its start count.
- **event**. .text -21 starts. 13 RVAs acquired changed nonexact classifications.
- **egos**. .text +21 starts. The 21 newly aligned code starts are individually listed in changed-text-starts.json. Reproduced in two clean builds.
- **bfiofile**. Every section retained its start count. The removed object supplied linker directives and no claimed functions.
- **campscor**. .bss +1 starts. The newly aligned symbol was FPSCounter::ReducedEffects at RVA 0x656758. All 13 initializer claims were already provided by the retained translation unit. Reproduced in two clean builds.
- **beacon**. Draw_On_Radar retained 608 bytes but changed 32 bytes outside relocations and shifted three Map references. The other 40 claims held.
- **abstract**. VC6 omitted the ordinary AbstractClass destructor at RVA 0xff90. Its generated deleting destructor remained in the original build position.
- **abstype**. VC6 omitted the ordinary AbstractTypeClass destructor at RVA 0x10740. Its generated deleting destructor remained in the original build position.
- **coopcamp**. All 21 multi-provider definitions and 13 CRT slots were attributed. Clear_Saved_Campaign at RVA 0x8e650 shrank from 704 to 656 bytes, first difference +0x11.
- **dropship**. .text +3 starts; .data -438 starts; .bss +1 starts.
- **netshare**. Net2DecodeGameopt at RVA 0x1beaf0 grew from 5600 to 5936 bytes. VC6 inlined the formerly direct Set_Player_Has_Scenario call. Seven moved bodies retained their raw COFF bytes.

The conditional mpcoop, wdtsel, netdlg2 and uicmnds sequence ended at the failed NetShare gate.
