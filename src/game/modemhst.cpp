// RA2 1.001 module for the host modem game lobby.
// The module spans two files because the halves use different declarations of the same classes.
// modemhst.cpp (game headers) has 6 claims (RVAs 0x195da0..0x199970).
// modemhst_extended.cpp (reconstructed declarations) has 44 claims (RVAs 0x195a20..0x1996a0).
// derived from mischa85/RedAlert2 src/modemhst.cpp

// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#define RA2_GEO_DROP (GEO_RECT_NONE | GEO_LEVEL_LEPTON_H) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: init1 2026-12-01 drops GEO_RECT_NONE (no 1.001 initializer in this module, GUIDE W56)
#include "always.h"
#include "modemhst.h"
#include "_rules.h"
#include "_timer.h"
#include "addon.h"
#include "ccrand.h"
#include "conquer.h"
#include "data.h"
#include "dbgprint.h"
#include "globals.h"
#include "goptions.h"
#include "houstype.h"
#include "init.h"
#include "language\language.h"
#include "lzopipe.h"
#include "mapgen.h"
#include "mplayer.h"
#include "msgbox.h"
#include "msgloop.h"
#include "netshare.h"
#include "nulldlg.h"
#include "nullmgr.h"
#include "ownrdraw.h"
#include "rules.h"
#include "scenario.h"
#include "sendfile.h"
#include "_rand.h"
#include "stimer.h"
#include "timer.h"
#include "trim.h"
#include "winstub.h"
#include "xpipe.h"

#undef LoadString
#include <stddef.h>
#include <wchar.h>
#include "stringtable.h"

char * __fastcall Wide_To_Narrow(wchar_t const * text); // RA2: 0x6FA120, static buffer
wchar_t * __fastcall Narrow_To_Wide(char const * narrow); // RA2: 0x6FA180, static buffer
wchar_t * __fastcall wcstrim(wchar_t * buffer);
extern char ModemRXString[];
void __fastcall Char_To_Wide(wchar_t * dest, char const * source, int limit);

namespace OwnerDraw {
void __fastcall WideToCharString(char * dest, wchar_t const * src, int count); // RA2: 0x006FA0F0, returns nothing
}

// Initialisers of geometry.h constants.
// level-2 1.001: 1.006 global _ModemHost removed (port2): the 1.001 state is the file static HostDialog 0xa589fc in src/game/modemhst.cpp, written by Process, read by Message_Callback

BOOL CALLBACK Modem_Host_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Process 0x595c10)







































































BOOL CALLBACK ModemHostDialogClass::Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
	int rc = OwnerDraw::Default_Dialog_Proc(window, message, wparam, lparam);

	if (rc != 0) {
		return(rc);
	}

	ModemHostDialogClass * _this = (ModemHostDialogClass *)GetWindowLong(window, DWL_USER);

	switch (message) {
		case WM_COMMAND: {
			switch (LOWORD(wparam)) {
				case IDC_MODEM_YOURSIDE:
					if (HIWORD(wparam) == CBN_SELCHANGE)
						_this->SetHouse();
					break;

				case IDC_NAME:
					if (HIWORD(wparam) == EN_MAXTEXT || HIWORD(wparam) == EN_CHANGE)
						_this->SetName(HIWORD(wparam) == EN_CHANGE);
					break;

				case IDC_MODEM_REDEPLOY_MCV:
					_this->SetMCVRedeploy();
					break;

				case IDC_MODEM_BASES:
					_this->SetBases();
					break;

				case IDC_BRIDGE_DESTROY:
					_this->SetBridgeDestruction();
					break;

				case IDC_HARVTRUCE:
					_this->SetHarvTruce();
					break;

				case 0x69a:
					_this->SetSWAllowed();
					break;

				case 0x69d:
					_this->SetBuildOffAlly();
					break;

				case IDC_MULTIMAP:
					if (!HIWORD(wparam))
						_this->Select_Multi_Map();
					break;

				case IDC_MODEM_FOG:
					_this->SetFogOfWar();
					break;

				case IDC_SHORT_GAME:
					_this->SetShortGame();
					break;

				case IDC_MULTI_ENGINEER:
					_this->SetCrapEngineers();
					break;

				case IDC_GOODIES:
					_this->SetGoodies();
					break;

				case IDC_INPUT:
					if (HIWORD(wparam) == EN_MAXTEXT)
						_this->SendCurrentMessage();
					break;

				case IDC_MODEM_YOURCOLOR:
					if (HIWORD(wparam) == CBN_SELCHANGE)
						_this->SetColor();
					break;

				case IDOK:
					if (!HIWORD(wparam) && _this->Read_Dialog() == true) {
						_this->Send_Game_Options();
						_this->RC = IDOK;
					}
					break;

				case IDCANCEL:
					if (!HIWORD(wparam)) {
						_this->Read_Dialog();
						_this->RC = IDCANCEL;
					}
					break;
			}
		}
		break;

		case WM_HSCROLL:
		case WM_VSCROLL:
			if (GetDlgItem(window, IDC_MODEM_UNITCOUNT) == (HWND)lparam)
				_this->SetUnitCount();
			else if (GetDlgItem(window, IDC_TECHLEVEL) == (HWND)lparam)
				_this->Tech_Level_Changed();
			else if (GetDlgItem(window, IDC_CREDITS) == (HWND)lparam)
				_this->Credits_Changed();
			else if (GetDlgItem(window, IDC_AIPLAYERS) == (HWND)lparam)
				_this->AI_Players_Changed();
			else if (GetDlgItem(window, IDC_AILEVEL_SLIDER) == (HWND)lparam)
				_this->AI_Difficulty_Changed();
			else if (GetDlgItem(window, IDC_GAME_SPEED_SLIDER) == (HWND)lparam)
				_this->Game_Speed_Changed();
			break;

		case WM_DESTROY:
			if (MultiplayerMapPreview != NULL) {
				delete MultiplayerMapPreview;
				MultiplayerMapPreview = NULL;
			}
			break;

		case WM_PAINT:
			if (MultiplayerMapPreview != NULL)
				MultiplayerMapPreview->Blit_Preview(window);
			ValidateRect(window, NULL);
			break;
	}

	return(0);
}

inline void Wide_SetText(HWND dialog, int id, wchar_t const * text)
{
	HWND item = GetDlgItem(dialog, id);
	SendMessage(item, 0x4b2, 0, (LPARAM)text);
}

inline int Wide_AddString(HWND handle, wchar_t const * text)
{
	return(SendMessage(handle, 0x4c2, 0, (LPARAM)text));
}

void ModemHostDialogClass::Init_Dialog(void)
{
	static bool first_time = true;
	wchar_t rxstring[1024];

	DebugString("ModemHost.InitDialog(enter)\n");

	if (first_time == true) {
		first_time = false;
		Special.Initialize();
		Session.Options.Credits = Rule->MPMoney;
		Session.Options.Bases = Rule->IsMPBasesOn;
		Session.Options.BridgeDestruction = Rule->IsMPBridgeDestruction;
		Session.Options.Goodies = Rule->IsMPCrates;
		Session.Options.AIPlayers = 0;
		Session.Options.UnitCount = Rule->MPUnitCount;
		Session.Options.ShortGame = false;
		Session.Options.SWAllowed = Rule->SuperWeaponsAllowed;
		Session.Options.BuildOffAlly = Rule->BuildOffAlly;
		Session.Options.GameSpeed = Options.GameSpeed;
		Session.Options.CrapEngineers = false;
	}

	HWND handle = GetDlgItem(_Dialog, IDC_NAME);
	if (handle) {
		Edit_LimitText(handle, MPLAYER_NAME_MAX-1);
		SendMessage(handle, 0x4b2, 0, (LPARAM)Narrow_To_Wide(Session.Handle));
	}
	DebugString("Name: %ls\n", Session.Handle);

	handle = GetDlgItem(_Dialog, IDC_MODEM_YOURCOLOR);
	if (handle) {
		ComboBox_ResetContent(handle);
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_GOLD", NULL, "C:\\RA2\\ModemHst.cpp", 0x197));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_RED", NULL, "C:\\RA2\\ModemHst.cpp", 0x198));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_BLUE", NULL, "C:\\RA2\\ModemHst.cpp", 0x199));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_GREEN", NULL, "C:\\RA2\\ModemHst.cpp", 0x19a));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_ORANGE", NULL, "C:\\RA2\\ModemHst.cpp", 0x19b));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_SKY_BLUE", NULL, "C:\\RA2\\ModemHst.cpp", 0x19c));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_PURPLE", NULL, "C:\\RA2\\ModemHst.cpp", 0x19d));
		SendMessage(handle, 0x4c1, -1, (LPARAM)StringTable::LoadString("TXT_PINK", NULL, "C:\\RA2\\ModemHst.cpp", 0x19e));

		for (int i = 0; i < ARRAY_SIZE(PlayerColorTable); i++) {
			SendMessage(handle, OD_SETCOLOR, i, PlayerColorTable[i]);
		}

		Session.PrefColor = Session.Color;
		ComboBox_SetCurSel(handle, Session.PrefColor);
	}
	DebugString("Color: %d\n", Session.PrefColor);

	handle = GetDlgItem(_Dialog, IDC_MODEM_YOURSIDE);
	if (handle) {
		ComboBox_ResetContent(handle);
		for (int i = 0; i < HouseTypes.Count(); i++) {
			HouseTypeClass * house = HouseTypes[i];
			if (house->IsMultiplay) {
				int index = Wide_AddString(handle, house->UIName);
				ComboBox_SetItemData(handle, index, i);
			}
		}
		int sel = ComboBox_Find_Item_Data(handle, -1, Session.House);
		ComboBox_SetCurSel(handle, sel);
	}

	handle = GetDlgItem(_Dialog, IDC_MODEM_UNITCOUNT);
	if (handle) {
		SetSliderRangeAndPos(handle, Rule->MinUnitCount, Rule->MaxUnitCount, Session.Options.UnitCount);
	}
	DebugString("UnitCount: %d\n", Session.Options.UnitCount);

	handle = GetDlgItem(_Dialog, IDC_TECHLEVEL);
	if (handle) {
		SetSliderRangeAndPos(handle, 1, MPLAYER_BUILD_LEVEL_MAX, BuildLevel);
	}
	DebugString("TechLevel: %d\n", BuildLevel);

	handle = GetDlgItem(_Dialog, IDC_CREDITS);
	if (handle) {
		SetSliderRangeAndPos(handle, Rule->MinMoney, Rule->MPMaxMoney, Session.Options.Credits);
		SendMessage(handle, OD_SETTRACKSTEP, 0, 250);
	}
	DebugString("Credits: %d\n", Session.Options.Credits);

	handle = GetDlgItem(_Dialog, IDC_AIPLAYERS);
	if (handle) {
		SetSliderRangeAndPos(handle, 0, 6, Session.Options.AIPlayers);
	}
	DebugString("AIPlayers: %d\n", Session.Options.AIPlayers);

	handle = GetDlgItem(_Dialog, IDC_GAME_SPEED_SLIDER);
	if (handle) {
		Slider_SetRange(handle, 0, 6);
		Slider_SetPos(handle, 6 - Options.GameSpeed);
	}
	DebugString("Game Speed: %d\n", Session.Options.GameSpeed);

	handle = GetDlgItem(_Dialog, IDC_AILEVEL_SLIDER);
	if (handle) {
		SetSliderRangeAndPos(handle, 0, 2, Session.Options.AIDifficulty);
	}
	DebugString("AIDifficulty: %d\n", Session.Options.AIDifficulty);

	handle = GetDlgItem(_Dialog, IDC_MODEM_REDEPLOY_MCV);
	if (handle) {
		Button_SetCheck(handle, Session.Options.MCVRedeploy == true);
	}
	DebugString("MCV Redeploy: %s\n", Session.Options.MCVRedeploy == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_MODEM_BASES);
	if (handle) {
		Button_SetCheck(handle, Session.Options.Bases == true);
	}
	DebugString("Bases: %s\n", Session.Options.Bases == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_GOODIES);
	if (handle) {
		Button_SetCheck(handle, Session.Options.Goodies == true);
	}
	DebugString("Crates: %s\n", Session.Options.Goodies == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_MODEM_FOG);
	if (handle) {
		Button_SetCheck(handle, Session.Options.FogOfWar == true);
	}
	DebugString("FogOfWar: %s\n", Session.Options.FogOfWar == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_BRIDGE_DESTROY);
	if (handle) {
		Button_SetCheck(handle, Session.Options.BridgeDestruction == true);
	}
	DebugString("BridgeDestroy: %s\n", Session.Options.BridgeDestruction == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_HARVTRUCE);
	if (handle) {
		Button_SetCheck(handle, Session.Options.HarvTruce == true);
	}
	DebugString("Harvester Truce: %s\n", Session.Options.HarvTruce == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_SHORT_GAME);
	if (handle) {
		Button_SetCheck(handle, Session.Options.ShortGame == true);
	}
	DebugString("Short Game: %s\n", Session.Options.ShortGame == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, 0x69a);
	if (handle) {
		Button_SetCheck(handle, Session.Options.SWAllowed == true);
	}
	DebugString("SuperWeapons: %s\n", Session.Options.SWAllowed == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, 0x69d);
	if (handle) {
		Button_SetCheck(handle, Session.Options.BuildOffAlly == true);
	}
	DebugString("BuildOffAlly: %s\n", Session.Options.BuildOffAlly == true ? "ON" : "OFF");

	handle = GetDlgItem(_Dialog, IDC_MULTI_ENGINEER);
	if (handle) {
		Button_SetCheck(handle, Session.Options.CrapEngineers == true);
	}
	DebugString("Crap Engineers: %s\n", Session.Options.CrapEngineers == true ? "ON" : "OFF");

	VerNum.Init_Clipping();

	srand(NonCriticalRandomNumber(1, 0x7fff));
	Seed = rand();

	Special.IsCaptureTheFlag = Rule->IsMPCaptureTheFlag;

	if (MultiplayerMapPreview != NULL) {
		delete MultiplayerMapPreview;
		MultiplayerMapPreview = NULL;
	}

	Clear_Vector(&Session.Players);

	Set_Scenario_Info_From_Index(0);
	Session.Options.ScenarioIndex = 0;
	Wide_SetText(_Dialog, IDC_SCENARIONAME, Session.Options.ScenarioDescription);

	Session.NetOpen = 1;

	if (CCFileClass(Session.ScenarioFileName).Is_Available()) {
		MultiplayerMapPreview = new MapPreviewClass;
		MultiplayerMapPreview->Read_INI_Preview(Session.ScenarioFileName);
		PostMessage(_Dialog, WM_PAINT, 0, 0);
	}

	if (strlen(ModemRXString) > 78) {
		ModemRXString[79] = 0;
	}

	if (strlen(ModemRXString) > 0) {
		Char_To_Wide(rxstring, ModemRXString, -1);
		DrawMessage(rxstring, -1, L"");
	}

	ModemRXString[0] = '\0';

	HWND window = GetDlgItem(_Dialog, 1);
	if (window) {
		EnableWindow(window, FALSE);
	}

	NullModem.Reset_Response_Time(true);

	DebugString("ModemHost.InitDialog(exit)\n");
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Read_Dialog 0x597110)










































































































































inline void ModemHostDialogClass::SendCurrentMessage(void)   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	wchar_t buf[256];

	memset(buf, 0, sizeof(buf));

	HWND handle = GetDlgItem(_Dialog, IDC_INPUT);
	if (handle) {
		SendMessage(handle, 0x4b3, 0x100, (LPARAM)buf);
		SendMessage(handle, 0x4b2, 0, (LPARAM)L"");
		if (wcslen(buf) && buf[0] != '\r') {
			wcstrim(buf);
			Send_Message(buf);
		}
	}
}

// level-2 1.001: LINK ModemHost::SetHouse is defined out of line once, as ?Side_Changed@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197820); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetHouse(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_YOURSIDE);
	if (handle) {
		int i = ComboBox_GetCurSel(handle);
		if (i != CB_ERR) {
			i = ComboBox_GetItemData(handle,i);
			if (i != CB_ERR) {
				Session.House = i;
				Transmit = true;
				Changed = true;
			}
		}
	}
}

// level-2 1.001: LINK ModemHost::SetColor is defined out of line once, as ?Color_Changed@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197880); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetColor(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_YOURCOLOR);
	if (handle) {
		int color = ComboBox_GetCurSel(handle);
		if (color != CB_ERR) {
			Session.PrefColor = color;
			Transmit = true;
			Changed = true;
			SendMessage(handle, OD_SETCOLOR, 0, (color >= 0 && color < MAX_PLAYERS ? PlayerColorTable[color] : ColorMe));
		}
	}
}

// level-2 1.001: LINK ModemHost::SetName is defined out of line once, as ?Name_Changed@ModemHostDialogClass@@AAEX_N@Z in src/game/modemhst.cpp (claimed 0x1978f0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetName(bool update)
{
	wchar_t namebuf[20];
	HWND handle = GetDlgItem(_Dialog, IDC_NAME);
	if (handle) {
		SendMessage(handle, 0x4b3, 0x14, (LPARAM)namebuf);
		wcstrim(namebuf);
		if (!update) {
			SendMessage(handle, 0x4b2, 0, (LPARAM)namebuf);
		}
		strcpy(Session.Handle, Wide_To_Narrow(namebuf));
		Transmit = true;
		Changed = true;
	}
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Set_Guest 0x597980)





















// level-2 1.001: LINK ModemHost::SetUnitCount is defined out of line once, as ?Unit_Count_Changed@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197a80); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetUnitCount(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_UNITCOUNT);
	if (handle) {
		Session.Options.UnitCount = Slider_GetPos(handle);
		Transmit = true;
	}
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Tech_Level_Changed 0x597ab0)








// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Credits_Changed 0x597ae0)








// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (AI_Players_Changed 0x597b10)








// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Game_Speed_Changed 0x597b40)








// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (AI_Difficulty_Changed 0x597b80)








// level-2 1.001: LINK ModemHost::SetMCVRedeploy is defined out of line once, as ?MCV_Redeploy_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197bb0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetMCVRedeploy(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_REDEPLOY_MCV);
	if (handle) {
		Session.Options.MCVRedeploy = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetBases is defined out of line once, as ?Bases_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197bf0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetBases(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_BASES);
	if (handle) {
		Session.Options.Bases = Button_GetCheck(handle) == TRUE;
		if (!Session.Options.Bases) {
			HWND handle = GetDlgItem(_Dialog, IDC_SHORT_GAME);
			if (handle) {
				Session.Options.ShortGame = false;
				SendDlgItemMessage(_Dialog, IDC_SHORT_GAME, BM_SETCHECK, FALSE, 0);
			}
		}
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetGoodies is defined out of line once, as ?Crates_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197c60); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetGoodies(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_GOODIES);
	if (handle) {
		Session.Options.Goodies = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetFogOfWar is defined out of line once, as ?Fog_Of_War_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197ca0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetFogOfWar(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MODEM_FOG);
	if (handle) {
		Session.Options.FogOfWar = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetBridgeDestruction is defined out of line once, as ?Bridge_Destruction_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197ce0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetBridgeDestruction(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_BRIDGE_DESTROY);
	if (handle) {
		Session.Options.BridgeDestruction = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetHarvTruce is defined out of line once, as ?Harvester_Truce_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197d20); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetHarvTruce(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_HARVTRUCE);
	if (handle) {
		Session.Options.HarvTruce = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetShortGame is defined out of line once, as ?Short_Game_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197d60); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetShortGame(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_SHORT_GAME);
	if (handle) {
		Session.Options.ShortGame = Button_GetCheck(handle) == TRUE;
		Transmit = true;
		if (Session.Options.ShortGame) {
			HWND handle = GetDlgItem(_Dialog, IDC_MODEM_BASES);
			if (handle) {
				Session.Options.Bases = true;
				SendDlgItemMessage(_Dialog, IDC_MODEM_BASES, BM_SETCHECK, TRUE, 0);
			}
		}
	}
}

// level-2 1.001: LINK ModemHost::SetSWAllowed is defined out of line once, as ?Super_Weapons_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197dd0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetSWAllowed(void)
{
	HWND handle = GetDlgItem(_Dialog, 0x69a);
	if (handle) {
		Session.Options.SWAllowed = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetBuildOffAlly is defined out of line once, as ?Build_Off_Ally_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197e10); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetBuildOffAlly(void)
{
	HWND handle = GetDlgItem(_Dialog, 0x69d);
	if (handle) {
		Session.Options.ShortGame = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

// level-2 1.001: LINK ModemHost::SetCrapEngineers is defined out of line once, as ?Crap_Engineers_Clicked@ModemHostDialogClass@@AAEXXZ in src/game/modemhst.cpp (claimed 0x197e50); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::SetCrapEngineers(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_MULTI_ENGINEER);
	if (handle) {
		Session.Options.CrapEngineers = Button_GetCheck(handle) == TRUE;
		Transmit = true;
	}
}

static inline LRESULT _Send_Dlg_Item_Message(HWND dialog, int id, UINT msg, WPARAM wparam, LPARAM lparam)
{
	HWND handle = GetDlgItem(dialog, id);
	return SendMessage(handle, msg, wparam, lparam);
}

void ModemHostDialogClass::Select_Multi_Map(void)
{
	DebugString("ModemHost.SelectMultiMap(enter)\n");

	int old_scenario_index = Session.Options.ScenarioIndex;

	char old_scenario_desc[132];
	strcpy(old_scenario_desc, Session.ScenarioFileName);

	wchar_t old_scenario_wdesc[130];
	wcscpy(old_scenario_wdesc, Session.Options.ScenarioDescription);

	ShowWindow(_Dialog, SW_HIDE);

	if (Scenario_Dialog(MainWindow) == IDCANCEL) {
		Session.Options.ScenarioIndex = old_scenario_index;
		Set_Scenario_Info_From_Index(old_scenario_index);
		Update_Network_Dialog_Preview(_Dialog);
		ShowWindow(_Dialog, SW_SHOW);

		if (stricmp(Session.Scenarios[Session.Options.ScenarioIndex]->Get_Filename(), "RandMap.Sed") == 0) {
			delete MultiplayerMapPreview;
			MultiplayerMapPreview = new MapPreviewClass;
			MultiplayerMapPreview->Read_PCX_Preview("RandMap.img");
			if (MultiplayerMapPreview->Get_Preview_Surface() == NULL) {
				Update_Network_Dialog_Preview(_Dialog);
			}
			InvalidateRect(_Dialog, NULL, FALSE);
		} else {
			Update_Network_Dialog_Preview(_Dialog);
		}
		InvalidateRect(_Dialog, NULL, FALSE);
	} else {
		ShowWindow(_Dialog, SW_SHOW);
		if (Set_Scenario_Info_From_Index(Session.Options.ScenarioIndex) == true) {
			_Send_Dlg_Item_Message(_Dialog, 0x5a8, 0x4b2, 0, (LPARAM)Session.Options.ScenarioDescription);

			if (stricmp(Session.Scenarios[Session.Options.ScenarioIndex]->Get_Filename(), "RandMap.Sed") == 0) {
				if (MultiplayerMapPreview != NULL) {
					delete MultiplayerMapPreview;
					MultiplayerMapPreview = new MapPreviewClass;
					MultiplayerMapPreview->Read_PCX_Preview("RandMap.img");
				}
				if (MultiplayerMapPreview->Get_Preview_Surface() == NULL) {
					Update_Network_Dialog_Preview(_Dialog);
				}
				InvalidateRect(_Dialog, NULL, FALSE);
			} else {
				Update_Network_Dialog_Preview(_Dialog);
			}
		} else {
			Session.Options.ScenarioIndex = old_scenario_index;
		}
	}

	Transmit = true;
	DebugString("ModemHost.SelectMultiMap(exit)\n");
}

void ModemHostDialogClass::Select_Random_Map(void)
{
	DebugString("ModemHost.SelectRandomMap(enter)\n");
	IsRandomMap = false;

	if (Do_Random_Map_Dialog(Message_Callback) == IDOK) {
		IsRandomMap = true;
		RandomMapGen.SeedData.Save("RandMap.Sed");

		if (MultiplayerMapPreview != NULL) {
			delete MultiplayerMapPreview;
			MultiplayerMapPreview = NULL;
		}

		_Send_Dlg_Item_Message(_Dialog, 0x5a8, 0x4b2, 0, (LPARAM)RandomMapGen.SeedData.MapDescription);
		bool found = false;

		int index = 0;
		for (; index < Session.Scenarios.Count(); index++) {
			if (stricmp(Session.Scenarios[index]->Get_Filename(), "RandMap.Sed") == 0) {
				found = true;
				break;
			}
		}

		char * digest = CalcRandomMapDigest();

		if (!found) {
			Session.Scenarios.Add(new MultiMission("RandMap.Sed", RandomMapGen.SeedData.MapDescription, digest, true)); // level-2 1.001: 4-argument constructor
		} else {
			Session.Scenarios[index]->Set_Digest(digest);
			Session.Scenarios[index]->Set_Description(RandomMapGen.SeedData.MapDescription);
		}

		delete digest;

		if (Set_Scenario_Info_From_Index(index) == true) {
			Session.Options.ScenarioIndex = index;
			strcpy(Session.ScenarioFileName, "RandMap.Sed");
			strcpy(Scen->ScenarioName, Session.ScenarioFileName);
			if (CCFileClass(Session.ScenarioFileName).Is_Available()) {
				MultiplayerMapPreview = new MapPreviewClass;
				MultiplayerMapPreview->Read_PCX_Preview("RandMap.img");
				PostMessage(_Dialog, WM_PAINT, 0, 0);
			}
		}

		Transmit = true;
	}

	IsRandomMap = true;
	DebugString("ModemHost.SelectMultiMap(exit)\n");
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Send_Timing 0x598350)





















// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Get_Message 0x598480)






















































































































































void ModemHostDialogClass::Send_Game_Options(void)
{
	SerialPacketType sendpacket;

	DebugString("Sending game options packet\n");
	EnableWindow(GetDlgItem(_Dialog, 1), FALSE);

	memset(&sendpacket, 0, sizeof(SerialPacketType));
	sendpacket.Command = SERIAL_GAME_OPTIONS;
	sendpacket.ScenarioInfo.CheatCheck = CheatCheck;
	sendpacket.ScenarioInfo.ArtCheatCheck = ArtCheatCheck;
	sendpacket.ScenarioInfo.AICheatCheck = AICheatCheck;
	sendpacket.ScenarioInfo.BuildNumber = Build_Number();
	sendpacket.ScenarioInfo.MinVersion = VerNum.Min_Version();
	sendpacket.ScenarioInfo.MaxVersion = VerNum.Max_Version();
	sendpacket.ScenarioInfo.Seed = Seed;
	sendpacket.ScenarioInfo.Special = Special;
	sendpacket.ScenarioInfo.GameSpeed = Session.Options.GameSpeed;
	sendpacket.ScenarioInfo.IsCrapEngineers = Session.Options.CrapEngineers;
	sendpacket.ScenarioInfo.IsBuildOffAlly = Session.Options.BuildOffAlly;
	sendpacket.ScenarioInfo.IsSWAllowed = Session.Options.SWAllowed;
	sendpacket.ScenarioInfo.IsShortGame = Session.Options.ShortGame;
	sendpacket.ID = Session.ModemType;
	strcpy(sendpacket.Name, Session.Handle);
	sendpacket.ScenarioInfo.House = (HousesType)Session.House;
	sendpacket.ScenarioInfo.Color = Session.PrefColor;
	sendpacket.ScenarioInfo.Credits = Session.Options.Credits;
	sendpacket.ScenarioInfo.IsBases = Session.Options.Bases;
	sendpacket.ScenarioInfo.IsMCVRedeploy = Session.Options.MCVRedeploy;
	sendpacket.ScenarioInfo.IsBridgeDestruction = Session.Options.BridgeDestruction;
	sendpacket.ScenarioInfo.IsGoodies = Session.Options.Goodies;
	sendpacket.ScenarioInfo.IsHarvTruce = Session.Options.HarvTruce;
	sendpacket.ScenarioInfo.IsFogOfWar = Session.Options.FogOfWar;
	sendpacket.ScenarioInfo.AIPlayers = Session.Options.AIPlayers;
	sendpacket.ScenarioInfo.AIDifficulty = Session.Options.AIDifficulty;
	sendpacket.ScenarioInfo.BuildLevel = BuildLevel;
	sendpacket.ScenarioInfo.UnitCount = Session.Options.UnitCount;

	wcscpy(sendpacket.ScenarioInfo.Scenario, Session.Scenarios[Session.Options.ScenarioIndex]->Description());
	CCFileClass file(Session.Scenarios[Session.Options.ScenarioIndex]->Get_Filename());

	sendpacket.ScenarioInfo.FileLength = file.Size();

	strncpy(sendpacket.ScenarioInfo.ShortFileName, Session.Scenarios[Session.Options.ScenarioIndex]->Get_Filename(), sizeof(sendpacket.ScenarioInfo.ShortFileName));
	strncpy((char *)sendpacket.ScenarioInfo.FileDigest, Session.Scenarios[Session.Options.ScenarioIndex]->Get_Digest(), sizeof sendpacket.ScenarioInfo.FileDigest);
	sendpacket.ScenarioInfo.OfficialScenario = Session.Scenarios[Session.Options.ScenarioIndex]->Get_Official();
	NullModem.Send_Message(&sendpacket, sizeof(sendpacket), 1);
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Send_Message 0x598d90)

















// level-2 1.001: LINK ModemHost::DrawMessage is defined out of line once, as ?Display_Message@ModemGuestDialogClass@@QAEXPBGH0@Z in src/game/modemgst.cpp (claimed 0x195310); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void ModemHostDialogClass::DrawMessage(const wchar_t * name, int color, const wchar_t * message)
{
	wchar_t buf[256];

	if (message != NULL) {
		HWND handle = GetDlgItem(_Dialog, 0x53f);
		if (handle) {
			COLORREF c = (color >= 0 && color < MAX_PLAYERS ? PlayerColorTable[color] : ColorMe);
			swprintf(buf, L"[%s] %s", name, message);
			_DrawMessage(c, buf, handle);
		}
	}
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Sign_Off 0x598f20)




































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Start_Game 0x599080)









































































































































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Message_Callback 0x599670)









// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemhst.cpp (Send_Preview 0x5996a0)





























































