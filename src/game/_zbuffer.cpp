// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _zbuffer.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: DepthBuffer .bss 0x821fac, the module between _xmouse (MouseCursor 0x821fa8) and abstract (ANGLE_90 0x821fb0) (link6, 2026-11-30)

class ZBuffer;

ZBuffer * DepthBuffer;   // level-2 1.001: _zbuffer.h also declares ZGradients (defined below since dat1)
#include "_zbuffer.h" // level-2 1.001 (dat1): ZGradStruct / ZGRAD_COUNT for the definition below

// level-2 1.001 (dat1): retail 0x7b90f8 (.data, between _rtti and aircraft: this "_zbuffer" module), was src/game/linkglobals.cpp;
// one entry per ZGradientType (zgrad.hh), read by the claimed m85 blit.cpp
ZGradStruct ZGradients[ZGRAD_COUNT] = {
	{1, 1, 1, 1, -1, true},   // ZGRAD_GROUND
	{2, 3, 2, 3, -1, true},   // ZGRAD_45DEG
	{1, 3, 1, 3, 1, false},   // ZGRAD_90DEG
	{1, 1, -1, -1, -1, true}  // ZGRAD_135DEG
};
