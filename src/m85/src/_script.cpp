// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// Adapted from gibbo101/ra2-decomp src/_script.cpp (commit in W/analysis/references_gpl_20261118/provenance.json)
#define RA2_GEO_DROP (GEO_SIZE_CELL_DIAGONAL | GEO_LEPTONS_PER_PIXELS | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_ANGLE_90 | GEO_LEVEL_LEPTON_H | GEO_CELL_SLOPE_ANGLE | GEO_CELL_DIAG_TILT | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_NONE | GEO_COORD_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h"
#include "geometry.h"
#include "_script.h"
#include "vector.h"
#include "stimer.h"
#include "mstimer.h"
#include "timer.h"

// level-2: adopted from gibbo101 _script.cpp (script list and frame timer).
DynamicVectorClass<ScriptClass *> Scripts;

// level-2 1.001: initializers at 0x40E970, 0x40E9B0 and 0x40E9F0, in CRT table order.
CDTimerClass<SystemTimerClass> FrameTimer;
CDTimerClass<MillisecondSystemTimerClass> NetFrameTimer;
TTimerClass<SystemTimerClass> TickCount;

// level-2 1.001: .bss 0x821c84..0x821cac, this module by retail data order; zero-initialised forms keep 1.001's order (end phase, data2)
#include "_surface.h"
#include "_tactica.h"
Surface * TileSurface = NULL;
Surface * SidebarSurface = NULL;
Surface * Unk1Surface = NULL; // level-2 1.001: retail storage 0x821c8c (no reference; name from the OpenTS _surface.h)
Surface * VisibleSurface = NULL;
Surface * HiddenSurface = NULL;
Surface * AlternateSurface = NULL;
Surface * LogicalSurface = NULL;
Surface * Unk2Surface = NULL; // level-2 1.001: retail storage 0x821ca0 (no reference; name from the OpenTS _surface.h)
Surface * CompositeSurface = NULL;
Surface * PreviewSurface = NULL;
Tactical * TacticalMap = NULL;
