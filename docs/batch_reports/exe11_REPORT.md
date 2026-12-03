# Round 10 result

Use state2 against Git commit 6e69a6de253c3a7c652d7b8ad607bcd046069daf. Ordering the VQA records directly after task.cpp and moving only Ground to const.cpp produced 766,873 equal file bytes, up 99 against the integrated round-9 image. Both changes were also measured independently.

State1 SHA-256 38c73ceb52a032ffab1068b050c4acca180f4fa29927d4417523f6ce356e6249
State2 SHA-256 66213117445c08f9d662f728899f58767b218186ea285c8883c3ae153e2c38e4

Two clean builds per state agree. Each accepted state has 17,891/17,891 raw claims exact, zero symbol conflicts and 17,743 linked exact. Every per-RVA classification and the five section-start counts were preserved. All 109 resource leaves verified. See NUMBERS.md in each state for first divergence by section. All comparisons used static files. No image was executed.

SESSION10.md and MATH_MAP_HOUSE10.md identify what the data extents prove and what remains unknown. VQA10.md and CONST_QUEUE10.md document the two accepted source changes and the reasons for keeping queue ownership unchanged. The overall image still differs from retail.
