// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// RA2: modules including this hold their own copy of these constants; include before globals.h, which defines LEVEL_LEPTON_H after them.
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
#define RA2_GEOCONST_LOCAL // level-2 1.001: this module holds its own copies, with internal linkage (see globals.h)

#include "geozero.h"

#include <cmath>
#include "fastmath.h"

const double ISO_TILE_SIZE = 60.0;
const double ONE_RAD = M_PI / 180.0;
#if RA2_GEO_DROP & GEO_SIZE_CELL_DIAGONAL
extern const double SIZE_CELL_DIAGONAL; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const double SIZE_CELL_DIAGONAL = fastmath::sqrt(pow(256.0, 2) * 2); // level-2 1.001: COUNT ANCHOR hash-slot name 296 (end phase); community name CELL_LEPTON_DIAG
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
// derived from mischa85/RedAlert2 include/geoconst1.h
