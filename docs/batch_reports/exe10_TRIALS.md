# Round 9 trials

| Single change relative to pin | Equal bytes | Delta | Linked exact | Raw exact | Conflicts |
|---|---:|---:|---:|---:|---:|
| Incoming | 711835 | 0 | 17743 | 17891 | 0 |
| Restore VQA VerTag and ReqTag | 766774 | +54939 | 17743 | 17891 | 0 |
| Move Ground and crate definitions | 711625 | -210 | 17741 | 17891 | 0 |
| Move Get_Mouse_Shape emission | 711815 | -20 | 17739 | 17886 | 4 |

All four rows have 3197 / 427 / 3060 / 0 / 0 at-retail starts in .text / .rdata / .data / .bss / .rsrc. Restoring the VQA definitions changes no per-RVA classification. In the const trial 0x83110 becomes equivalent_header_constant and 0x2446c0 becomes equivalent_end_member. The Map trial moves the two targeted starts 16 bytes closer but worsens five classifications.

The first VQA preflight caught an incomplete job-local library copy and exited before compilation. Once the copy completed, toolchain validation and the fresh i386 smoke succeeded. Separate House tests stopped at a byte-neutral direct link or a failed object check (HOUSE9.md). The archived queue's raw rematch is recorded separately (QUEUE9.md).
