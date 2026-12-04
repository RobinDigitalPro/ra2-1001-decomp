// RA2 1.001 module for the guest modem game lobby.
// The module spans two files because the halves use different declarations of the same classes.
// modemgst.cpp (game headers) has 1 claim (RVA 0x193340).
// modemgst_extended.cpp (reconstructed declarations) has 32 claims (RVAs 0x192c20..0x1957b0).
// derived from mischa85/RedAlert2 src/modemgst.cpp

// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h"
#include "modemgst.h"
#include "_rules.h"
#include "_timer.h"
#include "addon.h"
#include "conquer.h"
#include "data.h"
#include "dbgprint.h"
#include "globals.h"
#include "goptions.h"
#include "houstype.h"
#include "init.h"
#include "language\language.h"
#include "lzostraw.h"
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
#include "stimer.h"
#include "timer.h"
#include "trim.h"
#include "winstub.h"
#include "xstraw.h"

#undef LoadString
#include "stringtable.h"

#include <math.h>

namespace OwnerDraw {
void __fastcall WideToCharString(char * dest, wchar_t const * src, int count); // RA2: 0x006FA0F0, returns nothing
}
void __fastcall Char_To_Wide(wchar_t * dest, char const * source, int limit);
wchar_t * __fastcall Narrow_To_Wide(char const * narrow); // RA2: 0x6FA180, static buffer
wchar_t * __fastcall wcstrim(wchar_t * buffer);

BOOL CALLBACK Modem_Guest_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Process 0x592e10)


























































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Dialog_Proc 0x592f70)





































































extern char ModemRXString[];

static inline LRESULT Send_Control_Message(HWND window, UINT message, WPARAM wparam = 0, LPARAM lparam = 0)
{
	return SendMessageA(window, message, wparam, lparam);
}

void ModemGuestDialogClass::Init_Dialog(void)
{
	wchar_t text[1024];

	DebugString("ModemGuest.InitDialog(enter)\n");

	HWND control = GetDlgItem(_Dialog, IDC_DROPSHIP_OK);
	if (control) {
		Send_Control_Message(control, EM_LIMITTEXT, 19);
		Send_Control_Message(control, 0x4B2, 0, (LPARAM)Narrow_To_Wide(Session.Handle));
	}
	DebugString("Name: %ls\n", Session.Handle);

	control = GetDlgItem(_Dialog, IDC_MODEM_YOURCOLOR);
	if (control) {
		Send_Control_Message(control, CB_RESETCONTENT);
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_GOLD", 0, "C:\\RA2\\ModemGst.cpp", 0x118));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_RED", 0, "C:\\RA2\\ModemGst.cpp", 0x119));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_BLUE", 0, "C:\\RA2\\ModemGst.cpp", 0x11A));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_GREEN", 0, "C:\\RA2\\ModemGst.cpp", 0x11B));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_ORANGE", 0, "C:\\RA2\\ModemGst.cpp", 0x11C));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_SKY_BLUE", 0, "C:\\RA2\\ModemGst.cpp", 0x11D));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_PURPLE", 0, "C:\\RA2\\ModemGst.cpp", 0x11E));
		Send_Control_Message(control, 0x4C1, -1,
		             (LPARAM)StringTable::LoadString("TXT_PINK", 0, "C:\\RA2\\ModemGst.cpp", 0x11F));
		for (int index = 0; index < 8; index++) {
			Send_Control_Message(control, OD_SETCOLOR, index, PlayerColorTable[index]);
		}
		Session.PrefColor = Session.Color;
		Send_Control_Message(control, CB_SETCURSEL, Session.PrefColor);
	}
	DebugString("Color: %d\n", Session.PrefColor);

	control = GetDlgItem(_Dialog, IDC_MODEM_YOURSIDE);
	if (control) {
		Send_Control_Message(control, CB_RESETCONTENT);
		for (int house = 0; house < HouseTypes.Count(); house++) {
			if (HouseTypes[house]->IsMultiplay) {
				LPARAM name = (LPARAM)HouseTypes[house]->UIName;
				int row = Send_Control_Message(control, 0x4C2, 0, name);
				Send_Control_Message(control, CB_SETITEMDATA, row, house);
			}
		}
		int row = ComboBox_Find_Item_Data(control, -1, Session.House);
		Send_Control_Message(control, CB_SETCURSEL, row);
	}
	control = GetDlgItem(_Dialog, IDC_MODEM_UNITCOUNT);
	if (control) {
		Send_Control_Message(control, 0x406, 1,
		             ((unsigned long)(unsigned short)Rule->MaxUnitCount << 16) | (unsigned short)Rule->MinUnitCount);
		Send_Control_Message(control, 0x405, 1, Session.Options.UnitCount);
	}
	DebugString("UnitCount: %d\n", Session.Options.UnitCount);

	control = GetDlgItem(_Dialog, IDC_TECHLEVEL);
	if (control) {
		Send_Control_Message(control, 0x406, 1, 0xA0001);
		Send_Control_Message(control, 0x405, 1, BuildLevel);
	}
	DebugString("TechLevel: %d\n", BuildLevel);

	control = GetDlgItem(_Dialog, IDC_CREDITS);
	if (control) {
		Send_Control_Message(control, 0x406, 1,
		             ((unsigned long)(unsigned short)Rule->MPMaxMoney << 16) | (unsigned short)Rule->MinMoney);
		Send_Control_Message(control, 0x405, 1, Session.Options.Credits);
	}
	DebugString("Credits: %d\n", Session.Options.Credits);

	control = GetDlgItem(_Dialog, IDC_AIPLAYERS);
	if (control) {
		Send_Control_Message(control, 0x406, 1, 0x60000);
		Send_Control_Message(control, 0x405, 1, Session.Options.AIPlayers);
	}
	DebugString("AIPlayers: %d\n", Session.Options.AIPlayers);

	control = GetDlgItem(_Dialog, IDC_GAME_SPEED_SLIDER);
	if (control) {
		Send_Control_Message(control, 0x406, 1, 0x60000);
		Send_Control_Message(control, 0x405, 1, 6 - Session.Options.GameSpeed);
	}
	DebugString("Game Speed: %d\n", Session.Options.GameSpeed);

	control = GetDlgItem(_Dialog, IDC_AILEVEL_SLIDER);
	if (control) {
		Send_Control_Message(control, 0x406, 1, 0x20000);
		Send_Control_Message(control, 0x405, 1, Session.Options.AIDifficulty);
	}
	DebugString("AIDifficulty: %d\n", Session.Options.AIDifficulty);

	control = GetDlgItem(_Dialog, IDC_MODEM_REDEPLOY_MCV);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.MCVRedeploy == true);
	}
	DebugString("MCVRedeploy: %s\n", Session.Options.MCVRedeploy == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_MODEM_BASES);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.Bases == true);
	}
	DebugString("Bases: %s\n", Session.Options.Bases == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_SHORT_GAME);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.ShortGame == true);
	}
	DebugString("Short Game: %s\n", Session.Options.ShortGame == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, 0x69A);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.SWAllowed == true);
	}
	DebugString("SuperWeapons: %s\n", Session.Options.SWAllowed == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, 0x69D);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.BuildOffAlly == true);
	}
	DebugString("BuildOffAlly: %s\n", Session.Options.BuildOffAlly == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_MULTI_ENGINEER);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.CrapEngineers == true);
	}
	DebugString("Crap Engineers: %s\n", Session.Options.CrapEngineers == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_GOODIES);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.Goodies == true);
	}
	DebugString("Crates: %s\n", Session.Options.Goodies == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_MODEM_FOG);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.FogOfWar == true);
	}
	DebugString("FogOfWar: %s\n", Session.Options.FogOfWar == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_BRIDGE_DESTROY);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.BridgeDestruction == true);
	}
	DebugString("BridgeDestroy: %s\n", Session.Options.BridgeDestruction == true ? "ON" : "OFF");

	control = GetDlgItem(_Dialog, IDC_HARVTRUCE);
	if (control) {
		Send_Control_Message(control, BM_SETCHECK, Session.Options.HarvTruce == true);
	}
	DebugString("Harvester Truce: %s\n", Session.Options.HarvTruce == true ? "ON" : "OFF");

	VerNum.Init_Clipping();
	if (MultiplayerMapPreview) {
		delete MultiplayerMapPreview;
		MultiplayerMapPreview = 0;
	}
	if (strlen(ModemRXString) > 78) {
		ModemRXString[79] = 0;
	}
	if (strlen(ModemRXString)) {
		Char_To_Wide(text, ModemRXString, -1);
		DrawMessage(text, -1, L"");
	}
	ModemRXString[0] = 0;
	NullModem.Reset_Response_Time(true);
	Session.NetOpen = 1;
	Clear_Vector(&Session.Players);
	Session.Options.ScenarioDescription[0] = 0;

	DebugString("ModemGuest.InitDialog(exit)\n");
}

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Read_Dialog 0x593b50)


























// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Chat_Input 0x593c30)














// level-2 1.001: LINK ModemGuest::SetHouse is defined out of line once, as ?House_Changed@ModemGuestDialogClass@@QAEXXZ in src/game/modemgst.cpp (claimed 0x193dc0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (House_Changed 0x593dc0)












// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Color_Changed 0x593e10)




















// level-2 1.001: LINK ModemGuest::SetName is defined out of line once, as ?Name_Changed@ModemGuestDialogClass@@QAEX_N@Z in src/game/modemgst.cpp (claimed 0x193eb0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Name_Changed 0x593eb0)















// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Set_Host 0x593f30)


























// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Show_Options 0x594020)




































































































// level-2 1.001: LINK ModemGuest::AcceptOptions is defined out of line once, as ?Accept@ModemGuestDialogClass@@QAEXXZ in src/game/modemgst.cpp (claimed 0x1942f0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Accept 0x5942f0)












// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Service 0x594350)





















// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Receive 0x594480)

























































































































































































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Decode_Options 0x594c50)



























































































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Send_Info 0x595130)


















// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Send_Message 0x595200)

















inline void ModemGuestDialogClass::DrawMessage(const wchar_t * name, int color, const wchar_t * message) // level-2 1.001: INLINE COPY of Display_Message 0x595310 (claimed in src/game/modemgst.cpp): Init_Dialog inlines it in retail (port2)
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

// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Sign_Off 0x595390)




































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Start_Game 0x5954f0)

































































// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/modemgst.cpp (Receive_Preview 0x5957b0)
















































