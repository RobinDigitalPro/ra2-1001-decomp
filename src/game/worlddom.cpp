// RA2 1.001 module for the World Domination Tour campaign flow.
// The module spans two files because the halves use different declarations of the same classes.
// worlddom.cpp (game headers) has 1 claim (RVA 0x355830).
// worlddom_extended.cpp (reconstructed declarations) has 55 claims (RVAs 0x354550..0x355930).
// derived from mischa85/RedAlert2 src/worlddom.cpp

/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/
#define RA2_GEO_DROP (GEO_RECT_NONE | GEO_LEVEL_LEPTON_H) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#include "always.h"

#include "worlddom.h"

#include "_mixfile.h"
#include "_pk.h"
#include "_surface.h" // RA2: AlternateSurface, which the side choice dialog draws its pictures on
#include "addon.h"
#include "grphmenu.h"
#include "language\language.h"
#include "mapgen.h"
#include "mixfile.h"
#include "ownrdraw.h"
#include "pcx.h" // RA2: the side choice pictures are PCX files
#include "wdtnet.h"
#include "wonline.h"
#include "wstring.h" // RA2: the includes this file needs
#include "goptions.h" // RA2: Setup_Game switches the screen to 640x480 for the tour
#include "session.h" // RA2: as above
#include "misc.h" // RA2: VideoModeWidth
#include "netshare.h" // RA2: ODMessageBox
#include "stringtable.h" // RA2: the texts are loaded by label
#undef LoadString // RA2: windows.h maps it to LoadStringA


using namespace WorldDominationTour;


// RA2: callees that are not in a header yet
class Surface; // RA2: as above
void __fastcall Darken_Surface(Surface * surface, bool update); // RA2: 0x005159B0, dims the screen behind the dialog
void __fastcall Dialog_On_WM_PAINT(HWND dialog); // RA2: 0x005FEE70, defined in ownrdraw.cpp
void __fastcall Dialog_On_WM_DRAWITEM(long item); // RA2: 0x005FE380, as above
void __fastcall Slide_Pending_Dialog(HWND window); // RA2: 0x005E5F20, as above
bool __fastcall Test_Display_Mode_Dialog(int width, int height); // RA2: 0x00543A70, asks the player to confirm a screen mode (not in this module)
int Start_Quick_Match(void); // RA2: 0x00759E20, starts the match (not in this module); 1 once the game is over
extern void Play_Movie(char const * name, ThemeType theme, bool clrscrn_after, bool stretch, bool clrscrn_before, bool fullscreen); // RA2: 0x005A02D0, the overload with the fullscreen flag (movie.cpp)


rc_ptr<Campaign> const & __fastcall Current_WDT_Campaign(void); // RA2: 0x00769670, defined below
rc_ptr<Campaign> const & __fastcall Previous_WDT_Campaign(void); // RA2: 0x00769680, as above


/// <summary>
/// Fetches the name a faction is called in the tour's INI files.
/// </summary>
/// <param name="faction">The faction, 1 to 3.</param>
/// <returns>Returns with the faction's name, or "xx" for any other number.</returns>
// level-2 1.001: twin of 0x354740 Faction_Name (claimed in src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)
















/// <summary>
/// Fetches the short code of a faction, the one the LastDay keys of the history file end in.
/// </summary>
/// <param name="faction">The faction, 1 to 3.</param>
/// <returns>Returns with the faction's code, or "XX" for any other number.</returns>
// level-2 1.001: twin of 0x354870 Faction_Code (claimed in src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)















namespace OwnerDraw { // RA2: the modal dialog control classes live in ownrdraw.cpp and no header declares them; their layout is the executable's
	class DialogControl { // RA2: as in ownrdraw.cpp, where the dialog loop is
		public: // RA2: as above
			DialogControl(void); // RA2: as above
			virtual ~DialogControl(void); // RA2: as above
			virtual void Set_Window(unsigned int key, HWND window) = 0; // RA2: as above
			virtual bool Is_Done(void) = 0; // RA2: as above
			virtual HWND Get_Window(void) = 0; // RA2: as above
			virtual bool Is_Cancelled(void) = 0; // RA2: as above
	};

	class SimpleDialogControl : public DialogControl { // RA2: the base of the side choice control (constructor 0x006010C0, destructor 0x006010E0, Set_Window 0x006010F0)
		public: // RA2: as above
			SimpleDialogControl(void); // RA2: 0x006010C0
			virtual ~SimpleDialogControl(void); // RA2: 0x006010E0
			virtual void Set_Window(unsigned int key, HWND window); // RA2: 0x006010F0
			virtual bool Is_Done(void); // RA2: 0x00601170
			virtual HWND Get_Window(void); // RA2: 0x00601180
			virtual bool Is_Cancelled(void); // RA2: as above
			HWND window; // RA2: as above
			bool IsDone; // RA2: as above
	};

	int __fastcall Controlled_Dialog(int resource, DLGPROC procedure, DialogControl * control); // RA2: 0x006011A0
}


namespace WorldDominationTour { // RA2: the side choice dialog control (vtable 0x007AF9DC; fields +0x0C..+0x1C) is a class of this file
	typedef Surface FactionImage; // RA2: a PCX picture

	/*
	 * RA2: the dialog control of the side choice (Allies or Soviets). It remembers which side the
	 * mouse is over and which of the three pictures goes with it.
	 */
	class FactionSelectDialogControl : public OwnerDraw::SimpleDialogControl { // RA2: as above
		public: // RA2: as above
			FactionSelectDialogControl(void); // RA2: 0x00769790
			virtual ~FactionSelectDialogControl(void); // RA2: 0x00768800 (scalar deleting 0x00769740)

			void Update_Hover(HWND window, Point2D const & point); // RA2: 0x00768840
			void Draw(int unused); // RA2: 0x00768940

			int Selection; // RA2: +0x0C, 0 none, 2 Allies, 3 Soviets
			FactionImage * Image1; // RA2: +0x10, neither
			FactionImage * Image2; // RA2: +0x14, Allies
			FactionImage * Image3; // RA2: +0x18, Soviets
			FactionImage * Current; // RA2: +0x1C, the picture drawn
	};
}





/// <summary>
/// Works out which side the mouse is over and highlights its picture.
/// This routine finds the side by the clickable regions of the picture and redraws the dialog
/// when the choice changes.
/// </summary>
/// <param name="window">The dialog.</param>
/// <param name="point">The mouse position.</param>
// level-2 1.001: twin of 0x3549e0 (claimed in src/game/worlddom.cpp as FactionSelectDialogControl::Mouse_Over); 1.006 body removed (one definition, twins1)




























/// <summary>
/// Draws the picture of the side the mouse is over.
/// </summary>
// level-2 1.001: LINK WorldDominationTour::FactionSelectDialogControl::Draw is defined out of line once, as ?Draw@FactionSelectDialogControl@WorldDominationTour@@QAEXPAUHWND__@@@Z in src/game/worlddom.cpp (claimed 0x354ae0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void WorldDominationTour::FactionSelectDialogControl::Draw(int unused) // RA2: 0x00768940
{
	if (AlternateSurface != NULL && Current != NULL) { // RA2: the picture is blitted to the alternate surface over a black fill of its own rectangle (0x00768940)
		Rect rect = Current->Get_Rect(); // RA2: as above
		AlternateSurface->Fill_Rect(rect, 0); // RA2: as above
		AlternateSurface->Blit_From(rect, *Current, rect, false, true); // RA2: as above
	}
}


struct ToolTipTextRequest { // RA2: what the dialog is asked for with message 0x4E9
	HWND Window; // RA2: the control
	int Item; // RA2: the list item under the cursor, -1 for none
	WideWstring Text; // RA2: the answer
};


/// <summary>
/// Handles the dialog messages for the tour side choice.
/// This routine gives the owner draw default handler first refusal, tracks the mouse over the
/// two sides, paints the pictures and ends the dialog with the side that was clicked.
/// </summary>
/// <returns>
/// Returns with the result of the owner draw handler, or FALSE if it left the message alone.
/// </returns>
// level-2 1.001: twin of Faction_Select_Dialog_Proc (1.001 dialog procedure is part of src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)










































































/// <summary>
/// Loads a side choice picture.
/// </summary>
static inline void Load_Image(WorldDominationTour::FactionImage *& image, char const * name) // RA2: as in the executable's FactionSelectDialogControl constructor
{
	CCFileClass file(name); // RA2: the constructor of the side choice control loads each picture through this helper (inlined there)
	image = Read_PCX_File(file); // RA2: as above
}


/// <summary>
/// Asks the player which side to fight for in the tour.
/// This routine darkens the screen behind it and runs the side choice dialog.
/// </summary>
/// <returns>Returns with the side the player chose: 2 for the Allies, 3 for the Soviets, or zero if the choice was declined.</returns>
// level-2 1.001: twin of the inline-only Faction_Select_Dialog (its only caller, the 1.006 WDT_Setup_Game twin, is gone; 1.001 inlines it in src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)








/// <summary>
/// Asks the player which theater of the tour to fight in.
/// This routine runs the graphic menu of the chosen side.
/// </summary>
/// <param name="faction">The side the player chose.</param>
/// <returns>Returns with the theater the player picked, or zero if the choice was declined.</returns>
// level-2 1.001: twin of 0x354f70 (claimed in src/game/worlddom.cpp as WorldDominationTour::Theater_Choice); 1.006 body removed (one definition, twins1)



















// level-2 1.001: g_WDTChosenSide / g_WDTChosenTheater removed: 1.001 WorldDominationTour::CurrentSide / CurrentTheater in src/game/worlddom.cpp (twins1)


enum WDTSetupState { // RA2: the steps of Setup_Game
	WDT_SETUP_DONE = 0, // RA2: as above
	WDT_SETUP_CHOOSE_SIDE = 1, // RA2: as above
	WDT_SETUP_PLAY_THEATER_MOVIE = 2, // RA2: as above
	WDT_SETUP_CHOOSE_THEATER = 3, // RA2: as above
	WDT_SETUP_SELECT = 4, // RA2: as above
	WDT_SETUP_PLAY = 5, // RA2: as above
	WDT_SETUP_FINISHED = 6 // RA2: as above
};


// level-2 1.001: WDT_Setup_Game (0x355030) is defined and claimed in src/game/worlddom.cpp; this 1.006 twin body was removed (one definition).


// level-2 1.001: the 1.006 WDT state globals are removed; 1.001 defines them in src/game/worlddom.cpp (twins1)



namespace WorldDominationTour { extern rc_ptr<Campaign> CurrentCampaign; } // level-2 1.001: 0xb10210 (src/game/worlddom.cpp); was g_WDTNewCampaign



/// <summary>
/// Fetches the tour state the new campaign was built from.
/// </summary>
/// <returns>Returns with the holder of the new state.</returns>
// level-2 1.001: twin of 0x3556b0 Current_WDT_State (claimed in src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)





/// <summary>
/// Starts a fresh World Domination Tour campaign.
/// This routine adopts the state block the tour server handed back and builds the campaign
/// object that the tour screens work through for the logged in player.
/// </summary>
/// <param name="state">The tour state to start the campaign from.</param>
// level-2 1.001: WDT_Store_Current has the same body as ?Set_Current_State@@YIXABV?$rc_ptr@VWDTState@@@@@Z in src/game/worlddom.cpp (claimed 0x3556c0); this unreferenced second copy is removed (dedupe twin1)


/// <summary>
/// Fetches the tour state the resumed campaign was built from.
/// </summary>
/// <returns>Returns with the holder of the resumed state.</returns>
// level-2 1.001: twin of Previous_WDT_State (1.001 Current_State2 0x355730, src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)





/// <summary>
/// Resumes a World Domination Tour campaign already in progress.
/// This routine adopts the state block the tour server handed back and builds the campaign
/// object that the tour screens work through for the logged in player.
/// </summary>
/// <param name="state">The tour state to resume the campaign from.</param>
// level-2 1.001: twin of WDT_Store_Previous (1.001 Set_Current_State2 0x355740, src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)






// level-2 1.001: REMOVED WDT_Get_Unused_Pointer1 - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller









// level-2 1.001: REMOVED WDT_Set_Unused_Pointer1 - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller









// level-2 1.001: REMOVED WDT_Get_Unused_Pointer2 - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller









// level-2 1.001: REMOVED WDT_Set_Unused_Pointer2 - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller









/// <summary>
/// Fetches the campaign the player has just begun.
/// </summary>
/// <returns>Returns with the holder of the new campaign.</returns>
// level-2 1.001: twin of Current_WDT_Campaign (1.001 Current_Campaign 0x355810, src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)





/// <summary>
/// Fetches the campaign the player is picking up again.
/// </summary>
/// <returns>Returns with the holder of the resumed campaign.</returns>
// level-2 1.001: twin of Previous_WDT_Campaign (1.001 Current_Campaign2 0x355820, src/game/worlddom.cpp); 1.006 body removed (one definition, twins1)





/// <summary>
/// Fetches the territory that one of the campaign's conflicts is fought over.
/// This routine is used to resolve a conflict slot of the new campaign into the piece of
/// the world map it disputes.
/// </summary>
/// <param name="index">Index of the conflict to look up.</param>
/// <returns>
/// Returns with the territory in dispute. Otherwise, an empty pointer is returned.
/// </returns>
rc_ptr<WDTTerritory> Find_WDT_Territory(int index) // RA2: 0x00769690
{
	CONFLICT_ITER it = WorldDominationTour::CurrentCampaign->Get_Conflict_Iterator(index); // RA2: the territory is returned as a counted pointer (0x00769690)
	return(it ? (*it)->Territory : rc_ptr<WDTTerritory>()); // RA2: as above
}


// level-2 1.001: REMOVED WDT_Is_Allowed - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller











inline WorldDominationTour::FactionSelectDialogControl::FactionSelectDialogControl(void) // RA2: 0x00769790
	: Selection(0), Image1(NULL), Image2(NULL), Image3(NULL) // RA2: as above
{
	if (Image1 == NULL) { // RA2: each picture is loaded once (constructor 0x00769790)
		Load_Image(Image1, "WDTFSBSm.pcx"); // RA2: as above
	}
	if (Image2 == NULL) { // RA2: as above
		Load_Image(Image2, "WDTFSAsm.pcx"); // RA2: as above
	}
	if (Image3 == NULL) { // RA2: as above
		Load_Image(Image3, "WDTFSSsm.pcx"); // RA2: as above
	}
	Current = Image1; // RA2: as above
}
