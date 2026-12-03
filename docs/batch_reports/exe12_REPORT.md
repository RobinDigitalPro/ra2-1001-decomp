# Round 11 result

Adopt state1 against a0aaf6ee2f07702a698295e92e138dc24e238fbb. Moving the existing Is_Tournament_Session definition between its two Wstring neighbours recovered all 21 predicted retail .text starts and 442 additional same-offset bytes. Two independent clean builds of 547 translation units each produced SHA-256 4867516ccbd9122973c4d79635647798aae3f217b0cbe919ad08241af6081c3e. Raw verification matched 17,891 of 17,891 with zero conflicts. All linked classifications were preserved, including the pre-existing mismatch. The whole image remains open.

cand1 places the two Crate objects at the predicted addresses relative to the surrounding layout but costs 118 equal bytes. cand2 gains 124 equal bytes but loses the raw and linked match for CChatEventSink::OnChannelJoin at RVA 0x34cb20. Both are retained for analysis. The WorldDom constructor trial reproduced the baseline hash. SESSION has 4,000 bytes without proven ownership. See SESSION11.md for the evidence and PROPOSALS.md for the next tests.

TRIALS.md compares all measured states. Each candidate directory contains its patch against the same starting revision and its measurements. Apply state1 alone to reproduce the accepted change. The work used isolated builds and static verification. No game executable was launched.
