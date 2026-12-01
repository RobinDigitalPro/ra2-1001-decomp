// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).

#define RA2_GEOMETRY_H // geometry.h follows the includes
#define RA2_GEO_DROP (GEO_ANGLE_90 | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_DIAG_TILT | GEO_CELL_NONE | GEO_CELL_SLOPE_ANGLE | GEO_COORD_NONE | GEO_LEPTONS_PER_PIXELS | GEO_LEVEL_LEPTON_H | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_RECT_NONE | GEO_SIZE_CELL_DIAGONAL) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"
#include <math.h>
#include "rect.h"

#include "mpsiege.h"
#include "session.h"
#include <windows.h>
#undef LoadString
#include <stddef.h>
#include "stringtable.h"


#include "geometry.h"





// RA2: true when no player other than self is on the defender team
bool __stdcall Is_Last_Defender(int self)
{
	for (int i = 0; i < Session.Players.Count(); i++) {
		if (self != i && Session.Players[i]->Slot.SpectatorFlag == 1) {
			return(false);
		}
	}
	return(true);
}





