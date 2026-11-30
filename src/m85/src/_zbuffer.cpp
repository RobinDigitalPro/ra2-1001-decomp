// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _zbuffer.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: DepthBuffer .bss 0x821fac, the module between _xmouse (MouseCursor 0x821fa8) and abstract (ANGLE_90 0x821fb0) (link6, 2026-11-30)

class ZBuffer;

ZBuffer * DepthBuffer;   // level-2 1.001: _zbuffer.h also declares ZGradients; its 1.001 address is not known yet
