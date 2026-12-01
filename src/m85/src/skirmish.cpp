/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

/*
**	RA2: the skirmish setup dialog (Skirmish.cpp in the executable's debug text, resource 0x102): seven
**	computer player rows with a type, side and color box each, the game options, the map list and the preview.
**	TibSun's skirmish.cpp of the same name has the same entry point and dialog procedure, but its dialog is
**	another one (sliders for the number of computer players); the code here is the executable's from 0x00682600.
*/

#define RA2_GEOMETRY_H // RA2: geometry.h follows the rectangle below, as the executable initializes the rectangle first (0x00682600) and the geometry constants after it (0x00682620 to 0x006827D0)
#define RA2_GEO_DROP (GEO_ANGLE_90 | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_DIAG_TILT | GEO_CELL_NONE | GEO_CELL_SLOPE_ANGLE | GEO_COORD_NONE | GEO_LEPTONS_PER_PIXELS | GEO_LEVEL_LEPTON_H | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_RECT_NONE | GEO_SIZE_CELL_DIAGONAL) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"
#include <string.h> // RA2: the includes this file needs
#include <wchar.h> // RA2: the includes this file needs
#include "_rules.h"
#include "goptions.h"
#include "init.h"
#include "mplayer.h"
#include "msgbox.h"
#include "netshare.h"
#include "multiplayer.h" // RA2: the includes this file needs
#include "ownrdraw.h"
#include "rules.h"
#include "session.h" // RA2: the includes this file needs
#include "houstype.h"
#undef LoadString
#include "stringtable.h" // RA2: the includes this file needs
#include "skirmish.h"


#include "geometry.h" // RA2: this module holds its own copy of the geometry constants (initialized after the rectangle)

struct ToolTipTextRequest { // RA2: what a combo box asks for with message 0x4E9 (the same layout as netdlg2.cpp reads)
	HWND Window; // RA2: as above
	int Item; // RA2: as above
	WideWstring Text; // RA2: as above
};

HWND SkirmishDialog; // RA2: 0x00ABCDFC; the dialog while it runs (Skirmish_Mode_Dialog sets and clears it, Skirmish_Has_Computer_After reads it)

int __fastcall Skirmish_Player_Combo_ID(int index); // RA2: 0x006827F0, defined below
int __fastcall Skirmish_Player_Index(int id); // RA2: 0x00682850, defined below
wchar_t const * __fastcall Skirmish_Player_Type_Name(int type); // RA2: 0x006828B0, defined below
bool __fastcall Skirmish_Has_Computer_After(int player); // RA2: 0x00682930, defined below
void __fastcall Skirmish_On_WM_COMMAND(HWND dialog, int id, HWND control, int code); // RA2: 0x006829F0, defined below
BOOL __fastcall Skirmish_Is_Computer(HWND dialog, int id); // RA2: 0x006836B0, defined below after its first callers (they expand it)
void __fastcall Skirmish_Show_Players(HWND dialog, int first, int count); // RA2: 0x006836F0, defined below
void __fastcall Skirmish_Hide_Players(HWND dialog, int first); // RA2: 0x00683920, defined below
int __stdcall Skirmish_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam); // RA2: 0x00683D10, defined below (TibSun returns BOOL here)
int __fastcall Skirmish_On_WM_INITDIALOG(HWND dialog, WPARAM wparam, LPARAM lparam); // RA2: 0x00683FC0, defined below

int __fastcall Player_Control_ID(int player); // RA2: 0x004D0EE0, the id of the flag control of a player (netshare.cpp declares it the same)
int __fastcall Player_Side_Combo_ID(int player); // RA2: 0x004D1350, the id of the side combo box of a player
int __fastcall Player_Color_Combo_ID(int player); // RA2: 0x004D1CB0, the id of the color combo box of a player
void __fastcall Select_Color_Combo(HWND dialog, int id, int color); // RA2: 0x004D2480, selects the color with this item data in a color combo box (-2 for none)
void __fastcall Select_Side_Combo(HWND dialog, int id, int side); // RA2: 0x004D1A90, selects the side with this item data in a side combo box (-2 for none)
int __fastcall Side_Combo_Player(int id); // RA2: 0x004D13B0, the player a side combo box belongs to, or -1
int __fastcall Color_Combo_Player(int id); // RA2: 0x004D1D10, the player a color combo box belongs to, or -1
int __fastcall Side_Combo_Data(HWND dialog, int id, int index); // RA2: 0x004D1C70, the item data of a side combo box item (-1 for the selected one)
int __fastcall Color_Combo_Data(HWND dialog, int id, int index); // RA2: 0x004D2900, the item data of a color combo box item (-1 for the selected one)
wchar_t const * __fastcall Color_Name(int color); // RA2: 0x004D1D80, the text of a color
wchar_t const * __fastcall Side_Name(int side); // RA2: 0x004D1420, the text of a side
void __fastcall Fill_Side_Combos(HWND dialog); // RA2: 0x004D16D0, fills the side combo boxes of all players
void __fastcall Init_Color_Entries(void); // RA2: 0x004D1EA0, prepares the color table the color combo boxes list
void __fastcall Fill_Color_Combos(HWND dialog); // RA2: 0x004D2300, fills the color combo boxes of all players
void __fastcall Select_Player_Side(HWND dialog, int player); // RA2: 0x004D1820, selects the side of a player in its combo box
void __fastcall Select_Player_Color(HWND dialog, int player); // RA2: 0x004D23C0, selects the color of a player in its combo box
void __fastcall Show_Player_Flag(HWND dialog, int player); // RA2: 0x004D1230, shows the flag of the side a player has picked
void __fastcall Color_Combo_Changed(HWND dialog, int id); // RA2: 0x004D2700, a color combo box was changed
void __fastcall Set_Item_Text(HWND dialog, MultiplayerGameMode * mode); // RA2: 0x005C3450, puts the name of a game mode into the dialog
void __fastcall Set_Skirmish_Dialog_Text(HWND dialog); // RA2: 0x005C34B0, puts the description of the chosen map into the dialog
MultiplayerGameMode * Get_Current_Game_Mode(void); // RA2: 0x005C34D0, the game mode the session options name
void __fastcall Darken_Surface(Surface * surface, bool update); // RA2: 0x005159B0, dims the screen behind a dialog (init.cpp)
namespace OwnerDraw { bool __fastcall WS_Save_Dialog_Values(HWND dialog); bool __fastcall Is_Control_Disabled(HWND control); void __fastcall WideToCharString(char * dest, wchar_t const * src, int count); } // RA2: ownrdraw.cpp's 0x005E5FC0, 0x005E4720 and 0x006FA0F0 (narrows a wide string)
wchar_t * __fastcall Narrow_To_Wide(char const * narrow); // RA2: 0x006FA180, widens a string into a static buffer
MultiplayerGameMode * Default_Game_Mode(void); // RA2: 0x005B6EC0, the first game mode of the list

/// <summary>
/// The id of the player type combo box of a computer player.
/// </summary>
int __fastcall Skirmish_Player_Combo_ID(int index) // RA2: 0x006827F0
{
	if (index == 0) { // RA2: as above
		return(0x50B); // RA2: as above
	}
	if (index == 1) { // RA2: as above
		return(0x50E); // RA2: as above
	}
	if (index == 2) { // RA2: as above
		return(0x516); // RA2: as above
	}
	if (index == 3) { // RA2: as above
		return(0x51A); // RA2: as above
	}
	if (index == 4) { // RA2: as above
		return(0x51B); // RA2: as above
	}
	if (index == 5) { // RA2: as above
		return(0x51C); // RA2: as above
	}
	if (index == 6) { // RA2: as above
		return(0x51D); // RA2: as above
	}
	return(-1); // RA2: as above
}

/// <summary>
/// The index of the computer player a player type combo box belongs to.
/// </summary>
int __fastcall Skirmish_Player_Index(int id) // RA2: 0x00682850
{
	if (id == 0x50B) { // RA2: as above
		return(0); // RA2: as above
	}
	if (id == 0x50E) { // RA2: as above
		return(1); // RA2: as above
	}
	if (id == 0x516) { // RA2: as above
		return(2); // RA2: as above
	}
	if (id == 0x51A) { // RA2: as above
		return(3); // RA2: as above
	}
	if (id == 0x51B) { // RA2: as above
		return(4); // RA2: as above
	}
	if (id == 0x51C) { // RA2: as above
		return(5); // RA2: as above
	}
	if (id == 0x51D) { // RA2: as above
		return(6); // RA2: as above
	}
	return(-1); // RA2: as above
}

/// <summary>
/// The text of a player type.
/// </summary>
wchar_t const * __fastcall Skirmish_Player_Type_Name(int type) // RA2: 0x006828B0
{
	if (type == -1) { // RA2: as above
		return(StringTable::LoadString("STT:PlayerNone", NULL, "C:\\RA2\\Skirmish.cpp", 0x85)); // RA2: the tool tip of a type: none; line numbers 0x85 to 0x8B are the executable's
	}
	if (type == 2) { // RA2: as above
		return(StringTable::LoadString("STT:PlayerDumbAI", NULL, "C:\\RA2\\Skirmish.cpp", 0x87)); // RA2: as above
	}
	if (type == 1) { // RA2: as above
		return(StringTable::LoadString("STT:PlayerSmartAI", NULL, "C:\\RA2\\Skirmish.cpp", 0x89)); // RA2: as above
	}
	if (type == 0) { // RA2: as above
		return(StringTable::LoadString("STT:PlayerGeniusAI", NULL, "C:\\RA2\\Skirmish.cpp", 0x8B)); // RA2: as above
	}
	return(NULL); // RA2: as above
}

/// <summary>
/// Whether a player from this one on is a computer player.
/// </summary>
bool __fastcall Skirmish_Has_Computer_After(int player) // RA2: 0x00682930; the players are numbered from 1, so the combo box of player p is Skirmish_Player_Combo_ID(p - 1)
{
	HWND dialog = SkirmishDialog; // RA2: the dialog is not passed in, it is the global
	for (int index = player; index < 8; index++) { // RA2: as above
		if (Skirmish_Is_Computer(dialog, Skirmish_Player_Combo_ID(index - 1))) { // RA2: as above
			return(true);
		}
	}
	return(false);
}

/// <summary>
/// The commands of the skirmish dialog.
/// </summary>
// level-2 1.001: W26 extra removed (link9): unclaimed 1.006 body, no retail address, only unclaimed callers (Skirmish_On_WM_COMMAND)

















































































































































































































































































/// <summary>
/// Whether the player type combo box selects a computer player.
/// </summary>
BOOL __fastcall Skirmish_Is_Computer(HWND dialog, int id) // RA2: as above
{
	int selection = SendDlgItemMessage(dialog, id, CB_GETCURSEL, 0, 0); // RA2: as above
	int type = SendDlgItemMessage(dialog, id, CB_GETITEMDATA, selection, 0); // RA2: as above
	if (type != 0 && type != 1 && type != 2) { // RA2: as above
		return(FALSE);
	}
	return(TRUE);
}

/// <summary>
/// Shows the rows of some players.
/// </summary>
void __fastcall Skirmish_Show_Players(HWND dialog, int first, int count) // RA2: as above
{
	for (int player = first; player < first + count; player++) { // RA2: as above
		int combo = Skirmish_Player_Combo_ID(player - 1); // RA2: as above
		int row_id = Player_Control_ID(player); // RA2: as above
		int color_id = Player_Color_Combo_ID(player); // RA2: as above
		int side_id = Player_Side_Combo_ID(player); // RA2: as above
		HWND combo_window = GetDlgItem(dialog, combo); // RA2: as above
		HWND row_window = GetDlgItem(dialog, row_id); // RA2: as above
		HWND color_window = GetDlgItem(dialog, color_id); // RA2: as above
		HWND side_window = GetDlgItem(dialog, side_id); // RA2: as above
		ShowWindow(combo_window, SW_SHOW); // RA2: as above
		ShowWindow(row_window, SW_SHOW); // RA2: as above
		ShowWindow(color_window, SW_SHOW); // RA2: as above
		ShowWindow(side_window, SW_SHOW); // RA2: as above
		int row = Skirmish_Player_Index(combo) + 1; // RA2: as above
		int row_color = Player_Color_Combo_ID(row); // RA2: as above
		int row_side = Player_Side_Combo_ID(row); // RA2: as above
		int selection = SendDlgItemMessage(dialog, combo, CB_GETCURSEL, 0, 0); // RA2: as above
		int type = SendDlgItemMessage(dialog, combo, CB_GETITEMDATA, selection, 0); // RA2: as above
		bool enable = type == 0 || type == 1 || type == 2; // RA2: as above
		if (!enable) { // RA2: as above
			Select_Color_Combo(dialog, row_color, -2); // RA2: as above
			Select_Side_Combo(dialog, row_side, -2); // RA2: as above
		}
		HWND color_box = GetDlgItem(dialog, row_color); // RA2: as above
		HWND side_box = GetDlgItem(dialog, row_side); // RA2: as above
		EnableWindow(color_box, enable); // RA2: as above
		EnableWindow(side_box, enable); // RA2: as above
	}
}

/// <summary>
/// Resets and hides the rows of the players from this one on.
/// </summary>
void __fastcall Skirmish_Hide_Players(HWND dialog, int first) // RA2: as above
{
	int player; // RA2: as above
	for (player = first; player < 8; player++) { // RA2: as above
		int combo = Skirmish_Player_Combo_ID(player - 1); // RA2: as above
		int count = SendDlgItemMessage(dialog, combo, CB_GETCOUNT, 0, 0); // RA2: as above
		for (int item = 0; item < count; item++) { // RA2: as above
			if (SendDlgItemMessage(dialog, combo, CB_GETITEMDATA, item, 0) == -1) { // RA2: as above
				SendDlgItemMessage(dialog, combo, CB_SETCURSEL, item, 0); // RA2: as above
				break;
			}
		}
		int row = Skirmish_Player_Index(combo) + 1; // RA2: as above
		int row_color = Player_Color_Combo_ID(row); // RA2: as above
		int row_side = Player_Side_Combo_ID(row); // RA2: as above
		int selection = SendDlgItemMessage(dialog, combo, CB_GETCURSEL, 0, 0); // RA2: as above
		int type = SendDlgItemMessage(dialog, combo, CB_GETITEMDATA, selection, 0); // RA2: as above
		bool enable = type == 0 || type == 1 || type == 2; // RA2: as above
		if (!enable) { // RA2: as above
			Select_Color_Combo(dialog, row_color, -2); // RA2: as above
			Select_Side_Combo(dialog, row_side, -2); // RA2: as above
		}
		HWND color_box = GetDlgItem(dialog, row_color); // RA2: as above
		HWND side_box = GetDlgItem(dialog, row_side); // RA2: as above
		EnableWindow(color_box, enable); // RA2: as above
		EnableWindow(side_box, enable); // RA2: as above
	}
	for (player = first; player < 8; player++) { // RA2: as above
		int combo = Skirmish_Player_Combo_ID(player - 1); // RA2: as above
		int row_id = Player_Control_ID(player); // RA2: as above
		int side_id = Player_Side_Combo_ID(player); // RA2: as above
		int color_id = Player_Color_Combo_ID(player); // RA2: as above
		HWND combo_window = GetDlgItem(dialog, combo); // RA2: as above
		HWND row_window = GetDlgItem(dialog, row_id); // RA2: as above
		HWND side_window = GetDlgItem(dialog, side_id); // RA2: as above
		HWND color_window = GetDlgItem(dialog, color_id); // RA2: as above
		ShowWindow(combo_window, SW_HIDE); // RA2: as above
		ShowWindow(row_window, SW_HIDE); // RA2: as above
		ShowWindow(side_window, SW_HIDE); // RA2: as above
		ShowWindow(color_window, SW_HIDE); // RA2: as above
	}
}

/// <summary>
/// Runs the skirmish dialog.
/// </summary>
// level-2 1.001: twin of 0x279320 (claimed in src/ra2/Skirmish.cpp as Skirmish_Mode_Dialog; twins1)
































/// <summary>
/// The dialog procedure of the skirmish dialog.
/// </summary>
// level-2 1.001: W26 extra removed (link9): unclaimed 1.006 body, no retail address, only unclaimed callers (Skirmish_Dialog_Proc)


















































/// <summary>
/// Fills the skirmish dialog from the saved settings.
/// </summary>
// level-2 1.001: W26 extra removed (link9): unclaimed 1.006 body, no retail address, only unclaimed callers (Skirmish_On_WM_INITDIALOG)


































































































































































