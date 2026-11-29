// unidentified translation unit (GAMECONST.H initializers at 0xd970) (level-2 reconstruction of GAME.EXE 1.001)
// Only the shared header initializers are reconstructed so far.
#include "../RECT.H"
// Two 640x400 rectangles with their own dynamic initializers (0x40d8f0 -> .bss 0x821970, 0x40d920 -> .bss 0x821980), directly
// before ZeroRectA (0x40d950 -> .bss 0x821960). The m85 tree names these globals TacticalRect and VisibleRect (_rect.h); many
// matched functions read 0x821970/0x821980. Names provisional.
static RectangleStruct const Rect640A(0, 0, 640, 400);
static RectangleStruct const Rect640B(0, 0, 640, 400);
#include "../RECT.H"
static RectangleStruct const ZeroRectA(0, 0, 0, 0);
#include "../GAMECONST.H"
#include "../RECT.H"
static RectangleStruct const ZeroRectB(0, 0, 0, 0);
