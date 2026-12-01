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
**	RA2: the cooperative game mode of the multiplayer lobby: two players play the cooperative
**	campaigns of CoopCamp.ini together. TibSun has no such file; the code is the executable's
**	from 0x005A2610 (the static initializers of the geometry constants) to 0x005A6DD0.
*/
#define RA2_GEO_DROP (GEO_RECT_NONE | GEO_SIZE_CELL_DIAGONAL | GEO_LEPTONS_PER_PIXELS | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_ANGLE_90 | GEO_LEVEL_LEPTON_H | GEO_CELL_SLOPE_ANGLE | GEO_CELL_DIAG_TILT | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_NONE | GEO_COORD_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#include "geometry.h" // RA2: the geometry constants come before the rectangle of rect.h (the executable initializes them first)
#include "always.h" // RA2: the includes this file needs
#include "vector.h" // RA2: as above
#include "mpcoop.h" // RA2: as above
#include "ccini.h" // RA2: as above
#include "ccfile.h" // RA2: as above
#include "stringtable.h" // RA2: as above
#include "session.h" // RA2: as above
#include "globals.h" // RA2: as above
#include "houstype.h" // RA2: as above
#include "scenario.h" // RA2: as above
#include "gadget.h" // RA2: as above
#include "_rules.h" // RA2: as above
#include "rules.h" // RA2: as above
#include "mplayer.h" // RA2: as above
#include "mplayerscore.h" // RA2: as above
#include "mouse.h" // RA2: as above
#include "wonline.h" // RA2: as above
#include "ipxmgr.h" // RA2: as above
#include "_wsproto.h" // RA2: as above
#include "wsproto.h" // RA2: as above
#include "goptions.h" // RA2: as above
#include "_tooltip.h" // RA2: as above
#include "tooltip.h" // RA2: as above
#include "cctooltip.h" // RA2: as above
#include "ownertalk.h" // RA2: as above
#include "connect.h" // RA2: as above
#include "queue.h" // RA2: as above
#include "_map.h" // RA2: as above
#include "house.h" // RA2: as above
#include "netshare.h" // RA2: as above
#include "windlg.h" // RA2: as above
#include "dbgprint.h" // RA2: as above
#include <windows.h> // RA2: as above
#undef LoadString // RA2: as above
#include <stdio.h> // RA2: as above
#include <string.h> // RA2: as above
#include <stdlib.h> // RA2: as above
#include "rect.h" // RA2: as above


extern DynamicVectorClass<Cell> Build_Start_Waypoint_List(char); // RA2: 0x0065FFF0 (scenario.cpp), the starting cells of the scenario
extern int LobbyObserverSlot; // RA2: 0x007E6D90 (netdlg2.cpp), the lobby slot of the observer
void __fastcall Fill_Side_Combos(HWND dialog); // RA2: 0x004D16D0 (netdlg2.cpp)
int __fastcall Player_Side_Combo_ID(int player); // RA2: 0x004D1350 (netdlg2.cpp)
void __fastcall Select_Side_Combo(HWND dialog, int id, int side); // RA2: 0x004D1A90 (netshare.cpp)
void __fastcall Hide_Slot_Controls(HWND dialog, int first); // RA2: 0x005CB170 (netshare.cpp), hides the controls of the slots from the first one on
char * __fastcall Wide_To_Narrow(wchar_t const * text); // RA2: 0x006FA120 (a static buffer)
void __fastcall Set_Item_Text(HWND dialog, MultiplayerGameMode * mode); // RA2: 0x005C3450 (netshare.cpp)
void __fastcall Set_Skirmish_Dialog_Text(HWND dialog); // RA2: 0x005C34B0 (netshare.cpp)
int Get_Selected_Scenario_Row(void); // RA2: 0x005C67A0 (netshare.cpp), the highlighted row of the map list

const UINT CB_ADDITEM = 0x4C2; // RA2: WM_USER + 194, the game's own combo box message that adds an item (which the owner-drawn lists answer)
const UINT LB_ADDITEM = 0x4CD; // RA2: WM_USER + 205, the game's own list box message that adds an item (which the owner-drawn lists answer)
const int IDC_SCENARIO_LIST = 0x553; // RA2: the list of maps of the lobby dialog that the game opens first
const UINT ST_SETTEXT = 0x4B2; // RA2: WM_USER + 178, the game's own message that sets the text of an owner-drawn control
static int PlayerColors[8]; // RA2: 0x00A71118, the colors taken while the colors of the players are picked
extern int GameID; // RA2: 0x00B2A7FC, the game's number for the statistics (TXT_GAME_ID)
extern int GameProduct; // RA2: 0x00B2AB84, the product the statistics are sent for (set from g_GameSKU)
extern char PlayerNickname[]; // RA2: 0x00B2A6D8, the nickname of the local player, copied from g_NickName
extern int PlayerPings[8]; // RA2: 0x00B2A734, the ping of each player of the game
extern char Squad1Names[]; // RA2: 0x00B2A820, comma-separated names of the first fixed squad (session.cpp)
extern char Squad2Names[]; // RA2: 0x00B293D8, the second squad (session.cpp)
extern int g_GameSKU; // RA2: 0x007FD370 (wonline.cpp)
const int IDC_CAMPAIGN_DESCRIPTION = 0x72F; // RA2: the lobby's control that shows the description of the campaign



/// <summary>
/// Makes the mode: it reads CoopCamp.ini and makes a campaign object for every campaign in it.
/// </summary>
MPCooperative::MPCooperative(WideWstring const & title, WideWstring const & tooltip, Wstring const & inifile, Wstring const & mapfilter, bool aiallowed, int modeindex) : // RA2: 0x005A2960
	MultiplayerGameMode(title, tooltip, inifile, mapfilter, false, modeindex) // RA2: the computer players are never allowed
{
	Campaigns = new CoopCampaignListClass; // RA2: 0x00490510
	Campaign = NULL; // RA2: as above
	Field48 = 0; // RA2: as above
	CampaignIndex = 0; // RA2: as above
	ScoreScreen = NULL; // RA2: as above
	unknown_4 = false; // RA2: as above
	SavedCampaignChosen = false; // RA2: as above
	SaveListed = false; // RA2: as above
	LoadedRecord = 0; // RA2: as above
	PlayersChanged = true; // RA2: as above
	for (int j = CampaignStates.Count() - 1; j >= 0; j--) { // RA2: as above
		CoopCampaignClass * state = CampaignStates[j]; // RA2: as above
		if (state) { // RA2: as above
			delete state; // RA2: as above
		}
	}
	DynamicVectorClass<CoopCampaignClass *> * states = &CampaignStates; // RA2: the vector is reached through a pointer
	int max = states->Length(); // RA2: as above
	states->Clear(); // RA2: as above
	states->Resize(max, NULL); // RA2: as above
	int count; // RA2: as above
	Campaigns->Get_Count(&count); // RA2: as above
	for (int i = 0; i < count; i++) { // RA2: as above
		CoopCampaignClass * state = new CoopCampaignClass; // RA2: as above
		state->Start(i); // RA2: as above
		states->Add(state); // RA2: as above
	}
}



/// <summary>
/// Tells whether the campaign lets a player pick a house: the houses the campaign lists are the allowed ones, and the random and observer choices are when it lists more than one.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::IsCountryAllowed removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp


























/// <summary>
/// Reads the campaign objects again: one for every campaign of CoopCamp.ini.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::AssignTeams removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp





















/// <summary>
/// Finds the campaign whose first map is the selected scenario.
/// </summary>
int MPCooperative::Find_Campaign_Index(void) // RA2: 0x005A2E50
{
	if (Campaigns == NULL) { // RA2: as above
		return(-1); // RA2: as above
	}
	int found = -1; // RA2: as above
	for (int i = 0; i < Campaigns->Count; i++) { // RA2: as above
		CoopCampaignType * record; // RA2: as above
		Campaigns->Get_Campaign(i, &record); // RA2: as above
		for (int map = 0; map < 3; map++) { // RA2: as above
			if (Session.Options.ScenarioIndex != 0) { // RA2: as above
				if (strnicmp(Session.Scenarios[Session.Options.ScenarioIndex]->Get_Filename(), &record->Maps[map * _MAX_PATH], strlen(&record->Maps[map * _MAX_PATH])) == 0) { // RA2: as above
					found = i; // RA2: as above
				}
			}
		}
	}
	return(found); // RA2: as above
}

/// <summary>
/// Called when the lobby opens: tells the host there is no observer (O8), keeps or makes the campaign object and selects its campaign and first map.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_20 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp















































































/// <summary>
/// Marks the lobby's player section as changed.
/// </summary>
void MPCooperative::vt_entry_24(void) // RA2: 0x005A31F0
{
	PlayersChanged = true; // RA2: as above
}

/// <summary>
/// Makes the campaign object for the first campaign and returns the index of the scenario that is its first map.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::FirstValidMapIndex removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp























/// <summary>
/// Gives the campaign the names of the two players, then lets the base class check.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::CheckStartConditions removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp







/// <summary>
/// Picks the campaign (or the saved one) the host selected and gives it the players; a player whose house the campaign does not allow gets a random or the only allowed one.
/// </summary>
bool MPCooperative::AssignTeamsAtStart(void) // RA2: 0x005A3320
{
	if (Campaigns == NULL || Campaign == NULL) { // RA2: as above
		return(false); // RA2: as above
	}
	int count; // RA2: as above
	Campaigns->Get_Count(&count); // RA2: as above
	int selected = Get_Selected_Scenario_Row(); // RA2: as above
	if (selected >= count) { // RA2: as above
		if (Session.Players.Count() == 2) { // RA2: as above
			Campaign->Set_Players(Session.Players[0]->Name, Session.Players[1]->Name); // RA2: as above
		}
		if (!Campaign->Load()) { // RA2: as above
			return(false); // RA2: as above
		}
		SavedCampaignChosen = true; // RA2: as above
	} else if (WS_Top_Window_ID() == 0x6B) { // RA2: as above
		delete Campaign; // RA2: as above
		Campaign = CampaignStates[selected]; // RA2: as above
		CampaignStates[selected] = new CoopCampaignClass; // RA2: as above
		CampaignStates[selected]->Start(selected); // RA2: as above
		LoadedRecord = selected; // RA2: as above
		if (Session.Players.Count() == 2) { // RA2: as above
			Campaign->Set_Players(Session.Players[0]->Name, Session.Players[1]->Name); // RA2: as above
		}
	}
	CoopCampaignType * record; // RA2: as above
	Campaigns->Get_Campaign(CampaignIndex, &record); // RA2: as above
	if (record == NULL) { // RA2: as above
		return(false); // RA2: as above
	}
	int players = record->Players.Count(); // RA2: as above
	if (players == 0) { // RA2: as above
		return(false); // RA2: as above
	}
	Refresh_Player_Sides(GameoptWindow()); // RA2: as above
	for (int i = 0; i < Session.Players.Count(); i++) { // RA2: as above
		if (!IsCountryAllowed(Session.Players[i]->Get_Country())) { // RA2: as above
			if (players > 1) { // RA2: as above
				Session.Players[i]->Set_Country(-2); // RA2: as above
			} else { // RA2: as above
				int house = Coop_House_From_Name(record->Players[0]); // RA2: as above
				Session.Players[i]->Set_Country(house); // RA2: as above
			}
		}
	}
	return(true); // RA2: as above
}

/// <summary>
/// The house a player starts with: the only one the campaign lists, else random.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::DefaultCountry removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp















/// <summary>
/// Takes the campaign settings the host sent: the campaign, the choices of houses and colors, and the names of the players.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_48 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp


















/// <summary>
/// Adds the scores of the two players to the campaign's.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_4C removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp












/// <summary>
/// Fills a side combo box with the houses the campaign lets the players pick (and the random choice when there is more than one).
/// </summary>
void MPCooperative::Fill_House_Combo(HWND dialog, int id) // RA2: 0x005A3650
{
	int count = HouseTypes.Count(); // RA2: as above
	if (count != 0) { // RA2: as above
		HWND combo = GetDlgItem(dialog, id); // RA2: as above
		ShowWindow(combo, SW_HIDE); // RA2: as above
		SendMessageA(combo, CB_RESETCONTENT, 0, 0); // RA2: as above
		CoopCampaignType * record; // RA2: as above
		Campaigns->Get_Campaign(CampaignIndex, &record); // RA2: as above
		if (record != NULL) { // RA2: as above
			int players = record->Players.Count(); // RA2: as above
			if (players != 0) { // RA2: as above
				if (players > 1) { // RA2: as above
					wchar_t const * name = StringTable::LoadString("GUI:Random", NULL, "C:\\RA2\\MPCoop.cpp", 0x225); // RA2: as above
					LRESULT index = SendMessageA(combo, CB_ADDITEM, 0, (LPARAM)name); // RA2: as above
					SendMessageA(combo, CB_SETITEMDATA, index, -2); // RA2: as above
				}
				for (int i = 0; i < players; i++) { // RA2: as above
					int house = Coop_House_From_Name(record->Players[i]); // RA2: as above
					if (house >= 0 && house < count) { // RA2: as above
						wchar_t const * name = HouseTypes[house]->UIName; // RA2: as above
						LRESULT index = SendMessageA(combo, CB_ADDITEM, 0, (LPARAM)name); // RA2: as above
						SendMessageA(combo, CB_SETITEMDATA, index, house); // RA2: as above
					}
				}
				SendMessageA(combo, CB_SETCURSEL, 0, 0); // RA2: as above
				ShowWindow(combo, SW_SHOW); // RA2: as above
			}
		}
	}
}

/// <summary>
/// Fills the side combo boxes of the player slots with the campaign's houses and selects the only house, or the random choice; hides the slots that are not used and shows the campaign's description.
/// </summary>
// level-2 1.001: twin of 0x1a0490 (claimed in src/ra2/MPCoop.cpp as Refresh_Player_Sides; twins1)






































/// <summary>
/// Sends the campaign's options to the other player: the selected campaign is taken from the campaign object and the player section is filled again when it changed.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_50 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp













/// <summary>
/// Sets the colors of the eight slots to random (-2) and then the colors the players of the session chose.
/// </summary>
// level-2 1.001: LINK MPCooperative::Fill_Player_Colors is defined out of line once, as ?Init_Coop_Player_Colors@@YIXXZ in src/ra2/MPCoop.cpp (claimed 0x1a0650); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void MPCooperative::Fill_Player_Colors(void) // RA2: 0x005A3920; the executable expands it in vt_entry_54 and keeps this copy
{
	int i; // RA2: as above
	for (i = 0; i < 8; i++) { // RA2: as above
		PlayerColors[i] = -2; // RA2: as above
	}
	int count = Session.Players.Count(); // RA2: as above
	for (i = 0; i < count; i++) { // RA2: as above
		PlayerColors[i] = Session.Players[i]->Get_Color_Or_Random(); // RA2: as above
	}
}

/// <summary>
/// Chooses the houses and colors of the players and of the computer players for every map of the campaign and sends them to the other player as the game option C1.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_54 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp


















































/// <summary>
/// Takes the game option C1 the host sent: the number of maps and the house and color of every slot for each of them.
/// </summary>
/// <param name="kind">The digit after the C of the option.</param>
/// <param name="text">The rest of the option, split at the commas.</param>
void MPCooperative::vt_entry_64(unsigned kind, char * text) // RA2: 0x005A3CA0
{
	if (kind == 1) { // RA2: as above
		int rounds = atol(strtok(text, ",")); // RA2: as above
		int i; // RA2: as above
		for (i = 0; i < 8; i++) { // RA2: as above
			int capacity = HouseChoices[i].Length(); // RA2: as above
			HouseChoices[i].Clear(); // RA2: as above
			HouseChoices[i].Resize(capacity); // RA2: as above
			capacity = ColorChoices[i].Length(); // RA2: as above
			ColorChoices[i].Clear(); // RA2: as above
			ColorChoices[i].Resize(capacity); // RA2: as above
		}
		for (int round = 0; round < rounds; round++) { // RA2: as above
			for (i = 0; i < 8; i++) { // RA2: as above
				char * token = strtok(NULL, ","); // RA2: as above
				if (token != NULL) { // RA2: as above
					HouseChoices[i].Add(atol(token)); // RA2: as above
				} else { // RA2: as above
					HouseChoices[i].Add(-1); // RA2: as above
				}
				token = strtok(NULL, ","); // RA2: as above
				if (token != NULL) { // RA2: as above
					ColorChoices[i].Add(atol(token)); // RA2: as above
				} else { // RA2: as above
					ColorChoices[i].Add(-1); // RA2: as above
				}
			}
		}
	}
}

/// <summary>
/// Shows the description of the selected campaign in the lobby.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::UnfixAlliances removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp

















/// <summary>
/// The teams of the dropdown are the base class's.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::PopulateTeamDropdownForPlayer removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp




/// <summary>
/// Picks the starting cell of a house and marks it taken: the first house gets a random cell, the second the free cell nearest to the first, and every other the free cell farthest from the taken ones.
/// </summary>
/// <param name="result">Where the cell is returned.</param>
/// <param name="house">The index of the house.</param>
/// <param name="coords">The starting cells.</param>
/// <param name="satisfied">One flag per starting cell: taken or not.</param>
Cell * MPCooperative::AssignStartingPositionsToHouse(Cell * result, int house, DynamicVectorClass<Cell> * coords, unsigned char * satisfied) // RA2: 0x005A3F90
{
	int count = 0; // RA2: as above
	int i; // RA2: as above
	for (i = 0; i < coords->Count(); i++) { // RA2: as above
		if (satisfied[i]) { // RA2: as above
			count++; // RA2: as above
		}
	}
	int index; // RA2: as above
	if (count == 0) { // RA2: as above
		index = Scen->RandomNumber(0, coords->Count() - 1); // RA2: as above
		satisfied[index] = true; // RA2: as above
		*result = (*coords)[index];
		return(result); // RA2: as above
	} else { // RA2: as above
		int nearest = -1; // RA2: as above
		int nearest_index = -1; // RA2: as above
		if (count == 1) { // RA2: as above
			for (i = 0; i < coords->Count(); i++) { // RA2: as above
				if (!satisfied[i]) { // RA2: as above
					int sum = 0; // RA2: as above
					for (int j = 0; j < coords->Count(); j++) { // RA2: as above
						if (satisfied[j]) { // RA2: as above
							sum += (*coords)[i].Distance_To((*coords)[j]); // RA2: as above
						}
					}
					if (sum < nearest || nearest < 0) { // RA2: as above
						nearest = sum; // RA2: as above
						nearest_index = i; // RA2: as above
					}
				}
			}
			satisfied[nearest_index] = true; // RA2: as above
			*result = (*coords)[nearest_index];
			return(result); // RA2: as above
		} else { // RA2: as above
			int farthest = -1; // RA2: as above
			int farthest_index = -1; // RA2: as above
			for (i = 0; i < coords->Count(); i++) { // RA2: as above
				if (!satisfied[i]) { // RA2: as above
					int sum = 0; // RA2: as above
					for (int j = 0; j < coords->Count(); j++) { // RA2: as above
						if (satisfied[j]) { // RA2: as above
							sum += (*coords)[i].Distance_To((*coords)[j]); // RA2: as above
						}
					}
					if (sum > farthest) { // RA2: as above
						farthest = sum; // RA2: as above
						farthest_index = i; // RA2: as above
					}
				}
			}
			index = farthest_index; // RA2: as above
		}
	}
	satisfied[index] = true; // RA2: as above
	*result = (*coords)[index];
	return(result); // RA2: as above
}

/// <summary>
/// Gives every house that takes part a starting cell, which becomes the center of its base.
/// </summary>
bool MPCooperative::StartingPositionsToHouseBaseCells(char unused) // RA2: 0x005A4170
{
	DynamicVectorClass<Cell> cells = Build_Start_Waypoint_List(unused); // RA2: as above
	unsigned char taken[16]; // RA2: as above
	memset(taken, 0, sizeof(taken)); // RA2: as above
	for (int i = 0; i < Houses.Count(); i++) { // RA2: as above
		HouseClass * house = Houses[i]; // RA2: as above
		if (!house->Class->IsMultiplayPassive) { // RA2: as above
			DebugString("Assigning Starting Points for house %d (%s)\n", i, house->Class->Name()); // RA2: as above
			Cell cell; // RA2: as above
			Cell chosen = *AssignStartingPositionsToHouse(&cell, i, &cells, taken); // RA2: as above
			house->Center = Coord(chosen); // RA2: as above
		}
	}
	return(true); // RA2: as above
}

/// <summary>
/// Sets up the computer players of the selected map: all the slots from the third on that the map has players for, with the difficulty the campaign names.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_58 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp








































/// <summary>
/// Makes allies of all the human houses.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_70 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp
























/// <summary>
/// Picks a random house of the ones the campaign lists for the players.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::RandomHumanCountryIndex removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp




















/// <summary>
/// Picks a random house of the ones the campaign lists for the computer players.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::RandomAICountryIndex removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp




















/// <summary>
/// The start of the game is the base class's.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::OnGameStart removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp




/// <summary>
/// The mode never allows computer players (it sets up its own).
/// </summary>
bool MPCooperative::IsAIAllowed(void) // RA2: 0x005A46B0
{
	return(false); // RA2: as above
}

/// <summary>
/// Called when a map is over: when a human player is still alive the campaign goes on to its next map and is saved; the players and the settings of the lobby are kept so that the lobby can be made again.
/// </summary>
/// <param name="player_wins">Whether the local player won.</param>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_88 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp














































































/// <summary>
/// Shows the lobby's list of campaigns and the campaign object of the two players. The map list holds one row for each campaign, and one for the saved campaign when there is one.
/// </summary>
/// <param name="list">The map list box.</param>
/// <param name="maps">The scenarios the list is made of.</param>
/// <param name="map">The selected scenario.</param>
void MPCooperative::DrawTeamDropdown(HWND list, DynamicVectorClass<MultiMission const *> * maps, MultiMission const * map) // RA2: 0x005A4B70
{
	unknown_4 = true; // RA2: as above
	if (ScoreScreen == NULL) { // RA2: as above
		ScoreScreen = new CampaignScoreClass; // RA2: as above
	}
	SendMessageA(list, LB_RESETCONTENT, 0, 0); // RA2: as above
	SaveListed = false; // RA2: as above
	if (Campaign == NULL) { // RA2: as above
		if (Session.Players.Count() == 2) { // RA2: as above
			Campaign = new CoopCampaignClass(Session.Players[0]->Name, Session.Players[1]->Name); // RA2: as above
		}
	} else if (Session.Players.Count() != 2) { // RA2: as above
		Campaign->Set_Players(L"", L""); // RA2: as above
	}
	if (CampaignStates.Count() == 0) { // RA2: as above
		int records; // RA2: as above
		Campaigns->Get_Count(&records); // RA2: as above
		for (int r = 0; r < records; r++) { // RA2: as above
			CoopCampaignClass * state = new CoopCampaignClass; // RA2: as above
			state->Start(r); // RA2: as above
			CampaignStates.Add(state); // RA2: as above
		}
	}
	DynamicVectorClass<wchar_t *> names; // RA2: as above
	Campaigns->Get_Names(names); // RA2: as above
	int count = names.Length(); // RA2: as above
	int i; // RA2: as above
	for (i = 0; i < count; i++) { // RA2: as above
		if (names[i] != NULL) { // RA2: as above
			char * mapname; // RA2: as above
			CampaignStates[i]->Get_Map(&mapname, -1); // RA2: as above
			int map_count = maps->Count(); // RA2: as above
			char name[260]; // RA2: as above
			MultiMission const * found = NULL; // RA2: as above
			sprintf(name, "%s.MAP", mapname); // RA2: as above
			for (int k = 0; k < map_count; k++) { // RA2: as above
				if (found != NULL) { // RA2: as above
					break; // RA2: as above
				}
				char const * scenario = (*maps)[k]->Get_Filename(); // RA2: as above
				if (stricmp(scenario, name) == 0) { // RA2: as above
					found = (*maps)[k]; // RA2: as above
				}
			}
			if (found != NULL) { // RA2: as above
				wchar_t text[260]; // RA2: as above
				swprintf(text, L"%d. %s", i + 1, names[i]); // RA2: as above
				SendMessageA(list, LB_ADDITEM, 0, (LPARAM)text); // RA2: as above
				SendMessageA(list, LB_SETITEMDATA, i, (LPARAM)found); // RA2: as above
			} else { // RA2: as above
				DebugString("@@@@ Could not find %s for %s\n", name, names[i]); // RA2: as above
			}
			delete names[i]; // RA2: as above
		}
	}
	if (Campaign != NULL && Campaign->Is_Saved() && !SaveListed) { // RA2: as above
		char name[260]; // RA2: as above
		Campaign->Is_Finished(name); // RA2: as above
		strcat(name, ".MAP"); // RA2: as above
		int map_count = maps->Count(); // RA2: as above
		MultiMission const * found = NULL; // RA2: as above
		for (int k = 0; k < map_count; k++) { // RA2: as above
			if (found != NULL) { // RA2: as above
				break; // RA2: as above
			}
			char const * scenario = (*maps)[k]->Get_Filename(); // RA2: as above
			if (stricmp(scenario, name) == 0) { // RA2: as above
				found = (*maps)[k]; // RA2: as above
			}
		}
		if (found != NULL) { // RA2: as above
			SendMessageA(list, LB_ADDITEM, 0, (LPARAM)StringTable::LoadString("TXT_COOP_USE_SAVE", NULL, "C:\\RA2\\MPCoop.cpp", 0x501)); // RA2: as above; level-2 1.001: line 0x501 (1.006: 0x528)
			SendMessageA(list, LB_SETITEMDATA, i, (LPARAM)found); // RA2: as above
			SaveListed = true; // RA2: as above
		}
	}
	SendMessageA(list, LB_SETCURSEL, 0, 0); // RA2: as above
}

/// <summary>
/// Makes the campaign object again: the first campaign, named after the two players when there are two.
/// </summary>
bool MPCooperative::Recreate_Campaign(void) // RA2: 0x005A4F20
{
	if (Campaign != NULL) { // RA2: as above
		delete Campaign; // RA2: as above
	}
	Campaign = NULL; // RA2: as above
	Campaign = new CoopCampaignClass; // RA2: as above
	Campaign->Start(0); // RA2: as above
	if (Session.Players.Count() == 2) { // RA2: as above
		Campaign->Set_Players(Session.Players[0]->Name, Session.Players[1]->Name); // RA2: as above
	}
	return((Campaign != NULL) ? true : false); // RA2: as above
}

/// <summary>
/// Leaves the lobby: hides the description of the campaign and puts every player on his own team.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_84 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp















/// <summary>
/// Called when the lobby is left or entered again: in the map dialog it takes the row of the saved campaign off the list; in the lobby it loads the campaign again when the saved one was chosen, selects its map, and sends the options.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_78 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp























































/// <summary>
/// Makes the campaign object when there is none and, when the saved campaign is there, offers it: as a row in the list of maps, or as a lobby message.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_7C removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp












































/// <summary>
/// Returns 2 (the base class returns -1).
/// </summary>
int MPCooperative::vt_entry_80(void) // RA2: 0x005A5340
{
	return(2); // RA2: as above
}

/// <summary>
/// Shows the score screen of the map that was played and returns whether the players are done with it.
/// </summary>
bool MPCooperative::vt_entry_90(void) // RA2: 0x005A5350
{
	if (ScoreScreen == NULL) { // RA2: as above
		ScoreScreen = new CampaignScoreClass; // RA2: as above
	}
	if (Campaign == NULL) { // RA2: as above
		return(false); // RA2: as above
	}
	if (Campaigns == NULL) { // RA2: as above
		return(false); // RA2: as above
	}
	DynamicVectorClass<MPlayerScoreType *> scores; // RA2: as above
	int time; // RA2: as above
	Campaign->Get_Scores(scores, &time); // RA2: as above
	CoopCampaignType * record = NULL; // RA2: as above
	int type; // RA2: as above
	if (!Campaign->Get_Campaign_Type(&type)) { // RA2: as above
		type = -1; // RA2: as above
	} else { // RA2: as above
		Campaigns->Get_Campaign(type, &record); // RA2: as above
	}
	int difficulty = -1; // RA2: as above
	if (type == 0 || type == 1) { // RA2: as above
		difficulty = 0; // RA2: as above
	} else if (type == 2 || type == 3) { // RA2: as above
		difficulty = 1; // RA2: as above
	} else if (type == 4) { // RA2: as above
		difficulty = 2; // RA2: as above
	}
	int count; // RA2: as above
	Campaign->Get_Map_Count(&count); // RA2: as above
	int current; // RA2: as above
	Campaign->Get_Current_Map(&current); // RA2: as above
	if (record != NULL) { // RA2: as above
		ScoreScreen->Presentation(scores, Scen->ElapsedTimer(), current < count, difficulty, record->Name); // RA2: as above
	} else { // RA2: as above
		ScoreScreen->Presentation(scores, Scen->ElapsedTimer(), current < count, difficulty, L""); // RA2: as above
	}
	while (scores.Count() != 0) { // RA2: as above
		if (scores[0] != NULL) { // RA2: as above
			delete scores[0]; // RA2: as above
		}
		scores[0] = NULL; // RA2: as above
		scores.Delete_Index(0); // RA2: as above
	}
	bool result = CampaignScoreDone; // RA2: as above
	CampaignScoreDone = false; // RA2: as above
	return(result); // RA2: as above
}

/// <summary>
/// Shows the score screen of the whole campaign when the last map has been played.
/// </summary>
/// <param name="show">Whether the screen is shown.</param>
void MPCooperative::vt_entry_8C(bool show) // RA2: 0x005A5570
{
	if (Campaign != NULL) { // RA2: as above
		int count; // RA2: as above
		Campaign->Get_Map_Count(&count); // RA2: as above
		int current; // RA2: as above
		Campaign->Get_Current_Map(&current); // RA2: as above
		if (show && current >= count) { // RA2: as above
			CampaignEndScoreClass * score = new CampaignEndScoreClass; // RA2: as above
			if (score != NULL) { // RA2: as above
				DynamicVectorClass<MPlayerScoreType *> scores; // RA2: as above
				int time; // RA2: as above
				Campaign->Get_Scores(scores, &time); // RA2: as above
				CoopCampaignType * record = NULL; // RA2: as above
				int type; // RA2: as above
				if (!Campaign->Get_Campaign_Type(&type)) { // RA2: as above
					type = -1; // RA2: as above
				} else { // RA2: as above
					Campaigns->Get_Campaign(type, &record); // RA2: as above
				}
				int difficulty = -1; // RA2: as above
				if (type == 0 || type == 1) { // RA2: as above
					difficulty = 0; // RA2: as above
				} else if (type == 2 || type == 3) { // RA2: as above
					difficulty = 1; // RA2: as above
				} else if (type == 4) { // RA2: as above
					difficulty = 2; // RA2: as above
				}
				score->Presentation(scores, time, difficulty, type + 1, record->Name); // RA2: as above
				delete score; // RA2: as above
				while (scores.Count() != 0) { // RA2: as above
					if (scores[0] != NULL) { // RA2: as above
						delete scores[0]; // RA2: as above
					}
					scores[0] = NULL; // RA2: as above
					scores.Delete_Index(0); // RA2: as above
				}
			}
		}
	}
}

/// <summary>
/// Called when the lobby is made again after a map: puts the players and the settings of the lobby back that vt_entry_88 saved, sets up the next map of the campaign and its computer players, and sets the timing of the game; closes the connections.
/// </summary>
void MPCooperative::vt_entry_94(void) // RA2: 0x005A5720
{
	NetNumType net; // RA2: as above
	NetNodeType node; // RA2: as above
	char * map; // RA2: as above
	Campaign->Get_Map(&map, -1); // RA2: as above
	char name[260]; // RA2: as above
	sprintf(name, "%s.MAP", map); // RA2: as above
	strcpy(Scen->NextScenarioName, name); // RA2: as above
	Scen->Campaign = CAMPAIGN_NONE; // RA2: as above
	Scen->IsSkipScore = true; // RA2: as above
	int count = Session.Scenarios.Count(); // RA2: as above
	sprintf(name, "%s.MAP", map); // RA2: as above
	for (int i = 0; i < count; i++) { // RA2: as above
		if (strncmp(name, Session.Scenarios[i]->Get_Filename(), _MAX_PATH) == 0) { // RA2: as above
			Session.Options.ScenarioIndex = i; // RA2: as above
			break; // RA2: as above
		}
	}
	GameID = 0; // RA2: as above
	GameProduct = g_GameSKU; // RA2: as above
	WestwoodOnline_Tournament = 0; // RA2: as above
	strcpy(PlayerNickname, g_NickName.get()); // RA2: as above
	wcscpy(Session.GameName, HostName); // RA2: as above
	Clear_Vector(&Session.Players); // RA2: as above
	Session.NumPlayers = 0; // RA2: as above
	for (int p = 0; p < SavedPlayers.Count(); p++) { // RA2: as above
		NodeNameType * entry = new NodeNameType; // RA2: as above
		wcscpy(entry->Name, SavedPlayers[p]->Name); // RA2: as above
		entry->Slot.Clan = SavedPlayers[p]->Slot.Clan; // RA2: as above
		entry->Slot.Country = SavedPlayers[p]->Slot.Country; // RA2: as above
		entry->Slot.ColorIdx = SavedPlayers[p]->Slot.ColorIdx; // RA2: as above
		entry->Slot.HouseIndex = SavedPlayers[p]->Slot.HouseIndex; // RA2: as above
		strcpy(entry->Player.Serial, SavedPlayers[p]->Player.Serial); // RA2: as above
		entry->Slot.InitialCountry = SavedPlayers[p]->Slot.InitialCountry; // RA2: as above
		entry->Slot.InitialColor = SavedPlayers[p]->Slot.InitialColor; // RA2: as above
		entry->Slot.SpectatorFlag = SavedPlayers[p]->Slot.SpectatorFlag; // RA2: as above
		entry->Slot.Time = SavedPlayers[p]->Slot.Time; // RA2: as above
		entry->Slot.Unknown77 = SavedPlayers[p]->Slot.Unknown77; // RA2: as above
		entry->Slot.Clan = SavedPlayers[p]->Slot.Clan; // RA2: as above
		entry->Address = SavedPlayers[p]->Address; // RA2: as above
		Session.Players.Add(entry); // RA2: as above
		Session.NumPlayers++; // RA2: as above
	}
	int computers = Session.Scenarios[Session.Options.ScenarioIndex]->MaxPlayers - 2; // RA2: as above
	if (computers > 0) { // RA2: as above
		Session.Options.AIPlayers = computers; // RA2: as above
		int used = 0; // RA2: as above
		CoopCampaignType * record; // RA2: as above
		Campaigns->Get_Campaign(CampaignIndex, &record); // RA2: as above
		int current; // RA2: as above
		Campaign->Get_Current_Map(&current); // RA2: as above
		for (int slot = 2; slot < 8; slot++) { // RA2: as above
			if (used < computers) { // RA2: as above
				if (strcmp(record->AI, "Normal") == 0) { // RA2: as above
					Session.Options.AISlots.Difficulties[slot] = 1; // RA2: as above
				} else if (strcmp(record->AI, "Hard") == 0) { // RA2: as above
					Session.Options.AISlots.Difficulties[slot] = 0; // RA2: as above
				} else { // RA2: as above
					Session.Options.AISlots.Difficulties[slot] = 2; // RA2: as above
				}
				Session.Options.AISlots.Countries[slot] = HouseChoices[slot][current]; // RA2: as above
				Session.Options.AISlots.Colors[slot] = ColorChoices[slot][current]; // RA2: as above
				used++; // RA2: as above
			} else { // RA2: as above
				Session.Options.AISlots.Countries[slot] = -1; // RA2: as above
				Session.Options.AISlots.Colors[slot] = -1; // RA2: as above
			}
		}
	}
	Session.HostAddress = Session.Players[LocalPlayer]->Address; // RA2: as above
	wcscpy(Session.MasterPlayerName, Session.Players[LocalPlayer]->Name); // RA2: as above
	Session.MasterPlayerID = -1; // RA2: as above
	Session.House = (HousesType)SavedField74; // RA2: as above
	PacketTransport->Clear_Broadcast_Addresses(); // RA2: as above
	char address[32] = "xxx.xxx.xxx.xxx"; // RA2: as above
	for (int n = 1; n < Session.Players.Count(); n++) { // RA2: as above
		Session.Players[n]->Address.Get_Address(net, node); // level-2 1.001: the two-argument form (no port)
		PacketTransport->Set_Broadcast_Address(address); // level-2 1.001: address only
	}
	// level-2 1.001: no Session.SlotAddresses to restore (1.006: memcpy(Session.SlotAddresses, Addresses, ...))
	// level-2 1.001: the WOL player states, port bases, ports and master player are not restored (absent in 1.001)
	::Seed = Seed; // RA2: as above
	BuildLevel = TechLevel; // RA2: as above
	Session.Options.UnitCount = UnitCount; // RA2: as above
	Session.Options.Credits = Credits; // RA2: as above
	Session.Options.FogOfWar = FogOfWar; // RA2: as above
	Session.Options.BridgeDestruction = BridgeDestruction; // RA2: as above
	Session.Options.Goodies = Goodies; // RA2: as above
	Session.Options.MCVRedeploy = MCVRedeploy; // RA2: as above
	Session.Options.AlliesAllowed = AlliesAllowed; // RA2: as above
	Session.Options.HarvTruce = HarvTruce; // RA2: as above
	Session.Options.Bases = Bases; // RA2: as above
	Session.Options.CTF = CTF; // RA2: as above
	Session.Options.AIDifficulty = (DiffType)AIDifficulty; // RA2: as above
	Session.Options.ShortGame = ShortGame; // RA2: as above
	Session.Options.SWAllowed = SWAllowed; // RA2: as above
	Session.Options.BuildOffAlly = BuildOffAlly; // RA2: as above
	Session.Options.CrapEngineers = CrapEngineers; // RA2: as above
	Session.Options.GameSpeed = GameSpeed; // RA2: as above
	Set_Scenario_Info_From_Index(Session.Options.ScenarioIndex); // RA2: as above
	Options.GameSpeed = Session.Options.GameSpeed; // RA2: as above
	Scen->Scenario = Session.Options.ScenarioIndex; // RA2: as above
	switch (Session.Options.GameSpeed) { // RA2: as above
		case 0: // RA2: as above
			Session.MaxAhead = 40; // RA2: as above
			Session.PrecalcDesiredFrameRate = 60; // RA2: as above
			Session.FrameSendRate = 10; // RA2: as above
			break; // RA2: as above
		case 1: // RA2: as above
			Session.MaxAhead = 40; // RA2: as above
			Session.PrecalcDesiredFrameRate = 45; // RA2: as above
			Session.FrameSendRate = 10; // RA2: as above
			break; // RA2: as above
		case 2: // RA2: as above
			Session.MaxAhead = 30; // RA2: as above
			Session.PrecalcDesiredFrameRate = 30; // RA2: as above
			break; // RA2: as above
		case 3: // RA2: as above
			Session.MaxAhead = 20; // RA2: as above
			Session.PrecalcDesiredFrameRate = 20; // RA2: as above
			break; // RA2: as above
		case 4: // RA2: as above
			Session.MaxAhead = 20; // RA2: as above
			Session.PrecalcDesiredFrameRate = 15; // RA2: as above
			break; // RA2: as above
		case 5: // RA2: as above
			Session.MaxAhead = 20; // RA2: as above
			Session.PrecalcDesiredFrameRate = 12; // RA2: as above
			break; // RA2: as above
		default: // RA2: as above
			Session.MaxAhead = 10; // RA2: as above
			Session.PrecalcDesiredFrameRate = 10; // RA2: as above
			break; // RA2: as above
	}
	Session.PrecalcMaxAhead = 0; // RA2: as above
	if (!unknown_4) { // RA2: as above
		Session.PrecalcDesiredFrameRate = 0; // RA2: as above
	}
	int ping = 0; // RA2: as above
	for (int k = 0; k < Session.Players.Count(); k++) { // RA2: as above
		if (PlayerPings[k] > ping) { // RA2: as above
			ping = PlayerPings[k]; // RA2: as above
		}
	}
	Session.LatencyFudge = 1; // RA2: as above
	if (ping == 0 || ping == 1000) { // RA2: as above
		Session.PrecalcDesiredFrameRate = 0; // RA2: as above
		DebugString("Ping times not available\n"); // RA2: as above
	} else { // RA2: as above
		DebugString("Max ping is %d ms\n", ping); // RA2: as above
		if (ping > 1000) { // RA2: as above
			Session.LatencyFudge = 2; // RA2: as above
		} else if (ping < 600) { // RA2: as above
			Session.LatencyFudge = 1; // RA2: as above
		}
		int retry = ping * 60 / 1000; // RA2: as above
		retry += retry * 120 / 100; // RA2: as above
		Ipx.Set_Timing(retry, -1, retry * 8, true); // RA2: as above
		if (unknown_4) { // RA2: as above
			Ipx.Set_Lobby_Timing(5, -1, 120); // RA2: as above
			if (unknown_4) { // RA2: as above
				switch (Session.LatencyFudge) { // RA2: as above
					case 0: // RA2: as above
					case 1: // RA2: as above
						Session.PrecalcMaxAhead = Session.MaxAhead; // RA2: as above
						break; // RA2: as above
					case 2: // RA2: as above
						Session.PrecalcMaxAhead = Session.MaxAhead / 2 + Session.MaxAhead; // RA2: as above
						break; // RA2: as above
					case 3: // RA2: as above
						Session.PrecalcMaxAhead = Session.MaxAhead * 2; // RA2: as above
						break; // RA2: as above
				}
				Session.PrecalcMaxAhead = (unsigned int)Session.PrecalcMaxAhead / 10 * 10; // RA2: an unsigned division
			}
		}
	}
	Session.MaxMaxAhead = Session.MaxAhead; // RA2: as above
	memset(Session.ConnectionStats, 0, sizeof(Session.ConnectionStats)); // RA2: as above
	Squad1Names[0] = '\0'; // RA2: as above
	Options.GameSpeed = Session.Options.GameSpeed; // RA2: as above
	Squad2Names[0] = '\0'; // RA2: as above
	PregameSetup(); // RA2: as above
	DoList.Init(); // RA2: as above
	OutList.Init(); // RA2: as above
	ToolTips->Activate(false); // RA2: as above
	DebugString("@@@@ Before destroying connections players.count() = %d\n", Session.Players.Count()); // RA2: as above
	while (Ipx.Num_Connections()) { // RA2: as above
		Ipx.Delete_Connection(Ipx.Connection_ID(0)); // RA2: as above
	}
	if (Session.ViaPacketRouter) { // RA2: as above
		if (Ipx.LobbyChannel) { // RA2: as above
			OwnerTalk.Send_Shutdown(); // RA2: as above
		}
		Session.ViaPacketRouter = false; // RA2: as above
	}
	DebugString("@@@@ After destroying connections players.count() = %d\n", Session.Players.Count()); // RA2: as above
}

/// <summary>
/// Makes the lobby's players again from the saved ones: every saved player whose name is a house of the game is given the house's index.
/// </summary>
// level-2 1.001: mpcoop1: 1.006 twin MPCooperative::vt_entry_98 removed; the claimed 1.001 body is in src/ra2/MPCoop.cpp
































/// <summary>
/// Sets the result to zero and tells whether there is a campaign.
/// </summary>
bool MPCooperative::vt_entry_9C(DynamicVectorClass<int> list, int * result) // RA2: 0x005A6230
{
	*result = 0;
	if (Campaign != NULL) { // RA2: as above
		return(true); // RA2: as above
	}
	return(false); // RA2: as above
}

/// <summary>
/// Always true.
/// </summary>
bool MPCooperative::vt_entry_04(void) // RA2: 0x005A6280
{
	return(true); // RA2: as above
}

/// <summary>
/// Always true.
/// </summary>
bool MPCooperative::vt_entry_08(void) // RA2: 0x005A6290
{
	return(true); // RA2: as above
}

// level-2 1.001: no vt_entry_A0 (the 1.006 observer slot 40; the 1.001 vtable 0x791764 has 44 slots and slot 40 is CreateMPTeams)
// 1.006: bool MPCooperative::vt_entry_A0(void) { return(false); } // RA2: 0x005A62A0
