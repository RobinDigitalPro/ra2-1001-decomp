// RA2 1.001 module for the mission briefing dialog.
// The module spans two files because the halves use different declarations of the same classes.
// restate.cpp (game headers) has 0 claims (no function RVA). Defines MissionININame and BriefingKey.
// restate_extended.cpp (reconstructed declarations) has 15 claims (RVAs 0x232440..0x232810).
// derived from mischa85/RedAlert2 src/restate.cpp

// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).

#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"
#include <windows.h>
#undef LoadString
#include "_keyboar.h"
#include "_map.h"
#include "ccfile.h"
#include "ccini.h"
#include "globals.h"
#include "keyboard.h"
#include "ownrdraw.h"
#include "scenario.h"
#include "stringtable.h"

char const * MissionININame = "MISSION.INI"; // RA2
char const * BriefingKey = "Briefing"; // RA2
static wchar_t const * RestateText; // RA2: the briefing text the dialog shows

int CALLBACK Restate_Mission_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);



// level-2 1.001: REMOVED Restate_Mission_Dialog_Proc - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)




















