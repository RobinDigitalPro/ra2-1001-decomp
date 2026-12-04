// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _logic.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: Logic 0x81a7b0 (initializer 0xca70, atexit destructor 0xcab0)
#define RA2_GEO_DROP (GEO_RECT_NONE | GEO_LEVEL_LEPTON_H) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#include "always.h"
#define RA2_DEFER_LAYER_DEFINITIONS
#include "_logic.h"

LogicClass Logic;

#include "layer_inline.h"
inline LogicClass::LogicClass() {}
