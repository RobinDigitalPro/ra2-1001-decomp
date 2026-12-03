# Family trials

| Family | Bundle | At-retail delta | Raw exact | Conflicts | Linked exact |
|---|---|---:|---:|---:|---:|
| netshare | cand1 | 0 | 17891 | 0 | 17743 |
| mpcoop | cand2 | 0 | 17891 | 0 | 17743 |
| wdtsel | cand3 | 0 | 17891 | 0 | 17743 |
| beacon | state1 | 26 | 17891 | 0 | 17743 |
| netdlg2 | cand4 | 0 | 17891 | 0 | 17743 |
| uicmnds | cand5 | 0 | 17891 | 0 | 17743 |
| bitfont | cand6 | 0 | 17891 | 0 | 17743 |
| abstract | cand7 | -511 | 17891 | 31 | 17743 |
| abstype | cand8 | 0 | 17891 | 0 | 17743 |
| event | state2 | 3 | 17891 | 0 | 17743 |
| coopcamp | state3 | 13 | 17891 | 0 | 17743 |
| dropship | state4 | 3 | 17891 | 0 | 17743 |

## Supplier overlap and caller fan-out

Counts use the integrated image build. Shared definitions count named external COFF definitions in both sibling objects. Caller sections count distinct code sections containing an E8 REL32 call to either provider. External callers exclude both siblings. These values include unselected COMDATs and exclude indirect and already-inlined calls. The ranking sorts by supplier overlap followed by external caller sections.

| Family | Shared definitions | Direct caller sections | External caller sections |
|---|---:|---:|---:|
| wdtsel | 80 | 53 | 33 |
| mpcoop | 67 | 474 | 454 |
| uicmnds | 54 | 128 | 117 |
| coopcamp | 53 | 96 | 86 |
| netshare | 13 | 560 | 529 |
| abstract | 8 | 257 | 257 |
| netdlg2 | 2 | 435 | 422 |
| event | 1 | 448 | 434 |
| abstype | 0 | 112 | 112 |
| dropship | 0 | 79 | 76 |
| bitfont | 0 | 80 | 72 |
| beacon | 0 | 47 | 44 |
