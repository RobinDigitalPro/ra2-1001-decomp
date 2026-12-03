# Round 4 trial log

Reference image SHA-256 61f532f595ce2b49689f13dc6be60733fe7676a249416b22ce11fdb8f2dcae5c, 572,237 equal file bytes. Exact start counts in section order text / rdata / initialized data / bss / resources are 2270 / 3 / 2551 / 0 / 0.

| Trial | Equal file bytes | Exact start change by section | Outcome |
|---|---:|---|---|
| Move _rtti.cpp before TU_40D8F0.cpp | 572,229 | 0 / 0 / +17 / 0 / 0 | Screening passed. First data placement disagreement advances from +0x19c to +0xdc8. Single byte comparison still first differs at +0x9c. |
| Remove duplicate public game controls handler | 574,350 | 0 / −3 / 0 / 0 / 0 | Rejected. Three SmudgeTypeClass RTTI anchors lose their exact addresses. |
| Same removal plus 64-byte assembly segment alignment | 556,439 | 0 / +59 / −2551 / 0 / 0 | Rejected. Text virtual size falls to 0x383fea, 285 bytes above retail. The next section starts at its correct RVA, but initialized data starts one page too soon. |
| Broad header deferral plus rank | pending | pending | Rejected. A clean build had 17,736 exact linked claims vs required 17,743. |
| Two IAT symbol includes on shortened text | 556,440 | 0 / +60 / −2551 / 0 / 0 | First .rdata start now exact. .data still fails. |

## Later trials

- The first A-star change retained the raw and linked classifications and added three exact code starts. Expanding the named SDK definitions reduced unmapped read-only starts from 379 to 327.
- Placing the nine ADVAPI imports restored 10 consecutive IAT positions including the terminator. The first misposition moved to +0x28. Inverting the measured LINK permutation independently for each library restored all 383 slots including terminators, in order, at the original RVAs. The next .rdata placement discrepancy was the debug directory at +0x600. IAT *contents* still differ from the first byte as the name RVAs are shifted.
- Removing the unused out-of-line control-tip helper outright disturbed two operands in Control_Proc. Keeping both its declaration and its body as inline C++ retained the original class in the single-build screen on state5, added 50 exact .text starts and raised equal bytes to 578,760.
- In the audio provider screen on the state2 base, conditional class definitions advanced the first misplaced .text start from +0x580 to +0x9ea0 and gained 13 code starts. Three .data starts became misplaced and class definitions differed between translation units. With identical class definitions the same displacement improved, but 17,886/17,891 raw claims matched, with 398 symbol conflicts. Five linked functions acquired code mismatches and two further classifications regressed. Neither audio variant was accepted.
- The first scored BSS owner, AudioEventsCount, moved by −3,908 bytes. The start of its object was −3,680 bytes and the internal order accounted for the other −228. A VQA source trial restored two strings and 112 physical bytes, narrowing the displacement to −3,796. It lost 379 equal file bytes and advanced no owner-count or first-divergence gate. Two nearby zero runs lack confirmed ownership.
- Object relocation inspection found 13 code references in seven translation units to the GenericNode / GenericList destructor fallbacks, and two debug references in the fallback provider. The three scalar deleting destructor wrappers select a single linker provider. Source visibility and selection both matter before retiring those bodies. Use tools/coff_callers.py with a built repository, its out/build/obj directory and decorated symbols.

## Repeated symbol split on fixed objects

On the state6 object set, two separate links and VC6 REBASE symbol splits produced different images. After the allowed timestamp and MISC normalization, a direct comparison localized the variation to the checksum at file offsets 0x158–159 and two timestamps at 0x385620 and 0x38563c in former debug-directory slots. The placement screen gained 14 .rdata starts and moved the first discrepancy from +0x600 to +0x768. Adding LINK /Brepro on the state7 object set also produced different hashes on two repeats. The experiment fails the reproducibility gate and is excluded from all cumulative patches.
