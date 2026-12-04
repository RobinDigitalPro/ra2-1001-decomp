// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _keyboar.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: Keyboard .bss 0x81a7a8, the module between _isotile (IsometricTiles 0x81a788) and _logic (Logic 0x81a7b0) (link6, 2026-11-30)

#include "_keyboar.h"

KeyboardClass * Keyboard;
