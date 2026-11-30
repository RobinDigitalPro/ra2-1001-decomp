// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// RA2: modules including this hold their own copy of these constants; include before globals.h, which defines LEVEL_LEPTON_H after them.
#pragma once
#define RA2_GEOCONST_LOCAL // level-2 1.001: this module holds its own copies, with internal linkage (see globals.h)

#include "geozero.h"

#include <cmath>
#include "fastmath.h"

const double ISO_TILE_SIZE = 60.0;
const double ONE_RAD = M_PI / 180.0;
const double SIZE_CELL_DIAGONAL = fastmath::sqrt(pow(256.0, 2) * 2); // level-2 1.001: COUNT ANCHOR hash-slot name 296 (end phase); community name CELL_LEPTON_DIAG
const double LeptonsPerPixels = SIZE_CELL_DIAGONAL / ISO_TILE_SIZE; // level-2 1.001: COUNT ANCHOR hash-slot name 959 (end phase); community name LEPTONS_PER_PIXEL
const double gPixelsPerLepton = 1.0 / LeptonsPerPixels; // level-2 1.001: COUNT ANCHOR hash-slot name 833 (end phase); community name PIXELS_PER_LEPTON
const double Radians45 = ONE_RAD * 45; // level-2 1.001: COUNT ANCHOR hash-slot name 795 (end phase); community name RAD_45
const double RADIANS_60 = ONE_RAD * 60; // level-2 1.001: COUNT ANCHOR hash-slot name 394 (end phase); community name RAD_60
const double ANGLE_90 = ONE_RAD * 90; // level-2 1.001: COUNT ANCHOR hash-slot name 111 (end phase); community name RAD_90
