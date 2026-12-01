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

/* $Header: /CounterStrike/CONQUER.CPP 6     3/13/97 2:05p Steve_tall $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : CONQUER.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 3, 1991                                                *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   CC_Draw_Shape -- Custom draw shape handler.                                               *
 *   Call_Back -- Main game maintenance callback routine.                                      *
 *   Color_Cycle -- Handle the general palette color cycling.                                  *
 *   Crate_From_Name -- Given a crate name convert it to a crate type.                         *
 *   Disk_Space_Available -- returns bytes of free disk space                                  *
 *   Do_Record_Playback -- handles saving/loading map pos & current object                     *
 *   Fading_Table_Name -- Builds a theater specific fading table name.                         *
 *   Fetch_Techno_Type -- Convert type and ID into TechnoTypeClass pointer.                    *
 *   Force_CD_Available -- Ensures that specified CD is available.                             *
 *   Get_Radar_Icon -- Builds and alloc a radar icon from a shape file                         *
 *   Handle_Team -- Processes team selection command.                                          *
 *   Handle_View -- Either records or restores the tactical view.                              *
 *   KN_To_Facing -- Converts a keyboard input number into a facing value.                     *
 *   Keyboard_Process -- Processes the tactical map input codes.                               *
 *   Language_Name -- Build filename for current language.                                     *
 *   List_Copy -- Makes a copy of a cell offset list.                                          *
 *   Main_Game -- Main game startup routine.                                                   *
 *   Main_Loop -- This is the main game loop (as a single loop).                               *
 *   Map_Edit_Loop -- a mini-main loop for map edit mode only                                  *
 *   Message_Input -- allows inter-player message input processing                             *
 *   MixFileHandler -- Handles VQ file access.                                                 *
 *   Name_From_Source -- retrieves the name for the given SourceType                           *
 *   Owner_From_Name -- Convert an owner name into a bitfield.                                 *
 *   Play_Movie -- Plays a VQ movie.                                                           *
 *   Shake_The_Screen -- Dispatcher that shakes the screen.                                    *
 *   Shape_Dimensions -- Determine the minimum rectangle for the shape.                        *
 *   Source_From_Name -- Converts ASCII name into SourceType.                                  *
 *   Sync_Delay -- Forces the game into a 15 FPS rate.                                         *
 *   Theater_From_Name -- Converts ASCII name into a theater number.                           *
 *   Unselect_All -- Causes all selected objects to become unselected.                         *
 *   VQ_Call_Back -- Maintenance callback used for VQ movies.                                  *
 *   Game_Registry_Key -- Returns pointer to string containing the registry subkey for the game.
 *   Is_Counterstrike_Installed -- Function to determine the availability of the CS expansion.
 *   Is_Aftermath_Installed -- Function to determine the availability of the AM expansion.
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"

#include "conquer.h"

#include "_keyboar.h"
#include "_map.h"
#include "_palette.h"
#include "_rules.h"
#include "_source.h"
#include "_surface.h"
#include "_tactica.h"
#include "_theater.h"
#include "_timer.h"	// RA2: needed by the functions below
#include "_tooltip.h"
#include "_wsproto.h"
#include "beacon.h"	// RA2: needed by the functions below
#include "cctooltip.h"
#include "data.h"
#include "dbgprint.h"
#include "dsaudio.h"
#include "except.h"
#include "gamedlg.h"
#include "globals.h"
#include "houstype.h"
#include "incdec.h"
#include "init.h"
#include "internet.h"
#include "ipxmgr.h"
#include "keyboard.h"
#include "language\language.h"
#include "logic.h"
#include "mainloop.h"
#include "movie.h"
#include "mplayer.h"
#include "msgloop.h"
#include "netdlg.h"
#include "netdlg2.h"
#include "netshare.h"
#include "nulldlg.h"
#include "nullmgr.h"
#include "ownertalk.h"	// RA2: needed by the functions below
#include "progress.h"
#include "queue.h"
#include "restate.h"	// RA2: needed by the functions below
#include "rules.h"
#include "scenario.h"
#include "setpal.h"
#include "sidebar.h"
#include "sounddlg.h"
#include "stats.h"
#include "stringtable.h" // RA2: the includes this file needs
#include "movies.h"	// RA2: needed by the functions below
#include "surface.h"
#include "tactical.h"
#include "theme.h"
#include "voc.h"
#include "vox.h"
#include "wolapi.h"  // RA2: main has the WOL API headers flat in include/
#include "wonline.h"
#include "wsproto.h"
#include "wspudp.h"	// RA2: needed by the functions below

#include "special.hh"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <direct.h>
#include <dos.h>
#include <fcntl.h>
#include <io.h>
#include <share.h>


/****************************************
**	Function prototypes for this module **
*****************************************/
bool Main_Loop(void);
void Message_Input(KeyNumType &input);

void Print_MP_Stats(void);

//
// Special module globals for recording and playback
//
extern int TeamEvent;
extern int TeamNumber;

extern int ObserverMode;	// RA2: 0x00A72C68, nonzero for an observer
extern void * PacketLater;	// RA2: 0x00ABD530, cleared when an internet game starts
extern bool ConnectionLost;	// RA2: 0x00ABD500 (defined in queue.cpp)
extern char const * LayerName[LAYER_COUNT];	// RA2: 0x007D38C8, the layer names Layer_From_Name and Name_From_Layer read
extern int ProbeDelay;	// RA2: 0x007D333C, 1200 ticks between two port probes
void __fastcall Reload_Art_Set(void);	// RA2: 0x006F31B0 (txtlabel2.cpp), frees and loads again the art the end of a game replaced
void __fastcall Diplomacy_Dialog(MouseClass * map);	// RA2: 0x00634A00 (radar.cpp), shows the diplomacy dialog (resource 115) and redraws the map; a member of RadarClass once radar.cpp lands (a declaration in radar.h would unmatch base.cpp)
void __fastcall Register_Game_Start_Time(void);	// RA2: 0x0069A130, notes when the game started; the sibling of Register_Game_End_Time in internet.h (a declaration there would risk unmatching other files)
void Game_Options_Dialog(void);	// RA2: 0x004DD7D0, the options menu that Ingame_Menu_Dialog opens (dialog 181, 3002 or 255 by game type)
void Set_Type_Select_Mode(unsigned mode);	// RA2: 0x006F6780 (uicmnds.cpp), the select-by-type mode; 0 leaves it
extern bool g_ConnectionLost;	// RA2: 0x00B2ABDA (wonline.cpp), the online connection is gone
void Audio_Service(void);	// RA2: 0x00406EA0 (audio.cpp), the sound callback, theme and speech in one routine
void Queue_Ipx_Clear(void);	// RA2: 0x00623280 (queue.cpp)
void Stamp_Their_Timing(int index);	// RA2: 0x00623300 (queue.cpp)
char * Wide_To_Narrow(wchar_t const * text);	// RA2: 0x006FA120 (wonline.cpp), the narrow text in a static buffer
wchar_t * Narrow_To_Wide(char const * narrow);	// RA2: 0x006FA180 (wonline.cpp)
unsigned int __fastcall Compute_Name_CRC(wchar_t const * name);	// RA2: 0x005BBA50, the wide form of netdlg.h's
namespace OwnerDraw { // RA2: as above
	void __fastcall WideToCharString(char * dest, wchar_t const * src, int count);	// RA2: 0x006FA0F0
}

enum { // RA2: SpecialDialogType has no enumerator for dialog 9
	SDLG_RESTATE = 9	// RA2: dialog 9 restates the mission (0x0063B090)
};

/*
**	RA2: the global packet commands IPX_Call_Back handles that the enumeration lacks.
*/
enum { // RA2: NetCommandType lacks these four global packet commands
	NET_PLACE_BEACON = 32,	// RA2: a player placed a beacon
	NET_REMOVE_BEACON = 33,	// RA2: a player removed a beacon
	NET_BEACON_TEXT = 34,	// RA2: a player typed the text of a beacon
	NET_TAUNT = 29	// RA2: a player sent a taunt
};

static inline bool Same_Name(NodeNameType * a, NodeNameType * b)	// RA2: the inline compare of two lobby names (case insensitive, as narrow text)
{
	char * name = Wide_To_Narrow(a->Name); // RA2: the lobby names are wide; they are compared as narrow text
	return(stricmp(name, Wide_To_Narrow(b->Name)) == 0); // RA2: as above
}


// level-2 1.001: REMOVED Ingame_Menu_Dialog - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)































































































































/***********************************************************************************************
 * Main_Game -- Main game startup routine.                                                     *
 *                                                                                             *
 *    This is the first official routine of the game. It handles game initialization and       *
 *    the main game loop control.                                                              *
 *                                                                                             *
 *    Initialization:                                                                          *
 *    - Init_Game handles one-time-only inits                                                  *
 *    - Select_Game is responsible for initializations required for each new game played       *
 *      (these may be different depending on whether a multiplayer game is selected, and       *
 *      other parameters)                                                                      *
 *    - This routine performs any un-inits required, both for each game played, and one-time   *
 *                                                                                             *
 * INPUT:   argc  -- Number of command line arguments (including program name itself).         *
 *                                                                                             *
 *          argv  -- Array of command line argument pointers.                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/01/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: REMOVED Main_Game - unclaimed 1.006 twin; claim 0x81e20 is Main_Game(int, char *[]) in ra2 Conquer.CPP (names2)















































































































































































// level-2 1.001: REMOVED Serial_Call_Back - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)


























/***********************************************************************************************
 * Call_Back -- Main game maintenance callback routine.                                        *
 *                                                                                             *
 *    This routine handles all the "real time" processing that needs to                        *
 *    occur. This includes palette fading and sound updating. It needs                         *
 *    to be called as often as possible.                                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: defined in src/ra2/Conquer.CPP (one definition per function)
void Call_Back(void);


/// <summary>
/// Handles the game maintenance while the random map generator is working.
/// The generator calls this routine through its callback pointer so that sound, music, and
/// network traffic keep flowing while a map is being built.
/// </summary>
/// <returns>bool; Should the map generation be abandoned?</returns>
// level-2 1.001: twin of src/ra2/Conquer.CPP 0x82310, removed (link6)






/// <summary>
/// Handles the network maintenance for a network game.
/// This routine services the network connection and deals with the global packets that
/// have arrived -- players signing off, chat messages, kick proposals, and the loading
/// progress the other machines report. It needs to be called as often as possible.
/// </summary>
// level-2 1.001: extra (no retail evidence; W26) ?IPX_Call_Back@@YIXXZ removed (link7)

































































































































































































































































/***********************************************************************************************
 * Source_From_Name -- Converts ASCII name into SourceType.                                    *
 *                                                                                             *
 *    This routine is used to convert an ASCII name representing a                             *
 *    SourceType into the actual SourceType value. Typically, this is                          *
 *    used when processing the scenario INI file.                                              *
 *                                                                                             *
 * INPUT:   name  -- The ASCII source name to process.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with the SourceType represented by the name                                *
 *          specified.                                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/17/1994 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * Name_From_Source -- retrieves the name for the given SourceType                             *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      source      SourceType to get the name for                                             *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      name of SourceType                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/15/1994 BR : Created.                                                                  *
 *=============================================================================================*/



/***********************************************************************************************
 * Theater_From_Name -- Converts ASCII name into a theater number.                             *
 *                                                                                             *
 *    This routine converts an ASCII representation of a theater and converts it into a        *
 *    matching theater number. If no match was found, then THEATER_NONE is returned.           *
 *                                                                                             *
 * INPUT:   name  -- Pointer to ASCII name to convert.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with the name converted into a theater number.                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/01/1994 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * KN_To_Facing -- Converts a keyboard input number into a facing value.                       *
 *                                                                                             *
 *    This routine determine which compass direction is represented by the keyboard value      *
 *    provided. It is used for map scrolling and other directional control operations from     *
 *    the keyboard.                                                                            *
 *                                                                                             *
 * INPUT:   input -- The KN number to convert.                                                 *
 *                                                                                             *
 * OUTPUT:  Returns with the facing type that the keyboard number represents. If it could      *
 *          not be translated, then FACING_NONE is returned.                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/28/1994 JLB : Created.                                                                 *
 *=============================================================================================*/


#ifdef _DEBUG
/***************************************************************************
 * Map_Edit_Loop -- a mini-main loop for map edit mode only                *
 *                                                                         *
 * INPUT:                                                                  *
 *                                                                         *
 * OUTPUT:                                                                 *
 *                                                                         *
 * WARNINGS:                                                               *
 *                                                                         *
 * HISTORY:                                                                *
 *   10/19/1994 BR : Created.                                              *
 *=========================================================================*/
bool Map_Edit_Loop(void)
{
	if (!Debug_Map) return false;

	/*
	**	Redraw the map.
	*/
	Map.Render();

	if (GameActive) {

		/*
		**	Update the display, unless we're inside a dialog.
		*/
		if (SpecialDialog == SDLG_NONE && GameInFocus) {

			Map.Flag_To_Redraw();

			/*
			**	Get user input (keys, mouse clicks).
			*/
			KeyNumType input;
			int x;
			int y;

			MouseCursor->Erase_Mouse(HiddenSurface, true);

			Map.Input(input, x, y);

			/*
			**	Process keypress.
			*/
			if (input != KN_NONE) {

				/*
				**
				*/
				int scroll_distance = 21;
				bool scroll = false;

				if (Keyboard->Down(Options.KeySelect1) || Keyboard->Down(Options.KeySelect2)) {
					scroll_distance = scroll_distance * 2.5f;
					scroll = true;
				}

				if (Keyboard->Down(Options.KeyForceAttack1) || Keyboard->Down(Options.KeyForceAttack2)) {
					if (Map.MapRect.Width <= Map.MapRect.Height) {
						scroll_distance = Map.MapRect.Height * CELL_LEPTON;
					} else {
						scroll_distance = Map.MapRect.Width * CELL_LEPTON;
					}
					scroll = true;
				}

				if (scroll) {
					if (input == KN_E_LEFT) {
						Map.Scroll_Map(FACING_W, scroll_distance, true);
					}
					if (input == KN_E_RIGHT) {
						Map.Scroll_Map(FACING_E, scroll_distance, true);
					}
					if (input == KN_E_UP) {
						Map.Scroll_Map(FACING_N, scroll_distance, true);
					}
					if (input == KN_E_DOWN) {
						Map.Scroll_Map(FACING_S, scroll_distance, true);
					}
					input = KN_NONE;
				}

				switch (input) {
					case KN_ESC:
					case KN_SPACE:
						SpecialDialog = SDLG_OPTIONS;
						break;

					/*
					 * Block use of the arrow keys, the interfere with the gadgets.
					 */
					case KN_LEFT:
					case KN_RIGHT:
					case KN_UP:
					case KN_DOWN:
						break;

					default:
						Keyboard_Process(input);
						break;
				};
			}

			/// ::Frame++;

			Map.Render();
			TacticalMap->AI();
		}

	}

	Call_Back();								// maintains Theme.AI() for music
//	Color_Cycle();

	Sleep(1);

	return(!GameActive);
}


/// <summary>
/// Resizes the tactical view to suit the map editor.
/// This routine reallocates the drawing surfaces and hands the map its new view dimensions,
/// so that the tactical display either takes over the whole screen for editing, or shrinks
/// back to leave room for the sidebar and the tab strip.
/// </summary>
/// <param name="flag">Should the tactical view expand to fill the entire screen?</param>
static void Resize_Tactical_View(bool flag)
{
	static int _tab_height = 16;
	static int _sidebar_width = SidebarClass::SIDE_WIDTH;

	if (flag) {

		Rect hidden(0, 0, Options.ScreenWidth-_sidebar_width, Options.ScreenHeight);
		Rect comp(0, 0, Options.ScreenWidth, Options.ScreenHeight);
		Rect tile(0, 0, Options.ScreenWidth, Options.ScreenHeight);
		Rect sidebar(0, 0, _sidebar_width, Options.ScreenHeight);
		Allocate_Surfaces(hidden, comp, tile, sidebar);

		Rect view(0, 0, Options.ScreenWidth, Options.ScreenHeight);
		Map.Set_View_Dimensions(view);

		Sleep(2);

	} else {

		Rect hidden(0, 0, Options.ScreenWidth-_sidebar_width, Options.ScreenHeight);
		Rect comp(0, 0, Options.ScreenWidth-_sidebar_width, Options.ScreenHeight);
		Rect tile(0, 0, Options.ScreenWidth-_sidebar_width, Options.ScreenHeight);
		Rect sidebar(0, 0, _sidebar_width, Options.ScreenHeight);
		Allocate_Surfaces(hidden, comp, tile, sidebar);

		Rect view(0, _tab_height, Options.ScreenWidth-_sidebar_width, Options.ScreenHeight-_tab_height);
		Map.Set_View_Dimensions(view);

		Sleep(2);
	}
}


/***************************************************************************
 * Go_Editor -- Enables/disables the map editor                            *
 *                                                                         *
 * INPUT:                                                                  *
 *      flag      true = go into editor mode; false = go into game mode    *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   10/19/1994 BR : Created.                                              *
 *=========================================================================*/
void Go_Editor(bool flag)
{
	static bool _input_locked = false;

	Keyboard->Clear();

	/*
	 * Toggle the tactical view area.
	 */
	Resize_Tactical_View(flag);

	/*
	**	Go into Scenario Editor mode
	*/
	if (flag) {
		Debug_Map = true;
		Debug_Unshroud = true;

		/*
		 * Added otherwise scrolling does not work
		 */
		_input_locked = IgnoreInput;
		IgnoreInput = false;
		Scen->IsInputLocked = false;

		AllowVoice = false;

		/*
		**	Un-select any selected objects
		*/
		Unselect_All();
		Map.Abort_Drag_Select();

		/*
		**	Turn off the sidebar if it's on
		*/
		Map.Activate(0);

		/*
		**	Reset the map's Button list for the new mode
		*/
		Map.Init_IO();

		/*
		**	Force a complete redraw of the screen
		*/
		HiddenSurface->Fill(0);
		Map.Flag_To_Redraw(GS_REDRAW_ALL);
		Map.Render();

	} else {

		/*
		**	Go into normal game mode
		*/
		Debug_Map = false;
		Debug_Unshroud = false;

		/*
		 * Added otherwise scrolling does not restore after editor switch.
		 */
		IgnoreInput = _input_locked;
		Scen->IsInputLocked = _input_locked;

		AllowVoice = true;

		/*
		**	Un-select any selected objects
		*/
		Unselect_All();
		Map.Abort_Drag_Select();

		/*
		**	Reset the map's Button list for the new mode
		*/
		Map.Init_IO();

		/*
		**	Force a complete redraw of the screen
		*/
		HiddenSurface->Fill(0);
		Map.Flag_To_Redraw(GS_REDRAW_ALL);
		Map.Render();
	}

	Update_Visible_Surface(true, HiddenSurface);
}

#endif


/***********************************************************************************************
 * Unselect_All -- Causes all selected objects to become unselected.                           *
 *                                                                                             *
 *    This routine will unselect all objects that are currently selected.                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/Conquer.CPP 0x82960, removed (link6)









/***********************************************************************************************
 * Fetch_Techno_Type -- Convert type and ID into TechnoTypeClass pointer.                      *
 *                                                                                             *
 *    This routine will convert the supplied RTTI type number and the ID value into a valid    *
 *    TechnoTypeClass pointer. If there is an error in conversion, then NULL is returned.      *
 *                                                                                             *
 * INPUT:   type  -- RTTI type of the techno class object.                                     *
 *                                                                                             *
 *          id    -- Integer representation of the techno sub type number.                     *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the techno type class object specified or NULL if the    *
 *          conversion could not occur.                                                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: exec2: 1.006 twin of the claimed ra2 Conquer.CPP Fetch_Techno_Type 0x4829a0 removed (same decoration there now)

























/***************************************************************************
 * DISK_SPACE_AVAILABLE -- returns bytes of free disk space                *
 *                                                                         *
 * INPUT:      none                                                        *
 *                                                                         *
 * OUTPUT:     returns amount of free disk space                           *
 *                                                                         *
 * HISTORY:                                                                *
 *   08/11/1995 PWG : Created.                                             *
 *=========================================================================*/



/***********************************************************************************************
 * Crate_From_Name -- Given a crate name convert it to a crate type.                           *
 *                                                                                             *
 *    Use this routine to convert an ASCII crate name into a crate type. If no match could     *
 *    be found, then CRATE_MONEY is assumed.                                                   *
 *                                                                                             *
 * INPUT:   name  -- Pointer to the crate name text to convert into a crate type.              *
 *                                                                                             *
 * OUTPUT:  Returns with the crate name converted into a crate type.                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/12/1996 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * Owner_From_Name -- Convert an owner name into a bitfield.                                   *
 *                                                                                             *
 *    This will take an owner specification and convert it into a bitfield that represents     *
 *    it. Sometimes this will be just a single house bit, but other times it could be          *
 *    all the allies or soviet house bits combined.                                            *
 *                                                                                             *
 * INPUT:   text  -- Pointer to the text to convert into a house bitfield.                     *
 *                                                                                             *
 * OUTPUT:  Returns with the houses specified. The value is in the form of a bit field with    *
 *          one bit per house type.                                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/12/1996 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * Shake_The_Screen -- Dispatcher that shakes the screen.                                      *
 *                                                                                             *
 *    This routine will shake the game screen the number of shakes requested.                  *
 *                                                                                             *
 * INPUT:   shakes   -- The number of shakes to shake the screen.                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/04/1996 BWG : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * List_Copy -- Makes a copy of a cell offset list.                                            *
 *                                                                                             *
 *    This routine will make a copy of a cell offset list. It will only copy the significant   *
 *    elements of the list limited by the maximum length specified.                            *
 *                                                                                             *
 * INPUT:   source   -- Pointer to a cell offset list.                                         *
 *                                                                                             *
 *          len      -- The maximum number of cell offset elements to store in to the          *
 *                      destination list pointer.                                              *
 *                                                                                             *
 *          dest     -- Pointer to the destination list to store the copy into.                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Ensure that the destination list is large enough to hold the list copy.         *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/04/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/Conquer.CPP 0x82bb0, removed (link6)


















/// <summary>
/// Converts an ASCII name into a VQType.
/// This routine is used when processing the movie names found in the scenario INI file.
/// </summary>
/// <param name="name">Pointer to the ASCII movie name to convert.</param>
/// <returns>Returns with the movie that matches the name. VQ_NONE is returned if there is
/// no match.</returns>
#if 0 // level-2 1.001: LINK names5 2026-12-01: defined out of line once, as the claim 0x82c00 in src/ra2/Conquer.CPP; this twin body is compiled out (no second definition)
VQType VQ_From_Name(char const * name)
{
	if (name != NULL && strcmpi("<none>", name)) {
		for (int movie = 0; movie < Movies.Count(); movie++) {
			if (stricmp(name, Movies[movie]) == 0) return(VQType(movie));
		}
	}
	return(VQ_NONE);
}
#endif




















// level-2 1.001: REMOVED Print_MP_Stats - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)
















































