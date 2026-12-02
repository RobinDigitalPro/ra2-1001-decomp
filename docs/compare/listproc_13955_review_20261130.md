# Review: Codex List_Proc build 13,955 (job bb230275), 2026-11-30

Measured by Claude with `W/analysis/level2/claude_agents/lp11/m.py`, the same tool for both TUs. The tool masks relocations, cuts the
jump tables off and compares them separately, and aligns instructions before diffing. The headers (arraylist.h, dict.h) are identical
to P, and the TUs differ only inside List_Proc.

| | isd2 (instruction differences after alignment) | class split | mnemonic diff | bytes equal at same offset | size |
|---|---|---|---|---|---|
| P (lp12) | **74** | slot 1 / struct 49 / reg 24 | 19h / 182i | 10,503 | 14,544 |
| Codex 12,964 (earlier) | 155 | slot 34 / struct 70 / reg 51 | 23h / 180i | 12,971 | 14,528 |
| Codex 13,955 (this build) | 247 | slot 34 / struct 151 / reg 62 | 36h / 199i | **13,965** | **14,528** |

Retail size: 14,526. All three keep every other claim of ownrdraw.cpp exact.

## 1. The narrow-string length is not 1.001 code (main point)

Codex's TU (ownrdraw.cpp lines 9720-9723, insert-string handler):

```cpp
length = 0;
while (reinterpret_cast<char const *>(string)[length] != '\0') {
    ++length;
}
```

GAME.EXE at List_Proc + 0x2791 (RVA 0x1f0dd1) holds:

```
8b fb        mov  edi, ebx
83 c9 ff     or   ecx, -1
33 c0        xor  eax, eax
f2 ae        repne scasb
8b 7c 24 2c  mov  edi, [esp+0x2c]
f7 d1        not  ecx          (then dec ecx)
```

This is VC6's inlined intrinsic `strlen`, not a counted loop. The original source therefore reads
`length = strlen((const char *)string);`.

Why the loop still scores better on bytes at the same offset:
- An open structural difference earlier in the function (the `wide` head piece around 0x26b7, which leaves us +8 bytes off) shifts
  everything after it.
- The loop produces different code that happens to cancel part of that shift, so more later bytes line up.
- The loop is also a loop block. VC6 weights a variable's register priority by 2^loop depth, so the loop moves register choices, stack
  slots and web splits elsewhere in the function. This is why its struct/slot/reg differences grow (isd2 247).

lp12 measured the trade directly (HUNKS.md): with the real strlen in Codex's 12,964 text, isd2 dropped from 155 to 74, and the
equal-at-offset bytes dropped from 12,971 to 10,503.

Conclusion: the loop compensates for the `wide` difference instead of fixing it. When `wide` is fixed, the loop has to go again, and its
side effects with it.

## 2. Equal-at-offset bytes reward compensations

- One extra or missing byte early on misaligns every later byte. A second, opposite error restores alignment.
- So the 13,955 figure can grow while the number of real differences grows too: 155 to 247 between the two Codex builds, with struct
  differences 70 to 151.
- isd2 aligns the instructions first and counts what really differs. That is the work that is still left.

Request: report isd2 (or an instruction-aligned diff) next to the byte figure, and judge progress by both.

## 3. Smaller points (readability and labels, not bytes)

- LB_GETITEMRECT (lines 10030-10043):
  - The `(unsigned)` casts compile to the same object as the plain int form (lp12 measured this), so they can go.
  - The reuse of `row` and `height` (`row = height; height = relative * height; row = row + height;`) is steering, and it carries no
    `// level-2 1.001: STEERING` label.
- `wchar_t *const &text = node->Data;` and the "text case first" form are labelled STEERING. That is fine as kind 1.

## 4. What would help

1. Replace the loop with `strlen((const char *)string)` and attack the real structural residue: the `wide` head piece at 0x26b7.
   - lp12's lead: what decides it is the priority of `index` when it is popped (−6 with the strlen form, −13 with the loop form).
   - Search with W/tools/level2_ilsplit.py `variants --want wide:9698,9704,9716:ebp` rather than with byte metrics.
2. Report isd2, the class split and the mnemonic profile with every build.
3. Label every kept steering form.

## 5. Subset test (Claude agent lp13, 2026-11-30)
All 16 subsets of the 4 code units between Codex 13,955 and P were built. Pareto front on (isd2, size, linked): Codex 13,955 (247 / 14,528 /
13,965), Codex with P's 0x4c4 and 0x4cf forms = the 12,964 state (155 / 14,528 / 12,971), and P (74 / 14,544 / 10,503). P is the only point
with the real strlen; the other two rest on the counted-loop compensation. Per hunk: A (0x4c4 `original` local, lparam assigned first) under
strlen 198..293; B (`needle` local) neutral under P's A, +18 at 0x4c9 under Codex's A; C (counted loop) rejected; E (0x4cf `!=` order with
`wchar_t *const &text`) 84 (order alone 81, reference alone 79 = plain node->Data); the unsigned casts and comments are object-identical.
Per handler Codex is never structurally better than P. P keeps lp12. Details: batch_reports/claude_lp13_HUNKS.md.
