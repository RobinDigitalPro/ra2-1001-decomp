# Linked trial results

| Change against integrated baseline | Equal file bytes | Decision |
|---|---:|---|
| netdlg2 rank rotation | 572,155 | Lower |
| isotype rank rotation | 572,116 | Lower |
| ToolTip rank rotation | 572,221 | Accepted as state1 |
| TU_410A40 rank rotation | 572,092 | Lower |
| Complete WDTSel merge | 570,786 | Lower by 1,377 |
| Complete Super merge | 572,307 | Rejected by linked function checker |
| Two SuperClass moves alone | 572,179 | Kept for cumulative test |
| Two moves with ToolTip order | 572,237 | Accepted as state2 |

WDTSel put the scalar deleting destructor in WDTConflict at retail RVA 0x31c880 and the vector destructor in WDTCampaign at 0x31bb20. The candidate preserved 177 WDT claims and 1,014 additional checked functions. Folds fell from nine to four and picked providers from 60 to 58. Across common symbols 5,215 .data, four .rdata and 1,328 .bss addresses changed. See candidates/wdtsel and placement.json.

Complete Super preserved 10,704 bytes and 549 object relocations in the targeted check. It removed a redundant 432-byte deleting-destructor provider and kept the 32-byte provider. The full image regressed at Reposition_Sidebar (RVA 0x2770d0), from equivalent_end_pointer_same_object to byte_mismatch. See candidates/super.

| Workaround disabled alone on state2 | Outcome |
|---|---|
| cellfix | 140 duplicate-symbol diagnostics, LNK1169 |
| pickfix | Four duplicate-symbol diagnostics, LNK1169 |
| labels | Four unresolved externals, LNK1120 |
| fold | Link succeeded, 332,471 equal bytes, down 239,766 |

All four remain enabled in state2.
