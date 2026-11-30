// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// RA2: the rest of the per-module geometry constants; include after globals.h and coord.h.
#pragma once

const double CellSlopeAngle = fastmath::atan(LEVEL_LEPTON_H * (1 / 256.0)); // level-2 1.001: COUNT ANCHOR hash-slot name 436 (end phase); community name CELL_SLOPE_ANGLE
const double CELL_DIAG_TILT = fastmath::atan((LEVEL_LEPTON_H * 2) / SIZE_CELL_DIAGONAL); // level-2 1.001: COUNT ANCHOR hash-slot name 674 (end phase); community name CELL_DIAG_SLOPE_ANGLE
const int BRIDGE_LEPTON_HEIGHT = (int)((LEVEL_LEPTON_H * 4) + 0.5);
const Cell CELL_NONE(0, 0);
const Coord COORD_NONE(0, 0, 0);
