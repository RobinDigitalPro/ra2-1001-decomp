# Round 3 result

Apply state2/change.diff to 0875168e0f7e2208fe0d8e4c9ff73dbe3473ce9b. It contains both accepted changes. For an order-only integration use state1/change.diff on the same commit.

| Build | Equal absolute bytes of 4,387,088 | Gain | Linked exact | Exact object claims |
|---|---:|---:|---:|---:|
| Integrated baseline | 572,163 | — | 17,743 | 17,891 |
| ToolTip order | 572,221 | 58 | 17,743 | 17,891 |
| ToolTip order and two SuperClass moves | 572,237 | 74 | 17,743 | 17,891 |

Each accepted state reproduced its own image SHA-256 in two independent clean builds. Per-RVA classifications and zero symbol conflicts were preserved. The final image is 4,382,992 bytes, with 3,814,851 differences against retail including the length difference. Its SHA-256 is `61f532f595ce2b49689f13dc6be60733fe7676a249416b22ce11fdb8f2dcae5c`. Both source moves preserve function symbols and transfer ownership of Remove and Set_Ready to m85. Retail contribution runs fall from 787 to 785.

On both the baseline and accepted image, independent evidence accounts for every missing pointer slot in 1,768 of the 1,800 data definitions flagged by the official checker. The checker itself still reports 1,800 unresolved and 15,846 exact. Its value-error and relocation-mismatch counts are zero. The audit changes evidence coverage only.

The WDTSel and complete Super merges have useful provider evidence. Both are archived as rejected candidates. The executable remains short of retail identity.
