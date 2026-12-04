/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/
/* $Header: /CounterStrike/INTRO.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : INTRO.H                                                      *
 *                                                                                             *
 *                   Programmer : Barry W. Green                                               *
 *                                                                                             *
 *                   Start Date : May 8, 1995                                                  *
 *                                                                                             *
 *                  Last Update : May 8, 1995  [BWG]                                           *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
#define RA2_GEO_DROP (GEO_NONE_REDECL) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: MERGED module start: the initializers of TU_51E230.cpp are this module's own
#include "always.h"
#include "geometry.h" // level-2 1.001: MERGED module start: the own geometry constants of this module (were TU_51E230.cpp)
#include "rect.h" // level-2 1.001: MERGED module start: this module's RECT_NONE copy follows COORD_NONE (merge2)

#include "intro.h"

#include "conquer.h"
#include "globals.h"
#include "movie.h"
#include "special.h"


/***********************************************************************************************
 * Choose_Side -- play the introduction movies, select house                                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   5/08/1995 BWG : Created.                                                                  *
 *=============================================================================================*/
void Choose_Side(void)		// ajw - In RA, all this did was play a movie. Denzil is using it in its original sense.
{
	if (Special.IsFromInstall) {
		Play_Movie(VQ_From_Name("INTRO"), THEME_NONE, false);
	}
}
// derived from mischa85/RedAlert2 src/intro.cpp
