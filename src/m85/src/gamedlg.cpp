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

/* $Header: /CounterStrike/GAMEDLG.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : GAMEDLG.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Maria del Mar McCready Legg, Joe L. Bostic                   *
 *                                                                                             *
 *                   Start Date : Jan 8, 1995                                                  *
 *                                                                                             *
 *                  Last Update : Jan 18, 1995   [MML]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   OptionsClass::Process -- Handles all the options graphic interface.                       *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"

#include "gamedlg.h"

#include "_map.h"
#include "_tooltip.h"
#include "audio.h" // RA2: AudioDeviceAvailable
#include "stringtable.h" // RA2: StringTable::LoadString
#include "cctooltip.h"
#include "data.h"
#include "dbgprint.h"
#include "dsaudio.h"
#include "globals.h"
#include "init.h"
#include "language\language.h"
#include "ownrdraw.h"
#include "queue.h"
#include "session.h"
#include "techno.h"

#include "special.hh"

// level-2 1.001: MuteSWLaunches is Session.MultiplayerObserver (Session+0x2B0, offsetof probe; link8). // RA2: 0x00A3D548, nonzero while the launch announcements are muted (as the other files declare it)
namespace Game { extern int SpecialDialog; }


char const * const Game_Speed_Labels[OptionsClass::MAX_SPEED_SETTING] = { // RA2: string-table labels (the table holds the names, not ids)
	"TXT_SLOWEST", // RA2: as above
	"TXT_SLOWER", // RA2: as above
	"TXT_SLOW", // RA2: as above
	"TXT_MEDIUM", // RA2: as above
	"TXT_FAST", // RA2: as above
	"TXT_FASTER", // RA2: as above
	"TXT_FASTEST" // RA2: as above
};

char const * const Game_Scroll_Labels[OptionsClass::MAX_SCROLL_SETTING] = { // RA2: string-table labels (the table holds the names, not ids)
	"TXT_SLOWEST", // RA2: as above
	"TXT_SLOWER", // RA2: as above
	"TXT_SLOW", // RA2: as above
	"TXT_MEDIUM", // RA2: as above
	"TXT_FAST", // RA2: as above
	"TXT_FASTER", // RA2: as above
	"TXT_FASTEST" // RA2: as above
};

char const * const Game_Detail_Labels[OptionsClass::MAX_DETAIL_SETTING] = { // RA2: string-table labels (the table holds the names, not ids)
	"TXT_LOW", // RA2: as above
	"TXT_MEDIUM", // RA2: as above
	"TXT_HIGH" // RA2: as above
};


BOOL CALLBACK Game_Controls_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
void __fastcall Game_Controls_Command(HWND window, int message, HWND control, unsigned code); // RA2: replaces Game_Controls_Dialog_On_COMMAND
extern char const * const Difficulty_Labels[3]; // RA2: 0x007D8404, as init.cpp declares it
extern bool GameControlsShown; // RA2: 0x00A40D84, set by -SPEEDCONTROL, as init.cpp declares it

/***********************************************************************************************
 * OptionsClass::Process -- Handles all the options graphic interface.                         *
 *                                                                                             *
 *    This routine is the main control for the visual representation of the options            *
 *    screen. It handles the visual overlay and the player input.                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 * OUTPUT:  none                                                                               *
 * WARNINGS:   none                                                                            *
 * HISTORY:                                                                                    *
 *   12/31/1994 MML : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: REMOVED GameControlsClass::Dialog - dead2: unreached in the level-2 link, no 1.001 address (1.006 / TibSun body; W26)





































// level-2 1.001: REMOVED GameControlsClass::Set - dead2: unreached in the level-2 link, no 1.001 address (1.006 / TibSun body; W26)

































































// level-2 1.001: defined in src/ra2/GameDlg.CPP (one definition per function)
void __fastcall Game_Controls_Command(HWND window, int message, HWND control, unsigned code);
