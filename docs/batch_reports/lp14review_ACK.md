# ACK

Reviewed the eight manifest-verified inputs, including the canonical C++ handler. Accept P (SHA-256 50a2974d84a28ba61bd939a93bb001d5fba0b47f916ce6753611c4f29c913313) as the base for subsequent work. In lp14’s 8168 comparison, retail branches from +0x27b2 to rollback at +0x2ac7. P preserves that layout. A moves 23 instructions, accounting for all 46 additional aligned edits in the handler. Its four wide reloads persist even as its code section shrinks by eight bytes.

Our archived 22d1ffc1 LESSONS_LEARNED.md independently records rollback separating the two copy paths, a copy-call distance of 98 bytes versus retail’s 17, and 651 of 666 aligned bytes matching in the success path. The second layout splice included success in a 378-tuple range in one trace and excluded it from a 127-tuple range in the comparison. That supports the placement diagnosis. Those traces alone do not establish that the allocator event behind wide also causes the splice.
