// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// RA2: a static of four zeroed ints (initializer at the start of the module) that several modules share.
#pragma once
#ifndef RA2_GEO_BITS // level-2 1.001: per-module header statics; a module without a retail copy defines RA2_GEO_DROP
#define RA2_GEO_BITS // (an OR of these bits) before its first #include (evidence: agents/extra3 geoclass.json)
#define GEO_ZERO 0x1
#define GEO_SIZE_CELL_DIAGONAL 0x2
#define GEO_LEPTONS_PER_PIXELS 0x4
#define GEO_PIXELS_PER_LEPTON 0x8
#define GEO_RADIANS45 0x10
#define GEO_RADIANS_60 0x20
#define GEO_ANGLE_90 0x40
#define GEO_LEVEL_LEPTON_H 0x80
#define GEO_CELL_SLOPE_ANGLE 0x100
#define GEO_CELL_DIAG_TILT 0x200
#define GEO_BRIDGE_LEPTON_HEIGHT 0x400
#define GEO_CELL_NONE 0x800
#define GEO_COORD_NONE 0x1000
#define GEO_RECT_NONE 0x2000
#define GEO_NONE_REDECL 0x4000 // level-2 1.001: RA2_GEO_DROP bit: no extern redeclaration of CELL_NONE / COORD_NONE after their definition (globals.h; merge3)
#ifndef RA2_GEO_DROP
#define RA2_GEO_DROP 0
#endif
#endif

struct GeoZeroVars {
	int Var1;
	int Var2;
	int Var3;
	int Var4;
	GeoZeroVars(void) { Var1 = 0; Var2 = 0; Var3 = 0; Var4 = 0; }
};
#if !((RA2_GEO_DROP | RA2_GEO_LATE) & GEO_ZERO) // level-2 1.001: no copy in modules that drop it (RA2_GEO_DROP)
static GeoZeroVars GeoZero;
#endif
// derived from mischa85/RedAlert2 include/geozero.h
