# ica1 TRIED: OwnerDraw::Init_Control_Animation 0x1e04d0 (2026-12-02)

Base: ica1/base = P src + metadata copied 2026-12-02 (ownrdraw.cpp sha256 ba159520...; P has since changed one List_Proc line
only, see RESULT_SUMMARY). Scorer: ica1/tools/ex.py (W/tools/level2_ex.py, `ica` target, work dir ica1/work); every variant
also checked every ownrdraw.cpp claim (badclaims) and the sibling fingerprints. Priorities: W/tools/level2_prioterms.py
(R22/R23, hardware trace of C2.DLL 8168, read-only). Full per-variant lines: evidence/tried.log; spec files: evidence/specs.
`diff` = differing bytes of 1,021; `isd` = ex.py masked instruction diff; order = first-pass pops of window / record / parent.

| # | family | variant(s) | diff | isd | first-pass prio and register | verdict |
|---|---|---|---:|---:|---|---|
| 0 | current P text | cur, g0 (generator reproduces it) | 96 | 99 | window 146 esi, record 115 edi, parent 108 ebp | baseline; 1.001 = parent esi, window edi, record ebp |
| 1 | gibbo lead: `return TRUE;` in the frame-count arm | retframe, g_yr_ret | 96 | 99 | record 115 -> 119, order unchanged | same bytes, no effect |
| 2 | Is_Image_Mode3_Control body (no kind / kind without null test) | m3nokind, m3kind | 96 | 99 | unchanged | no effect on ICA (m3nokind also flips Control_Proc) |
| 3 | `unsigned int parent` (no 12 casts) | uparent | 524 | 91 | window 161, parent 145, record 130 | Mode3's getPointer refused (inline budget, 992 B); gap 38 -> 16 but wrong pattern |
| 4 | **YR control flow** (gibbo YR 0x60A5B0: mode chain, then `if (!animated)` image / else shape) | g_yr | 697 | 72 | **parent 129 esi, window 122 edi, record 77 ebp** | right registers but Typing_Sound expanded, Mode3 called (inline pattern) |
| 5 | YR flow x spellings (no temps, all casts, all Animation(), unsigned parent) | yr_nt, yr_cast, yr_wrap, yr_*_nt, yr_up* | 739-892 | 185-294 | mixed | inline pattern wrong in every one |
| 6 | DIAGNOSTIC (kind 2, not deliverable): YR flow + one empty inline probe call before `if (!animated)` + dead pads | yrp1_6..12, yrup1_9..15 | 128 | 57 | window 146 esi, parent 108 edi, **record 103 ebp** | 1.001 inline pattern restored; record right, window/parent still swapped |
| 7 | same with 2 probes | yrp2_* | 537-624 | 69-121 | - | pattern wrong |
| 8 | gibbo lead: getPointer without the named `offset` (diagnostic header copy work/inc_nooff, never P) | no_cur, no_ours_*, no_yr*_* | 128 at best | 57 | YR+probe order unchanged | our shape: pattern breaks (699) and 8 other ownrdraw claims break; no gain |
| 9 | helpers through the inline `Record_Kind` (dialog-kind function, YR FUN_0060D320 route) | rk_an, rk_lo, rk_ar, rk_ts, rk_all | 96 / 699 | 99 / 123 | unchanged / pattern change | Animated / Loops / Art: identical; Typing_Sound: pattern breaks; moving Record_Kind up flips Control_Proc |
| 10 | DIAGNOSTIC: Mode3 twin with a real id compare (block split before Is_Animated) | m3d_0..16 | 565+ | 80+ | parent 118 > window 115 at its own pattern | pattern differs; inconclusive, adds code |
| 11 | hybrid: our chain (image fetch in the image arm) + separate `if (animated)` / `if (animated && Shape == 0)` / `if (Shape == 0 && animated)` shape block, pads 0..24 | hyb*, hyb2*, hyb3* | 96 (hyb2) / 643+ | 99 / 111+ | hyb2 = P | hyb2 is an equivalent natural spelling of P (same object); others never reach the 1.001 pattern |
| 12 | record and parent declaration forms | rec_assign, par_after | 96 | 99 | unchanged | flat (declaration / ID shifts do not matter, as ne2 found) |
| 13 | record through a direct getPointer / Get_Animation_Record | rec_direct, rec_gar, yr_rec_direct | 829-931 | 334-493 | window address-taken | worse |
| 14 | `bool animated = false;` at the top | anim_top, anim_top0, yr_anim_top | 228-751 | 74-141 | record 119 | worse |
| 15 | code-free kind-1 statements referencing parent (rule 9): `parent = parent;`, `(void)parent;`, `if (parent) {}`, `if (parent == 0) {}`, dead copy `HWND dialog = parent;`, one in the dead mode-3 arm | cf_* | 699 | 123 | window 126, parent 117, record 93 | each is one inline-budget statement only: with the budget given back (one STEERING temp removed, cfself_s / cfself_i) the object and priorities equal P (146/115/108): no extra parent reference reaches C2 |
| 16 | Mode3 inline twin whose window parameter is first copied to a local (proposal 3 probe) | tw_m3copy, twcopy_s/_i/_si; control tw_m3plain | 524 / 96 | 91 / 99 | pattern 992 B in all budget compensations tried | inconclusive (the copy changes the twin's size and the pattern); the plain twin equals P |

Model searches (no compile): `level2_orderseek.py` on the current pop state and on the YR+probe state: no single R22 edit gives
parent > window > record; every solution needs two reference-level edits, e.g. `ref:_parent:0 + ref:_parent:<M3/AN block>` or
`ref:_parent:0 + unref:_window:0` (evidence/prio_*_blocks.txt).
