# VQA contribution order

The incoming .data objects put the unique 136-byte default configuration at 0x7e9800 (retail 0x7e97b0). The last task string is aligned at 0x7e988c (retail 0x7e983c), occupying 0x28 bytes in o00482 section 34. This inherited +0x50 displacement is already visible at WDTChoice.ini, retail 0x7e8bac vs build 0x7e8bfc. The two 16-bit BlitPlain and BlitTrans RTTI entries swap order without changing this interval's extent.

After the string, o00488 cmathstuff.asm has an empty .data section with 16-byte alignment, whereas o00489 contains the 0x70-byte version records with 4-byte alignment. Retail VerTag starts immediately at 0x7e9864; ReqTag is at 0x7e98b0. Incoming starts are 0x7e98c0 and 0x7e990c. The new source link rank orders the version unit directly after the task unit. No object bytes were edited. Predicted and measured file-score change +13. Both tags move back 12 bytes; the following alignments retain all subsequent section-start counts.
