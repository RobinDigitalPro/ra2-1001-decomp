// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#pragma once
#define RA2_GEOMETRY_H

#include "coord.h"

#include <cmath>

// Defined here, so every module including this header holds its own copy.
const double ISO_TILE_SIZE = 60.0;
const int ISO_TILE_PIXEL_W = 60;
const int ISO_TILE_PIXEL_H = 30;
const double ONE_RAD = M_PI / 180.0;

const double SIZE_CELL_DIAGONAL = fastmath::sqrt(pow((double)CELL_LEPTON_H, 2) * 2); // level-2 1.001: COUNT ANCHOR hash-slot name 296 (end phase); community name CELL_LEPTON_DIAG
const double LeptonsPerPixels = SIZE_CELL_DIAGONAL / ISO_TILE_SIZE; // level-2 1.001: COUNT ANCHOR hash-slot name 959 (end phase); community name LEPTONS_PER_PIXEL
const double gPixelsPerLepton = 1.0 / LeptonsPerPixels; // level-2 1.001: COUNT ANCHOR hash-slot name 833 (end phase); community name PIXELS_PER_LEPTON

const double Radians45 = ONE_RAD * 45; // level-2 1.001: COUNT ANCHOR hash-slot name 795 (end phase); community name RAD_45
const double RADIANS_60 = ONE_RAD * 60; // level-2 1.001: COUNT ANCHOR hash-slot name 394 (end phase); community name RAD_60
const double ANGLE_90 = ONE_RAD * 90; // level-2 1.001: COUNT ANCHOR hash-slot name 111 (end phase); community name RAD_90

const int LEVEL_LEPTON_H = (int)(fastmath::tan(ANGLE_90 - RADIANS_60) * SIZE_CELL_DIAGONAL * 0.5);
const double CellSlopeAngle = fastmath::atan(LEVEL_LEPTON_H * (1 / (double)CELL_LEPTON_H)); // level-2 1.001: COUNT ANCHOR hash-slot name 436 (end phase); community name CELL_SLOPE_ANGLE
const double CELL_DIAG_TILT = fastmath::atan((LEVEL_LEPTON_H * 2) / SIZE_CELL_DIAGONAL); // level-2 1.001: COUNT ANCHOR hash-slot name 674 (end phase); community name CELL_DIAG_SLOPE_ANGLE
const int BRIDGE_LEPTON_HEIGHT = (int)((LEVEL_LEPTON_H * BRIDGE_CELL_HEIGHT) + 0.5);

const Cell CELL_NONE(0, 0);
const Coord COORD_NONE(0, 0, 0);
