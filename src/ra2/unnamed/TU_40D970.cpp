// unidentified translation unit (GAMECONST.H initializers at 0xd970) (level-2 reconstruction of GAME.EXE 1.001)
// Only the shared header initializers are reconstructed so far.
#include "../RECT.H"
// Two 640x400 rectangles with their own dynamic initializers (0x40d8f0 -> .bss 0x821970, 0x40d920 -> .bss 0x821980), directly
// before ZeroRectA (0x40d950 -> .bss 0x821960). The m85 tree names these globals TacticalRect and VisibleRect (_rect.h); many
// matched functions read 0x821970/0x821980. Names provisional.
// level-2 1.001: TacticalRect (0x821970) and VisibleRect (0x821980) are defined in TU_40D8F0.cpp (the _rect module, link6)
//
#include "../RECT.H"
// level-2 1.001: SidebarRect (0x821960) is defined in TU_40D8F0.cpp
#include "../GAMECONST.H"
#include "../RECT.H"
static RectangleStruct const RECT_NONE(0, 0, 0, 0);
