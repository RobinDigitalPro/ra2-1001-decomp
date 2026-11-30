// Shared constants with internal linkage: every including translation unit gets its own copy and
// its own dynamic initializers (GAME.EXE e.g. 0x103b0..0x10571 for AbsType.cpp).
// The original header name is not known. Variable names: four are the TS names (they fit the retail .bss hash order, GUIDE W22); the other dynamically initialised ones are hash-slot names that put each copy at its retail .bss place (data4, end phase).
#pragma once
#include <math.h>
#include "COORD.H"
#include "FASTMATH.H"

static const double FRAMES = 60.0;
static const double DEG_TO_RAD = 0.017453292519943295;
static double const SIZE_CELL_DIAGONAL = fastmath::sqrt(pow(256.0, 2.0) * 2);   // level-2 1.001: COUNT ANCHOR hash-slot name 296 (end phase)
static double const LeptonsPerPixels = SIZE_CELL_DIAGONAL / FRAMES;   // level-2 1.001: COUNT ANCHOR hash-slot name 959 (end phase)
static double const gPixelsPerLepton = 1.0 / LeptonsPerPixels;   // level-2 1.001: COUNT ANCHOR hash-slot name 833 (end phase)
static double const Radians45 = DEG_TO_RAD * 45.0;   // level-2 1.001: COUNT ANCHOR hash-slot name 795 (end phase)
static double const RADIANS_60 = DEG_TO_RAD * 60.0;   // level-2 1.001: COUNT ANCHOR hash-slot name 394 (end phase)
static double const ANGLE_90 = DEG_TO_RAD * 90.0;   // level-2 1.001: COUNT ANCHOR hash-slot name 111 (end phase)
static int const LEVEL_LEPTON_H = (int)(fastmath::tan(ANGLE_90 - RADIANS_60) * SIZE_CELL_DIAGONAL * 0.5);   // 1.001 name (TS / OpenTS globals.cpp), bucket 1009 fits the retail .bss order
static double const CellSlopeAngle = fastmath::atan(LEVEL_LEPTON_H / 256.0);   // level-2 1.001: COUNT ANCHOR hash-slot name 436 (end phase)
static double const CELL_DIAG_TILT = fastmath::atan((LEVEL_LEPTON_H * 2) / SIZE_CELL_DIAGONAL);   // level-2 1.001: COUNT ANCHOR hash-slot name 674 (end phase)
static int const BRIDGE_LEPTON_HEIGHT = (int)(LEVEL_LEPTON_H * 4 + 0.5);   // 1.001 name (TS / OpenTS globals.cpp), bucket 957 fits the retail .bss order
static CellStruct const CELL_NONE(0, 0);   // 1.001 name (TS / OpenTS globals.cpp), bucket 263 fits the retail .bss order
static CoordStruct const COORD_NONE(0, 0, 0);   // 1.001 name (TS / OpenTS globals.cpp), bucket 600 fits the retail .bss order
