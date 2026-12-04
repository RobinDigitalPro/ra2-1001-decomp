// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _alpha.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: AlphaLightingRemapInit 0x8198f8 (initializer 0xac80, atexit destructor 0xaca0)
#define RA2_GEO_DROP (GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h"
#include "_alpha.h"

AlphaLightingRemapInitClass AlphaLightingRemapInit;
ABuffer * AlphaBuffer;                   // level-2 1.001: .bss 0x8198f4 (U group, bucket 289 < 547)
