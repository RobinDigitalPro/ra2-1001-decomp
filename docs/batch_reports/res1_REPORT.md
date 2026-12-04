# VC6 emission and NetShare placement

Candidate 1 restores the retail order and spacing of Set_Player_Has_Scenario and Net2DecodeGameopt. Retail starts are 0x5bea40 and 0x5beaf0. Rebuilt starts are 0x5c1e50 and 0x5c1f00. Both functions now sit 0x3410 above their targets and are 176 bytes apart. The parent placed the caller first.

The patch moves the public callee and its private inline helper into the caller's translation unit. Disabling automatic inlining around the callee definition restores the direct call. All 138 family claims and 2,309 relocations pass. Four placement controls alone failed to restore the call. This establishes a reproducible source construction. The original build settings remain unknown.

| Whole-image measure | Parent | Candidate |
|---|---:|---:|
| Starts at retail addresses | 8,077 | 8,077 |
| File bytes matching at original offsets | 755,819 | 755,830 |

Both independent clean builds compiled 543 of 543 units and produced SHA-256 `1eba66f0e5abe05d64575c3d2e834b1af49a2f9c25e25706e5f942b1044efa09`. Both passed verification, with 17,891 raw claims exact, zero symbol conflicts and identical linked classifications. One pre-existing linked byte mismatch remains.

For replay, start from `07536815cafb97f0c2772d7eb2ad590e50fad862`, apply [the accepted parent changes](cand1/parent.diff), then [the candidate](cand1/change.diff). Compare [family measurements](cand1/family.json) and [both whole-image checks](cand1/gates.json). The generated image was never launched.

Keep this as a research candidate. For the next placement experiment, trace the first contribution before the pair that introduces the common address offset. Promote a change after checking absolute starts and all existing claims.

[Research](RESEARCH.md) · [Feasibility](FEASIBILITY.md) · [Community findings](COMMUNITY.md) · [Rules](RULES.md) · [Lessons](LESSONS_LEARNED.md) · [Proposals](PROPOSALS.md)
