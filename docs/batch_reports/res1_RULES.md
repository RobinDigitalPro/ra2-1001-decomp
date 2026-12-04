# VC6 8168 rules for the guide

- On the tested NetShare pair, scope auto_inline(off) around the unmarked callee definition and restore auto_inline(on) immediately after it to preserve the direct call while retaining unrelated inlining.
- Check every family body and relocation target after a compilation-unit change. /Ob1 reproduced a direct E8 here while breaking ten claims.
- Distinguish callee definition order from the IL order of competing call sites. In the 8168 budget fixture only the latter changed which of two equal-size candidates expanded.
- Inspect compiler warnings when testing flags. /Gy- was ignored by this compiler; compare effective configurations and verify actual COFF section grouping.
- In the tested classes the first eligible constructor or non-inline destructor triggered the deleting body. Already available virtual bodies could intervene in definition order.
- In the two tested providers an out-of-class non-inline ordinary destructor emitted the required standalone body. An explicit same-unit qualified call to its inline counterpart did not guarantee emission.
- Verify relative spacing and absolute address independently. The NetShare pair is 176 bytes apart in both retail and the demo while both demo starts remain 0x3410 late.
- Treat a direct call, a shared basename or a monotone initializer table as evidence for a boundary hypothesis; record the independent observation needed to distinguish rival boundaries.
