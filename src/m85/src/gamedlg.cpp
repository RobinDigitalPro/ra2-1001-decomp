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
void GameControlsClass::Dialog(void)
{
	int res = -1;

	DebugString("GameControls: GameSpeed = %d, ScrollRate = %d, Detail = %d\n", Options.GameSpeed, Options.ScrollRate, Options.DetailLevel);

	if (GameActive == true) {
		_Dialog = OwnerDraw::Begin_Dialog(IDD_OPT_CTRL_GAME_MP, (DLGPROC)Game_Controls_Dialog_Proc); // RA2: Dialog at 0x4CF920 matches only so: no WOL dialog
	} else {
		_Dialog = OwnerDraw::Begin_Dialog(IDD_OPT_CTRL_GAME_SP, (DLGPROC)Game_Controls_Dialog_Proc);
	}

	if (_Dialog) {

		SetWindowLong(_Dialog, DWL_USER, (LONG)&res);

		OwnerDraw::Display_Dialog(_Dialog);

		while (res == -1) {
			if (OwnerDraw::Dialog_Message_Handler() == true) {
				res = 2;
			}
			if (!GameActive) {
				Title_Screen_Restore();
			}
		}
		if (res == 1) {
			Set();
			Options.Save_Settings();
		}

		OwnerDraw::End_Dialog(_Dialog);
	}

	DebugString("GameControls: GameSpeed = %d, ScrollRate = %d, Detail = %d\n", Options.GameSpeed, Options.ScrollRate, Options.DetailLevel);
}


/// <summary>
/// Sets the game options from the game controls dialog.
/// This routine is called when the player accepts the dialog. Each control is asked for
/// its current value and the answer is handed to the option it governs, along with any
/// notification the rest of the game needs -- the map is told to rebuild its cell drawers
/// when the detail level changes, and a game speed change during a network game is issued
/// as an event so that every player stays in step.
/// </summary>
void GameControlsClass::Set(void)
{
	HWND handle;

	handle = GetDlgItem(_Dialog, IDC_GAME_SPEED_SLIDER);
	if (handle) {
		int gamespeed = (OptionsClass::MAX_SPEED_SETTING-1) - Slider_GetPos(handle);
		if (Options.GameSpeed != gamespeed) {
			if (GameActive == true && Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
				OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::GAMESPEED, gamespeed));
			} else {
				Options.GameSpeed = gamespeed;
			}
		}
	}

	handle = GetDlgItem(_Dialog, IDC_SCROLL_SPEED_SLIDER);
	if (handle) {
		Options.ScrollRate = (OptionsClass::MAX_SCROLL_SETTING-1) - Slider_GetPos(handle);
	}

	handle = GetDlgItem(_Dialog, IDC_DETAIL_LEVEL_SLIDER);
	if (handle) {
		int detailevel = Slider_GetPos(handle);
		if (Options.DetailLevel != detailevel) {
			Options.DetailLevel = detailevel;
			Map.Reinit_Cell_Drawers();
		}
	}

	handle = GetDlgItem(_Dialog, IDC_TARGET_LINES); // RA2: Set at 0x4CFA00 matches only so: no sidebar cameo text check box before this
	if (handle) {
		Options.ActionLines = Button_GetCheck(handle) == TRUE;
		TechnoClass::Set_Action_Lines(Options.ActionLines);
	}

	handle = GetDlgItem(_Dialog, 1540); // RA2: the show-hidden check box
	if (handle) { // RA2: as above
		Options.IsShowHidden = Button_GetCheck(handle) == TRUE; // RA2: as above
	} // RA2: as above

	handle = GetDlgItem(_Dialog, IDC_TOOLTIPS);
	if (handle) {
		Options.ToolTips = Button_GetCheck(handle) == TRUE;
		if (ToolTips != NULL && GameActive == true) {
			ToolTips->Activate(Options.ToolTips);
		}
	}

	if (GameActive == false) { // RA2: Set at 0x4CFA00 matches only so: no scroll coasting check box before this
		handle = GetDlgItem(_Dialog, IDC_DIFFICULTY_SLIDER);
		if (handle) {
			Options.Difficulty = Slider_GetPos(handle);
		}
	}
}


/// <summary>
/// Handles the messages sent to the game controls dialog.
/// This routine gives the ownerdraw layer first refusal on every message. Anything it
/// leaves alone is used to prime the sliders and check boxes from the current options, to
/// track the label alongside a slider the player is dragging, and to route commands on to
/// Game_Controls_Command.
/// </summary>
/// <returns>Returns with a non-zero value if the message was consumed by the ownerdraw
/// layer.</returns>
BOOL CALLBACK Game_Controls_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
	HWND handle;
	int index;

	int rc = OwnerDraw::Default_Dialog_Proc(window, message, wparam, lparam);
	if (rc != 0) { // RA2: Game_Controls_Dialog_Proc at 0x4CFC00 returns the ownerdraw answer at once
		return(rc); // RA2: as above
	}

	switch (message) { // RA2: as above
		case OD_SUBCLASSED: // RA2: the controls are primed once OwnerDraw has taken them over, not on WM_INITDIALOG
			handle = GetDlgItem(window, IDC_GAME_SPEED_SLIDER); // RA2: as above
			if (Session.Type == GAME_NORMAL && !GameControlsShown) { // RA2: the game speed slider stays hidden in single player unless -SPEEDCONTROL was given
				ShowWindow(handle, SW_HIDE); // RA2: as above
				handle = GetDlgItem(window, 1812 /* RA2: the game speed caption, no name in language.h */); // RA2: as above
				ShowWindow(handle, SW_HIDE); // RA2: as above
				handle = GetDlgItem(window, IDC_GAME_SPEED_LABEL); // RA2: as above
				ShowWindow(handle, SW_HIDE); // RA2: as above
			} else if (handle) { // RA2: as above
				SendMessage(handle, OD_TRACKNUMBERS, 0, 0); // RA2: as above
				Slider_SetRange(handle, 0, (OptionsClass::MAX_SPEED_SETTING-1)); // RA2: as above
				Slider_SetPos(handle, (OptionsClass::MAX_SPEED_SETTING-1) - Options.GameSpeed); // RA2: as above
			}

			if (Session.MultiplayerObserver) { // RA2: muted launches hide the game speed slider as well
				handle = GetDlgItem(window, IDC_GAME_SPEED_SLIDER); // RA2: as above
				ShowWindow(handle, SW_HIDE); // RA2: as above
				handle = GetDlgItem(window, 1812 /* RA2: the game speed caption, no name in language.h */); // RA2: as above
				ShowWindow(handle, SW_HIDE); // RA2: as above
				handle = GetDlgItem(window, IDC_GAME_SPEED_LABEL); // RA2: as above
				ShowWindow(handle, SW_HIDE); // RA2: as above
			}

			handle = GetDlgItem(window, IDC_SCROLL_SPEED_SLIDER); // RA2: as above
			if (handle) { // RA2: as above
				SendMessage(handle, OD_TRACKNUMBERS, 0, 0); // RA2: as above
				Slider_SetRange(handle, 0, (OptionsClass::MAX_SCROLL_SETTING-1)); // RA2: as above
				Slider_SetPos(handle, (OptionsClass::MAX_SCROLL_SETTING-1) - Options.ScrollRate); // RA2: as above
			}

			handle = GetDlgItem(window, IDC_DETAIL_LEVEL_SLIDER); // RA2: as above
			if (handle) { // RA2: as above
				SendMessage(handle, OD_TRACKNUMBERS, 0, 0); // RA2: as above
				Slider_SetRange(handle, 0, (OptionsClass::MAX_DETAIL_SETTING-1)); // RA2: as above
				Slider_SetPos(handle, Options.DetailLevel); // RA2: as above
			}

			handle = GetDlgItem(window, IDC_TARGET_LINES); // RA2: no sidebar cameo text check box
			if (handle) { // RA2: as above
				Button_SetCheck(handle, Options.ActionLines != false); // RA2: as above
			}

			handle = GetDlgItem(window, 1540); // RA2: the show-hidden check box (as in Set)
			if (handle) { // RA2: as above
				Button_SetCheck(handle, Options.IsShowHidden != false); // RA2: as above
			} // RA2: as above

			handle = GetDlgItem(window, IDC_TOOLTIPS); // RA2: as above
			if (handle) { // RA2: as above
				Button_SetCheck(handle, Options.ToolTips != false); // RA2: as above
			}

			if (GameActive == true) { // RA2: no scroll coasting check box
				handle = GetDlgItem(window, IDC_OPT_SOUND_BTN); // RA2: as above
				if (handle) {
					EnableWindow(handle, AudioDeviceAvailable()); // RA2: the audio library's own test, not Audio_Available
					return(0); // RA2: the dialog proc answers 0 directly
				}
			} else {
				handle = GetDlgItem(window, IDC_DIFFICULTY_SLIDER); // RA2: as above
				if (handle) {
					SendMessage(handle, OD_TRACKNUMBERS, 0, 0); // RA2: as above
					Slider_SetRange(handle, 0, (OptionsClass::MAX_DIFFICULTY_SETTING-1)); // RA2: as above
					Slider_SetPos(handle, Options.Difficulty); // RA2: as above
					return(0); // RA2: as above
				}
			}
			break; // RA2: as above

		case WM_COMMAND: // RA2: the command handler is expanded here (and also kept out of line)
			Game_Controls_Command(window, LOWORD(wparam), (HWND)lparam, HIWORD(wparam)); // RA2: as above
			break; // RA2: as above

		case WM_HSCROLL: // RA2: as above
			if (LOWORD(wparam) == SB_THUMBTRACK) { // RA2: as above
				index = HIWORD(wparam); // RA2: as above
				char const * name; // RA2: the captions are string-table labels, not ids

				if ((HWND)lparam == GetDlgItem(window, IDC_GAME_SPEED_SLIDER)) { // RA2: as above
					name = Game_Speed_Labels[index]; // RA2: as above
					handle = GetDlgItem(window, IDC_GAME_SPEED_LABEL); // RA2: as above
				} else if ((HWND)lparam == GetDlgItem(window, IDC_SCROLL_SPEED_SLIDER)) { // RA2: as above
					name = Game_Scroll_Labels[index]; // RA2: as above
					handle = GetDlgItem(window, IDC_SCROLL_SPEED_LABEL); // RA2: as above
				} else if ((HWND)lparam == GetDlgItem(window, IDC_DETAIL_LEVEL_SLIDER)) { // RA2: as above
					name = Game_Detail_Labels[index]; // RA2: as above
					handle = GetDlgItem(window, IDC_DETAIL_LEVEL_LABEL); // RA2: as above
				} else {
					if (GameActive != false) { // RA2: as above
						return(0); // RA2: as above
					}
					if ((HWND)lparam != GetDlgItem(window, IDC_DIFFICULTY_SLIDER)) { // RA2: as above
						return(0); // RA2: as above
					}
					name = Difficulty_Labels[index]; // RA2: as above
					handle = GetDlgItem(window, IDC_DIFFICULTY_LABEL); // RA2: as above
				}
				if (handle) { // RA2: as above
					SendMessage(handle, OD_SETTEXTW, 0, (LPARAM)StringTable::LoadString(name, NULL, "C:\\RA2\\GameDlg.CPP", 420)); // RA2: the label's text, set as wide caption
					return(0); // RA2: as above
				}
			}
			break; // RA2: as above
	}
	return(0); // RA2: as above
}


// level-2 1.001: defined in src/ra2/GameDlg.CPP (one definition per function)
void __fastcall Game_Controls_Command(HWND window, int message, HWND control, unsigned code);
