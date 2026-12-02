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

/* $Header: /counterstrike/SIDEBAR.CPP 2     3/17/97 1:05a Steve_tall $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : SIDEBAR.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : October 20, 1994                                             *
 *                                                                                             *
 *                  Last Update : October 9, 1996 [JLB]                                        *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   SidebarClass::AI -- Handles player clicking on sidebar area.                              *
 *   SidebarClass::Abandon_Production -- Stops production of the object specified.             *
 *   SidebarClass::Activate -- Controls the sidebar activation.                                *
 *   SidebarClass::Activate_Demolish -- Controls the demolish button on the sidebar.           *
 *   SidebarClass::Activate_Repair -- Controls the repair button on the sidebar.               *
 *   SidebarClass::Activate_Upgrade -- Controls the upgrade button on the sidebar.             *
 *   SidebarClass::Add -- Adds a game object to the sidebar list.                              *
 *   SidebarClass::Draw_It -- Renders the sidebar display.                                     *
 *   SidebarClass::Factory_Link -- Links a factory to a sidebar strip.                         *
 *   SidebarClass::Init_Clear -- Sets sidebar to a known (and deactivated) state               *
 *   SidebarClass::Init_IO -- Adds buttons to the button list                                  *
 *   SidebarClass::Init_Theater -- Performs theater-specific initialization                    *
 *   SidebarClass::One_Time -- Handles the one time game initializations.                      *
 *   SidebarClass::One_Time -- Handles the one time game initializations.                      *
 *   SidebarClass::Recalc -- Examines the sidebar data and updates it as necessary.            *
 *   SidebarClass::Refresh_Cells -- Intercepts the refresh, looking for sidebar controls.      *
 *   SidebarClass::SBGadgetClass::Action -- Special function that controls the mouse over the s*
 *   SidebarClass::Scroll -- Handles scrolling the sidebar object strip.                       *
 *   SidebarClass::Set_Current -- Sets a specified object that controls the sidebar display.   *
 *   SidebarClass::SidebarClass -- Default constructor for the sidebar.                        *
 *   SidebarClass::SidebarClass -- This is the no initialization constructor for the sidebar.  *
 *   SidebarClass::StripClass::AI -- Input and AI processing for the side strip.               *
 *   SidebarClass::StripClass::Abandon_Produ -- Abandons production associated with sidebar.   *
 *   SidebarClass::StripClass::Activate -- Adds the strip buttons to the input system.         *
 *   SidebarClass::StripClass::Add -- Add an object to the side strip.                         *
 *   SidebarClass::StripClass::Deactivate -- Removes the side strip buttons from the input syst*
 *   SidebarClass::StripClass::Draw_It -- Render the sidebar display.                          *
 *   SidebarClass::StripClass::Factory_Link -- Links a factory to a sidebar button.            *
 *   SidebarClass::StripClass::Flag_To_Redra -- Flags the sidebar strip to be redrawn.         *
 *   SidebarClass::StripClass::Get_Special_Cameo -- Fetches the special event cameo shape.     *
 *   SidebarClass::StripClass::Init_Clear -- Sets sidebar to a known (and deactivated) state   *
 *   SidebarClass::StripClass::Init_IO -- Adds buttons to the button list                      *
 *   SidebarClass::StripClass::Init_Theater -- Performs theater-specific initialization        *
 *   SidebarClass::StripClass::One_Time -- Performs one time actions necessary for the side str*
 *   SidebarClass::StripClass::Recalc -- Revalidates the current sidebar list of objects.      *
 *   SidebarClass::StripClass::Scroll -- Causes the side strip to scroll.                      *
 *   SidebarClass::StripClass::SelectClass:: -- Action function when buildable cameo is selecte*
 *   SidebarClass::StripClass::SelectClass:: -- Assigns special values to a buildable select bu*
 *   SidebarClass::StripClass::SelectClass::SelectClass -- Default constructor.                *
 *   SidebarClass::StripClass::StripClass -- Default constructor for the side strip class.     *
 *   SidebarClass::Which_Column -- Determines which column a given type should appear.         *
 *   SidebarClass::Zoom_Mode_Control -- Handles the zoom mode toggle operation.                *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#define RA2_SIDEBAR_INLINE_COLUMN_AVAILABILITY // level-2 1.001: STEERING per-TU header form (kind 1): sidebar.h declares the inline twin Column_Availability; StripClass::Recalc 0x275a60 3 -> 0
#define RA2_HICOLOR_RGB_VIA_INTS // level-2 1.001: per-TU switch (dsurface.h): Build_Hicolor_Pixel(RGBClass) expands through the (red, green, blue) form, as in gibbo101/meastes; StripClass::Draw_It 0x274f90
#define RA2_GEO_DROP (GEO_ZERO) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, geozero.h); endC: 1.001 sidebar has one zero rectangle, RECT_NONE at 0xaa1188 (read by the StripClass ctor, Blit_Sidebar, Draw_It), initialised first (0x270c40); the GeoZero copy was a second initialiser (merge5)
#include "always.h"
#include "rect.h" // level-2 1.001: endC: RECT_NONE (rect.h) is the module's first initialiser in 1.001 (0x270c40), before the geometry constants
#include "geoconst1.h" // level-2 1.001: per-module geometry constants (sidebar's own CELL_NONE copy at 0xaa1198)
enum CountAnchorGeoZero { CountAnchorGeoZero_1, CountAnchorGeoZero_2, CountAnchorGeoZero_3 }; // level-2 1.001: COUNT ANCHOR (end phase, endC) 6 C1 symbol numbers: the count of the GeoZero static that RA2_GEO_DROP removes in geozero.h (trace endC fe S_drop: -6 for every global from geoconst1.h on); without it SelectClass::Action 0x2761a0 and Reposition_Sidebar 0x2770d0 move (W54). cnt1 2026-12-02: 4 since _house.h declares 1.001's member-wise ScoutStruct copy constructor (+2 numbers in every house.h includer, GetItem fold 0x4f6220); the anchor stands before house.h, so every symbol from _house.h on keeps its number (trace cnt1 fe).

#include "sidebar.h"
#include "bitfont.h" // RA2: the includes this file needs

#include "_bench.h"
#include "_convert.h"
#include "_map.h"
#include "_mixfile.h"
#include "_rtti.h"
#include "_rules.h"
#include "_surface.h"
#include "_tooltip.h"
#include "bench.h"
#include "building.h"
#include "cctooltip.h"
#include "conquer.h"
#include "convert.h"
#include "data.h"
#include "dialog.h"
#include "draw.h"
#include "event.h"
#include "factory.h"
#include "font.h"
#include "globals.h"
#include "goptions.h"
#include "house.h"
#include "stringtable.h" // RA2: the includes this file needs
#include "dsurface.h" // RA2: the includes this file needs
#include "scenario.h" // RA2: the includes this file needs
#include "houstype.h" // RA2: the includes this file needs
#include "incdec.h"
#include "language\language.h"
#include "map.h"
#include "mixfile.h"
#include "movie.h"
#include "queue.h"
#include "rect.h"
#include "rules.h"
#include "scheme.h"
#include "session.h"
#include "shapeset.h"
#include "super.h"
#include "suprtype.h"
#include "surface.h"
#include "voc.h"
#include "vox.h"

#include "bench.hh"
#include "color.hh"
#include "bittext.h" // RA2: the includes this file needs
#include "ftimer.h" // RA2: the includes this file needs
#include "geoconst2.h" // level-2 1.001: this module holds its own copy (per-TU constant addresses; the GAMECONST block 0x270c60..0x270e10)

inline int Bottom_Extra(void) // RA2: the strips leave this much room for the scroll buttons, inline in the strip's Draw_It (0x67F800)
{
	return Scen->IsGDI ? 26 : 18; // RA2: as above
}
inline int Max_Visible_Rows(void) // RA2: the rows that fit, inline in Draw_It (0x67CF80) and AI (0x67DC90); Get_Row_Count (0x6820A0) has the same term out of line
{
	return (SidebarRect.Y + SidebarRect.Height - SidebarClass::StripTop - (Scen->IsGDI ? 26 : 18) - 7) / 50; // RA2: as above
}
PaletteClass * Get_Game_Palette(void); // RA2: 0x6F45E0, the pointer at 0xAC11A0 (the sidebar layout's module)
extern int SidebarWidth; // RA2: 0x7ADD80
void Set_Tab_Building(BuildingClass * building); // RA2: 0x6F8A00; the structure or defense tab (by the building type's build category) shows this building
namespace Unsorted { extern bool ArmageddonMode; } // RA2: as above
namespace Game { extern bool IsActive; extern HWND hWnd; } // RA2: as above
namespace Unsorted { extern bool ScenarioStarted; } // RA2: as above
namespace Game { extern unsigned char RecordingFlag; } // RA2: as above
namespace Game { extern int SpecialDialog; } // RA2: as above
namespace Unsorted { extern int WSDialogCount; } // RA2: as above
Rect * Drawing_GetTextDimensions(Rect * out, wchar_t const * text, Point2D loc, unsigned short flags, int marginX, int marginY); // RA2: 0x497360 (dialog.cpp)
static inline Rect Text_Rect(wchar_t const * text, Point2D loc, unsigned short flags, int marginx, int marginy) {Rect rect; return(*Drawing_GetTextDimensions(&rect, text, loc, flags, marginx, marginy));} // RA2: the box a text needs
void __fastcall Blend_Rect(Rect * area, Surface * surface, int color, int alpha); // RA2: 0x5FEB60 (ownrdraw.cpp), dims the box behind the text
extern RGBClass TooltipColor; // RA2: 0xAC1028, the outline colour of a tooltip, also the text colour of the strips


ShapeSet const * SidebarClass::SidebarShapes[SBSHAPE_COUNT]; // RA2: 0xABCD20; one array instead of TibSun's four shapes
bool SidebarClass::SidebarShapeAllocated[SBSHAPE_COUNT]; // RA2: 0xABCD40
int SidebarClass::TopButtonX; // RA2: 0xABCD48
int SidebarClass::TopButtonY; // RA2: 0xABCD4C
int SidebarClass::TopButtonSpacing; // RA2: 0xABCD50
int SidebarClass::TabButtonX; // RA2: 0xABCD54
int SidebarClass::TabButtonY; // RA2: 0xABCD58
int SidebarClass::TabButtonSpacing; // RA2: 0xABCD5C
int SidebarClass::StripLeft; // RA2: 0xABCD60
int SidebarClass::StripTop; // RA2: 0xABCD64
int SidebarClass::CameoWidth; // RA2: 0xABCD68
int SidebarClass::CameoHeight; // RA2: 0xABCD6C
int SidebarClass::PowerBarLeft; // RA2: 0xABCD74
int SidebarClass::SidebarBottomY; // RA2: 0xABCD78
int SidebarClass::SidebarEdgeWidth; // RA2: 0xABCD7C
int SidebarClass::SidebarEdgeStep; // RA2: 0xABCD80
// level-2 1.001: no separate flags: 1.006's IsCameoTextShown (0x8373C0) is Map.IsCameoText (Map+0x4EE0 = retail 0x81f700) and
// SidebarClass::IsSidebarRedrawPending (0x8373C3) is Map.IsForceCompleteRedraw (Map+0x4EE3 = 0x81f703); offsetof probes, fieldtwin1
wchar_t CameoHelpBuffer[66]; // RA2: 0xAB9484; the help text of a cameo
wchar_t SidebarTipBuffer[256]; // level-2 1.001: 0xAA0D74; a tooltip with its "disabled" note (size provisional)

/***************************************************************************
**	This points to the main sidebar shapes. These include the upgrade and
**	repair buttons.
*/
//TheaterType SidebarClass::StripClass::LastTheater = THEATER_NONE;

enum ButtonNumberType {
	BUTTON_RADAR = 100,
	BUTTON_REPAIR,
	BUTTON_POWER,
	BUTTON_SELL,
	BUTTON_UPGRADE,
	BUTTON_WAYPOINT
};

/*
**	Sidebar buttons
*/
SidebarClass::SBGadgetClass SidebarClass::Background; // RA2: 0xAB9718
ShapeButtonClass SidebarClass::Repair; // RA2: 0xAB96B8
ShapeButtonClass SidebarClass::Upgrade; // RA2: 0xABCC58
ShapeButtonClass SidebarClass::TabButton[STRIPS]; // RA2: 0xAB9508
ShapeButtonClass SidebarClass::ScrollDownButton; // RA2: 0xABCBE8
ShapeButtonClass SidebarClass::ScrollUpButton; // RA2: 0xABCCC0
SidebarClass::StripClass::SelectClass SidebarClass::StripClass::SelectButton[STRIPS * MAX_SLOTS_PER_STRIP]; // RA2: 0xAB9740

bool SidebarClass::IsToBlitSidebar = false;
bool SidebarClass::IsToEraseSidebarMouse = false;

/*
**	Shape data pointers
*/
ShapeSet * SidebarClass::StripClass::LogoShapes = NULL;
ShapeSet const * SidebarClass::StripClass::ClockShapes;
ShapeSet const * SidebarClass::StripClass::RechargeClockShapes;
ShapeSet const * SidebarClass::StripClass::DarkenShapes; // RA2: 0xAB9480

void Print_Cameo_Text(wchar_t const * string, Point2D const & point, Rect const & cliprect, int maxlinelen); // RA2: wide text; the flag is a global
extern bool IsCameoTextShown; // level-2 1.001: COUNT ANCHOR (end phase): no definition and no user; the flag is Map.IsCameoText (Map+0x4EE0 = retail 0x81f700). Removing this declaration renumbers Reposition_Sidebar (fieldtwin1 gate s4/b1)
/// <summary>
/// Default constructor for the sidebar background gadget.
/// This gadget exists to cover the sidebar so that the mouse reverts to its normal shape
/// whenever it strays over there. The sidebar gives the gadget its real position and size
/// when it lays itself out.
/// </summary>
SidebarClass::SBGadgetClass::SBGadgetClass(void) :
	GadgetClass(0, 0, 1, 1, LEFTUP)
{
}


/***********************************************************************************************
 * SidebarClass::SidebarClass -- Default constructor for the sidebar.                          *
 *                                                                                             *
 *    Constructor for the sidebar handler. It basically sets up the sidebar to the empty       *
 *    condition.                                                                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/17/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
SidebarClass::SidebarClass(void) :
	BASECLASS(),
	ActiveTabIndex(0), // RA2: 0x67B700
	RedrawUntilFrame(0), // RA2: as above
	IsCameoText(false),
	IsSidebarActive(false),
	IsToRedraw(true),
	IsToRedrawCredits(false),
	IsDemolishActive(false), // RA2: as above
	IsRepairActive(false) // RA2: as above
{
	/*
	**	Set up the coordinates for the sidebar strips. These coordinates are for
	**	the upper left corner.
	**	Set up the strips (RA2 has four, one per tab).
	*/
	for (int index = 0; index < STRIPS; index++) { // RA2: four strips
		new (&Column[index]) StripClass(InitClass()); // RA2: as above
	}
}


/***********************************************************************************************
 * SidebarClass::SidebarClass -- This is the no initialization constructor for the sidebar.    *
 *                                                                                             *
 *    Unlike the normal constructor, this one doesn't do any initialization. There is one      *
 *    exception to this. The stip classes can't call an explicit NoInitClass constructor       *
 *    since they are an array. Since the default constructor is called for these strips, we    *
 *    must reset the X and Y location to what we know they should be.                          *
 *                                                                                             *
 * INPUT:   flag to indicate that this is a no initialization constructor.                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/06/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
SidebarClass::SidebarClass(NoInitClass const & x) :
	BASECLASS(x)
{

}


/// <summary>
/// Turns the cameo cost text on or off.
/// This routine is called when the player changes the option. With the text enabled, every
/// build cameo is captioned with its cost, so the sidebar is flagged to redraw itself.
/// </summary>
/// <param name="on">Should the cameo text be displayed?</param>
void SidebarClass::Set_Cameo_Text(bool state) // RA2: as above
{
	// RA2: 0x67B880; the body is empty (the caption flag is a global here)
}


/***********************************************************************************************
 * SidebarClass::One_Time -- Handles the one time game initializations.                        *
 *                                                                                             *
 *    This routine is used to load the graphic data that is needed by the sidebar display. It  *
 *    should only be called ONCE.                                                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Only call this routine once when the game first starts.                         *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/28/94   JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::One_Time(void)
{
	BASECLASS::One_Time();

	for (int index = 0; index < STRIPS; index++) { // RA2: as above
		Column[index].One_Time(index); // RA2: as above
	}
}


/***********************************************************************************************
 * SidebarClass::Init_Clear -- Sets sidebar to a known (and deactivated) state                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::Init_Clear(void)
{
	PowerClass::Init_Clear(); // RA2: as above
	IsToRedraw = true;
	IsRepairActive = false;
	IsDemolishActive = false;
	for (int index = 0; index < 4; index++) { // RA2: as above
		Column[index].Clear_Buildables(); // RA2: as above
	}
	ActiveTabIndex = 0; // RA2: as above
	RedrawUntilFrame = 0; // RA2: as above
	Activate(0); // RA2: as above
}


/***********************************************************************************************
 * SidebarClass::Init_IO -- Adds buttons to the button list                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::Recalc_Layout() // RA2: as above
{
	SidebarRect.Width = SidebarWidth; // RA2: as above
	SidebarRect.Y = 0x9E; // RA2: as above
	SidebarRect.Height = TacticalRect.Y + TacticalRect.Height + TabBarHeight - 0x9E; // RA2: as above
	if (Scen->IsGDI) { // RA2: as above
		TopButtonY = 0xA6; // RA2: as above
		TopButtonSpacing = 0x40; // RA2: as above
		TabButtonY = 0xC5; // RA2: as above
		TabButtonSpacing = 0x1D; // RA2: as above
		StripTop = 0xE3; // RA2: as above
		CameoWidth = 0x3F; // RA2: as above
	} else {
		TopButtonY = 0xA5; // RA2: as above
		TopButtonSpacing = 0x34; // RA2: as above
		TabButtonY = 0xC5; // RA2: as above
		TabButtonSpacing = 0x20; // RA2: as above
		StripTop = 0xE3; // RA2: as above
		CameoWidth = 0x40; // RA2: as above
	}
	CameoHeight = 0x32; // RA2: as above
	int extra; // RA2: as above
	if (Scen->IsGDI) { // RA2: as above
		extra = 26; // RA2: as above
	} else {
		extra = 18; // RA2: as above
	}
	PowerBarHeight = (SidebarRect.Height - extra - 0x4C) / 50 * 50; // RA2: as above
	if (Scen->IsGDI) { // RA2: as above
		SidebarBottomY = PowerBarHeight + 0xEA; // RA2: as above
		SidebarEdgeWidth = 0x2E; // RA2: as above
		SidebarEdgeStep = 0x32; // RA2: as above
	} else {
		SidebarBottomY = PowerBarHeight + 0xEA; // RA2: as above
		SidebarEdgeWidth = 0x2D; // RA2: as above
		SidebarEdgeStep = 0x32; // RA2: as above
	}
}


void SidebarClass::Recalc_Horizontal_Layout() // RA2: as above
{
	int x = Options.IsSidebarOnRight ? TacticalRect.X + TacticalRect.Width : 0; // RA2: as above
	SidebarRect.X = x; // RA2: as above
	StripLeft = x + 22; // RA2: as above
	if (Scen->IsGDI) { // RA2: as above
		TopButtonX = x + 20; // RA2: as above
		TabButtonX = x + 26; // RA2: as above
		PowerBarLeft = x + 39; // RA2: as above
	} else {
		TopButtonX = x + 33; // RA2: as above
		TabButtonX = x + 20; // RA2: as above
		PowerBarLeft = x + 39; // RA2: as above
	}
}


void SidebarClass::Init_IO() // RA2: as above
{
	RadarClass::Init_IO(); // RA2: as above
	Recalc_Layout(); // RA2: as above
	Recalc_Horizontal_Layout(); // RA2: as above
	if (Debug_Map) { // RA2: as above
		return;
	}

	Upgrade.IsSticky = true;
	Upgrade.ID = 101; // RA2: as above
	Upgrade.X = TopButtonX; // RA2: as above
	Upgrade.Y = TopButtonY; // RA2: as above
	Upgrade.DrawOffsetX = -480; // RA2: as above
	Upgrade.DrawOffsetY = 0; // RA2: as above
	Upgrade.DrawOnSidebar = true;
	Upgrade.ShapeDrawer = SidebarDrawer;
	Upgrade.IsOn = false; // RA2: as above
	Upgrade.IsToggleType = 1; // RA2: as above
	Upgrade.ReflectButtonState = true;
	Upgrade.Stop_Flashing(); // RA2: as above

	/*
	**	Add the sidebar's buttons only if we're not in editor mode.
	*/
	Repair.IsSticky = true;
	Repair.ID = 102; // RA2: as above
	Repair.X = Upgrade.X + TopButtonSpacing; // RA2: as above
	Repair.Y = Upgrade.Y; // RA2: as above
	Repair.DrawOffsetX = -480; // RA2: as above
	Repair.DrawOffsetY = 0; // RA2: as above
	Repair.DrawOnSidebar = true;
	Repair.ShapeDrawer = SidebarDrawer;
	Repair.IsOn = false; // RA2: as above
	Repair.IsToggleType = 1; // RA2: as above
	Repair.ReflectButtonState = true;
	Repair.Stop_Flashing(); // RA2: as above

	for (int index = 0; index < 4; index++) { // RA2: as above
		TabButton[index].IsSticky = true; // RA2: as above
		TabButton[index].ID = 203 + index; // RA2: as above
		TabButton[index].X = TabButtonSpacing * index + TabButtonX; // RA2: as above
		TabButton[index].Y = TabButtonY; // RA2: as above
		TabButton[index].DrawOffsetX = -480; // RA2: as above
		TabButton[index].DrawOffsetY = 0; // RA2: as above
		TabButton[index].DrawOnSidebar = true; // RA2: as above
		TabButton[index].ShapeDrawer = SidebarDrawer; // RA2: as above
		TabButton[index].IsOn = false; // RA2: as above
		TabButton[index].IsToggleType = 2; // RA2: as above
		TabButton[index].ReflectButtonState = true; // RA2: as above
		TabButton[index].Disable(); // RA2: as above
		TabButton[index].Stop_Flashing(); // RA2: as above
	}

	ScrollDownButton.IsSticky = true; // RA2: as above
	ScrollDownButton.ID = 201; // RA2: as above
	ScrollDownButton.DrawOnSidebar = true; // RA2: as above
	ScrollDownButton.ShapeDrawer = SidebarDrawer; // RA2: as above
	ScrollDownButton.Set_Flags(0x55); // RA2: as above
	ScrollDownButton.Stop_Flashing(); // RA2: as above

	ScrollUpButton.IsSticky = true; // RA2: as above
	ScrollUpButton.ID = 200; // RA2: as above
	ScrollUpButton.DrawOnSidebar = true; // RA2: as above
	ScrollUpButton.ShapeDrawer = SidebarDrawer; // RA2: as above
	ScrollUpButton.Set_Flags(0x55); // RA2: as above
	ScrollUpButton.Stop_Flashing(); // RA2: as above

	for (int column = 0; column < 4; column++) { // RA2: as above
		Column[column].X = StripLeft; // RA2: as above
		Column[column].Y = StripTop; // RA2: as above
		Column[column].ObjectRect = Rect(0, 0, 60, PowerBarHeight); // RA2: as above
		Column[column].Init_Buttons(column); // RA2: as above
	}
	Reposition_Sidebar();
	if (IsSidebarActive) {
		Activate(0); // RA2: as above
		Activate(1);
	}
}


void SidebarClass::Init_For_House() // RA2: as above
{
	PowerClass::Init_For_House(); // RA2: as above
	PaletteClass palette = *Get_Game_Palette(); // RA2: as above
	if (SidebarDrawer) { // RA2: as above
		delete SidebarDrawer;
		SidebarDrawer = 0; // RA2: as above
	}
	SidebarDrawer = new ConvertClass(palette, palette, *VisibleSurface, 1, false); // RA2: as above
	SidebarShapes[SBSHAPE_CLOCK] = (ShapeSet const *)Load_Alloc_Data("GCLOCK2.SHP", SidebarShapeAllocated[SBSHAPE_CLOCK]); // RA2: as above

	bool allocated = false; // RA2: as above
	Repair.Set_Shape((ShapeSet const *)Load_Alloc_Data("SELL.SHP", allocated)); // RA2: as above
	Repair.Set_Shape_Loaded(allocated); // RA2: as above
	Repair.ShapeDrawer = SidebarDrawer;

		/*
		**	If a game was loaded & the sidebar was enabled, pop it up now
		*/
	Upgrade.Set_Shape((ShapeSet const *)Load_Alloc_Data("REPAIR.SHP", allocated)); // RA2: as above
	Upgrade.Set_Shape_Loaded(allocated); // RA2: as above
	Upgrade.ShapeDrawer = SidebarDrawer;

	for (int index = 0; index < 4; index++) { // RA2: as above
		char name[256]; // RA2: as above
		sprintf(name, "TAB%02d.SHP", index); // RA2: as above
		TabButton[index].Set_Shape((ShapeSet const *)Load_Alloc_Data(name, allocated)); // RA2: as above
		TabButton[index].Set_Shape_Loaded(allocated); // RA2: as above
		TabButton[index].ShapeDrawer = SidebarDrawer; // RA2: as above
	}

	ScrollDownButton.Set_Shape((ShapeSet const *)Load_Alloc_Data("R-DN.SHP", allocated)); // RA2: as above
	ScrollDownButton.Set_Shape_Loaded(allocated); // RA2: as above
	ScrollDownButton.ShapeDrawer = SidebarDrawer; // RA2: as above

	ScrollUpButton.Set_Shape((ShapeSet const *)Load_Alloc_Data("R-UP.SHP", allocated)); // RA2: as above
	ScrollUpButton.Set_Shape_Loaded(allocated); // RA2: as above
	ScrollUpButton.ShapeDrawer = SidebarDrawer; // RA2: as above

	SidebarShapes[SBSHAPE_TOP] = (ShapeSet const *)Load_Alloc_Data("SIDE1.SHP", SidebarShapeAllocated[SBSHAPE_TOP]); // RA2: as above
	SidebarShapes[SBSHAPE_MIDDLE] = (ShapeSet const *)Load_Alloc_Data("SIDE2.SHP", SidebarShapeAllocated[SBSHAPE_MIDDLE]); // RA2: as above
	SidebarShapes[SBSHAPE_BOTTOM] = (ShapeSet const *)Load_Alloc_Data("SIDE3.SHP", SidebarShapeAllocated[SBSHAPE_BOTTOM]); // RA2: as above
	SidebarShapes[SBSHAPE_ADDON] = (ShapeSet const *)Load_Alloc_Data("ADDON.SHP", SidebarShapeAllocated[SBSHAPE_ADDON]); // RA2: as above
}


void SidebarClass::DisposeOfArt() // RA2: as above
{
	PowerClass::DisposeOfArt(); // RA2: as above
	if (SidebarShapeAllocated[SBSHAPE_TOP]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_TOP]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_TOP] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_MIDDLE]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_MIDDLE]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_MIDDLE] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_BOTTOM]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_BOTTOM]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_BOTTOM] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_ADDON]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_ADDON]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_ADDON] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_SHUTTER_BACK]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_SHUTTER_BACK]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_SHUTTER_BACK] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_SHUTTER_MIDDLE]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_SHUTTER_MIDDLE]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_SHUTTER_MIDDLE] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_SHUTTER_FRONT]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_SHUTTER_FRONT]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_SHUTTER_FRONT] = false; // RA2: as above
	}
	if (SidebarShapeAllocated[SBSHAPE_CLOCK]) { // RA2: as above
		operator delete((void *)SidebarShapes[SBSHAPE_CLOCK]); // RA2: as above
		SidebarShapeAllocated[SBSHAPE_CLOCK] = false; // RA2: as above
	}
	Repair.Clear_Shape(); // RA2: as above
	Upgrade.Clear_Shape(); // RA2: as above
	for (int index = 0; index < 4; index++) { // RA2: as above
		TabButton[index].Clear_Shape(); // RA2: as above
	}
	ScrollDownButton.Clear_Shape(); // RA2: as above
	ScrollUpButton.Clear_Shape(); // RA2: as above
}


#if 0 // level-2 1.001: not in 1.001 (1.006 0x67C100; 1.001 writes the redraw out at its callers)
void SidebarClass::Request_Redraw() // RA2: as above
{
	IsToRedraw = true;
	Column[ActiveTabIndex].IsToRedraw = true; // RA2: as above
	Map.Flag_To_Redraw();
	if (RedrawUntilFrame <= Frame) { // RA2: as above
		RedrawUntilFrame = Frame + 2; // RA2: as above
	}
}

#endif


void SidebarClass::Notice_Object_Change(ObjectClass * object) // RA2: as above
{
	if (!IsSidebarActive || !object) { // RA2: as above
		return;
	}
	TechnoTypeClass const * type = object->Techno_Type_Class(); // RA2: as above
	if (!PlayerPtr) { // RA2: as above
		return;
	}
	RTTIType kind = object->Fetch_RTTI(); // RA2: as above
	int id = object->Fetch_Heap_ID(); // RA2: as above
	int tab = Which_Tab(kind, id, false); // level-2 1.001: the tab is kept and indexes the column
	if (tab == ActiveTabIndex && PlayerPtr->Is_Build_Limited(type)) { // level-2 1.001: no helipad branch (1.006 redraws column 3 for a helipad)
		IsToRedraw = true; // level-2 1.001: the redraw is written out with the tab as column
		Column[tab].IsToRedraw = true;
		Map.Flag_To_Redraw();
		if (RedrawUntilFrame <= Frame) {
			RedrawUntilFrame = Frame + 2;
		}
	}
}


void SidebarClass::Flag_Tab_To_Redraw(int column) // RA2: as above
{
	if (column == ActiveTabIndex) { // RA2: as above
		IsToRedraw = true;
		Column[column].IsToRedraw = true; // RA2: as above
		Map.Flag_To_Redraw();
	}
}


#if 0 // level-2 1.001: not in 1.001 (1.006 0x67C310)
void SidebarClass::Request_Column_Redraw(int column) // RA2: as above
{
	if (column == ActiveTabIndex) { // RA2: as above
		IsToRedraw = true;
		Column[ActiveTabIndex].IsToRedraw = true; // RA2: as above
		Map.Flag_To_Redraw();
		if (RedrawUntilFrame <= Frame) { // RA2: as above
			RedrawUntilFrame = Frame + 2; // RA2: as above
		}
	}
}

#endif


bool SidebarClass::Factory_Link(FactoryClass * factory, RTTIType type, int id)
{
	return Column[Which_Tab(type, id, false)].Factory_Link(factory, type, id); // RA2: as above
}


/***********************************************************************************************
 * SidebarClass::Activate_Repair -- Controls the repair button on the sidebar.                 *
 *                                                                                             *
 *    Use this routine to turn the repair sidebar button on and off. Typically, the button     *
 *    is enabled when the currently selected structure is friendly and damaged.                *
 *                                                                                             *
 * INPUT:   control  -- The controls how the button is to be activated or deactivated;         *
 *                      0  -- Turn button off.                                                 *
 *                      1  -- Turn button on.                                                  *
 *                      -1 -- Toggle button state.                                             *
 *                                                                                             *
 * OUTPUT:  bool; Was the button previously activated?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool SidebarClass::Activate_Repair(int control)
{
	bool old = IsRepairActive;

	if (control == -1) {
		control = IsRepairActive ? 0 : 1;
	}
	switch (control) {
		case 1:
			IsRepairActive = true;
			break;

		default:
		case 0:
			IsRepairActive = false;
			break;
	}
	if (old != IsRepairActive) {
		Flag_To_Redraw();
		IsToRedraw = true;

		if (!IsRepairActive) {
//			Help_Text(TXT_NONE);
			Set_Default_Mouse(MOUSE_NORMAL, false);
		}
	}
	return(old);
}


/***********************************************************************************************
 * SidebarClass::Activate_Demolish -- Controls the demolish button on the sidebar.             *
 *                                                                                             *
 *    Use this routine to turn the demolish/dismantle sidebar button on and off. Typically,    *
 *    the button is enabled when a friendly building is selected and disabled otherwise.       *
 *                                                                                             *
 * INPUT:   control  -- The controls how the button is to be activated or deactivated;         *
 *                      0  -- Turn button off.                                                 *
 *                      1  -- Turn button on.                                                  *
 *                      -1 -- Toggle button state.                                             *
 *                                                                                             *
 * OUTPUT:  bool; Was the button previously activated?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool SidebarClass::Activate_Demolish(int control)
{
	bool old = IsDemolishActive;

	if (control == -1) {
		control = IsDemolishActive ? 0 : 1;
	}
	switch (control) {
		case 1:
			IsDemolishActive = true;
			break;

		default:
		case 0:
			IsDemolishActive = false;
			break;
	}
	if (old != IsDemolishActive) {
		Flag_To_Redraw();
		IsToRedraw = true;
		if (!IsDemolishActive) {
			Set_Default_Mouse(MOUSE_NORMAL, false);
		}
	}
	return(old);
}


/***********************************************************************************************
 * SidebarClass::Add -- Adds a game object to the sidebar list.                                *
 *                                                                                             *
 *    This routine is used to add a game object to the sidebar. Call this routine when a       *
 *    factory type building is created. It handles the case of adding an item that has already *
 *    been added -- it just ignores it.                                                        *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that is being added.                             *
 *                                                                                             *
 * OUTPUT:  bool; Was the object added to the sidebar?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/17/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool SidebarClass::Add(RTTIType type, int id)
{
	if (!Debug_Map) {
		int column = Which_Tab(type, id, false); // RA2: as above
		if (Column[column].Add(type, id)) {
			Enable_Column_Button(column); // RA2: as above
			Activate(1);
			IsToRedraw = true; // level-2 1.001: no first-column tab selection
			Flag_To_Redraw();
			if (column == ActiveTabIndex) { // RA2: as above
				IsToBlitSidebar = true;
			}
			return(true);
		}
	}

	return(false);
}


/***********************************************************************************************
 * SidebarClass::Scroll -- Handles scrolling the sidebar object strip.                         *
 *                                                                                             *
 *    This routine is used to scroll the sidebar strip of objects. The strip appears whenever  *
 *    a building is selected that can produce units. If the number of units to produce is      *
 *    greater than what the sidebar can hold, this routine is used to scroll the other object  *
 *    into view so they can be selected.                                                       *
 *                                                                                             *
 * INPUT:   up -- Should the scroll be upwards? Upward scrolling reveals object that are       *
 *                later in the list of objects.                                                *
 *                                                                                             *
 * OUTPUT:  bool; Did scrolling occur?                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/28/94   JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::Update_Build_Buttons() // RA2: as above
{
	if (Column[ActiveTabIndex].BuildableCount > Get_Doubled_Row_Count()) { // RA2: as above
		if (!ScrollDownButton.Is_Enabled()) { // RA2: as above
			ScrollDownButton.Enable(); // RA2: as above
		}
		if (!ScrollUpButton.Is_Enabled()) { // RA2: as above
			ScrollUpButton.Enable(); // RA2: as above
		}
	} else {
		if (ScrollDownButton.Is_Enabled()) { // RA2: as above
			ScrollDownButton.Disable(); // RA2: as above
		}
		if (ScrollUpButton.Is_Enabled()) { // RA2: as above
			ScrollUpButton.Disable(); // RA2: as above
		}
	}
}




void SidebarClass::Enable_Column_Button(int index) // RA2: as above
{
	if (First_Used_Column() == -1 && SidebarShapes[SBSHAPE_SHUTTER_BACK]) { // RA2: as above
		ShutterStep = 1; // RA2: as above
		ShutterFrame = 0; // RA2: as above
	}
	if (!TabButton[index].Is_Enabled()) { // RA2: as above
		TabButton[index].Enable(); // RA2: as above
	}
	if (index == ActiveTabIndex) { // RA2: as above
		Update_Build_Buttons(); // RA2: as above
	}
}


void SidebarClass::Update_Column_Availability(int index) // RA2: as above
{
	if (Column[index].BuildableCount > 0) { // RA2: as above
		Update_Build_Buttons(); // RA2: as above
	} else {
		TabButton[index].Disable(); // RA2: as above
		int first = -1; // RA2: as above
		for (int i = 0; i < 4; i++) { // RA2: as above
			if (Column[i].BuildableCount > 0) { // RA2: as above
				first = i; // RA2: as above
				break;
			}
		}
		if (first == -1) { // RA2: as above
			Update_Build_Buttons(); // RA2: as above
			if (SidebarShapes[SBSHAPE_SHUTTER_BACK]) { // RA2: as above
				ShutterStep = -1; // RA2: as above
				ShutterFrame = (SidebarShapes[SBSHAPE_SHUTTER_BACK])->Get_Count(); // RA2: as above
			}
		} else {
			Select_Tab(first); // RA2: as above
		}
	}
}


// level-2 1.001: STEERING (kind 1) the same body as an inline member (sidebar.h, RA2_SIDEBAR_INLINE_COLUMN_AVAILABILITY).
// 1.001 expands Update_Column_Availability in StripClass::Recalc 0x275a60 and also keeps the plain member at 0x272210, which
// nothing calls; under VC6 8168 the plain member is over the automatic inline limit, so Recalc calls this inline twin.
inline void SidebarClass::Column_Availability(int index)
{
	if (Column[index].BuildableCount > 0) {
		Update_Build_Buttons();
	} else {
		TabButton[index].Disable();
		int first = -1;
		for (int i = 0; i < 4; i++) {
			if (Column[i].BuildableCount > 0) {
				first = i;
				break;
			}
		}
		if (first == -1) {
			Update_Build_Buttons();
			if (SidebarShapes[SBSHAPE_SHUTTER_BACK]) {
				ShutterStep = -1;
				ShutterFrame = (SidebarShapes[SBSHAPE_SHUTTER_BACK])->Get_Count();
			}
		} else {
			Select_Tab(first);
		}
	}
}


bool SidebarClass::Scroll(bool up, int column)
{
	if (_dialog_count) { // RA2: as above
		return(false);
	}

	if (column == -1) {
		column = ActiveTabIndex; // RA2: as above
	}
	if (Column[column].Step(up)) { // RA2: as above
		Flag_To_Redraw();
		return(true);
	}

	return(false);
}


/// <summary>
/// Handles paging the sidebar object strips.
/// This routine works just like Scroll, save that the strips move a whole screenful of
/// objects at a time. The player is scolded with a sound effect when there is nothing left
/// in that direction to page to.
/// </summary>
/// <param name="up">Should the paging be upwards?</param>
/// <param name="column">The strip to page, or -1 to page both of them together.</param>
/// <returns>bool; Did any paging occur?</returns>
bool SidebarClass::Page(bool up, int column)
{
	if (column == -1) {
		column = ActiveTabIndex; // RA2: as above
	}
	StripClass &strip = Column[column]; // RA2: as above
	int amount = Get_Row_Count(); // RA2: as above
	if (strip.Scroll(up, amount)) { // RA2: as above
		Flag_To_Redraw();
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * SidebarClass::Draw_It -- Renders the sidebar display.                                       *
 *                                                                                             *
 *    This routine performs the actual drawing of the sidebar display.                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Was the sidebar imagery changed at all?                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/28/94   JLB : Created.                                                                 *
 *   12/31/1994 JLB : Split rendering off into the sidebar strip class.                        *
 *=============================================================================================*/
void SidebarClass::Draw_It(bool complete)
{
	Map.LastDrawRect = RECT_NONE; // RA2: as above
	Surface *old = LogicalSurface; // RA2: as above
	LogicalSurface = SidebarSurface;
	bool drawn = false; // RA2: as above
	Rect window(0, 0, SidebarSurface->Get_Width(), SidebarSurface->Get_Height());
	complete = complete || IsToRedraw || IsForceCompleteRedraw; // RA2: as above

	if (IsSidebarActive && complete && !Debug_Map) { // RA2: as above
		if (IsForceCompleteRedraw) { // RA2: as above
			drawn = true; // RA2: as above
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_TOP], 0, // RA2: as above
				Point2D(0, SidebarRect.Y), window, SHAPE_WIN_REL); // RA2: as above
			int y = StripTop; // RA2: as above
			int row = 0; // RA2: as above
			while (true) { // RA2: as above
				if (row >= Max_Visible_Rows()) { // RA2: as above
					break;
				}
				Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_MIDDLE], 0, // RA2: as above
					Point2D(0, y), window, SHAPE_WIN_REL); // RA2: as above
				y += (SidebarShapes[SBSHAPE_MIDDLE])->Get_Height(); // RA2: as above
				row++; // RA2: as above
			}
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_BOTTOM], 0, // RA2: as above
				Point2D(0, y), window, SHAPE_WIN_REL); // RA2: as above
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_ADDON], 0, // RA2: as above
				Point2D(0, y + (SidebarShapes[SBSHAPE_BOTTOM])->Get_Height()), window, SHAPE_WIN_REL); // RA2: as above
		}
		Repair.Draw_Me(drawn); // RA2: as above
		Upgrade.Draw_Me(drawn); // RA2: as above
		for (int index = 0; index < 4; index++) { // RA2: as above
			TabButton[index].Draw_Me(true); // RA2: as above
		}
		ScrollDownButton.Draw_Me(drawn); // RA2: as above
		ScrollUpButton.Draw_Me(drawn); // RA2: as above
		if (ShutterStep) { // RA2: as above
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_SHUTTER_BACK], ShutterFrame, // RA2: as above
				Point2D(0, StripTop), window, SHAPE_WIN_REL); // RA2: as above
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_SHUTTER_MIDDLE], ShutterFrame, // RA2: as above
				Point2D(0, StripTop), window, SHAPE_WIN_REL); // RA2: as above
			Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_SHUTTER_FRONT], ShutterFrame, // RA2: as above
				Point2D(0, StripTop), window, SHAPE_WIN_REL); // RA2: as above
		}
		IsToBlitSidebar = true;
	}
	Column[ActiveTabIndex].Draw_It(IsForceCompleteRedraw); // RA2: as above
	PowerClass::Draw_It(complete || drawn); // RA2: as above
	if (Repair.IsDrawn) {
		Repair.IsDrawn = false;
		IsToBlitSidebar = true;
	}
	if (Upgrade.IsDrawn) {
		Upgrade.IsDrawn = false;
		IsToBlitSidebar = true;
	}
	for (int tab = 0; tab < 4; tab++) { // RA2: as above
		if (TabButton[tab].IsDrawn) { // RA2: as above
			IsToBlitSidebar = true;
			TabButton[tab].IsDrawn = false; // RA2: as above
		}
	}
	if (ScrollDownButton.IsDrawn) { // RA2: as above
		ScrollDownButton.IsDrawn = false; // RA2: as above
		IsToBlitSidebar = true;
	}
	if (ScrollUpButton.IsDrawn) { // RA2: as above
		ScrollUpButton.IsDrawn = false; // RA2: as above
		IsToBlitSidebar = true;
	}
	if (ToolTips) {
		ToolTips->Draw_Current(true);
	}
	Blit_Sidebar(IsToBlitSidebar || IsForceCompleteRedraw); // RA2: as above
	IsToRedraw = false;
	IsForceCompleteRedraw = false;
	LogicalSurface = old;
}


/// <summary>
/// Copies the sidebar onto the visible screen.
/// This routine is the last step of the sidebar's redraw. When nothing but the credits have
/// changed, only that much is copied, so an idle sidebar costs almost nothing.
/// </summary>
/// <param name="complete">Should the entire sidebar be copied rather than just the portion
/// that changed?</param>
void SidebarClass::Blit_Sidebar(bool complete)
{
	if (IsSidebarActive && GameActive && ScenarioActive) {

		RECT crect;
		GetClientRect(MainWindow, &crect);

		POINT scrnpt;
		scrnpt.x = crect.left;
		scrnpt.y = crect.top;
		ClientToScreen(MainWindow, &scrnpt);

		if (!IsToBlitSidebar && !complete) {
			IsToBlitSidebar = false;
			if (Map.LastDrawRect == RECT_NONE) { // RA2: as above
				if (IsToRedrawCredits) {
					MouseCursor->Draw_Mouse(SidebarSurface, true);
					VisibleSurface->Blit_From(
						Rect(scrnpt.x + (Options.IsSidebarOnRight ? TacticalRect.Width : 0), scrnpt.y, SidebarRect.Width, 16), // RA2: as above
						*SidebarSurface, Rect(0, 0, SidebarRect.Width, 16), false, true);
					IsToRedrawCredits = false;
					IsToEraseSidebarMouse = true;
				}
				IsToBlitSidebar = false;
				return;
			}
		} else {
			IsToBlitSidebar = true;
		}

		MouseCursor->Draw_Mouse(SidebarSurface, true);
		if (Map.LastDrawRect == RECT_NONE && !complete) { // RA2: as above
			if (IsToRedrawCredits) {
				VisibleSurface->Blit_From(
					Rect(scrnpt.x + (Options.IsSidebarOnRight ? TacticalRect.Width : 0), scrnpt.y, SidebarRect.Width, 16), // RA2: as above
					*SidebarSurface, Rect(0, 0, SidebarRect.Width, 16), false, true);
				IsToRedrawCredits = false;
			}
			VisibleSurface->Blit_From(
				Rect(scrnpt.x + (Options.IsSidebarOnRight ? TacticalRect.Width : 0), scrnpt.y + SidebarRect.Y, // RA2: as above
					 SidebarRect.Width, SidebarSurface->Get_Height() - SidebarRect.Y), // RA2: as above
				*SidebarSurface, Rect(0, SidebarRect.Y, SidebarRect.Width, SidebarRect.Height), false, true);
		} else if (IsToBlitSidebar) { // RA2: as above
			Rect sb_rect = SidebarSurface->Get_Rect();
			VisibleSurface->Blit_From(
				Rect(scrnpt.x + (Options.IsSidebarOnRight ? TacticalRect.Width : 0), scrnpt.y, sb_rect.Width, sb_rect.Height), // RA2: as above
				*SidebarSurface, Rect(0, 0, sb_rect.Width, sb_rect.Height), false, true);
		} else {
			VisibleSurface->Blit_From(
				Rect(scrnpt.x + Map.LastDrawRect.X + (Options.IsSidebarOnRight ? TacticalRect.Width : 0), // RA2: as above
					 scrnpt.y + Map.LastDrawRect.Y, Map.LastDrawRect.Width, Map.LastDrawRect.Height), // RA2: as above
				*SidebarSurface, Map.LastDrawRect, false, true);
		}
		IsToEraseSidebarMouse = true;
	}
	IsToBlitSidebar = false;
}


/***********************************************************************************************
 * SidebarClass::AI -- Handles player clicking on sidebar area.                                *
 *                                                                                             *
 *    This routine handles the processing necessary when the player clicks on the sidebar.     *
 *    Typically, this is selection of the item to build.                                       *
 *                                                                                             *
 * INPUT:   input -- Reference to the keyboard input value.                                    *
 *                                                                                             *
 *          x,y   -- Mouse coordinates at time of input.                                       *
 *                                                                                             *
 * OUTPUT:  bool; Was the click handled?                                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/28/94   JLB : Created.                                                                 *
 *   11/11/1994 JLB : Processes input directly.                                                *
 *   12/26/1994 JLB : Uses factory manager class for construction handling.                    *
 *   12/31/1994 JLB : Simplified to use the sidebar strip class handlers.                      *
 *   12/31/1994 JLB : Uses mouse coordinate parameters.                                        *
 *   06/27/1995 JLB : <TAB> key toggles sidebar.                                               *
 *=============================================================================================*/
// RA2 1.001: Activate_Tab starts at 0x672FA0.
void SidebarClass::Activate_Tab(int index) // RA2: as above
{
	ActiveTabIndex = index; // RA2: as above
	ShapeButtonClass &button = TabButton[index]; // level-2 1.001: INFERRED named references as in Select_Tab below (same bytes here; the button is one of the named locals 1.001's Activate 0x2739b0 carries through this inline)
	button.Turn_On(); // RA2: as above
	StripClass &current = Column[ActiveTabIndex]; // level-2 1.001: INFERRED as above
	current.Activate(); // RA2: as above
	Update_Build_Buttons(); // RA2: as above
}


void SidebarClass::Select_Tab(int index) // RA2: as above
{
	if (index == ActiveTabIndex) { // RA2: as above
		return;
	}
	ShapeButtonClass &old_button = TabButton[ActiveTabIndex]; // RA2: as above
	old_button.Turn_Off(); // RA2: as above
	StripClass &old = Column[ActiveTabIndex]; // RA2: as above
	old.Deactivate(); // RA2: as above
	ActiveTabIndex = index; // RA2: as above
	ShapeButtonClass &button = TabButton[ActiveTabIndex]; // RA2: as above
	button.Turn_On(); // RA2: as above
	StripClass &current = Column[ActiveTabIndex]; // RA2: as above
	current.Activate(); // RA2: as above
	Update_Build_Buttons(); // RA2: as above
	IsForceCompleteRedraw = true; // RA2: as above
}


void SidebarClass::Start_Tab_Flash(int index) // RA2: as above
{
	int delay = 10 - Frame % 10; // RA2: as above
	TabButton[index].Start_Flashing(10, delay, (Frame + delay) / 10 % 2 == 0); // RA2: as above
	Map.IsForceCompleteRedraw = true; // RA2: as above
	Map.Flag_To_Redraw();
}





#if 0 // level-2 1.001: not in 1.001 (1.006 0x67DC70; 1.001 calls the tab button directly)
bool SidebarClass::Stop_Tab_Flash(int index) // RA2: as above
{
	return TabButton[index].Stop_Flashing(); // RA2: as above
}

#endif


void SidebarClass::AI(KeyNumType & input, Point2D const & xy)
{
	Point2D point = xy - Point2D(SidebarRect.X, 0); // RA2: as above
	if (!Debug_Map) {
		Activate(1);	// Force the sidebar always on in Win95 mode
		for (int index = 0; index < 4; index++) { // RA2: as above
			Column[index].AI(input, point); // RA2: as above
		}
	}

	if (IsSidebarActive) {
		if (ShutterStep == 1) { // RA2: as above
			ShutterFrame++; // RA2: as above
			if (ShutterFrame > (SidebarShapes[SBSHAPE_SHUTTER_BACK])->Get_Count()) { // RA2: as above
				ShutterStep = 0; // RA2: as above
				ShutterFrame = 0; // RA2: as above
			}
		} else if (ShutterStep == -1) { // RA2: as above
			ShutterFrame--; // RA2: as above
			if (ShutterFrame < 0) { // RA2: as above
				ShutterStep = 0; // RA2: as above
				ShutterFrame = 0; // RA2: as above
			}
		}

		Activate_Demolish(PlayerPtr->CurBuildings > 0); // RA2: as above

		if (input == 0x8066) { // RA2: as above
			VocClass::PlayGlobal(Rule->GUIMainButtonSound, 1.0f, 0x2000, 0); // RA2: as above
			Sell_Mode_Control(-1);
		} else if (input == 0x8065) { // RA2: as above
			VocClass::PlayGlobal(Rule->GUIMainButtonSound, 1.0f, 0x2000, 0); // RA2: as above
			Repair_Mode_Control(-1);
		} else if (input >= 0x80CB && input < 0x80CF) { // RA2: as above
			Select_Tab(input - 0x80CB); // RA2: as above
			VocClass::PlayGlobal(Rule->GUITabSound, 1.0f, 0x2000, 0); // RA2: as above
		} else if ((input & ~0x4000) == (ScrollDownButton.ID | 0x8000)) { // RA2: as above
			ScrollDownButton.IsPressed = false; // RA2: as above
			// level-2 1.001: ported from meastes/redalert2-decomp src/recovered/sidebar.cpp @613e28e4e0 (GPL-3.0-or-later).
			StripClass &strip = Column[ActiveTabIndex];
			if (!strip.Scroll(false, (SidebarRect.Y + SidebarRect.Height - StripTop - (Scen->IsGDI ? 26 : 18) - 7) / 50)) {
				VocClass::PlayGlobal(Rule->ScoldSound, 1.0f, 0x2000, 0); // RA2: as above
			} else {
				VocClass::PlayGlobal(Rule->GUITabSound, 1.0f, 0x2000, 0); // RA2: as above
			}
		} else if ((input & ~0x4000) == (ScrollUpButton.ID | 0x8000)) { // RA2: as above
			ScrollUpButton.IsPressed = false; // RA2: as above
			if (!Column[ActiveTabIndex].Page(true)) { // RA2: as above
				VocClass::PlayGlobal(Rule->ScoldSound, 1.0f, 0x2000, 0); // RA2: as above
			} else {
				VocClass::PlayGlobal(Rule->GUITabSound, 1.0f, 0x2000, 0); // RA2: as above
			}
		}

		bool flashed = false; // RA2: as above
		for (int tab = 0; tab < 4; tab++) { // RA2: as above
			if (TabButton[tab].AI()) { // RA2: as above
				flashed = true; // RA2: as above
			}
		}
		if (flashed) { // RA2: as above
			IsToRedraw = true;
			IsToBlitSidebar = true;
			Map.IsForceCompleteRedraw = true; // RA2: as above
			Flag_To_Redraw();
		}
	}

	if (!IsSellMode && Repair.IsOn) { // RA2: as above
		Repair.Turn_Off();
	}
	if (!IsRepairMode && Upgrade.IsOn) { // RA2: as above
		Upgrade.Turn_Off();
	}
	PowerClass::AI(input, xy); // RA2: as above
}




/***********************************************************************************************
 * SidebarClass::Recalc -- Examines the sidebar data and updates it as necessary.              *
 *                                                                                             *
 *    Occasionally a factory gets destroyed. This routine must be called in such a case        *
 *    because it might be possible that sidebar object need to be removed. This routine will   *
 *    examine all existing objects in the sidebar class and if no possible factory can         *
 *    produce it, then it will be removed.                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine is exhaustive and thus time consuming. Only call it when really    *
 *             necessary. Such as when a factory is destroyed rather than when a non-factory   *
 *             is destroyed.                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/30/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::Recalc(void)
{
	bool redraw = false;
	for (int index = 0; index < STRIPS; index++) { // RA2: as above
		if (Column[index].Recalc() && index == ActiveTabIndex) { // RA2: as above
			Column[index].IsToRedraw = true; // RA2: as above
			redraw = true;
		}
	}
	if (redraw) {
		IsToRedraw = true;
		Flag_To_Redraw();
	}
}


/***********************************************************************************************
 * SidebarClass::Activate -- Controls the sidebar activation.                                  *
 *                                                                                             *
 *    Use this routine to turn the sidebar on or off. This routine handles updating the        *
 *    necessary flags.                                                                         *
 *                                                                                             *
 * INPUT:   control  -- Tells what to do with the sidebar according to the following:          *
 *                         0 = Turn sidebar off.                                               *
 *                         1 = Turn sidebar on.                                                *
 *                         -1= Toggle sidebar on or off.                                       *
 *                                                                                             *
 * OUTPUT:  bool; Was the sidebar already on?                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool SidebarClass::Activate(int control)
{
	bool old = IsSidebarActive;

	if (Session.Play && Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH)
		return(old);

	/*
	**	Determine the new state of the sidebar.
	*/
	switch (control) {
		case -1:
			IsSidebarActive = IsSidebarActive == false;
			break;

		case 1:
			IsSidebarActive = true;
			break;

		default:
		case 0:
			IsSidebarActive = false;
			break;
	}

	/*
	**	Only if there is a change in the state of the sidebar will anything
	**	be done to change it.
	*/
	bool changed = IsSidebarActive != old; // RA2: as above
	if (changed) { // RA2: as above
		bool active = IsSidebarActive; // level-2 1.001: INFERRED named state (see the note at Activate_Tab below)
		Set_Buttons(active); // RA2: as above
		if (IsSidebarActive) {
			Reposition_Sidebar();
			IsToRedraw = true;
			Repair.Zap();
			Add_A_Button(Repair);
			Upgrade.Zap();
			Add_A_Button(Upgrade);
			for (int tab = 0; tab < STRIPS; tab++) { // RA2: as above
				TabButton[tab].Zap(); // RA2: as above
				TabButton[tab].IsPressed = false; // RA2: the exe clears the byte at +0x2C of the button (IsPressed), not IsOn at +0x2D
				Add_A_Button(TabButton[tab]); // RA2: as above
			}
			ScrollDownButton.Zap(); // RA2: as above
			Map.Add_A_Button(ScrollDownButton); // RA2: as above
			ScrollUpButton.Zap(); // RA2: as above
			Map.Add_A_Button(ScrollUpButton); // RA2: as above
			Background.Zap();
			Add_A_Button(Background);
			RadarButton.Zap();
			Add_A_Button(RadarButton);
			for (int index = 0; index < STRIPS; index++) { // RA2: as above
				Column[index].TopIndex = 0; // RA2: as above
				int count = Column[index].BuildableCount; // level-2 1.001: INFERRED named count
				if (count > 0) { // RA2: as above
					TabButton[index].Enable(); // RA2: as above
				}
			}
			Activate_Tab(ActiveTabIndex); // level-2 1.001: the inline Activate_Tab (0x67D7E0) instead of its three statements written out; the store of ActiveTabIndex to itself folds away. 1.001's Activate holds 8..12 more named locals than the flattened form (measured: byte-identical with 8..12 extra named initialised locals anywhere in the function or its inlines, see OPEN_PATTERNS F20); this call's parameter and button are two of them
		} else {
			Stop_Ingame_Movie();
			Remove_A_Button(Repair);
			Remove_A_Button(Upgrade);
			Remove_A_Button(Background);
			for (int tab = 0; tab < STRIPS; tab++) { // RA2: as above
				ShapeButtonClass &button = TabButton[tab]; // level-2 1.001: INFERRED named reference, as in Select_Tab
				Remove_A_Button(button); // RA2: as above
			}
			Remove_A_Button(ScrollDownButton); // RA2: as above
			Remove_A_Button(ScrollUpButton); // RA2: as above
			int active_tab = ActiveTabIndex; // level-2 1.001: INFERRED named index
			StripClass &current = Column[active_tab]; // level-2 1.001: named strip as in Select_Tab and gibbo101/ra2-decomp src/sidebar.cpp (YR SidebarClass::Activate, `StripClass & current = Column[ActiveTabIndex];`)
			current.Remove_Buttons(); // RA2: as above
			Remove_A_Button(RadarButton);
		}

		/*
		**	Since the sidebar status has changed, update the map so that the graphics
		**	will be rendered correctly.
		*/
		Flag_To_Redraw(GS_REDRAW_ALL);
	}
	return changed; // RA2: as above
}


/***********************************************************************************************
 * SidebarClass::StripClass::StripClass -- Default constructor for the side strip class.       *
 *                                                                                             *
 *    This constructor is used to reset the side strip to default empty state.                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
int __fastcall SidebarClass::Cameos_Width(int value) // RA2: as above
{
	return CameoWidth * value; // RA2: as above
}


int __fastcall SidebarClass::Cameos_Height(int value) // RA2: as above
{
	return CameoHeight * value + 1; // RA2: as above
}


SidebarClass::StripClass::StripClass(InitClass const &) :
	X(0),
	Y(0),
	ObjectRect(RECT_NONE),
	ID(0),
	IsToRedraw(true),
	IsBuilding(false),
	IsScrollingDown(false),
	IsScrolling(false),
	Flasher(-1),
	TopIndex(0),
	Scroller(0),
	Slid(0),
	LastSlid(0),
	BuildableCount(0)
{
	for (int index = 0; index < MAX_BUILDABLES; index++) {
		Buildables[index].BuildableID = 0;
		Buildables[index].BuildableType = RTTI_NONE;
		Buildables[index].IsAlt = false; // RA2: 0x67E660
		Buildables[index].Factory = NULL;
	}
}


/***********************************************************************************************
 * SidebarClass::StripClass::One_Time -- Performs one time actions necessary for the side stri *
 *                                                                                             *
 *    Call this routine ONCE at the beginning of the game. It handles retrieving pointers to   *
 *    the shape files it needs for rendering.                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::One_Time(int )
{
	DarkenShapes = (ShapeSet*)MFCD::Retrieve("DARKEN.SHP");
}


/***********************************************************************************************
 * SidebarClass::StripClass::Get_Special_Cameo -- Fetches the special event cameo shape.       *
 *                                                                                             *
 *    This routine will return with a pointer to the cameo data for the special objects that   *
 *    can appear on the sidebar (e.g., nuclear bomb).                                          *
 *                                                                                             *
 * INPUT:   type  -- The special type to fetch the cameo imagery for.                          *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the cameo imagery for the specified special object.      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/19/1995 JLB : commented                                                                *
 *=============================================================================================*/
ShapeSet const * SidebarClass::StripClass::Get_Special_Cameo(SuperWeaponType type)
{
	if ((unsigned)type < (unsigned)SuperWeaponTypes.Count()) {
		return(SuperWeaponTypes[type]->CameoData);
	}
	return(NULL);
}


/***********************************************************************************************
 * SidebarClass::StripClass::Init_Clear -- Sets sidebar to a known (and deactivated) state     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::Clear_Buildables() // RA2: as above
{
	IsScrollingDown = false;
	IsScrolling = false;
	IsBuilding = false;
	Flasher = -1;
	TopIndex = 0;
	Slid = 0;
	BuildableCount = 0;
	for (int index = 0; index < 75; index++) { // RA2: as above
		Buildables[index].BuildableID = 0;
		Buildables[index].BuildableType = RTTI_NONE;
		Buildables[index].IsAlt = 0; // RA2: as above
		Buildables[index].Factory = 0; // RA2: as above
		Buildables[index].Unknown_10 = 0; // RA2: as above
		Buildables[index].Progress.Set_Rate(0); // RA2: as above
		Buildables[index].Progress.Set_Stage(0); // RA2: as above
		Buildables[index].FlashEndFrame = 0; // RA2: as above
	}
}


/***********************************************************************************************
 * SidebarClass::StripClass::Init_IO -- Initializes the strip's buttons                        *
 *                                                                                             *
 * This routine doesn't actually add any buttons to the list.                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::Init_Buttons(int id) // RA2: as above
{
	ID = id;
	int rows = Map.Get_Row_Count(); // RA2: as above
	for (int row = 0; row < rows; row++) { // RA2: as above
		for (int column = 0; column < 2; column++) { // RA2: as above
			int index = row * 2 + column; // RA2: as above
			SelectClass &button = SelectButton[ID * 60 + index]; // RA2: as above
			button.ID = 202; // RA2: as above
			button.X = Map.Column[ID].X + CameoWidth * column; // RA2: as above
			button.Y = Map.Column[ID].Y + CameoHeight * row + 1; // RA2: as above
			button.Width = 60; // RA2: as above
			button.Height = 48; // RA2: as above
			button.Strip = this; // RA2: as above
			button.Index = index; // RA2: as above
		}
	}
}


/***********************************************************************************************
 * SidebarClass::StripClass::Deactivate -- Removes the side strip buttons from the input syste *
 *                                                                                             *
 *    Call this routine to remove all the buttons on the side strip from the map's input       *
 *    system.                                                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Never call this routine unless the Activate() function was previously called.   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::Add_Buttons() // RA2: as above
{

	int max = Map.Get_Doubled_Row_Count(); // RA2: as above
	for (int index = 0; index < max; index++) { // RA2: as above
		SelectButton[ID * 60 + index].Zap(); // RA2: as above
		Map.Add_A_Button(SelectButton[ID * 60 + index]); // RA2: as above
	}
	Map.IsForceCompleteRedraw = true; // RA2: as above
}


void SidebarClass::StripClass::Remove_Buttons() // RA2: as above
{
	int max = Map.Get_Doubled_Row_Count(); // RA2: as above
	for (int index = 0; index < max; index++) { // RA2: as above
		SelectClass &button = SelectButton[ID * 60 + index]; // level-2 1.001: INFERRED named button as in Init_Buttons above (same bytes out of line at 0x67E9A0 and in every inline copy)
		Map.Remove_A_Button(button); // RA2: as above
	}
}


/***********************************************************************************************
 * SidebarClass::StripClass::Add -- Add an object to the side strip.                           *
 *                                                                                             *
 *    Use this routine to add a buildable object to the side strip.                            *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object type that can be built and is to be added to     *
 *                      the side strip.                                                        *
 *                                                                                             *
 * OUTPUT:  bool; Was the object successfully added to the side strip? Failure could be the    *
 *                result of running out of room in the side strip array or the object might    *
 *                already be in the list.                                                      *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool SidebarClass::StripClass::Is_Before(RTTIType type, int id, RTTIType other_type, int other_id) // RA2: as above
{
	TechnoTypeClass *techno = (TechnoTypeClass *)Fetch_Techno_Type(type, id); // RA2: as above
	TechnoTypeClass *other = (TechnoTypeClass *)Fetch_Techno_Type(other_type, other_id); // RA2: as above
	wchar_t const *name; // RA2: as above
	wchar_t const *other_name; // RA2: as above
	if (other_type == RTTI_NONE) { // RA2: as above
		return(true);
	}

	bool super = type == RTTI_SPECIAL || type == RTTI_SUPERWEAPON || type == RTTI_SUPERWEAPONTYPE; // RA2: as above
	bool other_super = other_type == RTTI_SPECIAL || other_type == RTTI_SUPERWEAPON || other_type == RTTI_SUPERWEAPONTYPE; // RA2: as above
	if (super) { // RA2: as above
		if (other_super) { // RA2: as above
			SuperWeaponTypeClass *weapon = SuperWeaponTypes[id]; // RA2: as above
			SuperWeaponTypeClass *other_weapon = SuperWeaponTypes[other_id]; // RA2: as above
			if (weapon->RechargeTime < other_weapon->RechargeTime) { // RA2: as above
				return(true);
			}
			if (weapon->RechargeTime > other_weapon->RechargeTime) { // RA2: as above
				return(false);
			}
			name = weapon->UIName; // RA2: as above
			other_name = other_weapon->UIName; // RA2: as above
			return wcscmp(name, other_name) <= 0 ? true : false; // RA2: as above
		}
	} else if (!other_super) { // RA2: as above
		int side = PlayerPtr->Class->Side; // RA2: as above
		bool own = side == techno->AIBasePlanningSide; // RA2: as above
		bool other_own = side == other->AIBasePlanningSide; // RA2: as above
		if (own && !other_own) { // RA2: as above
			return(true);
		}
		if (!own && other_own) { // RA2: as above
			return(false);
		}
	}

	bool unit = type == RTTI_UNITTYPE || type == RTTI_AIRCRAFTTYPE; // RA2: as above
	bool aircraft = unit && techno->ConsideredAircraft; // RA2: as above
	bool naval = unit && techno->Naval; // RA2: as above
	bool ground = !aircraft && !naval; // RA2: as above
	bool other_unit = other_type == RTTI_UNITTYPE || other_type == RTTI_AIRCRAFTTYPE; // RA2: as above
	bool other_aircraft = other_unit && other->ConsideredAircraft; // RA2: as above
	bool other_naval = other_unit && other->Naval; // RA2: as above
	bool other_ground = !other_aircraft && !other_naval; // RA2: as above

	if (super) { // RA2: as above
		if (other_aircraft || other_naval || other_ground) { // RA2: as above
			return(true);
		}
	} else if (ground) { // RA2: as above
		if (other_super) { // RA2: as above
			return(false);
		}
		if (other_aircraft || other_naval) { // RA2: as above
			return(true);
		}
	} else if (aircraft) { // RA2: as above
		if (other_super) { // RA2: as above
			return(false);
		}
		if (other_ground) { // RA2: as above
			return(false);
		}
		if (other_naval) { // RA2: as above
			return(true);
		}
	} else if (naval) { // RA2: as above
		if (other_super) { // RA2: as above
			return(false);
		}
		if (other_ground || other_aircraft) { // RA2: as above
			return(false);
		}
	}

	if (techno->Level < other->Level) { // RA2: as above
		return(true);
	}
	if (techno->Level > other->Level) { // RA2: as above
		return(false);
	}
	int cost = techno->Cost_Of(PlayerPtr); // RA2: as above
	int other_cost = other->Cost_Of(PlayerPtr); // RA2: as above
	if (cost < other_cost) { // RA2: as above
		return(true);
	}
	if (cost > other_cost) { // RA2: as above
		return(false);
	}
	name = techno->UIName; // RA2: as above
	other_name = other->UIName; // RA2: as above
	return wcscmp(name, other_name) <= 0 ? true : false; // RA2: as above
}


void SidebarClass::StripClass::Insert_Buildable(RTTIType type, int id) // RA2: as above
{
	BuildableCount++;
	for (int index = 0; index < BuildableCount; index++) {
		RTTIType other_type = Buildables[index].BuildableType; // RA2: as above
		int other_id = Buildables[index].BuildableID; // RA2: as above
		if (Is_Before(type, id, other_type, other_id)) { // RA2: as above
			for (int move = BuildableCount - 1; move > index; move--) { // RA2: as above
				Buildables[move] = Buildables[move - 1]; // RA2: as above
			}
			Buildables[index].BuildableType = type; // RA2: as above
			Buildables[index].BuildableID = id; // RA2: as above
			if (type == RTTI_BUILDINGTYPE) { // RA2: as above
				Buildables[index].IsAlt = HouseClass::Build_Category(type, id); // RA2: as above
			}
			Buildables[index].Factory = 0; // RA2: as above
			Buildables[index].Unknown_10 = 0; // RA2: as above
			Buildables[index].Progress.Set_Stage(0); // RA2: as above
			Buildables[index].Progress.Set_Rate(0); // RA2: as above
			Buildables[index].FlashEndFrame = 0; // RA2: as above
			return;
		}
	}
}


bool SidebarClass::StripClass::Add(RTTIType type, int id)
{
	if (BuildableCount <= 75) { // RA2: as above
		for (int index = 0; index < BuildableCount; index++) {
			if (Buildables[index].BuildableType == type && Buildables[index].BuildableID == id) {
				return(false);
			}
		}
		if (!ScenarioInit && type != RTTI_SPECIAL) {
			Queue_Speech("EVA_NewConstructionOptions", -1, -1); // RA2: as above
		}
		Insert_Buildable(type, id); // RA2: as above
		IsToRedraw = true;
		Map.IsForceCompleteRedraw = true; // RA2: as above
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * SidebarClass::StripClass::Scroll -- Causes the side strip to scroll.                        *
 *                                                                                             *
 *    Use this routine to flag the side strip to scroll. The direction scrolled is controlled  *
 *    by the parameter. Scrolling is merely initiated by this routine. Subsequent calls to     *
 *    the AI function and the Draw_It function are required to properly give the appearance    *
 *    of scrolling.                                                                            *
 *                                                                                             *
 * INPUT:   bool; Should the side strip scroll UP? If it is to scroll down then pass false.    *
 *                                                                                             *
 * OUTPUT:  bool; Was the side strip started to scroll in the desired direction?               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *   07/29/1995 JLB : Simplified scrolling logic.                                              *
 *=============================================================================================*/
bool SidebarClass::StripClass::Scroll(bool up, int amount) // RA2: as above
{
	if (up) { // RA2: 0x67EE60
		if (!TopIndex) { // RA2: as above
			return false; // RA2: as above
		}
		Scroller -= amount; // RA2: as above
		return true; // RA2: as above
	}
	if ((TopIndex + Map.Get_Row_Count()) * 2 >= BuildableCount) { // RA2: as above
		return false; // RA2: as above
	}
	Scroller += amount; // RA2: as above
	return true; // RA2: as above
}


/// <summary>
/// Causes the side strip to scroll by a whole page.
/// Use this routine to flag the side strip to move a full screenful of cameos rather than
/// the single one that Scroll would move. As with scrolling, this routine only starts the
/// motion; the AI and Draw_It routines carry it out.
/// </summary>
/// <param name="up">Should the side strip page UP? If it is to page down then pass false.</param>
/// <returns>bool; Was the side strip started to page in the desired direction?</returns>
bool SidebarClass::StripClass::Step(bool up) // RA2: as above
{
	return Scroll(up, 1); // RA2: 0x67EEF0
}


bool SidebarClass::StripClass::Page(bool up)
{
	int amount = Map.Get_Row_Count(); // RA2: 0x67EF70
	return Scroll(up, amount); // RA2: as above
}


/***********************************************************************************************
 * SidebarClass::StripClass::Flag_To_Redraw -- Flags the sidebar strip to be redrawn.          *
 *                                                                                             *
 *    This utility routine is called when something changes on the sidebar and it must be      *
 *    reflected the next time drawing is performed.                                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::Flag_To_Redraw(void)
{
	IsToRedraw = true;
	Map.Flag_To_Redraw();
}


/***********************************************************************************************
 * SidebarClass::StripClass::AI -- Input and AI processing for the side strip.                 *
 *                                                                                             *
 *    The side strip AI processing is performed by this function. This function not only       *
 *    checks for player input, but also handles any graphic logic updating necessary as a      *
 *    result of flashing or construction animation.                                            *
 *                                                                                             *
 * INPUT:   input -- The player input code.                                                    *
 *                                                                                             *
 *          x,y   -- Mouse coordinate to use.                                                  *
 *                                                                                             *
 * OUTPUT:  bool; Did the AI detect that it will need a rendering change? If this routine      *
 *                returns true, then the Draw_It function should be called at the              *
 *                earliest opportunity.                                                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *   12/31/1994 JLB : Uses mouse coordinate parameters.                                        *
 *=============================================================================================*/
bool SidebarClass::StripClass::AI(KeyNumType & input, Point2D const & xy) // RA2: 0x67F050; the scroll buttons are handled in SidebarClass::AI
{
	bool redraw = false; // RA2: as above

	/*
	**	Reflect the scroll desired direction/value into the scroll
	**	logic handler. This might result in up or down scrolling.
	*/
	if (!IsScrolling && Scroller) { // RA2: as above
		int columns = COLUMNS; // RA2: two cameos to a row
		int rows = Map.Get_Row_Count(); // RA2: the rows are computed once and used twice
		if (BuildableCount <= rows * 2) { // RA2: two cameos to a row
			Scroller = 0;
		} else {

			/*
			**	Top of list is moving toward lower ordered entries in the object list. It looks like
			**	the "window" to the object list is moving up even though the actual object images are
			**	scrolling downward.
			*/
			if (Scroller < 0) {
				if (!TopIndex) {
					Scroller = 0;
				} else {
					Scroller++;
					IsScrollingDown = false;
					IsScrolling = true;
					TopIndex--;
					Slid = 0;
				}

			} else {
				if ((TopIndex + rows) * 2 >= BuildableCount) { // RA2: two cameos to a row
					Scroller = 0;
				} else {
					Scroller--;
					Slid = SidebarClass::CameoHeight; // RA2: the step from one row of cameos to the next
					IsScrollingDown = true;
					IsScrolling = true;
				}
			}
		}
	}

	/*
	**	Scroll logic is handled here.
	*/
	if (IsScrolling) {
		if (IsScrollingDown) {
			Slid -= SidebarClass::SidebarEdgeStep; // RA2: 0xABCD80
			if (Slid <= 0) {
				IsScrolling = false;
				Slid = 0;
				TopIndex++;
			}
		} else {
			Slid += SidebarClass::SidebarEdgeStep; // RA2: as above
			if (Slid >= SidebarClass::CameoHeight) { // RA2: as above
				IsScrolling = false;
				Slid = 0;
			}
		}
		redraw = true;
	}

	/*
	**	Handle any flashing logic. Flashing occurs when the player selects an object
	**	and provides the visual feedback of a recognized and legal selection.
	*/
	if (Flasher != -1) {
		if (Graphic_Logic()) {
			redraw = true;
			if (Fetch_Stage() >= 7) {
				Set_Rate(0);
				Set_Stage(0);
				Flasher = -1;
			}
		}
	}

	if (Map.RedrawUntilFrame > Frame) { // RA2: the sidebar was asked to redraw for a few more frames
		redraw = true; // RA2: as above
	}

	/*
	**	Handle any building clock animation logic.
	*/
	if (IsBuilding) {
		for (int index = 0; index < BuildableCount; index++) {
			FactoryClass * factory = Buildables[index].Factory;

			if (factory && factory->Has_Changed()) {
				redraw = true;
				if (factory->Has_Completed()) {

					/*
					**	Construction has been completed. Announce this fact to the player and
					**	try to get the object to automatically leave the factory. Buildings are
					**	the main exception to the ability to leave the factory under their own
					**	power.
					*/
					TechnoClass * pending = factory->Get_Object();
					if (pending != NULL) {
						TechnoTypeClass const * ttype = pending->Techno_Type_Class(); // level-2 1.001
						RTTIType rtti = pending->Fetch_RTTI(); // level-2 1.001
						int tab = Which_Tab(rtti, ttype->Fetch_Heap_ID(), false); // level-2 1.001: the tab the object was built from
						switch (rtti) { // level-2 1.001
							case RTTI_BUILDING: {
								Queue_Speech("EVA_ConstructionComplete", -1, -1); // RA2: RA2's EVA speaks through Queue_Speech
								Map.Start_Tab_Flash(tab); // level-2 1.001: the tab of the strip flashes while the building waits for placement (1.006 hands the building to Set_Tab_Building and flashes from a scan of the strip)
								break;
							}

							case RTTI_UNIT: // RA2: the jump table of the exe sends these three kinds to one body
							case RTTI_AIRCRAFT: // RA2: as above
							case RTTI_INFANTRY: // RA2: as above
								OutList.Add(EventClass(pending->Owner(), EventClass::PLACE, pending->Fetch_RTTI(), -1, pending->Techno_Type_Class()->Naval, CELL_NONE)); // RA2: the event carries the naval flag of the type
								Queue_Speech("EVA_UnitReady", -1, -1); // level-2 1.001
								Buildables[index].Unknown_10 = 0; // RA2: the entry is cleared once the placement event is queued (or dropped)
								break;
						}
					}
				}
			}
		}
	}

	/*
	**	The cameo clocks of the entries that are not producing are reset, and all of them are
	**	advanced here.
	*/
	for (int index = 0; index < BuildableCount; index++) { // RA2: as above
		if (Buildables[index].Unknown_10 == 1) { // RA2: as above
			FactoryClass * factory = Buildables[index].Factory; // RA2: as above
			if (factory != NULL && (!factory->Is_Building() || factory->Is_On_Hold())) { // RA2: as above
				Buildables[index].Progress.Set_Rate(0); // RA2: as above
				Buildables[index].Progress.Set_Stage(0); // RA2: as above
			}
			if (Buildables[index].Progress.Graphic_Logic()) { // RA2: as above
				redraw = true; // RA2: as above
				if (Buildables[index].Progress.Fetch_Stage() >= 53) { // RA2: the clock has 54 frames; at the last one it stops and keeps the stage
					Buildables[index].Progress.Set_Rate(0); // RA2: as above
				}
			}
		}
	}

	/*
	**	If any of the logic determined that this side strip needs to be redrawn, then
	**	set the redraw flag for this side strip.
	*/
	if (redraw) {
		Map.Flag_Tab_To_Redraw(Map.ActiveTabIndex); // RA2: as above
		Flag_To_Redraw();
		Map.IsForceCompleteRedraw = true; // RA2: as above
		SidebarClass::IsToBlitSidebar = true; // RA2: as above
	}

	return(redraw);
}
















/// <summary>
/// Fetches the tooltip text for one of the strip's cameos.
/// This routine composes the name and cost line that appears when the mouse lingers over a
/// build cameo. Only the cost is given when the player has cameo text turned on, since the
/// name is already printed beneath the cameo itself.
/// </summary>
/// <param name="id">The cameo slot, counted from the top of the strip as it is displayed.</param>
/// <returns>Returns with a pointer to the help text, or NULL if that slot is empty.</returns>
wchar_t const *SidebarClass::StripClass::Help_Text(int gadget_index) // RA2: as above
{
	int index = gadget_index + TopIndex * 2; // RA2: as above
	if (!GameActive || index >= BuildableCount || BuildableCount >= 75) { // RA2: as above
		return(0);
	}
	if (Buildables[index].BuildableType == RTTI_SPECIAL) { // RA2: as above
		return SuperWeaponTypes[Buildables[index].BuildableID]->UIName; // RA2: as above
	}
	TechnoTypeClass const * type = Fetch_Techno_Type(Buildables[index].BuildableType, Buildables[index].BuildableID); // RA2: as above
	if (Map.IsCameoText) { // RA2: as above
		swprintf(CameoHelpBuffer, // RA2: as above
			StringTable::LoadString("TXT_MONEY_FORMAT_1", 0, "C:\\RA2\\Sidebar.CPP", 2555), // level-2 1.001: line 2555 (1.006: 2627)
			type->Cost_Of(PlayerPtr)); // RA2: as above
	} else {
		swprintf(CameoHelpBuffer, // RA2: as above
			StringTable::LoadString("TXT_MONEY_FORMAT_2", 0, "C:\\RA2\\Sidebar.CPP", 2557), // level-2 1.001: line 2557 (1.006: 2629)
			type->UIName, type->Cost_Of(PlayerPtr)); // RA2: as above
	}
	int length = wcslen(CameoHelpBuffer); // RA2: as above
	for (int i = 0; i < length; i++) { // RA2: as above
		if (CameoHelpBuffer[i] == ' ') { // RA2: as above
			CameoHelpBuffer[i] = '\n'; // RA2: as above
		}
	}
	return CameoHelpBuffer; // RA2: as above
}


void SidebarClass::StripClass::Activate() // RA2: as above
{
	AllowedToDraw = true; // RA2: as above
	Add_Buttons(); // RA2: as above
}


void SidebarClass::StripClass::Deactivate() // RA2: as above
{
	AllowedToDraw = false; // RA2: as above
	Remove_Buttons(); // RA2: as above
}


int SidebarClass::StripClass::Get_Progress(int index) // RA2: as above
{
	int progress = 0; // RA2: as above
	if (Buildables[index].Factory) { // RA2: as above
		progress = Buildables[index].Factory->Completion(); // RA2: as above
	}
	if (Buildables[index].Unknown_10 == 1 && Buildables[index].Progress.Fetch_Stage() > progress) { // RA2: as above
		progress = (progress + Buildables[index].Progress.Fetch_Stage()) / 2; // RA2: as above
	}
	return progress; // RA2: as above
}


/***********************************************************************************************
 * SidebarClass::StripClass::Draw_It -- Render the sidebar display.                            *
 *                                                                                             *
 *    Use this routine to render the sidebar display. It checks to see if it needs to be       *
 *    redrawn and only redraw if necessary. If the "complete" parameter is true, then it       *
 *    will force redraw the entire strip.                                                      *
 *                                                                                             *
 * INPUT:   complete -- Should the redraw be forced? A force redraw will ignore the redraw     *
 *                      flag.                                                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/31/1994 JLB : Created.                                                                 *
 *   08/06/1995 JLB : Handles multi factory tracking in same strip.                            *
 *=============================================================================================*/
void SidebarClass::StripClass::Draw_It(bool complete)
{
	if (AllowedToDraw && (IsToRedraw || complete)) { // RA2: only an active strip is drawn
		IsToRedraw = false;
		IsToBlitSidebar = true;
		Rect cliprect; // RA2: the whole sidebar surface
		cliprect.X = 0; // RA2: as above
		cliprect.Y = 0; // RA2: as above
		cliprect.Width = SidebarSurface->Get_Width(); // RA2: as above
		cliprect.Height = SidebarSurface->Get_Height(); // RA2: as above

		/*
		**	RA2: while a building is being made or is on hold, no other building can be started.
		*/
		bool busy = false; // RA2: as above
		for (int i = 0; i < BuildableCount; i++) { // RA2: as above
			if (Buildables[i].Unknown_10 == 1 || Buildables[i].Unknown_10 == 2) { // RA2: as above
				busy = true; // RA2: as above
				break; // RA2: as above
			}
		}

		/*
		**	Loop through all the buildable objects that are visible in the strip and render
		**	them. Their Y offset may be adjusted if the strip is in the process of scrolling.
		*/
		int columns = COLUMNS; // RA2: two cameos to a row
		int rows = Map.Get_Row_Count() + (IsScrolling ? 1 : 0); // RA2: the rows are counted once, and two cameos make a row
		for (int row = 0; row < rows; row++) { // RA2: as above
			for (int col = 0; col < columns; col++) { // RA2: as above
				bool draw = complete; // RA2: only changed cameos are drawn unless the strip is redrawn in full
				int stage = 0; // RA2: as above
				ShapeSet const * shapefile = NULL; // RA2: as above
				FactoryClass * factory = NULL; // RA2: as above
				wchar_t const * state = NULL; // RA2: the readout is wide text
				int index = col + (TopIndex + row) * columns; // RA2: as above
				bool production = false; // RA2: as above
				bool completed = false; // RA2: as above
				bool darken = false; // RA2: as above
				bool hover = false; // RA2: the mouse is over this cameo
				int x = CameoWidth * col - SidebarRect.X + X; // RA2: the cameo sizes are the sidebar's
				int y = CameoHeight * row + 1 + Y; // RA2: as above
				SelectClass * button = &SelectButton[row * columns + ID * MAX_SLOTS_PER_STRIP + col]; // RA2: as above

				/*
				**	If the strip is scrolling, then the offset is adjusted accordingly.
				*/
				if (IsScrolling) { // RA2: as above
					y += Slid - CameoHeight; // RA2: as above
				}

				wchar_t const * name = NULL; // RA2: wide names
				TechnoTypeClass const * obj = NULL; // RA2: as above

				/*
				**	Fetch the shape number for the object type located at this current working
				**	slot. This shape pointer is used to draw the underlying graphic there.
				*/
				if (index < BuildableCount) { // RA2: as above
					hover = button->IsHovered && !IgnoreInput; // RA2: the mouse is over the button and input is on (Is_Hovered, 0x681690, is a separate function)

					if (Buildables[index].BuildableType != RTTI_SPECIAL) { // RA2: as above

						obj = Fetch_Techno_Type(Buildables[index].BuildableType, Buildables[index].BuildableID); // RA2: as above
						if (obj != NULL) { // RA2: as above

							name = obj->UIName; // RA2: the wide UI name

							/*
							**	If there is already a factory producing this kind of object, then all
							**	objects of this type are displays in a disabled state.
							*/
							bool isbusy = false; // RA2: as above
							if (obj->RTTI == RTTI_BUILDINGTYPE && busy) { // RA2: the strip's own busy flag
								isbusy = true; // RA2: as above
							} else if (obj->Who_Can_Build_Me(true, true, true, PlayerPtr) == NULL) { // RA2: as above
								isbusy = true; // RA2: as above
							} else {
								TechnoTypeClass const * type = Fetch_Techno_Type(Buildables[index].BuildableType, Buildables[index].BuildableID); // RA2: as above
								bool none = PlayerPtr->Can_Build(type, false, false) == -1; // RA2: as above
								bool limited = PlayerPtr->Is_Build_Limited(type); // RA2: as above
								if (none || limited) { // RA2: as above
									isbusy = true; // RA2: as above
								}
							}

							shapefile = (ShapeSet const *)obj->Get_Cameo_Data(); // RA2: as above
							factory = Buildables[index].Factory; // RA2: as above
							if (factory != NULL) { // RA2: as above
								production = true; // RA2: as above
								completed = factory->Has_Completed(); // RA2: as above
								if (completed) { // RA2: as above
									state = StringTable::LoadString("TXT_READY", NULL, "C:\\RA2\\Sidebar.CPP", 2773); // RA2: wide text; level-2 1.001: line 2773 (1.006: 2845)
								} else {
									draw = true; // RA2: a cameo that is being built is redrawn every time
								}
								stage = Get_Progress(index); // RA2: as above
								darken = false; // RA2: as above
							} else {
								production = false; // RA2: as above

								/*
								**	Darken the imagery if a factory of a matching type is
								**	already busy.
								*/
								darken = isbusy; // RA2: as above

								/*
								**	RA2: an entry without a factory is still shown as in progress while it is
								**	queued (1), on hold (2) or waits to be placed (3).
								*/
								switch (Buildables[index].Unknown_10) { // RA2: as above
									case 1: // RA2: as above
										draw = true; // RA2: as above
										production = true; // RA2: as above
										stage = Get_Progress(index); // RA2: as above
										darken = false; // RA2: as above
										break; // RA2: as above

									case 3: // RA2: as above
										production = true; // RA2: as above
										completed = true; // RA2: as above
										darken = false; // RA2: as above
										break; // RA2: as above

									case 2: // RA2: as above
										production = true; // RA2: as above
										completed = false; // RA2: as above
										darken = true; // RA2: as above
										stage = Get_Progress(index); // RA2: as above
										break; // RA2: as above

									case 0: // RA2: as above
										if (!complete) { // RA2: nothing changed, so the cameo is left as it is
											continue; // RA2: as above
										}
										break; // RA2: as above
								}
							}
						} else {
							darken = false; // RA2: as above
						}

					} else {

						int id = Buildables[index].BuildableID; // RA2: as above
						name = SuperWeaponTypes[id]->UIName; // RA2: as above
						shapefile = Get_Special_Cameo(SuperWeaponType(id)); // RA2: as above

						production = true; // RA2: as above
						completed = PlayerPtr->SuperWeapon[id]->Is_Charging() == false; // RA2: as above
						state = PlayerPtr->SuperWeapon[id]->State_String(); // RA2: as above
						stage = PlayerPtr->SuperWeapon[id]->Anim_Stage(); // RA2: as above
						darken = false; // RA2: as above
						draw = true; // RA2: a superweapon cameo is redrawn every time
					}

				} else {
					production = false; // RA2: as above
				}

				/*
				**	Now that the shape of the object at the current working slot has been found,
				**	draw it and any graphic overlays as necessary.
				*/
				Rect window(0, 0, x + 60, y + 48); // RA2: the clipping window follows the cameo
				if (draw) { // RA2: as above
					if (shapefile != NULL) { // RA2: as above
						Draw_Shape(*SidebarSurface, *CameoDrawer, shapefile, 0, Point2D(x, y), window, ShapeFlags_Type(SHAPE_WIN_REL)); // RA2: as above
					}

					/*
					**	RA2: the mouse is over this cameo, so it gets an outline in the tooltip colour.
					*/
					RGBClass const & color = TooltipColor; // RA2: shared by the outline and the text below (meastes 1.006 form)
					if (hover) { // RA2: as above
						SidebarSurface->Draw_Rect(window, Rect(x, y, 60, 48), DSurface::Build_Hicolor_Pixel(RGBClass(color))); // RA2: the outline packs a copy of the colour (meastes 1.006 form)
					}

					/*
					**	Darken this object because it cannot be produced or is otherwise
					**	unavailable.
					*/
					if (darken) { // RA2: as above
						Draw_Shape(*SidebarSurface, *SidebarDrawer, DarkenShapes, 0, Point2D(x, y), window, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_DARKEN)); // RA2: as above
					}

					/*
					**	RA2: a cameo flashes (darkened every other half second) until its flash frame is past.
					*/
					if (Buildables[index].FlashEndFrame > Frame && Frame % 16 > 8) { // RA2: as above
						Draw_Shape(*SidebarSurface, *SidebarDrawer, DarkenShapes, 0, Point2D(x, y), window, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_TRANSLUCENT50)); // RA2: as above
					}

					if (name != NULL) { // RA2: as above
						Print_Cameo_Text(name, Point2D(x, y + 36), cliprect, 60); // RA2: the caption sits 36 below the cameo's top and is 60 wide
					}

					bool hasqueuecount = false; // RA2: as above
					unsigned pixel = DSurface::Build_Hicolor_Pixel(color); // RA2: the text colour is the tooltip colour
					if (obj != NULL) { // RA2: as above
						FactoryClass * queue = PlayerPtr->Fetch_Factory(obj->Fetch_RTTI(), obj->Naval, 0); // RA2: the factory is picked by type and naval flag
						if (queue != NULL) { // RA2: as above
							int total = queue->Total(obj); // RA2: as above
							if (total > 1 || total > 0 && !queue->Is_Currently_Producing(obj)) { // RA2: as above
								wchar_t buffer[256]; // RA2: the queued count, with a dimmed box behind it
								swprintf(buffer, L"%d", total); // RA2: as above
								Point2D point(x + QUEUE_COUNT_X_OFFSET, y + 1); // RA2: as above
								TextPrintType style = TextPrintType(0x242); // level-2 1.001: STEERING named print style (gibbo101 form); with the two below and `onhold` it sets Draw_It's local count that decides the text pixel's channel order (count-type, fragile; REMATCH)
								Rect rect = Text_Rect(buffer, point, style, 2, 1); // RA2: as above
								Blend_Rect(&rect, SidebarSurface, 0, 175); // RA2: as above
								Fancy_Text_Print(L"%d", *SidebarSurface, cliprect, point, pixel, 0, style, total); // RA2: as above
								hasqueuecount = true; // RA2: as above
							}
						}
					}

					/*
					**	Draw the overlapping clock shape if this is object is being constructed.
					**	If the object is completed, then display "Ready" with no clock shape.
					*/
					if (production) { // RA2: as above

						/*
						**	Display text showing that the object is ready to place.
						*/
						if (state != NULL) { // RA2: as above
							Point2D point(x + TEXT_X_OFFSET, y + 1); // RA2: the readout sits on a dimmed box
							TextPrintType style = TextPrintType(0x142); // level-2 1.001: STEERING named print style, as above
							Rect rect = Text_Rect(state, point, style, 2, 1); // RA2: as above
							Blend_Rect(&rect, SidebarSurface, 0, 175); // RA2: as above
							Fancy_Text_Print(state, *SidebarSurface, cliprect, point, pixel, 0, style); // RA2: as above
						}

						if (!completed) { // RA2: as above

							Draw_Shape(*SidebarSurface, *SidebarDrawer, SidebarShapes[SBSHAPE_CLOCK], stage + 1, Point2D(x, y), window, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_TRANSLUCENT50)); // RA2: one clock for all

							/*
							**	Display text showing that the construction is temporarily on hold.
							*/
							bool onhold = factory && !factory->Is_Building() || Buildables[index].Unknown_10 == 2; // RA2: also an entry on hold (2); level-2 1.001: STEERING named condition (one local-count unit, see the print styles)
							if (onhold) { // RA2: as above
								wchar_t const * hold = StringTable::LoadString("TXT_HOLD", NULL, "C:\\RA2\\Sidebar.CPP", 2998); // RA2: wide text; level-2 1.001: line 2998 (1.006: 3070)
								if (hasqueuecount) { // RA2: as above
									Point2D point(x + 2, y + 1); // RA2: left aligned next to the count
									TextPrintType style = TextPrintType(0x42); // level-2 1.001: STEERING named print style, as above
									Rect rect = Text_Rect(hold, point, style, 2, 1); // RA2: as above
									Blend_Rect(&rect, SidebarSurface, 0, 175); // RA2: as above
									Fancy_Text_Print(hold, *SidebarSurface, cliprect, point, pixel, 0, style); // RA2: as above
								} else {
									Point2D point(x + TEXT_X_OFFSET, y + 1); // RA2: as above
									Rect rect = Text_Rect(hold, point, 0x142, 2, 1); // RA2: as above
									Blend_Rect(&rect, SidebarSurface, 0, 175); // RA2: as above
									Fancy_Text_Print(hold, *SidebarSurface, cliprect, point, pixel, 0, TextPrintType(0x142)); // RA2: as above
								}
							}
						}
					}
				}
			}
		}

		LastSlid = Slid;

	}
}


/***********************************************************************************************
 * SidebarClass::StripClass::Recalc -- Revalidates the current sidebar list of objects.        *
 *                                                                                             *
 *    This routine will revalidate all the buildable objects in the sidebar. This routine      *
 *    comes in handy when a factory has been destroyed, and the sidebar needs to reflect any   *
 *    change that this requires. It checks every object to see if there is a factory available *
 *    that could produce it. If none can be found, then the object is removed from the         *
 *    sidebar.                                                                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; The sidebar has changed as a result of this call?                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   06/26/1995 JLB : Doesn't collapse sidebar when buildables removed.                        *
 *=============================================================================================*/
bool SidebarClass::StripClass::Recalc(void)
{
	int ok;

	if (Debug_Map || !BuildableCount) {
		return(false);
	}

	bool scroll = false;
	int max_visible = Map.Get_Doubled_Row_Count(); // level-2 1.001: two cameos to a row
	SmartPtr<BuildType> unshifted(new BuildType[max_visible]); // level-2 1.001: a SmartPtr as in gibbo101/ra2-decomp src/sidebar.cpp (YR 0x6AA600, commit 719fcc7c6ed43aaa4883bf815ebb3773fb4d4da5, GPL-3.0-or-later); its inline uses make new[] call the StageClass ctor (0x677C50) out of line

	for (int i = 0; i < max_visible; i++) {
		if (i + TopIndex * 2 < BuildableCount) { // level-2 1.001: as above
			unshifted[i] = Buildables[i + TopIndex * 2];
		}
	}

	/*
	**	Sweep through all objects listed in the sidebar. If any of those object can
	**	not be created -- even in theory -- then they must be removed form the sidebar and
	**	any current production must be abandoned.
	*/
	bool redraw = false;
	for (int index = 0; index < BuildableCount; index++) {
		TechnoTypeClass const * tech = Fetch_Techno_Type(Buildables[index].BuildableType, Buildables[index].BuildableID);
		if (tech != NULL) {
			BuildingClass const * who = tech->Who_Can_Build_Me(true, false, false, PlayerPtr);
			ok = who != NULL && who->House->Can_Build(tech, false, true); // level-2 1.001: (tech, false, true)
		} else {
			if ((unsigned)Buildables[index].BuildableID < (unsigned)PlayerPtr->SuperWeapon.Count()) {
				ok = PlayerPtr->SuperWeapon[Buildables[index].BuildableID]->Is_Present();
			} else {
				ok = false;
			}
		}

		if (!ok) {

			/*
			**	The production of the entry is abandoned, and a building waiting for
			**	placement is dropped from the cursor.
			*/
			if (Buildables[index].Factory) { // level-2 1.001
				RTTIType object_type = Buildables[index].BuildableType; // level-2 1.001: STEERING
				int object_id = Buildables[index].BuildableID; // level-2 1.001: STEERING
				OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::ABANDON, object_type, object_id, tech->Naval));
				if (Buildables[index].BuildableType == RTTI_BUILDINGTYPE || Buildables[index].BuildableType == RTTI_BUILDING) {
					Map.PendingObjectPtr = NULL;
					Map.PendingObject = NULL;
					Map.PendingHouse = HOUSE_NONE;
					Map.Set_Cursor_Shape(NULL);
				}
			}

			/*
			**	Every queued copy of the object is abandoned too.
			*/
#ifndef LEVEL2_FACTORY_QUEUE_1001_OFF // level-2 1.001: needs FactoryClass::QueuedObjects accessible to the strip (factory.h)
			if (tech != NULL) { // level-2 1.001
				FactoryClass * factory = PlayerPtr->Fetch_Factory(tech->Fetch_RTTI(), tech->Naval, 0);
				if (factory != NULL) {
					for (int queue = factory->QueuedObjects.Count() - 1; queue >= 0; queue--) {
						if (factory->QueuedObjects[queue] == tech) {
							OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::ABANDON, Buildables[index].BuildableType, Buildables[index].BuildableID, tech->Naval));
						}
					}
				}
			}
#endif

			for (int i = 0; i < max_visible; i++) {
				if (unshifted[i] == Buildables[index]) {
					unshifted[i] = BuildType(0, RTTI_NONE);
				}
			}

			/*
			**	Removes this entry from the list.
			*/
			if (BuildableCount > 1 && index < BuildableCount-1) {
				memmove(&Buildables[index], &Buildables[index+1], sizeof(Buildables[0])*((BuildableCount-index)-1));
			}
			redraw = true;
			scroll = true;
			int last = BuildableCount - 1; // level-2 1.001: the freed last entry is cleared (index form as in gibbo101 YR Recalc; 1.001 computes BuildableCount-1 once)
			Buildables[last].Factory = NULL;
			Buildables[last].BuildableID = 0;
			Buildables[last].BuildableType = RTTI_NONE;
			Buildables[last].IsAlt = 0;
			Buildables[last].Unknown_10 = 0;
			Buildables[last].Progress.Set_Stage(0);
			Buildables[last].Progress.Set_Rate(0);
			Buildables[last].FlashEndFrame = 0;
			IsToRedraw = true;
			BuildableCount--;
			index--;
		}
	}

	Map.Column_Availability(ID); // level-2 1.001: the expanded Update_Column_Availability (inline twin above)

	if (scroll) {
		bool got_old = false;

		int pos; // level-2 1.001: one scan position for both searches (the old list, then the new one)
		for (pos = 0; pos < max_visible; pos++) {
			if (unshifted[pos] != BuildType(0, RTTI_NONE)) {
				got_old = true;
				break;
			}
		}

				// A successful first scan leaves pos within the visible range.
		if (got_old && BuildableCount != 0) {
			int oldpos = pos; // level-2 1.001: the old position is kept while pos walks the new list
			bool got_new = false;
			for (pos = 0; pos < BuildableCount; pos++) {
				if (Buildables[pos] == unshifted[oldpos]) {
					got_new = true;
					break;
				}
			}

			if (got_new) {
				TopIndex = TopIndex - (oldpos - pos) / 2; // level-2 1.001: TopIndex counts rows of two
				TopIndex = MAX(0, MIN(TopIndex, (BuildableCount - max_visible) / 2));
			} else {
				TopIndex = 0;
			}
		} else {
			TopIndex = 0;
			Map.TabButton[ID].GadgetClass::Disable(); // level-2 1.001: the strip is empty
		}
		Map.IsForceCompleteRedraw = true; // level-2 1.001
	}

	delete[] unshifted;
	return(redraw);
}


/***********************************************************************************************
 * SidebarClass::StripClass::SelectClass::SelectClass -- Default constructor.                  *
 *                                                                                             *
 *    This is the default constructor for the button that controls the buildable cameos on     *
 *    the sidebar strip.                                                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   The coordinates are set to zero by this routine. They must be set to the        *
 *             correct values before this button will function.                                *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
SidebarClass::StripClass::SelectClass::SelectClass(void) :
	ControlClass(0, 0, 0, 60, 48, LEFTPRESS|RIGHTPRESS|LEFTUP), // level-2 1.001: the button is the 60x48 cameo
	Strip(0),
	Index(0)
{
}


/***********************************************************************************************
 * SidebarClass::StripClass::SelectClass:: -- Assigns special values to a buildable select but *
 *                                                                                             *
 *    Use this routine to set custom buildable vars for this particular select button. It      *
 *    uses this information to properly know what buildable object to start or stop production *
 *    on.                                                                                      *
 *                                                                                             *
 * INPUT:   strip    -- Reference to the strip that owns this buildable button.                *
 *                                                                                             *
 *          index    -- The index (0 .. MAX_VISIBLE-1) of this button. This is used to let     *
 *                      the owning strip know what index this button refers to.                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::StripClass::SelectClass::Set_Owner(StripClass & strip, int index)
{
	Strip = &strip;
	Index = index;
}


/***********************************************************************************************
 * SidebarClass::StripClass::SelectClass:: -- Action function when buildable cameo is selected *
 *                                                                                             *
 *    This function is called when the buildable icon (cameo) is clicked on. It handles        *
 *    starting and stopping production as indicated.                                           *
 *                                                                                             *
 * INPUT:   flags -- The input event that triggered the call.                                  *
 *                                                                                             *
 *          key   -- The keyboard value at the time of the input.                              *
 *                                                                                             *
 * OUTPUT:  Returns with whether the input list should be scanned further.                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   10/09/1996 JLB : Sonar pulse converted to regular event type.                             *
 *=============================================================================================*/
// level-2 1.001: the body is rebuilt from the 1.001 disassembly (0x6761A0) on the structure of gibbo101's
// Yuri's Revenge SelectClass::Action (gibbo101/ra2-decomp src/sidebar.cpp, GAMEMD 0x6AAD00, commit
// f8916323fcb0cbb0df1821530bd65afa7b0df804, GPL-3.0-or-later). The YR-only parts (the modifier argument,
// ABANDON_ALL, the placement-mode resets of the super weapon path) are left out.
int SidebarClass::StripClass::SelectClass::Action(unsigned flags, KeyNumType & key)
{
	if (Strip == NULL) {
		return(1);
	}

	int spc = -1; // level-2 1.001: the super weapon index, -1 for none

	int index = Strip->TopIndex * 2 + Index; // level-2 1.001: two cameos to a row
	RTTIType otype = Strip->Buildables[index].BuildableType;
	int oid = Strip->Buildables[index].BuildableID;
	TechnoTypeClass const * choice = NULL; // level-2 1.001: STEERING declare choice after the buildable ID to preserve VC6 reload order
	int category = Strip->Buildables[index].IsAlt; // level-2 1.001: the factory category of the entry
	FactoryClass * factory = Strip->Buildables[index].Factory;
	Map.Override_Mouse_Shape(MOUSE_NORMAL, false);

	if (index < Strip->BuildableCount) {
		if (otype != RTTI_SPECIAL) {
			choice = Fetch_Techno_Type(otype, oid);
		} else {
			spc = oid;
		}
	}

	if (spc != -1) {

		/*
		**	Display the help text if the mouse is over the button.
		*/
		if (flags & LEFTUP) {
			flags &= ~LEFTUP;
		}

		/*
		**	A right mouse button signals "cancel".  If we are in targeting
		**	mode then we don't want to be any more.
		*/
		if (flags & RIGHTPRESS) {
			Map.IsTargettingMode = SUPER_NONE;
		}

		/*
		**	A left mouse press signal "activate".  If our weapon type is
		**	available then we should activate it.
		*/
		if (flags & LEFTPRESS) {
			if ((unsigned)spc < (unsigned)PlayerPtr->SuperWeapon.Count()) {
				VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001: the click sound
				SuperClass * super = PlayerPtr->SuperWeapon[spc];
				if (super->Can_Place()) {
					if (PlayerPtr->SuperWeapon[spc]->Class->Action == ACTION_NONE) {
						Cell cell; // level-2 1.001: built field by field
						cell.X = 0;
						cell.Y = 0;
						OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::SPECIAL_PLACE, PlayerPtr->SuperWeapon[spc]->Class->HeapID, cell));
					} else {
						Map.IsTargettingMode = SuperWeaponType(spc);
						Unselect_All();
						Queue_Speech("EVA_SelectTarget", -1, -1); // level-2 1.001: EVA speaks through Queue_Speech
					}
				} else {
					super->Impatient_Click();
				}
			}
		}

	} else if (choice != NULL) {

		/*
		**	Display the help text if the mouse is over the button.
		*/
		if (flags & LEFTUP) {
			flags &= ~LEFTUP;
		}

		/*
		**	A right mouse button signals "cancel".
		*/
		if (flags & RIGHTPRESS) {

			/*
			**	If production is in progress, put it on hold. If production is already
			**	on hold, then abandon it. Money will be refunded, the factory
			**	manager deleted, and the object under construction is returned to
			**	the free pool.
			*/
			if (factory != NULL) {

				/*
				**	Cancels placement mode if the sidebar factory is abandoned or
				**	suspended.
				*/
				if (Map.PendingObjectPtr && Dynamic_Cast<TechnoClass *>(Map.PendingObjectPtr)) {
					Map.PendingObjectPtr = NULL;
					Map.PendingObject = NULL;
					Map.PendingHouse = HOUSE_NONE;
					Map.Set_Cursor_Shape(NULL);
				}

				if (!factory->Is_Building()) {
					VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001: as above
					Queue_Speech("EVA_Canceled", -1, -1); // level-2 1.001: as above
					OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::ABANDON, otype, oid, choice->Naval)); // level-2 1.001: the event carries the naval flag
				} else {
					VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001: as above
					Queue_Speech("EVA_OnHold", -1, -1); // level-2 1.001: as above
					OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::SUSPEND, otype, oid, choice->Naval)); // level-2 1.001: as above
					Map.Column[Strip->ID].IsToRedraw = true; // level-2 1.001: only the strip of this button
				}
			} else {

				/*
				**	An entry whose production waits for its factory is put on hold.
				*/
				if (Strip->Buildables[index].Unknown_10 == 1) { // level-2 1.001
					Strip->Buildables[index].Unknown_10 = 2;
					Strip->Flag_To_Redraw();
					VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL);
					Queue_Speech("EVA_OnHold", -1, -1);
					OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::SUSPEND, otype, oid, choice->Naval));
				}

				/*
				 * Cancel a queued production.
				 */
				FactoryClass * fptr = PlayerPtr->Fetch_Factory(otype, choice->Naval, category); // level-2 1.001: by kind, naval flag and category
				if (fptr != NULL && fptr->Is_Queued(choice)) {
					VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001
					OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::ABANDON, otype, oid, choice->Naval));
				}
			}
		}

		if (flags & LEFTPRESS) {

			if (factory != NULL && !factory->Is_Building()) {

				/*
				**	If production has completed, then attempt to have the object exit
				**	the factory or go into placement mode.
				*/
				if (factory->Has_Completed()) {

					TechnoClass * pending = factory->Get_Object();
					if (!pending) {
						if (factory->Get_Special_Item() != -1) {
							Map.IsTargettingMode = SUPER_ANY;
						}
					} else {
						VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001
						BuildingClass * builder = pending->Who_Can_Build_Me(false, false);
						if (!builder) {
							OutList.Add(EventClass(pending->Owner(), EventClass::ABANDON, otype, oid, choice->Naval));
							Queue_Speech("EVA_UnableToComply", -1, -1); // level-2 1.001
						} else if (pending->Fetch_RTTI() == RTTI_BUILDING) {

							/*
							**	If the completed object is a building, then change the
							**	game state into building placement mode. This fact is
							**	not transmitted to any linked computers until the moment
							**	the building is actually placed down.
							*/
							PlayerPtr->Manual_Place(builder, (BuildingClass *)pending);
						} else {

							/*
							**	For objects that can leave the factory under their own
							**	power, queue this event and process through normal house
							**	production channels.
							*/
							OutList.Add(EventClass(pending->Owner(), EventClass::PLACE, otype, -1, choice->Naval, CELL_NONE)); // level-2 1.001
						}
					}
				} else {

					/*
					**	The factory must have been in a suspended state. Resume construction
					**	normally.
					*/
					VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL); // level-2 1.001
					if (otype == RTTI_INFANTRYTYPE) {
						Queue_Speech("EVA_Training", -1, -1);
					} else {
						Queue_Speech("EVA_Building", -1, -1);
					}
					TechnoTypeClass const * type = Fetch_Techno_Type(Strip->Buildables[index].BuildableType, Strip->Buildables[index].BuildableID); // level-2 1.001
					bool naval = type && type->Naval;
					PlayerPtr->Set_Production_Pending(otype, choice->Naval, category);
					OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::PRODUCE, Strip->Buildables[index].BuildableType, Strip->Buildables[index].BuildableID, naval));
					Strip->Buildables[index].Unknown_10 = 1;
					Strip->Buildables[index].Progress.Set_Stage(Strip->Get_Progress(index));
					Strip->Buildables[index].Progress.Set_Rate(factory->Build_Rate() + 1);
					Strip->Flag_To_Redraw();
					Map.IsForceCompleteRedraw = true;
				}

			} else {

				/*
				**	If there is already a factory attached to this strip but the player didn't click
				**	on the icon that has the attached factory, then say that the factory is busy and
				**	ignore the click.
				*/
				factory = PlayerPtr->Fetch_Factory(otype, choice->Naval, category); // level-2 1.001
				TechnoTypeClass const * type = Fetch_Techno_Type(Strip->Buildables[index].BuildableType, Strip->Buildables[index].BuildableID);
				bool naval = type && type->Naval;
				bool limited = PlayerPtr->Is_Build_Limited(type);
				bool busy;
				bool produce = false;
				if (factory != NULL && (factory->Is_Building() || factory->Has_Production_Target())) {
					busy = true;
					if (otype == RTTI_BUILDINGTYPE) {
						Queue_Speech("EVA_UnableToComply", -1, -1);
					} else {
						produce = true;
					}

				} else {

					/*
					**	If this side strip is already busy with production, then ignore the
					**	input and announce this fact.
					*/
					busy = false;
					if (otype == RTTI_INFANTRYTYPE) {
						if (!limited) {
							Queue_Speech("EVA_Training", -1, -1);
						}
					} else {
						if (!limited) {
							Queue_Speech("EVA_Building", -1, -1);
						}
					}
					produce = true;
				}

				if (produce) {
					bool queued = PlayerPtr->Is_Production_Pending(otype, choice->Naval, category);
					bool started = false;
					if (!limited) {
						VocClass::PlayGlobal(Rule->GUIBuildSound, 1.0f, 0x2000, NULL);
						if (factory == NULL && !queued) {
							PlayerPtr->Set_Production_Pending(otype, choice->Naval, category);
							started = true;
						}
						OutList.Add(EventClass(PlayerPtr->HeapID, EventClass::PRODUCE, Strip->Buildables[index].BuildableType, Strip->Buildables[index].BuildableID, naval));
					}

					/*
					**	The clock of a newly started entry runs at the expected build rate.
					*/
					if (started || !queued) {
						if (!busy && !limited) {
							Strip->Buildables[index].Unknown_10 = 1;
							Strip->Flag_To_Redraw();
							TechnoTypeClass const * tech = Fetch_Techno_Type(otype, Strip->Buildables[index].BuildableID);
							if (tech) {
								int ahead = Session.MaxAhead;
								if (PlayerPtr->Available_Money() >= tech->Cost_Of(PlayerPtr) * ahead / 54 && tech->Who_Can_Build_Me(true, false, false, PlayerPtr)) {
									int time = tech->Time_To_Build();
									if (tech->Fetch_RTTI() == RTTI_BUILDINGTYPE && ((BuildingTypeClass const *)tech)->IsWall) {
										time = time * Rule->WallBuildSpeedCoefficient;
									}
									int least = ahead + 15;
									if (time <= least) {
										time = least;
									}
									int steps = time / 54;
									if (steps * 54 < least) {
										steps++;
									}
									if (steps < 1) {
										steps = 1;
									} else if (steps > 255) {
										steps = 255;
									}
									Strip->Buildables[index].Progress.Set_Stage(0);
									Strip->Buildables[index].Progress.Set_Rate(steps);
								}
							}
						}
					}
				}
			}
		}
	} else {
		flags = 0;
	}

	ControlClass::Action(flags, key);

	return(true);
}


/// <summary>
/// The mouse has moved onto a cameo button: show its tooltip without delay and redraw the strip.
/// </summary>
void SidebarClass::StripClass::SelectClass::Mouse_Enter(void) // level-2 1.001: 0x676D60
{
	ToolTips->Save_Timer_Delay();
	ToolTips->Set_Timer_Delay(0);
	IsHovered = true;
	Strip->IsToRedraw = true;
	Map.Flag_To_Redraw();
	Map.IsForceCompleteRedraw = true;
	SidebarClass::IsToBlitSidebar = true;
}


/// <summary>
/// The mouse has left a cameo button: restore the tooltip delay and redraw the strip.
/// </summary>
void SidebarClass::StripClass::SelectClass::Mouse_Leave(void) // level-2 1.001: 0x676DB0
{
	ToolTips->Restore_Timer_Delay();
	IsHovered = false;
	Strip->IsToRedraw = true;
	Map.Flag_To_Redraw();
	Map.IsForceCompleteRedraw = true;
	SidebarClass::IsToBlitSidebar = true;
}


/// <summary>
/// Is the mouse over this cameo while input is accepted?
/// </summary>
bool SidebarClass::StripClass::SelectClass::Is_Hover_Live(void) // level-2 1.001: 0x676DF0, no references
{
	return(IsHovered && !IgnoreInput);
}


/***********************************************************************************************
 * SidebarClass::SBGadgetClass::Action -- Special function that controls the mouse over the si *
 *                                                                                             *
 *    This routine is called whenever the mouse is over the sidebar. It makes sure that the    *
 *    mouse is always the normal shape while over the sidebar.                                 *
 *                                                                                             *
 * INPUT:   flags -- The event flags that resulted in this routine being called.               *
 *                                                                                             *
 *          key   -- Reference the keyboard code that may be present.                          *
 *                                                                                             *
 * OUTPUT:  Returns that no further keyboard processing is necessary.                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/28/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int SidebarClass::SBGadgetClass::Action(unsigned , KeyNumType & )
{
	Map.Override_Mouse_Shape(MOUSE_NORMAL, false);
	return(true);
}


/***********************************************************************************************
 * SidebarClass::StripClass::Factory_Link -- Links a factory to a sidebar button.              *
 *                                                                                             *
 *    This routine will link the specified factory to this sidebar strip. The exact button to  *
 *    link to is determined from the object type and id specified. A linked button is one that *
 *    will show appropriate construction animation (clock shape) that matches the state of     *
 *    the factory.                                                                             *
 *                                                                                             *
 * INPUT:   factory  -- The factory number to link to the sidebar.                             *
 *                                                                                             *
 *          type     -- The object type that this factory refers to.                           *
 *                                                                                             *
 *          id       -- The object sub-type that this factory refers to.                       *
 *                                                                                             *
 * OUTPUT:  Was the factory successfully attached? Failure would indicate that there is no     *
 *          object of the specified type and sub-type in the sidebar list.                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: ported from meastes/redalert2-decomp src/recovered/sidebar.cpp @613e28e4e0 (GPL-3.0-or-later).
// RA2 1.001: Factory_Link starts after alignment at 0x676E30.
bool SidebarClass::StripClass::Factory_Link(FactoryClass * factory, RTTIType type, int id)
{
	for (int index = 0; index < BuildableCount; index++) {
		if (Buildables[index].BuildableType == type && Buildables[index].BuildableID == id) {
			Buildables[index].Factory = factory;
			IsBuilding = true;
			/*
			**	Flag that all the icons on this strip need to be redrawn
			*/
			IsToRedraw = true;
			Map.Flag_To_Redraw();
			return(true);
		}
	}
	return(false);
}


bool SidebarClass::StripClass::Has_Buildables(void) const // RA2: as above
{
	return BuildableCount > 0; // RA2: as above
}
/// <summary>
/// Abandons the production of an object kind in the strip it is built from.
/// </summary>
/// <param name="type">The object type's RTTI.</param>
/// <param name="id">The object type's index; with the kind it gives the strip.</param>
/// <param name="factory">The factory that was producing.</param>
/// <returns>Was the factory abandoned?</returns>
bool SidebarClass::Abandon_Production(RTTIType type, int id, FactoryClass * factory) // RA2: 0x681740 takes the object id too; the strip comes from Which_Tab, whose body is expanded here
{
	return(Column[Which_Tab(type, id, false)].Abandon_Production(factory)); // RA2: as above
}




/***********************************************************************************************
 * SidebarClass::Abandon_Production -- Stops production of the object specified.               *
 *                                                                                             *
 *    This routine is used to abandon production of the object specified. The factory will     *
 *    be completely disabled by this call.                                                     *
 *                                                                                             *
 * INPUT:   type     -- The object type that is to be abandoned. The sub-type is not needed    *
 *                      since it is presumed there can be only one type in production at any   *
 *                      one time.                                                              *
 *                                                                                             *
 *          factory  -- The factory number that is doing the production.                       *
 *                                                                                             *
 * OUTPUT:  Was the factory successfully abandoned?                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
#if 0 // level-2 1.001: not in 1.001 (1.006 only)
bool SidebarClass::Abandon_Production(RTTIType type, FactoryClass * factory)
{
	return(Column[Which_Column(type)].Abandon_Production(factory));
}
#endif


/***********************************************************************************************
 * SidebarClass::StripClass::Abandon_Produ -- Abandons production associated with sidebar.     *
 *                                                                                             *
 *    Production of the object associated with this sidebar is abandoned when this routine is  *
 *    called.                                                                                  *
 *                                                                                             *
 * INPUT:   factory  -- The factory index that is to be suspended.                             *
 *                                                                                             *
 * OUTPUT:  Was the production abandonment successful?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/18/1995 JLB : Created.                                                                 *
 *   08/06/1995 JLB : More intelligent abandon logic for multiple factories.                   *
 *=============================================================================================*/
bool SidebarClass::StripClass::Abandon_Production(FactoryClass const * factory)
{
	bool noprod = true;
	bool abandon = false;
	for (int index = 0; index < BuildableCount; index++) {
		if (Buildables[index].Factory == factory) {
			((FactoryClass *)factory)->Abandon();
			Buildables[index].Factory = NULL;
			abandon = true;
			Buildables[index].Unknown_10 = 0; // level-2 1.001: this field is cleared too
		} else {
			if (Buildables[index].Factory != NULL) {
				noprod = false;
			}
		}
	}

	/*
	**	If there was a change to the strip, then flag the strip to be redrawn.
	*/
	if (abandon) {
		TabButton[ID].Stop_Flashing(); // level-2 1.001: the tab stops flashing
		Flag_To_Redraw();
		Map.IsForceCompleteRedraw = true; // level-2 1.001: as above
	}

	/*
	**	If there is no production whatsoever on this strip, then flag it so.
	*/
	if (noprod) {
		TabButton[ID].Stop_Flashing(); // level-2 1.001: as above
		IsBuilding = false;
	}
	return(abandon);
}


/***********************************************************************************************
 * SidebarClass::Zoom_Mode_Control -- Handles the zoom mode toggle operation.                  *
 *                                                                                             *
 *    This is the function that is called when the map button is pressed. It will toggle       *
 *    between the different modes that the radar map can assume.                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/31/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void SidebarClass::Zoom_Mode_Control(void)
{
	/*
	**	If radar is active, cycle as follows:
	**	Zoomed => not zoomed
	**	not zoomed => player status (multiplayer only)
	**	player status => radar spying readout
	**	radar spying readout => zoomed
	*/
	if (Session.Type!=GAME_NORMAL) {
		SpecialDialog = SDLG_SPECIAL; // level-2 1.001: the map button only raises the special dialog (1.006 cycles the radar modes)
	}
}

/// <summary>
/// Determines which sidebar tab an object type is built from.
/// </summary>
/// <param name="type">The object type's RTTI.</param>
/// <param name="id">The object type's index.</param>
/// <param name="naval">Unused.</param>
/// <returns>The tab (0 to 3), or -1 if the type is not built from the sidebar.</returns>
int SidebarClass::Which_Tab(RTTIType type, int id, bool naval) // RA2: 0x6818D0; level-2 1.001: out of line here (0x677000, called by other modules), the earlier calls in this file still carry the body
{
	if (type == RTTI_INFANTRY || type == RTTI_INFANTRYTYPE) { // RA2: as above
		return 2; // RA2: as above
	}
	if (type == RTTI_UNIT || type == RTTI_UNITTYPE || type == RTTI_AIRCRAFT || type == RTTI_AIRCRAFTTYPE) { // RA2: as above
		return 3; // RA2: as above
	}
	if (type == RTTI_BUILDING || type == RTTI_BUILDINGTYPE) { // RA2: as above
		return HouseClass::Build_Category(type, id) == 5; // RA2: as above
	}
	if (type == RTTI_SUPERWEAPON || type == RTTI_SUPERWEAPONTYPE || type == RTTI_SPECIAL) { // RA2: as above
		return 1; // RA2: as above
	}
	return -1; // RA2: as above
}

/// <summary>
/// Determines which sidebar tab an object type is built from, when the build category is known already.
/// </summary>
/// <param name="type">The object type's RTTI (only the type classes are tabbed this way).</param>
/// <param name="category">The build category of the object (5 for the defense buildings).</param>
/// <param name="naval">Unused.</param>
/// <returns>The tab (0 to 3), or -1 if the kind is not built from the sidebar.</returns>
int Sidebar_Which_Tab_By_Category(RTTIType type, int category, bool naval) // RA2: 0x681940 (YR: SidebarClass::GetObjectTabIdxByCat)
{
	if (type == RTTI_INFANTRYTYPE) { // RA2: as above
		return 2; // RA2: as above
	}
	if (type == RTTI_UNITTYPE || type == RTTI_AIRCRAFTTYPE) { // RA2: as above
		return 3; // RA2: as above
	}
	if (type == RTTI_BUILDINGTYPE) { // RA2: as above
		return category == 5; // RA2: as above
	}
	return -1; // RA2: as above
}



/// <summary>
/// Repositions the sidebar and everything that sits on it.
/// This routine is called whenever the sidebar changes which edge of the screen it lives
/// on, or the display it must fit into changes size. The sidebar rectangle is placed first
/// and then the mode buttons, scroll arrows, cameo buttons and their tooltip regions are
/// moved to suit.
/// </summary>
int SidebarClass::First_Used_Column() // RA2: as above
{
	for (int index = 0; index < 4; index++) { // RA2: as above
		if (Column[index].BuildableCount > 0) { // RA2: as above
			return index; // RA2: as above
		}
	}
	return -1; // RA2: as above
}


void SidebarClass::Reposition_Sidebar() // RA2: as above
{
	PowerClass::Reposition_Sidebar(); // RA2: as above

	/*
	 * Position the sidebar.
	 */
	// level-2 1.001: COUNT ANCHOR 30 dead initialised locals (no code): they move the symbol IDs of the later locals, temporaries and promoted TacticalRect/RadarButton fields by one ID chunk, which gives 1.001's operand sorts and loads at +0x12/+0x18, +0xd8..+0xe2 (lea base) and +0xf1..+0xfc (C2 R12/R13; exact at 30-31 and 72-73 anchors here, together with Y + Height below; anchor1) (end phase)
	int count_anchor_0 = 0, count_anchor_1 = 0, count_anchor_2 = 0, count_anchor_3 = 0, count_anchor_4 = 0, count_anchor_5 = 0, count_anchor_6 = 0, count_anchor_7 = 0, count_anchor_8 = 0, count_anchor_9 = 0, count_anchor_10 = 0, count_anchor_11 = 0, count_anchor_12 = 0, count_anchor_13 = 0, count_anchor_14 = 0, count_anchor_15 = 0, count_anchor_16 = 0, count_anchor_17 = 0, count_anchor_18 = 0, count_anchor_19 = 0, count_anchor_20 = 0, count_anchor_21 = 0, count_anchor_22 = 0, count_anchor_23 = 0, count_anchor_24 = 0, count_anchor_25 = 0, count_anchor_26 = 0, count_anchor_27 = 0, count_anchor_28 = 0, count_anchor_29 = 0;
	if (Options.IsSidebarOnRight) {
		SidebarRect.X = TacticalRect.X + TacticalRect.Width;
	} else {
		SidebarRect.X = 0; // RA2: as above
	}
	StripLeft = SidebarRect.X + 0x16; // RA2: as above
	if (Scen->IsGDI) { // RA2: as above
		TopButtonX = SidebarRect.X + 0x14; // RA2: as above
		TabButtonX = SidebarRect.X + 0x1A; // RA2: as above
		PowerBarLeft = SidebarRect.X + 0x27; // RA2: as above
	} else {
		TopButtonX = SidebarRect.X + 0x21; // RA2: as above
		TabButtonX = SidebarRect.X + 0x14; // RA2: as above
		PowerBarLeft = SidebarRect.X + 0x27; // RA2: as above
	}

	/*
	 * Position the sidebar's buttons.
	 */
	if (SidebarShapes[SBSHAPE_TOP] == 0) { // RA2: as above
		SidebarShapes[SBSHAPE_TOP] = (ShapeSet const *)MixFileClass::Retrieve("SIDEGDI1.SHP"); // RA2: as above
		SidebarShapes[SBSHAPE_MIDDLE] = (ShapeSet const *)MixFileClass::Retrieve("SIDEGDI2.SHP"); // RA2: as above
		SidebarShapes[SBSHAPE_BOTTOM] = (ShapeSet const *)MixFileClass::Retrieve("SIDEGDI3.SHP"); // RA2: as above
	}

	Background.Set_Position(SidebarRect.X + 0x10, TacticalRect.Y); // RA2: as above
	Background.Flag_To_Redraw();
	int x = 0;
	int top = RadarButton.Y + RadarButton.Height; // RA2: as above (the operand order comes from the count anchor above)
	if (Options.IsSidebarOnRight) {
		int right = TacticalRect.Width + TacticalRect.X;
		Background.Set_Position(right, top); // RA2: as above
	} else {
		Background.Set_Position(x, top); // RA2: as above
	}
	Background.Set_Size(SidebarSurface->Get_Width(), SidebarSurface->Get_Height() - top); // RA2: as above

	Upgrade.Set_Position(TopButtonX, TopButtonY); // RA2: as above
	Upgrade.Flag_To_Redraw();
	Upgrade.DrawOffsetX = -SidebarRect.X;

	int repair_x = Upgrade.X + TopButtonSpacing;
	Repair.Set_Position(repair_x, Upgrade.Y); // RA2: as above
	Repair.Flag_To_Redraw();
	Repair.DrawOffsetX = -SidebarRect.X;

	for (int tab = 0; tab < 4; tab++) { // RA2: as above
		int tab_x = TabButtonSpacing * tab + TabButtonX;
		TabButton[tab].Set_Position(tab_x, TabButtonY); // RA2: as above
		TabButton[tab].Flag_To_Redraw(); // RA2: as above
		TabButton[tab].DrawOffsetX = -SidebarRect.X; // RA2: as above
	}

	ScrollDownButton.Set_Position(PowerBarLeft, SidebarBottomY); // RA2: as above
	ScrollDownButton.Flag_To_Redraw(); // RA2: as above
	ScrollDownButton.DrawOffsetX = -SidebarRect.X; // RA2: as above

	int up_x = PowerBarLeft + SidebarEdgeWidth;
	ScrollUpButton.Set_Position(up_x, SidebarBottomY); // RA2: as above
	ScrollUpButton.Flag_To_Redraw(); // RA2: as above
	ScrollUpButton.DrawOffsetX = -SidebarRect.X; // RA2: as above

	/*
	 * Create the tooltips for the sidebar.
	 */
	int rows = Get_Row_Count(); // RA2: as above
	int count = rows * 2; // RA2: as above
	for (int column = 0; column < 4; column++) { // RA2: as above
		StripClass::SelectClass *button = &StripClass::SelectButton[column * 60]; // RA2: as above
		for (int row = 0; row < rows; row++) { // RA2: as above
			for (int side = 0; side < 2; side++, button++) { // RA2: as above
				int cameo_y = CameoHeight * row + StripTop + 1;
				int cameo_x = CameoWidth * side + StripLeft;
				button->Set_Position(cameo_x, cameo_y); // RA2: as above
				button->Flag_To_Redraw(); // RA2: as above
			}
		}
	}

	if (ToolTips != 0) { // RA2: as above
		ToolTip tip; // RA2: as above
		for (int tab = 0; tab < 4; tab++) { // RA2: as above
			tip.ID = tab + 0xCB; // RA2: as above
			tip.Text = 0; // RA2: as above
			ShapeButtonClass const & tab_button = TabButton[tab];
			tip.Region.X = tab_button.X;
			tip.Region.Y = tab_button.Y;
			tip.Region.Width = tab_button.Width;
			tip.Region.Height = tab_button.Height;
			ToolTips->Remove(tip.ID); // RA2: as above
			ToolTips->Add(&tip); // RA2: as above
		}
		for (int index = 0; index < count; index++) { // RA2: as above
			tip.ID = index + 1000; // RA2: as above
			tip.Text = 0; // RA2: as above
			StripClass::SelectClass const & cameo_button = StripClass::SelectButton[index];
			tip.Region.X = cameo_button.X;
			tip.Region.Y = cameo_button.Y;
			tip.Region.Width = cameo_button.Width;
			tip.Region.Height = cameo_button.Height;
			tip.IsAnchored = true; // RA2: as above
			ToolTips->Remove(tip.ID); // RA2: as above
			ToolTips->Add(&tip); // RA2: as above
		}
		tip.IsAnchored = false; // RA2: as above
		tip.ID = 0x66; // RA2: as above
		tip.Text = (int)"TXT_SELL_MODE"; // level-2 1.001: the tip carries the string-table label (0x7C7FD0), not a text number; INFERRED cast until tooltip.h types Text as char const *
		tip.Region.X = Repair.X; // RA2: as above
		tip.Region.Y = Repair.Y; // RA2: as above
		tip.Region.Width = Repair.Width; // RA2: as above
		tip.Region.Height = Repair.Height; // RA2: as above
		ToolTips->Remove(0x66); // RA2: as above
		ToolTips->Add(&tip); // RA2: as above
		tip.ID = 0x65; // RA2: as above
		tip.Text = (int)"TXT_REPAIR_MODE"; // level-2 1.001: the tip carries the string-table label (0x7C7F9C), not a text number; INFERRED cast as above
		tip.Region.X = Upgrade.X; // RA2: as above
		tip.Region.Y = Upgrade.Y; // RA2: as above
		tip.Region.Width = Upgrade.Width; // RA2: as above
		tip.Region.Height = Upgrade.Height; // RA2: as above
		ToolTips->Remove(0x65); // RA2: as above
		ToolTips->Add(&tip); // RA2: as above
		tip.ID = 0xC8; // RA2: as above
		tip.Text = 0; // RA2: as above
		tip.Region.X = ScrollUpButton.X; // RA2: as above
		tip.Region.Y = ScrollUpButton.Y; // RA2: as above
		tip.Region.Width = ScrollUpButton.Width; // RA2: as above
		tip.Region.Height = ScrollUpButton.Height; // RA2: as above
		ToolTips->Remove(0xC8); // RA2: as above
		ToolTips->Add(&tip); // RA2: as above
		tip.ID = 0xC9; // RA2: as above
		tip.Text = 0; // RA2: as above
		tip.Region.X = ScrollDownButton.X; // RA2: as above
		tip.Region.Y = ScrollDownButton.Y; // RA2: as above
		tip.Region.Width = ScrollDownButton.Width; // RA2: as above
		tip.Region.Height = ScrollDownButton.Height; // RA2: as above
		ToolTips->Remove(0xC9); // RA2: as above
		ToolTips->Add(&tip); // RA2: as above
	}
}


/// <summary>
/// Fetches the tooltip text for a sidebar gadget.
/// This routine is called by the tooltip manager. Any gadget the map layers underneath do
/// not claim is taken to be a build cameo and handed to the strip that owns it.
/// </summary>
/// <param name="id">The gadget identifier that text is wanted for.</param>
/// <returns>Returns with a pointer to the help text, or NULL if the gadget has none.</returns>
wchar_t const * SidebarClass::Help_Text(int id) // level-2 1.001: the scroll and tab buttons have tips, with a note while disabled
{
	wchar_t const * text = BASECLASS::Help_Text(id);
	if (text != NULL) {
		return(text);
	}
	bool disabled = false;
	if (id == 200) {
		text = StringTable::LoadString("Tip:ScrollUp", 0, "C:\\RA2\\Sidebar.CPP", 4202);
		disabled = !ScrollUpButton.Is_Enabled();
	} else if (id == 201) {
		text = StringTable::LoadString("Tip:ScrollDown", 0, "C:\\RA2\\Sidebar.CPP", 4208);
		disabled = !ScrollDownButton.Is_Enabled();
	} else if (id >= 203 && id < 207) {
		int tab = id - 203;
		if (tab == 0) {
			text = StringTable::LoadString("Tip:Tab1", 0, "C:\\RA2\\Sidebar.CPP", 4216);
		} else if (tab == 1) {
			text = StringTable::LoadString("Tip:Tab2", 0, "C:\\RA2\\Sidebar.CPP", 4218);
		} else if (tab == 2) {
			text = StringTable::LoadString("Tip:Tab3", 0, "C:\\RA2\\Sidebar.CPP", 4220);
		} else if (tab == 3) {
			text = StringTable::LoadString("Tip:Tab4", 0, "C:\\RA2\\Sidebar.CPP", 4222);
		}
		disabled = !TabButton[tab].Is_Enabled();
	} else {
		int extra; // level-2 1.001: the row count is written out here
		if (Scen->IsGDI) {
			extra = 26;
		} else {
			extra = 18;
		}
		int rows = (SidebarRect.Y + SidebarRect.Height - StripTop - extra - 7) / 50;
		if (id >= GADGET_CAMEO && id < GADGET_CAMEO + rows * 2) {
			return(Column[ActiveTabIndex].Help_Text(id - GADGET_CAMEO)); // RA2: the cameo text is wide
		}
	}
	if (disabled) {
		swprintf(SidebarTipBuffer, L"%s\n(%s)", text, StringTable::LoadString("Tip:Disabled", 0, "C:\\RA2\\Sidebar.CPP", 4241));
		return(SidebarTipBuffer);
	}
	return(text);
}


/// <summary>
/// Determines how many cameos a sidebar strip can show.
/// The answer follows from the height of the sidebar, so it varies with the screen
/// resolution. It is used to lay the strips out and to decide when scrolling is called for.
/// </summary>
/// <returns>Returns with the number of build cameos that will fit in one strip.</returns>
int SidebarClass::Get_Row_Count(void) // RA2: as above
{
	int extra; // RA2: as above
	if (Scen->IsGDI) { // RA2: 0x6820A0
		extra = 26; // RA2: as above
	} else {
		extra = 18; // RA2: as above
	}
	return (SidebarRect.Y + SidebarRect.Height - StripTop - extra - 7) / 50; // RA2: as above
}


int SidebarClass::Get_Doubled_Row_Count() // RA2: as above
{
	int const rows = Get_Row_Count(); // RA2: as above
	int const count = rows + rows; // RA2: as above
	return count; // RA2: as above
}


/// <summary>
/// Prints the descriptive text that goes with a sidebar cameo.
/// This routine is used by the strip renderer to caption a cameo with its name and cost.
/// Text too wide for the space is broken at a space or a hyphen and carried onto as many
/// lines as it takes.
/// </summary>
/// <param name="point">Where to print the last line. Earlier lines stack upward from
/// there.</param>
/// <param name="cliprect">The clipping rectangle to print within.</param>
/// <param name="maxlinelen">The width, in pixels, a line may reach before it is broken.</param>
/// <remarks>Nothing at all is printed unless the player has cameo text turned on.</remarks>
void Print_Cameo_Text(wchar_t const * string, Point2D const & point, Rect const & cliprect, int maxlinelen) // RA2: as above
{
	if (Map.IsCameoText && string != NULL) { // RA2: 0x682140
		Point2D drawpoint = point;
		BitFont * font = BitFont::Instance; // RA2: as above
		ColorScheme * scheme = Fetch_Scheme_By_Name("DarkRed", 1); // RA2: as above
		RGBClass rgb = scheme->HSV; // RA2: as above
		unsigned color = ((rgb.Get_Red() >> DSurface::RedLeft) << DSurface::RedRight) | ((rgb.Get_Green() >> DSurface::GreenLeft) << DSurface::GreenRight) | ((rgb.Get_Blue() >> DSurface::BlueLeft) << DSurface::BlueRight); // RA2: as above
		LTRBStruct box; // RA2: as above
		box.Left = cliprect.X; // RA2: as above
		box.Top = cliprect.Y; // RA2: as above
		box.Right = cliprect.X + cliprect.Width; // RA2: as above
		box.Bottom = cliprect.Y + cliprect.Height; // RA2: as above
		font->Set_Clip(true); // RA2: as above
		font->Set_Bounds(&box); // RA2: as above
		font->Set_Color(color); // RA2: as above
		int textwidth; // RA2: as above
		int textheight; // RA2: as above
		font->Text_Dimensions(string, &textwidth, &textheight, maxlinelen); // RA2: as above
		drawpoint.Y += font->LineHeight - textheight; // RA2: as above
		BitText::Instance->Draw_Text(font, SidebarSurface, string, drawpoint.X, drawpoint.Y, maxlinelen, 0, 0, 0, 0); // RA2: as above
	}
}


/// <summary>
/// Loads the sidebar from the save game stream.
/// There is nothing of the sidebar's own to read back, so the stream is simply passed down
/// to the map layers underneath it.
/// </summary>
/// <returns>Returns with S_OK if the load succeeded.</returns>
HRESULT SidebarClass::Load(IStream * stream)
{
	return BASECLASS::Load(stream); // RA2: as above
}


/// <summary>
/// Saves the sidebar to the save game stream.
/// The sidebar keeps nothing of its own that must survive a save, so the real work falls to
/// the map layers underneath it.
/// </summary>
/// <returns>Returns with S_OK if the save succeeded.</returns>
HRESULT SidebarClass::Save(IStream * stream)
{
	return BASECLASS::Save(stream); // RA2: as above
}


/// <summary>
/// Makes the cameo of an object type flash for a while (the trigger action that points at a cameo).
/// </summary>
/// <param name="type">The object type whose cameo is to flash.</param>
/// <param name="frames">How many frames the cameo flashes.</param>
void SidebarClass::Flash_Cameo(TechnoTypeClass const * type, int frames) // level-2 1.001: 0x6779E0, missing in the 1.006 adoption
{
	int id;
	for (id = 0; id < InfantryTypes.Count(); id++) {
		if ((void const *)InfantryTypes[id] == (void const *)type) { // RA2: the type classes are incomplete here
			goto found;
		}
	}
	for (id = 0; id < UnitTypes.Count(); id++) {
		if ((void const *)type == (void const *)UnitTypes[id]) {
			goto found;
		}
	}
	for (id = 0; id < AircraftTypes.Count(); id++) {
		if ((void const *)type == (void const *)AircraftTypes[id]) {
			goto found;
		}
	}
	for (id = 0; id < BuildingTypes.Count(); id++) {
		if ((void const *)type == (void const *)BuildingTypes[id]) {
			goto found;
		}
	}
	return;

found:
	RTTIType kind = type->Fetch_RTTI();
	int tab; // RA2: the tab is chosen as in Which_Tab, but a kind without a tab returns at once
	if (kind == RTTI_INFANTRY || kind == RTTI_INFANTRYTYPE) {
		tab = 2;
	} else if (kind == RTTI_UNIT || kind == RTTI_UNITTYPE || kind == RTTI_AIRCRAFT || kind == RTTI_AIRCRAFTTYPE) {
		tab = 3;
	} else if (kind == RTTI_BUILDING || kind == RTTI_BUILDINGTYPE) {
		tab = HouseClass::Build_Category(kind, id) == 5;
	} else if (kind == RTTI_SUPERWEAPON || kind == RTTI_SUPERWEAPONTYPE || kind == RTTI_SPECIAL) {
		tab = 1;
	} else {
		return;
	}
	Column[tab].Set_Flash(id, frames);
	RedrawUntilFrame = Frame + frames + 1;
}


void SidebarClass::StripClass::Set_Flash(int id, int delay) // RA2: as above
{
	for (int index = 0; index < 75; index++) { // RA2: as above
		if (Buildables[index].BuildableID == id) { // RA2: as above
			Buildables[index].FlashEndFrame = Frame + delay; // RA2: as above
			return;
		}
	}
}
/***********************************************************************************************
 * SidebarClass::Reload_Sidebar -- Loads appropriate sidebar shapes depending on house         *
 *                                                                                             *
 * INPUT:  none                                                                                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   9/18/1996 BWG : Created.                                                                  *
 *=============================================================================================*/
#if 0 // level-2 1.001: not in 1.001
void SidebarClass::Reload_Sidebar(void)
{
	Column[0].X = COLUMN_ONE_X;
	Column[0].Y = COLUMN_ONE_Y;
	Column[0].ObjectRect = Rect(Column[0].X, Column[0].Y, StripClass::OBJECT_WIDTH, (StripClass::OBJECT_HEIGHT) * Get_Row_Count()); // RA2: as above

	Column[1].X = COLUMN_TWO_X;
	Column[1].Y = COLUMN_ONE_Y;
	Column[1].ObjectRect = Rect(Column[1].X, Column[1].Y, StripClass::OBJECT_WIDTH, (StripClass::OBJECT_HEIGHT) * Get_Row_Count()); // RA2: as above
}
#endif


/***********************************************************************************************
 * SidebarClass::Which_Column -- Determines which column a given type should appear.           *
 *                                                                                             *
 *    Use this function to resolve what column the specified object type should be placed      *
 *    into.                                                                                    *
 *                                                                                             *
 * INPUT:   otype -- Pointer to the object type class of the object in question.               *
 *                                                                                             *
 * OUTPUT:  Returns with the column number that the object should be placed in.                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/01/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: REMOVED SidebarClass::Which_Column - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller








/***********************************************************************************************
 * SidebarClass::Activate_Upgrade -- Controls the upgrade button on the sidebar.               *
 *                                                                                             *
 *    Use this routine to turn the upgrade sidebar button on and off. Typically, the button    *
 *    is enabled when the currently selected structure can be upgraded and disabled otherwise. *
 *                                                                                             *
 * INPUT:   control  -- The controls how the button is to be activated or deactivated;         *
 *                      0  -- Turn button off.                                                 *
 *                      1  -- Turn button on.                                                  *
 *                      -1 -- Toggle button state.                                             *
 *                                                                                             *
 * OUTPUT:  bool; Was the button previously activated?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: REMOVED SidebarClass::Activate_Upgrade - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller



int PowerBarHeight; // level-2 1.001 (dat1): defined in its module (retail 0xaa4878; was src/ra2/LinkGlobals.cpp; owner evidence N; M)
