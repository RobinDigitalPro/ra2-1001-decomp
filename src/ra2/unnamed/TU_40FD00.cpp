// The 1.001 _xmouse module (level-2 reconstruction of GAME.EXE 1.001): its RECT_NONE (initializer 0x40fd00, .bss 0x821f98) and
// MouseCursor (.bss 0x821fa8; m85 _xmouse.h), in U-group hash order (RECT_NONE 213 < MouseCursor 261). The rectangle was
// Abstract.cpp's ZeroRectA until link6 (2026-11-30).
#include "../RECT.H"

static RectangleStruct const RECT_NONE(0, 0, 0, 0);

class Mouse;
Mouse * MouseCursor;
