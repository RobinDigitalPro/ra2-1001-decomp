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
**	RA2: the two player cooperative campaign: the campaigns CoopCamp.ini offers, and the state of
**	the one being played (the maps each player drew, the scores so far), which is kept in
**	coopsave.ini and sent to the partner with the game options. TibSun has no such file; the code
**	is the executable's from 0x0048DE60.
*/
#define RA2_GEO_DROP (GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#define RA2_GEOMETRY_H // RA2: this module has no copy of the geometry constants (the executable has no initializer before its first function)
#include "always.h" // RA2: the includes this file needs
#include <string.h> // RA2: as above
#include <stdio.h> // RA2: as above
#include <ctype.h> // RA2: as above
#include <wchar.h> // RA2: as above
#include "ccfile.h" // RA2: as above
#include "ccini.h" // RA2: as above
#include "vector.h" // RA2: as above
#include "house.h" // RA2: as above
#include "houstype.h" // RA2: as above
#include "mplayerscore.h" // RA2: as above
#include "globals.h" // RA2: as above
#include "scenario.h" // RA2: as above
#include "session.h" // RA2: as above
#include "netshare.h" // RA2: as above
#include "ccrand.h" // RA2: as above
#include "dbgprint.h" // RA2: as above
#undef LoadString // RA2: as above
#include "stringtable.h" // RA2: as above
#include "coopcamp.h" // RA2: as above

char EncodedBuffer[1024]; // RA2: 0x00851170, 1024 characters, the result of Quoted_Printable_Encode
// level-2 1.001: coop2: DecodedBuffer removed: the 1.001 buffer is the file static DecodeBuffer 0x8398a0 of src/ra2/coopcamp.cpp, and its users here were twin bodies
// level-2 1.001: coop2: CoopCampBuffer removed: the 1.001 buffer is the file static CampaignBuffer 0x839cf8 of src/ra2/coopcamp.cpp (its user here was a twin body)
char * Wide_To_Narrow(wchar_t const * text); // RA2: 0x006FA120, static buffer

/// <summary>
/// The hexadecimal digit for a value from 0 to 15, or 0 for any other value.
/// </summary>
// level-2 1.001: LINK ?Hex_Digit@@YIDH@Z is claimed in src/ra2/coopcamp.cpp (0x8dc40), the one strong definition. This twin
// half still expands it and calls it out of line (its same-body copies of the ra2 functions need it), so this copy is
// file-local (static): it emits no external Hex_Digit; the code is unchanged (merge2 2026-11-29; merge1's interim was inline)
inline char __fastcall Hex_Digit(int value) // RA2: 0x0048DE60; // level-2 1.001: LINK (img1) not static: one pick-any COMDAT with the src/ra2/coopcamp.cpp copy (claimed 0x8dc40), so Clear_Saved_Campaign calls the module's one Hex_Digit
{
	if (value < 0 || value > 15) return(0); // RA2: a value outside 0 to 15 has no digit and gives 0
	if (value < 10) return(value + '0'); // RA2: 0 to 9 are '0' to '9'
	return(value + '7'); // RA2: 10 to 15 are 'A' to 'F' ('A' is '7' + 10)
}

/// <summary>
/// The value of a hexadecimal digit, or 0 when the character is none.
/// </summary>
// level-2 1.001: LINK ?Hex_Value@@YIHD@Z is defined out of line once, in src/ra2/coopcamp.cpp (claimed 0x8dc60); this copy is inline so that it only feeds the inline expansions of this TU and emits no second definition (dedupe dup1)
// level-2 1.001: coop2: unused inline copy of Hex_Value removed (its only user, the inline Quoted_Printable_Decode copy, went with the twin bodies; claimed 0x8dc60 in src/ra2/coopcamp.cpp)







/// <summary>
/// Turns a name into letters and digits only (everything else becomes =XX), so that it can be part of an
/// INI section name. The result is in a static buffer.
/// </summary>
char * __fastcall Quoted_Printable_Encode(char const * input) // RA2: 0x0048DEC0
{
	char const * cursor = input; // RA2: as above
	int length; // RA2: as above
	for (length = 0; *cursor && length < 1021; ++length, ++cursor) { // RA2: stops at 1021 so that the three characters of a =XX still fit the 1024 character buffer at 0x00851170
		if (!isalnum(*cursor)) { // RA2: everything but letters and digits is written as = and two hexadecimal digits
			EncodedBuffer[length] = '='; // RA2: the escape mark
			++length; // RA2: as above
			EncodedBuffer[length] = Hex_Digit(*cursor >> 4); // RA2: the high nibble of the (signed) character
			++length; // RA2: as above
			EncodedBuffer[length] = Hex_Digit(*cursor & 15); // RA2: the low nibble
		} else {
			EncodedBuffer[length] = *cursor; // RA2: letters and digits are copied
		}
	}
	EncodedBuffer[length] = 0; // RA2: as above
	return(EncodedBuffer); // RA2: as above
}

/// <summary>
/// Undoes Quoted_Printable_Encode. The result is in a static buffer.
/// </summary>
// level-2 1.001: LINK Quoted_Printable_Decode is defined out of line once, as ?Decode_Name@@YIPADPBD@Z in src/ra2/coopcamp.cpp (claimed 0x8dd50); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: coop2: unused inline copy of Quoted_Printable_Decode removed (claimed as Decode_Name 0x8dd50 in src/ra2/coopcamp.cpp)




























/// <summary>
/// Sets the names of the two players (as narrow strings), or clears the one given as NULL.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Set_Names removed; the claimed 1.001 body is Set_Players 0x8df70 in src/ra2/coopcamp.cpp







/// <summary>
/// Fills in the score record of the first (or, with skip_first, of the second) human player of the game that was
/// just played: wins, kills, buildings and units made, losses and points.
/// </summary>
// level-2 1.001: coop2: 1.006 twin Fill_Player_Score removed; the claimed 1.001 body is Fill_Coop_Score 0x8dff0 in src/ra2/coopcamp.cpp














































/// <summary>
/// The time as hours, minutes and seconds (99 hours at most).
/// </summary>
// level-2 1.001: coop2: unused inline Format_Time removed (its users were twin bodies)



















/// <summary>
/// Replaces the list with the score records of the two players (the local player first) with the campaign's
/// totals, and gives the time the campaign has taken.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Get_Player_Scores removed; the claimed 1.001 body is Get_Scores 0x8e4f0 in src/ra2/coopcamp.cpp




























/// <summary>
/// Opens coopsave.ini for writing.
/// </summary>
inline void Prepare_Campaign_Save_File(FileClass & file) // RA2: as above
{
	file.Set_Name("coopsave.ini"); // RA2: as above
	file.Open(FileClass::WRITE); // RA2: opened for writing
}

/// <summary>
/// Removes this pair of players' section from coopsave.ini.
/// </summary>
bool CoopCampaignClass::Clear_Saved_Campaign(void) // RA2: 0x0048E870
{
	if (Players[0].Name[0] && Players[1].Name[0]) { // RA2: as above; level-2 1.001: coop2: claimed member names (were FirstName / SecondName)
		CCFileClass saved("coopsave.ini"); // RA2: as above
		CCINIClass ini; // RA2: as above
		ini.Load(saved, false, false); // RA2: as above
		saved.Close(); // RA2: as above
		char section[100]; // RA2: as above
		strcpy(section, Quoted_Printable_Encode(Players[0].Name)); // RA2: as above
		strcat(section, Quoted_Printable_Encode(Players[1].Name)); // RA2: as above
		CCFileClass output; // RA2: as above
		Prepare_Campaign_Save_File(output); // RA2: as above
		ini.Clear(section, 0); // RA2: as above
		ini.Save(output, false); // RA2: as above
		output.Close(); // RA2: as above
	}
	return(true); // RA2: as above
}

/// <summary>
/// Reads this pair of players' campaign back from coopsave.ini.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Load_Saved_Campaign removed; the claimed 1.001 body is Load 0x8e910 in src/ra2/coopcamp.cpp












































/// <summary>
/// Writes the campaign to coopsave.ini: the maps, the two players' houses and colors and the totals.
/// </summary>



// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Save_Campaign removed; the claimed 1.001 body is Save 0x8ee20 in src/ra2/coopcamp.cpp
























































/// <summary>
/// Starts the campaign at this index of CoopCamp.ini: each map's variant is drawn at random.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Load_Campaign removed; the claimed 1.001 body is Start 0x8f370 in src/ra2/coopcamp.cpp









































/// <summary>
/// Adds the scores of one map to the totals and makes that map the current one.
/// </summary>



// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Add_Score removed; the claimed 1.001 body is Set_Progress 0x8f510 in src/ra2/coopcamp.cpp

















/// <summary>
/// Sets up the campaign the host sent: the campaign, the variant of each map and the players' (encoded) names.
/// </summary>



// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Set_Campaign_Info removed; the claimed 1.001 body is Setup 0x8f5b0 in src/ra2/coopcamp.cpp








































/// <summary>
/// The name of a map of the campaign (the current one for -1).
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Get_Map_Name removed; the claimed 1.001 body is Get_Map 0x8f920 in src/ra2/coopcamp.cpp












/// <summary>
/// The house and color of the local player.
/// </summary>
// level-2 1.001: CoopCampaignClass::Get_First_Player_Settings has the same body as ?Get_Player1@CoopCampaignClass@@QAE_NPAH0@Z in src/ra2/coopcamp.cpp (claimed 0x8f970); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// The house and color of the partner.
/// </summary>
// level-2 1.001: CoopCampaignClass::Get_Second_Player_Settings has the same body as ?Get_Player2@CoopCampaignClass@@QAE_NPAH0@Z in src/ra2/coopcamp.cpp (claimed 0x8f9a0); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Whether coopsave.ini has a section for this pair of players.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Has_Saved_Campaign removed; the claimed 1.001 body is Is_Saved 0x8f9d0 in src/ra2/coopcamp.cpp

















/// <summary>
/// Whether the saved campaign of this pair of players has no name for the map it stands at; the name is put in the buffer.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Saved_Map_Is_Undefined removed; the claimed 1.001 body is Is_Finished 0x8fc50 in src/ra2/coopcamp.cpp






















/// <summary>
/// Sends the campaign (type, current map, totals, each map's variant and the players' names) to the partner with
/// the game options.
/// </summary>



// level-2 1.001: coop2: 1.006 twin CoopCampaignClass::Send_Campaign_Options removed; the claimed 1.001 body is Send 0x8ff30 in src/ra2/coopcamp.cpp





























/// <summary>
/// The index of the house type with this given name or ID, -2 for "&lt;random&gt;" and -1 when there is none.
/// </summary>
// level-2 1.001: coop2: 1.006 twin Find_Country_Index removed; the claimed 1.001 body is Coop_House_From_Name 0x90280 in src/ra2/coopcamp.cpp












/// <summary>
/// Reads CoopCamp.ini: for each campaign its title, difficulty name, maps with their variants and the
/// house names of the players and enemies.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampListClass::CoopCampListClass removed; the claimed 1.001 body is CoopCampaignListClass::CoopCampaignListClass 0x902f0 in src/ra2/coopcamp.cpp

















































































/// <summary>
/// The campaign at this index.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampListClass::Get_Record removed; the claimed 1.001 body is CoopCampaignListClass::Get_Campaign 0x90a30 in src/ra2/coopcamp.cpp









/// <summary>
/// How many campaigns there are; false when CoopCamp.ini could not be read.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampListClass::Get_Count removed; the claimed 1.001 body is CoopCampaignListClass::Get_Count 0x90a70 in src/ra2/coopcamp.cpp





/// <summary>
/// Frees the campaigns.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampListClass::~CoopCampListClass removed; the claimed 1.001 body is CoopCampaignListClass::~CoopCampaignListClass 0x90a80 in src/ra2/coopcamp.cpp























/// <summary>
/// Makes a copy of each campaign's title for a list box.
/// </summary>
// level-2 1.001: coop2: 1.006 twin CoopCampListClass::Copy_Names removed; the claimed 1.001 body is CoopCampaignListClass::Get_Names 0x90be0 in src/ra2/coopcamp.cpp











