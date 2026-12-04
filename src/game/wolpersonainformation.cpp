// RA2 1.001 module for Westwood Online player profiles.
// The module spans two files because the halves use different declarations of the same classes.
// wolpersonainformation.cpp (game headers) has 1 claim (RVA 0x32e730).
// wolpersonainformation_extended.cpp (reconstructed declarations) has 36 claims (RVAs 0x32d010..0x32ec80).
// derived from mischa85/RedAlert2 src/wolpersonainformation.cpp

/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/*
**	RA2: the profile of the player in Westwood Online (WOLPersonaInformation.cpp): the record of a
**	persona (locale, country, color, ranking) that wolinfo.ini keeps under the persona's name, the
**	settings of the [Ask] and [DefaultPersona] sections, and the filling of the profile dialog.
**	TibSun has no such file; the code is the executable's from 0x00738450.
*/
#define RA2_GEO_DROP (GEO_RECT_NONE | GEO_SIZE_CELL_DIAGONAL | GEO_LEPTONS_PER_PIXELS | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_ANGLE_90 | GEO_LEVEL_LEPTON_H | GEO_CELL_SLOPE_ANGLE | GEO_CELL_DIAG_TILT | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_NONE | GEO_COORD_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#define RA2_GEOMETRY_H // RA2: geometry.h follows the includes, as its constants take their initializers after the one of the rectangle below
#include "always.h" // RA2: the includes this file needs
#include "cdfile.h" // RA2: as above
#include "ini.h" // RA2: as above
#include "rect.h" // RA2: as above
#include "rcptr.h" // RA2: as above
#include "playerprofile.h" // RA2: as above
#include "wolapi.h" // RA2: as above
#include "wolopt.h" // RA2: as above
#undef LoadString // RA2: windows.h maps it to LoadStringA
#include "stringtable.h" // RA2: as above
#include <stdlib.h> // RA2: as above
#include <wchar.h> // RA2: as above


#include "geometry.h" // RA2: this module holds its own copy of the geometry constants (initialized after the rectangle, from 0x00738470)

enum PersonaControl // RA2: the controls of the profile dialog this file fills, by the settings they show
{
	PERSONA_NICKNAMES = 0x628, // RA2: the persona's nickname (an owner drawn combo box that holds narrow or wide text)
	PERSONA_SERVER = 0x629, // RA2: the server the persona plays on
	PERSONA_LOCALE = 0x62A, // RA2: the locale; the item data of each entry is a locale
	PERSONA_COUNTRY = 0x6A1, // RA2: the country; the item data of each entry is a country
	PERSONA_COLOR = 0x6A2, // RA2: the color; the item data of each entry is a color
	PERSONA_TITLE = 0x6EF, // RA2: the title text "profile of ..."
	PERSONA_WINS = 0x6F0, // RA2: the wins
	PERSONA_LOSSES = 0x6F1, // RA2: the losses
	PERSONA_RANK = 0x6F4, // RA2: the rank
	PERSONA_POINTS = 0x6F5, // RA2: the points
	PERSONA_DISCONNECTS = 0x701 // RA2: the disconnects
};

enum ProfileMessage // RA2: the messages of the owner drawn combo box and static text, named for the text they take
{
	PM_SET_TEXT_WIDE = 0x4B2, // RA2: sets the text from a wide string
	PM_SET_TEXT = 0x4B4, // RA2: sets the text from a narrow string
	PM_FIND_STRING = 0x4B9, // RA2: finds an entry by its narrow text (wParam is the entry to start after)
	PM_FIND_STRING_WIDE = 0x4BF, // RA2: finds an entry by its wide text
	PM_HAS_WIDE_TEXT = 0x4CE // RA2: whether the combo box holds wide text
};

extern WideWstring __fastcall Wstring_ToWide(Wstring const & text); // RA2: 0x007711C0
extern WideWstring __fastcall WideWstring_FromInt(int value); // RA2: 0x007710C0

// level-2 1.001: init1 2026-12-01: 1.006 global Wstring DefaultProfileSection("_Default_") (1.006 0x00B26418) removed: never used here; 1.001 has no initializer for it (GUIDE W56)

static inline int Profile_Get_Int(INIClass & ini, Wstring const & section, char const * key, int defvalue) // RA2: the locale is read through a helper (without it the executable's function and ours differ in what the compiler expands of the INIClass constructor)
{
	return ini.Get_Int(section, key, defvalue); // RA2: as above
}

static inline void Profile_Put_String(INIClass & ini, Wstring const & section, char const * key, Wstring const & value) // RA2: the server name is written through a helper, for the same reason as above
{
	Wstring name(key); // RA2: as above
	ini.Put_String(section, name, value); // RA2: as above
}



// level-2 1.001: PlayerProfile::Load is claimed in src/game/wolpersonainformation.cpp (0x32d440); this unclaimed second definition is removed (link2: LNK2005 after the Wstring names)

// level-2 1.001: PlayerProfile::PlayerProfile is claimed in src/game/wolpersonainformation.cpp (0x32d800); this unclaimed second definition is removed (link2: LNK2005 after the Wstring names)

/// <summary>
/// Whether the player is logged in automatically: [Ask] AutoLogin of wolinfo.ini, true when the file exists and has no such entry, false without the file.
/// </summary>
// level-2 1.001: twin of 0x32d870 (claimed in src/game/wolpersonainformation.cpp as WOL_Get_Auto_Login; twins1)











/// <summary>
/// Writes [Ask] AutoLogin of wolinfo.ini, making the file when it is missing.
/// </summary>
// level-2 1.001: twin of 0x32d960 (claimed in src/game/wolpersonainformation.cpp as WOL_Set_Auto_Login; twins1)















/// <summary>
/// Whether the player's matches add their opponents as buddies: [Ask] AddMatchBuddies of wolinfo.ini, true when the file exists and has no such entry, false without the file.
/// </summary>
// level-2 1.001: WOL_Get_Add_Match_Buddies has the same body as ?Get_Auto_Login@@YI_NXZ in src/game/wolpersonainformation.cpp (claimed 0x32d870); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Writes [Ask] AddMatchBuddies of wolinfo.ini, making the file when it is missing.
/// </summary>
// level-2 1.001: WOL_Set_Add_Match_Buddies has the same body as ?Set_Auto_Login@@YIX_N@Z in src/game/wolpersonainformation.cpp (claimed 0x32d960); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// The persona that logs in automatically: [DefaultPersona] AutoLogin of wolinfo.ini, empty without the file.
/// </summary>
// level-2 1.001: twin of 0x32dc70 (claimed in src/game/wolpersonainformation.cpp as WOL_Auto_Login_Persona; twins1)

















/// <summary>
/// Writes [DefaultPersona] AutoLogin of wolinfo.ini, making the file when it is missing.
/// </summary>
// level-2 1.001: twin of 0x32ddb0 (claimed in src/game/wolpersonainformation.cpp as WOL_Set_Auto_Login_Persona; twins1)



















/// <summary>
/// The persona that logged in last: [DefaultPersona] LastValid of wolinfo.ini, empty without the file.
/// </summary>
// level-2 1.001: twin of 0x32def0 (claimed in src/game/wolpersonainformation.cpp as WOL_Last_Valid_Persona; twins1)

















/// <summary>
/// Writes [DefaultPersona] LastValid of wolinfo.ini, making the file when it is missing.
/// </summary>
// level-2 1.001: twin of 0x32e030 (claimed in src/game/wolpersonainformation.cpp as WOL_Set_Last_Valid_Persona; twins1)





















/// <summary>
/// Writes the profile into wolinfo.ini when it changed: under the given persona name in lower case, or under _Default_ without a name. A named profile is only written when the options allow it.
/// </summary>
// level-2 1.001: Save(Wstring const *) (0x007395D0) was the 1.006 twin of ?Save@PlayerProfile@@QAEXABVWstring@@@Z (0x32e190), defined and claimed in src/game/wolpersonainformation.cpp; the callers call the claim (twins7)

/// <summary>
/// Sets the name the server knows the persona by.
/// </summary>
// level-2 1.001: SetName(Wstring const *) (0x00739920) was the 1.006 twin of ?Set_Server@PlayerProfile@@QAEXABVWstring@@@Z (0x32e4e0), defined and claimed in src/game/wolpersonainformation.cpp; the callers call the claim (twins7)

/// <summary>
/// Sets the locale when the new one is allowed to replace the old: the same locale only upgrades the verified flag (state 2), another one must not have a lower status than the one held, and 0 is never taken.
/// </summary>
// level-2 1.001: twin of 0x32e510 (claimed in src/game/wolpersonainformation.cpp as SetLocale; twins1)

























/// <summary>
/// Sets the country.
/// </summary>
// level-2 1.001: twin of 0x32e570 (claimed in src/game/wolpersonainformation.cpp as SetCountry; twins1)







/// <summary>
/// Sets the color.
/// </summary>
// level-2 1.001: twin of 0x32e590 (claimed in src/game/wolpersonainformation.cpp as SetColor; twins1)







/// <summary>
/// Takes rank, points, wins, losses and disconnects over from a ladder record.
/// </summary>
// level-2 1.001: UpdateStats(Ladder const *) (0x007399F0) was the 1.006 twin of ?Set_Ladder@PlayerProfile@@QAEXABULadder@@@Z (0x32e5b0), defined and claimed in src/game/wolpersonainformation.cpp; the callers call the claim (twins7)

/// <summary>
/// Puts the "unknown" text into the statistics of the profile dialog (title, wins, losses, disconnects, rank and points) and, when asked, empties the nickname list.
/// </summary>
// level-2 1.001: WOL_Unknown_Stats_Text (0x00739A50) was the 1.006 twin of ?Clear_Dialog@PlayerProfile@@SIXPAUHWND__@@_N@Z (0x32e610), defined and claimed in src/game/wolpersonainformation.cpp; the callers call the claim (twins7)

static inline void Profile_Set_Text(HWND dialog, int id, WideWstring const & text) // RA2: the statistics are set through a helper (as in the YR decompilation, which matches the temporaries of the conditional expressions of its caller)
{
	HWND item = GetDlgItem(dialog, id); // RA2: as above
	SendMessageA(item, PM_SET_TEXT_WIDE, 0, (LPARAM)text.text()); // RA2: as above
}

/// <summary>
/// Fills the profile dialog from the profile: the nickname list (when asked), the server, the locale, country and color lists, the statistics and the title. Statistics that are not known show the "unknown" text.
/// </summary>
void PlayerProfile::PopulateDialog(HWND dialog, Wstring const * name, bool update) // RA2: 0x00739B70
{
	if (update) { // RA2: as above
		HWND item = GetDlgItem(dialog, PERSONA_NICKNAMES); // RA2: as above
		bool wide = SendMessageA(item, PM_HAS_WIDE_TEXT, 0, 0) != 0; // RA2: as above
		if (name->length() != 0 && !wide) { // RA2: as above
			int selected = SendMessageA(item, PM_FIND_STRING, -1, (LPARAM)name->text()); // RA2: as above
			SendMessageA(item, CB_SETCURSEL, selected, 0); // RA2: as above
			if (selected == -1) { // RA2: as above
				SendMessageA(item, PM_SET_TEXT, 0, (LPARAM)name->text()); // RA2: as above
			}
		} else {
			WideWstring nickname = Wstring_ToWide(*name); // RA2: as above
			int selected = -1; // RA2: as above
			if (name->length() > 0) { // RA2: as above
				selected = SendMessageA(item, PM_FIND_STRING_WIDE, -1, (LPARAM)nickname.text()); // RA2: as above
			}
			if (selected == -1) { // RA2: as above
				nickname = StringTable::LoadString("GUI:Default", NULL, "C:\\RA2\\WOLPersonaInformation.cpp", 668); // RA2: as above
				selected = SendMessageA(item, PM_FIND_STRING_WIDE, -1, (LPARAM)nickname.text()); // RA2: as above
			}
			SendMessageA(item, CB_SETCURSEL, selected, 0); // RA2: as above
			if (selected == -1) { // RA2: as above
				SendMessageA(item, PM_SET_TEXT_WIDE, 0, (LPARAM)nickname.text()); // RA2: as above
			}
		}
	}

	HWND item = GetDlgItem(dialog, PERSONA_SERVER); // RA2: as above
	int selected = SendMessageA(item, PM_FIND_STRING, -1, (LPARAM)Name.text()); // RA2: as above
	SendMessageA(item, CB_SETCURSEL, selected, 0); // RA2: as above

	item = GetDlgItem(dialog, PERSONA_LOCALE); // RA2: as above
	if (item) { // RA2: as above
		int count = SendMessageA(item, CB_GETCOUNT, 0, 0); // RA2: as above
		for (int i = 0; i < count; i++) { // RA2: as above
			LRESULT data = SendMessageA(item, CB_GETITEMDATA, i, 0); // RA2: as above
			if (data == Locale) { // RA2: as above
				SendMessageA(item, CB_SETCURSEL, i, 0); // RA2: as above
				break; // RA2: as above
			}
		}
	}

	item = GetDlgItem(dialog, PERSONA_COUNTRY); // RA2: as above
	if (item) { // RA2: as above
		int count = SendMessageA(item, CB_GETCOUNT, 0, 0); // RA2: as above
		for (int i = 0; i < count; i++) { // RA2: as above
			LRESULT data = SendMessageA(item, CB_GETITEMDATA, i, 0); // RA2: as above
			if (data == Country) { // RA2: as above
				SendMessageA(item, CB_SETCURSEL, i, 0); // RA2: as above
				break; // RA2: as above
			}
		}
	}

	item = GetDlgItem(dialog, PERSONA_COLOR); // RA2: as above
	if (item) { // RA2: as above
		int count = SendMessageA(item, CB_GETCOUNT, 0, 0); // RA2: as above
		for (int i = 0; i < count; i++) { // RA2: as above
			LRESULT data = SendMessageA(item, CB_GETITEMDATA, i, 0); // RA2: as above
			if (data == Color) { // RA2: as above
				SendMessageA(item, CB_SETCURSEL, i, 0); // RA2: as above
				break; // RA2: as above
			}
		}
	}

	WideWstring unknown(StringTable::LoadString("GUI:UnknownStats", NULL, "C:\\RA2\\WOLPersonaInformation.cpp", 729)); // RA2: as above

	Profile_Set_Text(dialog, PERSONA_RANK, Rank == -1 ? unknown : WideWstring_FromInt(Rank)); // RA2: as above
	Profile_Set_Text(dialog, PERSONA_POINTS, Points == -1 ? unknown : WideWstring_FromInt(Points)); // RA2: as above
	Profile_Set_Text(dialog, PERSONA_WINS, Wins == -1 ? unknown : WideWstring_FromInt(Wins)); // RA2: as above
	Profile_Set_Text(dialog, PERSONA_LOSSES, Losses == -1 ? unknown : WideWstring_FromInt(Losses)); // RA2: as above
	Profile_Set_Text(dialog, PERSONA_DISCONNECTS, Disconnects == -1 ? unknown : WideWstring_FromInt(Disconnects)); // RA2: as above

	if (name->length() > 0) { // RA2: as above
		WideWstring label(StringTable::LoadString("GUI:UserProfileLabel", NULL, "C:\\RA2\\WOLPersonaInformation.cpp", 737)); // RA2: as above
		wchar_t * title = new wchar_t[label.length() + name->length() + 1]; // RA2: as above
		swprintf(title, label.get(), name->text()); // RA2: as above
		HWND titleItem = GetDlgItem(dialog, PERSONA_TITLE); // RA2: as above
		SendMessageA(titleItem, PM_SET_TEXT_WIDE, 0, (LPARAM)title); // RA2: as above
		delete [] title; // RA2: as above
	} else {
		HWND titleItem = GetDlgItem(dialog, PERSONA_TITLE); // RA2: as above
		SendMessageA(titleItem, PM_SET_TEXT_WIDE, 0, (LPARAM)L""); // RA2: as above
	}
}
