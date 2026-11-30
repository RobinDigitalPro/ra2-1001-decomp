// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#define RA2_GEO_DROP (GEO_SIZE_CELL_DIAGONAL | GEO_LEPTONS_PER_PIXELS | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_ANGLE_90 | GEO_LEVEL_LEPTON_H | GEO_CELL_SLOPE_ANGLE | GEO_CELL_DIAG_TILT | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_NONE | GEO_COORD_NONE | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#define RA2_GEOMETRY_H // geometry.h follows the code
#include "always.h"
#include "rect.h"
#include "mpfreeforall.h"
#include "session.h"
#include <windows.h>
#undef LoadString
#include <math.h>

int __fastcall Clear_ComboBox(HWND list); // RA2: 0x006007F0

FreeForAll::FreeForAll(WideWstring const & title, WideWstring const & tooltip, Wstring const & inifile, Wstring const & mapfilter, bool aiallowed, int modeindex) :
	MultiplayerGameMode(title, tooltip, inifile, mapfilter, aiallowed, modeindex)
{
}

FreeForAll::~FreeForAll(void)
{
}

bool FreeForAll::AssignTeams(void)
{
	return(MultiplayerGameMode::AssignTeams());
}

bool FreeForAll::CheckStartConditions(WideWstring * message)
{
	if (!MultiplayerGameMode::CheckStartConditions(message)) {
		return(false);
	}
	NodeNameType * node;
	for (int i = 0; i < Session.Players.Count(); i++) {
		node = Session.Players[i];
		if (node->Slot.SpectatorFlag != -1) {
			Session.Players[i]->Slot.SpectatorFlag = i;
		}
	}
	return(true);
}

bool FreeForAll::AssignTeamsAtStart(void)
{
	if (!MultiplayerGameMode::AssignTeamsAtStart()) {
		return(false);
	}
	for (int i = 0; i < Session.Players.Count(); i++) {
		if (Session.Players[i]->Slot.SpectatorFlag != -1) {
			Session.Players[i]->Slot.SpectatorFlag = i;
		}
	}
	return(true);
}

void FreeForAll::PopulateTeamDropdownForPlayer(HWND hwnd, int index)
{
	Clear_ComboBox(hwnd);
	MultiplayerTeam * team = GetTeam(index);
	if (team) {
		team->AddToList(hwnd);
	}
	team = GetTeam(-1);
	if (team) {
		team->AddToList(hwnd);
	}
	SendMessage(hwnd, CB_SETCURSEL, 0, 0);
}

bool FreeForAll::IsSkirmishAllowed(void)
{
	return(true);
}


#include "geometry.h"
