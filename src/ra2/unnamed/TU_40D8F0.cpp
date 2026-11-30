// The 1.001 _rect module (level-2 reconstruction of GAME.EXE 1.001): the three screen rectangles with their dynamic initializers
// 0x40d8f0 / 0x40d920 / 0x40d950. Split out of TU_40D970 (link6, 2026-11-30): retail .bss holds them at 0x821960..0x82198f in the
// U-group hash order of their names (SidebarRect 260 < TacticalRect 814 < VisibleRect 833), before the next module's header
// statics (ANGLE_90 0x821990, RECT_NONE 0x821998, ...). Names and values as meastes OpenTS src/_rect.cpp (GPL-3.0-or-later)
// and m85 _rect.h; many matched functions of other modules read these addresses.
#include "../RECT.H"
RectangleStruct TacticalRect(0, 0, 640, 400);   // .bss 0x821970
RectangleStruct VisibleRect(0, 0, 640, 400);    // .bss 0x821980
RectangleStruct SidebarRect(0, 0, 0, 0);        // .bss 0x821960
