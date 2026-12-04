// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// Adapted from gibbo101/ra2-decomp src/_astar2.cpp (commit in W/analysis/references_gpl_20261118/provenance.json)

#include "always.h"
#include "geometry.h" // level-2 1.001: MERGED module start: this module's own geometry constants (were TU_40B280.cpp)
#include <windows.h>
#include "bomblist.h"

// level-2: adopted from gibbo101 _astar2.cpp (the global of this object file; 1.001 initializer 0x40B450 and its atexit destructor 0x40B4D0)
BombListClass BombList;
