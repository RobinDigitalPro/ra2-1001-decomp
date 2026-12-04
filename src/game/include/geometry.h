// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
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
#define RA2_GEOMETRY_H

#include "coord.h"

#include <cmath>

// Defined here, so every module including this header holds its own copy.
const double ISO_TILE_SIZE = 60.0;
const int ISO_TILE_PIXEL_W = 60;
const int ISO_TILE_PIXEL_H = 30;
const double ONE_RAD = M_PI / 180.0;

#if RA2_GEO_DROP & GEO_SIZE_CELL_DIAGONAL
extern const double SIZE_CELL_DIAGONAL; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double SIZE_CELL_DIAGONAL = fastmath::sqrt(pow((double)CELL_LEPTON_H, 2) * 2); // level-2 1.001: COUNT ANCHOR hash-slot name 296 (end phase); community name CELL_LEPTON_DIAG
#endif
#if RA2_GEO_DROP & GEO_LEPTONS_PER_PIXELS
extern const double LeptonsPerPixels; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double LeptonsPerPixels = SIZE_CELL_DIAGONAL / ISO_TILE_SIZE; // level-2 1.001: COUNT ANCHOR hash-slot name 959 (end phase); community name LEPTONS_PER_PIXEL
#endif
#if RA2_GEO_DROP & GEO_PIXELS_PER_LEPTON
extern const double gPixelsPerLepton; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double gPixelsPerLepton = 1.0 / LeptonsPerPixels; // level-2 1.001: COUNT ANCHOR hash-slot name 833 (end phase); community name PIXELS_PER_LEPTON
#endif

#if RA2_GEO_DROP & GEO_RADIANS45
extern const double Radians45; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double Radians45 = ONE_RAD * 45; // level-2 1.001: COUNT ANCHOR hash-slot name 795 (end phase); community name RAD_45
#endif
#if RA2_GEO_DROP & GEO_RADIANS_60
extern const double RADIANS_60; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double RADIANS_60 = ONE_RAD * 60; // level-2 1.001: COUNT ANCHOR hash-slot name 394 (end phase); community name RAD_60
#endif
#if RA2_GEO_DROP & GEO_ANGLE_90
extern const double ANGLE_90; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double ANGLE_90 = ONE_RAD * 90; // level-2 1.001: COUNT ANCHOR hash-slot name 111 (end phase); community name RAD_90
#endif

#if RA2_GEO_DROP & GEO_LEVEL_LEPTON_H
extern const int LEVEL_LEPTON_H; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const int LEVEL_LEPTON_H = (int)(fastmath::tan(ANGLE_90 - RADIANS_60) * SIZE_CELL_DIAGONAL * 0.5);
#endif
#if RA2_GEO_DROP & GEO_CELL_SLOPE_ANGLE
extern const double CellSlopeAngle; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double CellSlopeAngle = fastmath::atan(LEVEL_LEPTON_H * (1 / (double)CELL_LEPTON_H)); // level-2 1.001: COUNT ANCHOR hash-slot name 436 (end phase); community name CELL_SLOPE_ANGLE
#endif
#if RA2_GEO_DROP & GEO_CELL_DIAG_TILT
extern const double CELL_DIAG_TILT; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double CELL_DIAG_TILT = fastmath::atan((LEVEL_LEPTON_H * 2) / SIZE_CELL_DIAGONAL); // level-2 1.001: COUNT ANCHOR hash-slot name 674 (end phase); community name CELL_DIAG_SLOPE_ANGLE
#endif
#if RA2_GEO_DROP & GEO_BRIDGE_LEPTON_HEIGHT
extern const int BRIDGE_LEPTON_HEIGHT; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const int BRIDGE_LEPTON_HEIGHT = (int)((LEVEL_LEPTON_H * BRIDGE_CELL_HEIGHT) + 0.5);
#endif

#if RA2_GEO_DROP & GEO_CELL_NONE
extern const Cell CELL_NONE; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const Cell CELL_NONE(0, 0);
#endif
#if RA2_GEO_DROP & GEO_COORD_NONE
extern const Coord COORD_NONE; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const Coord COORD_NONE(0, 0, 0);
#endif
#if (RA2_GEO_LATE & GEO_RECT_NONE) && !(RA2_GEO_DROP & GEO_RECT_NONE) // level-2 1.001: RA2_GEO_LATE: the module's RECT_NONE copy follows COORD_NONE (retail order, merge2)
const Rect RECT_NONE(0, 0, 0, 0); // RA2: rect.h leaves it out in such a module
#define RA2_RECT_NONE_LATE_DONE
#ifdef RA2_SHAPESET_H // level-2 1.001: shapeset.h left its inline Get_Rect (which returns RECT_NONE) for this point
inline Rect ShapeSet::Get_Rect(int shape) const
{
	ShapeRecord const * record = Fetch_Record_Pointer(shape);
	if (record) {
		return(Rect(record->X, record->Y, record->Width, record->Height));
	}
	return(RECT_NONE);
}
#endif
#endif
// derived from mischa85/RedAlert2 include/geometry.h
