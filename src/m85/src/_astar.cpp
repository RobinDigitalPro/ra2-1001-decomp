// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _astar.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: Search 0x819908 (initializer 0xaea0, atexit destructor 0xaec0)

#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE)
#include "always.h"
#define RA2_DEFER_OPEN_NODE_POOL_CTOR
#include "astar.h"
#undef RA2_DEFER_OPEN_NODE_POOL_CTOR
#include "_astar.h"

AStarClass Search;

// The array-construction helper follows Search in this module.
inline AStarClass::RegularOpenNodePool::RegularOpenNodePool(void) : ActiveCount(0) {}

// These headers emit the array destructors and subzone vector after Search.
#include "session.h"
#include "_map.h"
