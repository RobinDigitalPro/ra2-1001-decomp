/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 * Copyright 2026 ra2-decomp contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/
#pragma once

#include "always.h"
#include "ccini.h"
#include "vector.h"

struct MPlayerScoreType; // RA2: RTTI .?AV?$DynamicVectorClass@PAUMPlayerScoreType@@@@

// level-2 1.001: coop2: one declaration of the claimed 1.001 classes of src/game/coopcamp.cpp (the writer half: Load / Save /
// Setup / Set_Progress / Start ...), with the claimed member names. The 1.006 names of this header were CoopCampEntry,
// CoopCampListClass (Get_Record / Get_Count const / Copy_Names), Set_Names, Get_Player_Scores, Load_Saved_Campaign,
// Save_Campaign, Load_Campaign, Add_Score, Set_Campaign_Info, Get_Map_Name, Get_First / Second_Player_Settings,
// Has_Saved_Campaign, Saved_Map_Is_Undefined, Send_Campaign_Options and Find_Country_Index; their same-address twin bodies
// in src/m85/src/coopcamp.cpp are removed. Layouts checked with an offsetof probe (0x44 / 0x5C / 0x70 on both sides).

/*
**	RA2: one cooperative campaign as CoopCamp.ini lists it: its title, how many maps it has, the
**	three variants of each map (260 characters each), the players' and the enemies' house
**	names per map, and the difficulty name of the computer players.
*/
struct CoopCampaignType
{
	int ID; // RA2: +0x00, the entry's position in the Campaigns section
	wchar_t * Name; // RA2: +0x04, the campaign's title from the string table
	signed char MapCount; // RA2: +0x08, NumberOfCampaignMaps
	char Pad9[3];
	char * Maps; // RA2: +0x0C, MapCount records of three 260 character map names
	DynamicVectorClass<char *> Players; // RA2: +0x10, the CampaignPlayer<n> house names
	DynamicVectorClass<char *> Enemies; // RA2: +0x28, the CampaignEnemy<n> house names
	char * AI; // RA2: +0x40, CampaignAI
};

/*
**	RA2: the list of cooperative campaigns, read from CoopCamp.ini when the object is made.
*/
class CoopCampaignListClass
{
	public:
		CoopCampaignListClass(void); // 1.001: 0x4902F0
		~CoopCampaignListClass(void); // 1.001: 0x490A80
		bool Get_Campaign(int index, CoopCampaignType * * campaign); // 1.001: 0x490A30
		bool Get_Count(int * count); // 1.001: 0x490A70
		bool Get_Names(VectorClass<wchar_t *> & names); // 1.001: 0x490BE0, a copy of each campaign's title

		CCINIClass INI; // RA2: +0x00, CoopCamp.ini
		CoopCampaignType * Campaigns; // RA2: +0x50
		int Count; // RA2: +0x54
		bool IsLoaded; // RA2: +0x58, false when CoopCamp.ini could not be read
};

/*
**	RA2: one of the two players of a cooperative campaign.
*/
struct CoopPlayerType
{
	char Name[20]; // RA2: +0x00, the player's name (narrow)
	int House; // RA2: +0x14, -2 until set
	int Color; // RA2: +0x18, -2 until set
};

/*
**	RA2: the state of a two player cooperative campaign: which campaign, which map of it comes
**	next, the maps each of the two players drew from the three variants, and the scores added
**	up over the maps played. It is saved in coopsave.ini under a section named after the two
**	player names.
*/
class CoopCampaignClass
{
	public:
		CoopCampaignClass(void); // 1.001: 0x48DE20
		CoopCampaignClass(wchar_t const * name1, wchar_t const * name2); // 1.001: 0x48DE70
		~CoopCampaignClass(void); // 1.001: 0x48DF30

		void Set_Players(wchar_t const * name1, wchar_t const * name2); // 1.001: 0x48DF70
		bool Next_Map(void); // 1.001: 0x48E140
		bool Get_Campaign_Type(int * type); // 1.001: 0x48E490
		bool Get_Map_Count(int * count); // 1.001: 0x48E4B0
		bool Get_Current_Map(int * map); // 1.001: 0x48E4D0
		bool Get_Scores(DynamicVectorClass<MPlayerScoreType *> & list, int * time); // 1.001: 0x48E4F0
		bool Clear_Saved_Campaign(void); // 1.001: 0x48E650
		bool Load(void); // 1.001: 0x48E910
		bool Save(void); // 1.001: 0x48EE20
		bool Start(int campaign); // 1.001: 0x48F370
		bool Set_Progress(int map, int time, MPlayerScoreType score1, MPlayerScoreType score2); // 1.001: 0x48F510
		bool Setup(CoopCampaignListClass * list, int campaign, DynamicVectorClass<int> picks, char const * name2, char const * name1); // 1.001: 0x48F5B0
		bool Get_Map(char * * map, int index); // 1.001: 0x48F920
		bool Get_Player1(int * house, int * color); // 1.001: 0x48F970
		bool Get_Player2(int * house, int * color); // 1.001: 0x48F9A0
		bool Is_Saved(void); // 1.001: 0x48F9D0
		bool Is_Finished(char * buffer); // 1.001: 0x48FC50
		bool Send(CoopCampaignListClass * list); // 1.001: 0x48FF30

		CoopPlayerType Players[2]; // RA2: +0x00, +0x1C: the local player, the partner
		int CurrentMap; // RA2: +0x38, -1 before the first map
		char * * Maps; // RA2: +0x3C, one 260 character name per map
		int MapCount; // RA2: +0x40
		int CampaignType; // RA2: +0x44, the index in CoopCamp.ini, -1 until set
		int Kills[2]; // RA2: +0x48, per player
		int Built[2]; // RA2: +0x50
		int Lost[2]; // RA2: +0x58
		int Score[2]; // RA2: +0x60
		int Time; // RA2: +0x68, the time the campaign has taken so far
		bool IsActive; // RA2: +0x6C
};

int __fastcall Coop_House_From_Name(char const * name); // 1.001: 0x490280, the index of a house type by given or ID name, -2 for "<random>"
// derived from mischa85/RedAlert2 include/coopcamp.h
