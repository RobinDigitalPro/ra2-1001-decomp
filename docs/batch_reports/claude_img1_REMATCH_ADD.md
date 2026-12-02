# REMATCH additions (img1, 2026-12-02)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. Three labelled LINK forms (one entity per retail object):

- src/ra2/coopcamp.cpp `#define SaveFileName "coopsave.ini"` (was `static char const SaveFileName[]`): 1.001's one
  "coopsave.ini" is the pooled .data literal 0x7c007c used by both halves of the split coopcamp module. Rework: a named
  `static char const *` would again be a second object; keep the literal (or one shared definition once the module is one TU).
- src/ra2/coopcamp.cpp `inline char Hex_Digit(int)` and src/m85/src/coopcamp.cpp `inline char __fastcall Hex_Digit(int)`
  (was `static inline` in m85): one pick-any COMDAT for the split module (claimed 0x8dc40). Rework: when the two coopcamp
  halves become one TU, Hex_Digit returns to a plain function (1.001 auto-inlines it) and Clear_Saved_Campaign 0x8e650 moves to
  that TU; evidence for the inline-budget window that blocked the move now: evidence/variant_trials.md.
- src/m85/src/goptions.cpp `!LatencyTimer.Value()` / `!SpeedTimer.Value()` (was the implicit operator int): same bytes, the
  one retail body CDTimerClass<SystemTimerClass>::Value 0xdd890.

Open for the end phase (DEFERRED_TO_END candidate, equal value, no execution difference):
- mapgen.cpp Direction_Weighted_Cell_Distance 0x179f20: `static const float zero` is a second 0.0f object; 1.001 loads the
  pooled __real@4@00000000000000000000 with `fld dword`. Every literal / local form tried gives `fld qword [__real@8@0]`.
