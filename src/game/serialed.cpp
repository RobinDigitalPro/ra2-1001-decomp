// RA2 1.001 module for the serial port settings editor.
// The module spans two files because the halves use different declarations of the same classes.
// serialed.cpp (game headers) has 1 claim (RVA 0x264190).
// serialed_extended.cpp (reconstructed declarations) has 27 claims (RVAs 0x263470..0x264bd0).
// derived from mischa85/RedAlert2 src/serialed.cpp

// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h"
#include "serialed.h"
#include "data.h"
#include "dbgprint.h"
#include "globals.h"
#include "init.h"
#include "language\language.h"
#include "modemreg.h"
#include "msgbox.h"
#include "nullmgr.h"
#include "ownrdraw.h"
#include "trim.h"
#include "winfix.h"
#include "stringtable.h"

#include <math.h>

#undef Edit_SetText
#undef Edit_GetText
#undef ListBox_GetText
#undef ListBox_AddString
#undef ListBox_FindString
#undef ComboBox_GetLBText
#undef ComboBox_AddString
#undef ComboBox_FindString
#define Edit_SetText(h, s) ((int)SendMessage((h), 0x4b4, 0, (LPARAM)(s)))
#define Edit_GetText(h, s, n) ((int)SendMessage((h), 0x4b5, (n), (LPARAM)(s)))
#define ListBox_GetText(h, i, s) ((int)SendMessage((h), 0x4b7, (i), (LPARAM)(s)))
#define ListBox_AddString(h, s) ((int)SendMessage((h), 0x4c8, 0, (LPARAM)(s)))
#define ListBox_FindString(h, i, s) ((int)SendMessage((h), 0x4c4, (i), (LPARAM)(s)))
#define ComboBox_GetLBText(h, i, s) ((int)SendMessage((h), 0x4bd, (i), (LPARAM)(s)))

static inline int ComboBox_AddString(HWND h, const void *s) { return (int)SendMessage(h, 0x4c2, 0, (LPARAM)s); }
#define ComboBox_FindString(h, i, s) ((int)SendMessage((h), 0x4b8, (i), (LPARAM)(s)))
static inline int ComboBox_AddStringA(HWND h, const void *s) { return (int)SendMessage(h, 0x4bc, 0, (LPARAM)s); }
#define LS(name, line) StringTable::LoadString(name, NULL, "C:\\RA2\\SerialEd.cpp", line)
static wchar_t const *baudname[] = {
	L"14400",
	L"19200",
	L"28800",
	L"38400",
	L"57600",
	L"115200",
};
BOOL CALLBACK Com_Settings_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Process removed (port3, W51)






























// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Dialog_Proc (message part) removed (port3, W51)











































































































































// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Dialog_Proc removed (port3, W51)












// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Read_Settings removed (port3, W51)






































































































































// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Init removed (port3, W51)










































void SerialSettingsDialogClass::Build_Port_List(void) // level-2 1.001: claim 0x264190 under its GAME.EXE decoration (port3, was SerialEdit::Build_Port_Listbox)
{
	static const char *portname[] = {
		"TXT_COM1",
		"TXT_COM2",
		"TXT_COM3",
		"TXT_COM4",
		"TXT_CUSTOM",
	};

	int i;
	int index;
	int port_index;
	wchar_t custom[128];
	wchar_t custom_port[128];

	HWND handle = GetDlgItem(_Dialog, IDC_SERIAL_PORT);
	if (handle) {

		ComboBox_ResetContent(handle);
		for (i = 0; i < ARRAY_SIZE(portname)-1; i++) {
			index = ComboBox_AddString(handle, LS(portname[i], 0x287));
			ComboBox_SetItemData(handle, index, i);
		}

		ModemsFound = 0;
		for (i= 0; i < 10; i++) {
			ModemRegistryEntryClass *modemregistry = new ModemRegistryEntryClass (i);
			if (modemregistry) {
				if (modemregistry->Get_Modem_Name()) {
					strncpy(ModemNames[ModemsFound], modemregistry->Get_Modem_Name(), MODEM_NAME_MAX);
					index = ComboBox_AddStringA(handle, ModemNames[ModemsFound]);
					ComboBox_SetItemData(handle, index, ModemsFound + 5);
					ModemsFound++;
				}
				delete modemregistry;
			}
		}

		wcscpy(custom, LS("TXT_CUSTOM", 0x2a2));
		index = ComboBox_AddString(handle, custom);
		ComboBox_SetItemData(handle, index, 4);
		ComboBox_SetCurSel(handle, 0);

		if (strlen(TempSettings.ModemName)) {
			port_index = ComboBox_FindString(handle, -1, TempSettings.ModemName);
			if (port_index == CB_ERR) {
				port_index = ComboBox_Find_Item_Data(handle, -1, 4);
				if (port_index != CB_ERR) {
					swprintf(custom, L"%s %hs", LS("TXT_CUSTOM", 0x2b4), TempSettings.ModemName);
					ComboBox_DeleteString(handle, port_index);
					port_index = ComboBox_AddString(handle, custom);
					ComboBox_SetItemData(handle, port_index, 4);
				}
			}

			ComboBox_SetCurSel(handle, port_index);

		} else {
			switch (TempSettings.Port) {
				case ( 0x3f8 ):
					port_index = 0;
					port_index = ComboBox_Find_Item_Data(handle, -1, port_index);
					break;

				case ( 0x2f8 ):
					port_index = 1;
					port_index = ComboBox_Find_Item_Data(handle, -1, port_index);
					break;

				case ( 0x3e8 ):
					port_index = 2;
					port_index = ComboBox_Find_Item_Data(handle, -1, port_index);
					break;

				case ( 0x2e8 ):
					port_index = 3;
					port_index = ComboBox_Find_Item_Data(handle, -1, port_index);
					break;

				default:
					port_index = 4;
					port_index = ComboBox_Find_Item_Data(handle, -1, port_index);
					if (port_index != CB_ERR) {
						swprintf(custom_port, L"%s %x", LS("TXT_CUSTOM", 0x2da), TempSettings.Port);
						ComboBox_DeleteString(handle, port_index);
						port_index = ComboBox_AddString(handle, custom_port);
						ComboBox_SetItemData(handle, port_index, 4);
					}
					break;
			}
			ComboBox_SetCurSel(handle, port_index);
		}

	}
}

// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Build_Baud_List removed (port3, W51)














































// level-2 1.001: LINK SerialEdit::Build_Call_Wait_Listbox is defined out of line once, as ?Build_Call_Wait_List@SerialSettingsDialogClass@@AAEXXZ in src/game/serialed.cpp (claimed 0x264520); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Build_Call_Wait_List removed (port3, W51)
















// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Build_Init_String_List removed (port3, W51)




















// level-2 1.001: LINK SerialEdit::Set_Dial_Method is defined out of line once, as ?Update_Dial_Method@SerialSettingsDialogClass@@AAEXXZ in src/game/serialed.cpp (claimed 0x264660); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Update_Dial_Method removed (port3, W51)














// level-2 1.001: LINK SerialEdit::Set_String is defined out of line once, as ?Show_Custom_Edit@SerialSettingsDialogClass@@AAEXH@Z in src/game/serialed.cpp (claimed 0x2646d0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Show_Custom_Edit removed (port3, W51)

















// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Port_Edit_Done removed (port3, W51)
































































// level-2 1.001: LINK SerialEdit::Set_Init_String is defined out of line once, as ?Call_Wait_Edit_Done@SerialSettingsDialogClass@@AAEXXZ in src/game/serialed.cpp (claimed 0x2648e0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Call_Wait_Edit_Done removed (port3, W51)













// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Set_Custom_Item removed (port3, W51)





















// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Add_Init_String removed (port3, W51)





























// level-2 1.001: twin of the claimed ra2 SerialSettingsDialogClass::Remove_Init_String removed (port3, W51)




















