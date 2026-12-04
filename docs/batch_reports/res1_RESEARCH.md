# VC6 8168 function order and inline decisions in RA2 1.001

## 1. A direct call survives co-definition on NetShare — proven

The control keeps Net2DecodeGameopt and Set_Player_Has_Scenario in separate compilation units. The diagnostic co-locates the callee and its adapted helper. Moving the callee earlier, later, to first use or into retail order gave the same 5,936-byte caller and eliminated the direct call. It left 137/138 family claims exact. Placing VC6's auto_inline(off) around **only the callee definition** and restoring auto_inline(on) afterward reproduces the separate-object caller at 5,600 bytes. The local comparison confirms the direct E8 with relocation operand at +0x69f, the 176-byte callee, 440 caller relocations and all 2,309 family relocation entries. This establishes a sufficient source-level mechanism on a real family. It does not identify a pragma used by Westwood, or establish that both entire modern files were one historical unit.

Selected sequential screens on the partial merge are below. The switch is applied to the receiving compilation unit. All trials use the same donor control.

|Receiving-unit change|Caller bytes|Direct operand offset|Exact family claims out of 138|
|---|---:|---|---:|
|Separate control|5600|0x69f|138|
|Co-definition, four definition positions|5936|absent|137|
|/Ob1|4592|0x5ca|128|
|/Ob0|4464|0x55c|91|
|/Oy-|5840|absent|90|
|/Gy-|5936|absent|137|
|/O1|3807|0x4e3|54|
|/Os|4081|0x4f5|54|
|auto_inline(off) at callee|5600|0x69f|138|
|auto_inline(off) at caller|5936|absent|137|
|inline_depth(0) at caller|4464|0x55c|137|
|inline_recursion(off) at caller or callee|5936|absent|137|

/Ob1 and /Ob0 are refuted as family-wide fixes on the tested reconstruction. A direct call by itself is insufficient. The delivery patch moves one ownership entry on the pinned base, separately from the six-move diagnostic background; the pinned variant independently passed the same 138-claim test.

## 2–3. Materialization of functions and destructors

On 8168, a generated scalar-deleting destructor followed the first tested constructor or ordinary non-inline destructor. Swapping them changed which one it followed. An earlier unrelated out-of-line virtual did not trigger it. In fixtures, materialized inline bodies defined before address-taking callers followed those callers in first-use order. When both definitions came later, identical references left the bodies at the end in definition order. These observations refute a universal rule that all sections are in textual definition order. They do not prove a general algorithm for every generated helper.

For the real Abstract and AbsType providers, adding inline to the out-of-class ordinary destructor removed exactly its own claim, RVA 0xff90 or 0x10740. Generated deleting sections remained 64 and 144 bytes respectively. An explicit qualified same-unit destruction call did not restore either ordinary provider. Reverting that keyword restored 45/45 and 21/21 claims. Moving the ordinary definition above the first constructor put the generated deleting section immediately behind it while preserving both local counts. On the prior wider Abstract merge, keeping 58/58 local claims still left 31 conflicts. The source change demonstrates emission control locally.

## 4. Inlining order and budgets

The read-only backend hash is 45187b0b6288240f73272a7c61e6329c50048a76e57db3bb87b6f0229e09e27d. Direct inspection confirms that the driver at 0x1072e80a reads a 16-bit field at +0x6d and compares the derived value to 1000 at 0x1072e815. The eligibility path at 0x107313dc reads flags at +0x73. The supplied C2_RULES_3 research gives additional constraints including a pool of clamp(2 × caller front-end size, 1000, 35000), small expansions through size 40 free, and a separate front-end eligibility gate. These units are unrelated to final x86 byte count.

Eight fresh sequential compile-only experiments vary the order of the same call sites while holding the set of calls fixed. In the equal-size case, twelve calls to one declared-inline body and one to a second identical-size body produced eight expanded sites. Placing the second body last left its call intact; placing it first expanded it and one more call to the other body survived. Both arrangements emitted 96 external calls inside the caller. Repeating with tiny early sites left the late candidate expanded in both orders. See analysis/budget.py and budget.json. This directly supports competition between sites in 8168. In NetShare, four callee definition positions gave the same result. A budget explanation for the *historical* caller remains open; the fixture changes call-site order, while the family screen changes definition order.

## 5. Historical object order

See COMMUNITY.md and FEASIBILITY.md. Compiler stamps, startup tables, source-file anchors and E8 relocation targets narrow the possibilities independently. None uniquely identifies every historical translation-unit boundary. The five-family order analysis rejects simple concatenation of the currently assigned pair of source-definition lists in either order. The proof of co-definition addresses one specific call and leaves the upstream family-head placement as a separate question.

The -Gy suffix in the initial /Gy- row was ignored (D4002). A separate valid packing control compared /Ox /Ob2 /GF with and without /Gy. The COFF layout changed from separate sections to shared sections while the caller stayed 5,936 bytes and 137/138 claims exact in both variants. Suppressing auto-inline only at the declaration or at the inline helper also failed. The callee-only pragma worked with its definition on either side of the caller. Five shortened parser prefixes (1,888–4,944 caller bytes), dropping the earlier C handler (5,024), moving K dispatch first (5,936), and pre-site scratch size stress (6,096–8,496) all retained expansion. Thus repeating size-only searches on these source shapes has little justification.

For destructor ordering, two virtual slot bodies available at the constructor were emitted after it in definition order, before the generated deleting body, even when vtable slot order differed. Defining the bodies later put the deleting section at the constructor and materialized the bodies later. Array helper sections followed the first tested function with a nontrivial local array, also after swapping users. A separate constructor consumer referenced the vtable and its generated scalar deleting body referenced the ordinary destructor. An unused inline-only provider emitted zero text. This distinguishes a reference in the consuming object from emission in a different object.
