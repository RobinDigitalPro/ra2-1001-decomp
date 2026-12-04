// RA2 1.001 module for the modem phone book and entry editor.
// The module spans two files because the halves use different declarations of the same classes.
// phoneed.cpp (game headers) has 3 claims (RVAs 0x2055d0..0x205d40).
// phoneed_extended.cpp (reconstructed declarations) has 23 claims (RVAs 0x205360..0x2065d0).
// derived from mischa85/RedAlert2 src/phoneed.cpp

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
#define RA2_GEO_DROP (GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#define RA2_GEOMETRY_H // RA2: this module has no initializer for the geometry constants of globals.h (nothing runs before its first function at 0x0060D970), so they stay undefined
#include "always.h"

#include "phoneed.h"

#include "data.h"
#include "dbgprint.h"
#include "init.h"
#include "language\language.h"
#include "ownrdraw.h"
#include "serialed.h"
#include "trim.h"
#undef LoadString // RA2: windows.h maps LoadString to LoadStringA
#include "stringtable.h" // RA2: the captions come from the string table

#undef Edit_SetText // RA2: the dialog's edit boxes are owner drawn and take the owner draw layer's own messages
#undef Edit_GetText // RA2: as above
#define Edit_SetText(h, s) ((int)SendMessage((h), 0x4b4, 0, (LPARAM)(s))) // RA2: 0x4B4 sets the text of an edit box as ANSI
#define Edit_GetText(h, s, n) ((int)SendMessage((h), 0x4b5, (n), (LPARAM)(s))) // RA2: 0x4B5 gets the text as ANSI
#define Edit_SetTextW(h, s) ((int)SendMessage((h), 0x4b2, 0, (LPARAM)(s))) // RA2: 0x4B2 sets the text as wide characters
#define Edit_GetTextW(h, s, n) ((int)SendMessage((h), 0x4b3, (n), (LPARAM)(s))) // RA2: 0x4B3 gets the text as wide characters
#define LS(name, line) StringTable::LoadString(name, NULL, "C:\\RA2\\PhoneEd.cpp", line) // RA2: the string table lookup keeps its label and source line

wchar_t * __fastcall wcstrim(wchar_t * buffer); // RA2: 0x6EEF80, as in modemgst.cpp

static int _cdecl Phone_Compare (const void *p1, const void *p2);

class PhoneEntryDialogClass // level-2 1.001: the 1.001 class; its claims are in src/game/phoneed.cpp (port2)
{
	public:
		static BOOL CALLBACK Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
		PhoneEntryDialogClass(void) {};
		bool Process(PhoneEntryClass *phone);

	public:
		void Save_Controls(void);
		void Init_Controls(void);

	public:
		HWND _Dialog;
		int RC;
		PhoneEntryClass * Phone;
		SerialSettingsType TempSettings;
};



BOOL CALLBACK Phone_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
BOOL CALLBACK Edit_Phone_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);


/// <summary>
/// Lets the user edit the phone directory and dial.
/// Serial options must have been read from the configuration beforehand. Any change to the
/// phone book is written back with the multiplayer settings when the dialog closes.
/// </summary>
/// <returns>bool; Was a phone book entry chosen to be dialed?</returns>
// level-2 1.001: LINK PhoneEdit::Dialog is defined out of line once, as ?Process@PhoneBookDialogClass@@QAE_NXZ in src/game/phoneed.cpp (claimed 0x205550); this same-body copy is inline so that it emits no second definition (dedupe twin1)
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (PhoneBookDialogClass::Process 0x605550)






































/// <summary>
/// Handles the messages for the phone directory dialog.
/// Anything the owner draw layer does not claim is dealt with here -- the list box columns
/// are set up, the add, edit and delete buttons are routed to the phone book, and picking a
/// listing copies its number into the edit box.
/// </summary>
/// <returns>Returns with the owner draw handler's result, or zero for a message this
/// routine dealt with itself.</returns>
BOOL CALLBACK PhoneBookDialogClass::Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
	HWND handle;

	int rc = OwnerDraw::Default_Dialog_Proc(window, message, wparam, lparam);

	if (rc == 0) {
		PhoneBookDialogClass * _this = (PhoneBookDialogClass *)GetWindowLong(window, DWL_USER);

		switch (message) {
		case OD_SUBCLASSED: // RA2: the executable has one case for the subclassed message and none for WM_INITDIALOG; the name limit is set here with the columns
			SendDlgItemMessage(window, IDC_PHONE_NAME, EM_SETLIMITTEXT, 20, 0);
			SendDlgItemMessage(window, IDC_PHONE_LIST, OD_ADDCOLUMN, 144, 2);
			SendDlgItemMessage(window, IDC_PHONE_LIST, OD_ADDCOLUMN, 121, 150);
			SendDlgItemMessage(window, IDC_PHONE_LIST, OD_ADDCOLUMN, 0, 275);
			break;

		case WM_COMMAND: {
			switch (LOWORD(wparam)) {
			case IDC_PHONE_EDIT:
				if (HIWORD(wparam) == 0) {
					_this->Edit_Entry();
				}
				break;

			case IDC_SERIAL_ADD:
				if (HIWORD(wparam) == 0) {
					_this->New_Entry();
				}
				break;

			case IDC_PHONE_LIST:
				if (HIWORD(wparam) == LBN_SELCHANGE) {
					handle = GetDlgItem(_this->_Dialog, IDC_PHONE_LIST);
					if (handle != 0) {
						if (ListBox_GetCount(handle) > 0) {
							Session.CurPhoneIdx = ListBox_GetCurSel(handle);
							if (Session.CurPhoneIdx > -1) {
								handle = GetDlgItem(_this->_Dialog, IDC_PHONE_NAME);
								Edit_SetText(handle, Session.PhoneBook[Session.CurPhoneIdx]->Number);
								SetFocus(handle);
							}
						}
					}
				}
				break;

			case IDOK:
				if (HIWORD(wparam) == 0) {
					if (_this->Accept_Number() == true) {
						_this->RC = IDOK;
					}
				}
				break;

			case IDCANCEL:
				if (HIWORD(wparam) == 0) {
					_this->RC = IDCANCEL;
				}
				break;

			case IDC_PHONE_DELETE:
				if (HIWORD(wparam) == 0) {
					_this->Delete_Entry(); // RA2: the executable calls the member here, where TibSun's procedure carried the code
				}
				break;
			}
		} break;
		}
		rc = 0;
	}

	return(rc);
}

/*------------------------------------------------------------------
Dial the current number
------------------------------------------------------------------*/

/// <summary>
/// Settles which number the dialer is about to call.
/// A number typed into the edit box that does not belong to any listing earns a phone book
/// entry of its own, so that whatever gets dialed can be dialed again later.
/// </summary>
/// <returns>bool; Is there a number worth dialing?</returns>
bool PhoneBookDialogClass::Accept_Number(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_PHONE_NAME);
	Edit_GetText(handle, Number, sizeof(Number)); // RA2: the owner drawn edit box is read with its own message
	HWND handle2 = GetDlgItem(_Dialog, IDC_PHONE_LIST);
	Session.CurPhoneIdx = ListBox_GetCurSel(handle2);

	/*...............................................................
	If no item is selected, just dial the number in the phone #
	edit box:
	- Create a new phone entry
	- Copy the phone number into it
	- Set settings to defaults
	...............................................................*/
	if (Session.CurPhoneIdx == -1 ||
		strcmp( Session.PhoneBook[Session.CurPhoneIdx]->Number, Number) ) {

		if ( strlen(Number) == 0) {	// do not dial
			return(false);
		}

		PhoneEntryClass *p_entry = new PhoneEntryClass();
		if (p_entry == NULL) {
			return(false);
		}

		wcscpy( p_entry->Name, LS("TXT_NONAME", 231) ); // RA2: the name is a wide string from the string table
		strcpy( p_entry->Number, Number);
		p_entry->Settings.Port = 0;
		p_entry->Settings.IRQ = -1;
		p_entry->Settings.Baud = -1;
		p_entry->Settings.DialMethod = DIAL_TOUCH_TONE;
		p_entry->Settings.InitStringIndex = -1;
		p_entry->Settings.CallWaitStringIndex = CALL_WAIT_CUSTOM;
		p_entry->Settings.CallWaitString[0] = 0;

		Session.PhoneBook.Add (p_entry);
		Fill_List();
		Changed = true;

		/*............................................................
		Set the current listbox index to the newly-added item.
		............................................................*/
		Session.CurPhoneIdx = Session.PhoneBook.ID(p_entry);
	}
	return(true);
}


/// <summary>
/// Rebuilds the phone entry list box from scratch.
/// The phone book is sorted by name and then number first. Each entry becomes a row with its
/// name, number and baud rate, and the phone number edit box is refilled from the current
/// selection.
/// </summary>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (Fill_List 0x605a20)






















































































/*------------------------------------------------------------------
New phone listing selected.
------------------------------------------------------------------*/

/// <summary>
/// Handles a new listing being picked in the phone directory.
/// The chosen entry becomes the current one and its number is placed in the edit box, ready
/// for the user to dial or amend.
/// </summary>
// level-2 1.001: PhoneEdit::Select has the same body as ?Selection_Changed@PhoneBookDialogClass@@QAEXXZ in src/game/phoneed.cpp (claimed 0x205cc0); this unreferenced second copy is removed (dedupe twin1)


/*------------------------------------------------------------------
Add a new entry
------------------------------------------------------------------*/

/// <summary>
/// Adds a fresh entry to the phone book.
/// A blank entry set to the default modem settings is handed to the entry editor. It only
/// joins the phone book if the user accepts it, and it becomes the current selection so
/// that it can be dialed straight away.
/// </summary>
void PhoneBookDialogClass::New_Entry(void)
{
	/*...............................................................
	Allocate a new phone book entry
	...............................................................*/
	PhoneEntryClass *p_entry = new PhoneEntryClass();
	if (p_entry == NULL) {
		return;
	}

	p_entry->Name[0] = '\0';
	p_entry->Number[0] = '\0';
	p_entry->Settings.Port = 0;
	p_entry->Settings.IRQ = -1;
	p_entry->Settings.Baud = -1;
	p_entry->Settings.DialMethod = DIAL_TOUCH_TONE;
	p_entry->Settings.InitStringIndex = -1;
	p_entry->Settings.CallWaitStringIndex = CALL_WAIT_CUSTOM;
	p_entry->Settings.CallWaitString[0] = '\0';

	ShowWindow(_Dialog, SW_HIDE);
	UpdateWindow(MainWindow);

	/*...............................................................
	Invoke the entry editor; if user clicks Save, add the new entry
	to the list, and rebuild the list box.
	...............................................................*/
	if ( PhoneEntryDialogClass().Process( p_entry ) == true ) {
		Session.PhoneBook.Add (p_entry);
		Changed = true;
		Fill_List();
		/*............................................................
		Set the current listbox index to the newly-added item.
		............................................................*/
		Session.CurPhoneIdx = Session.PhoneBook.ID(p_entry);

		/*........................................................................
		Fill in phone number edit buffer
		........................................................................*/
		if (Session.CurPhoneIdx > -1) {
			HWND handle = GetDlgItem(_Dialog, IDC_PHONE_LIST);
			if (handle != 0) {
				ListBox_SetCurSel(handle, Session.CurPhoneIdx);
			}
			handle = GetDlgItem(_Dialog, IDC_PHONE_NAME);
			if (handle != 0) {
				Edit_SetText(handle, Session.PhoneBook[Session.CurPhoneIdx]->Number);
			}
		}

	} else {

		/*...............................................................
		If the user clicked Cancel, delete the entry & keep looping.
		...............................................................*/
		delete p_entry;
	}
	ShowWindow(_Dialog, SW_SHOW);
}


/*------------------------------------------------------------------
Edit the current entry
------------------------------------------------------------------*/

/// <summary>
/// Hands the selected phone book entry to the entry editor.
/// The editor works on a copy, so the phone book only sees the changes if the user accepts
/// them. The list box is rebuilt afterward so that the new name and number show up.
/// </summary>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (Edit_Entry 0x605ec0)






















































/*------------------------------------------------------------------
Delete the current entry
------------------------------------------------------------------*/

/// <summary>
/// Removes the selected entry from the phone book.
/// The list box is rebuilt afterward so that the deletion shows up, and the number edit box
/// is cleared if nothing is left to select.
/// </summary>
// level-2 1.001: LINK PhoneEdit::Delete is defined out of line once, as ?Delete_Entry@PhoneBookDialogClass@@QAEXXZ in src/game/phoneed.cpp (claimed 0x206000); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void PhoneBookDialogClass::Delete_Entry(void)
{
	HWND handle = GetDlgItem(_Dialog, IDC_PHONE_LIST);
	if (handle == 0) {
		return;
	}

	Session.CurPhoneIdx = ListBox_GetCurSel(handle);

	/*...............................................................
	Do nothing if no entry is selected.
	...............................................................*/
	if (Session.CurPhoneIdx <= -1) {
		return;
	}

	/*...............................................................
	Delete the current item & rebuild the phone listbox
	...............................................................*/
	Session.PhoneBook.Delete_Index(Session.CurPhoneIdx);
	Changed = true;
	Fill_List();

	if (Session.CurPhoneIdx == -1) {
		handle = GetDlgItem(_Dialog, IDC_PHONE_NAME);
		if (handle != 0) {
			Edit_SetText(handle, "");
		}
	}
}


/// <summary>
/// Lets the user edit a phone book entry.
/// </summary>
/// <returns>bool; true if the user accepted the changes, false if canceled.</returns>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (PhoneEntryDialogClass::Process 0x6060a0)
































/// <summary>
/// Handles the messages for the phone book entry editor dialog.
/// Anything the owner draw layer does not claim is dealt with here -- the name and number
/// boxes are trimmed as the user leaves them, the custom setting button hands off to the
/// serial settings editor, and the buttons end the dialog.
/// </summary>
/// <returns>Returns with the owner draw handler's result, or zero for a message this
/// routine dealt with itself.</returns>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (PhoneEntryDialogClass::Dialog_Proc 0x606120)











































































/// <summary>
/// Stores the entry editor dialog back into the phone book entry.
/// The name and number are taken from their edit boxes and the entry either keeps the modem
/// settings the user built up in the settings editor or is reset to the defaults. An entry
/// left without a name is given the placeholder name.
/// </summary>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (Save_Controls 0x606380)















































/*
----------------------------- Various Inits ------------------------------
*/

/// <summary>
/// Fills the entry editor dialog in from the phone book entry.
/// The name and number are placed in their edit boxes and the modem settings are staged in
/// a working copy, so that the settings editor has something sensible to start from even
/// when the entry is set to use the defaults.
/// </summary>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (Init_Controls 0x6064e0)


































/// <summary>
/// Compares two phone book entries for qsort.
/// Entries are ordered by name, and by number when the names are the same.
/// </summary>
/// <returns>int; 0 = same, negative = (*p1) goes before (*p2), positive = (*p1) goes after (*p2).</returns>
// level-2 1.001: unclaimed 1.006 twin removed (port2): the 1.001 body is the claim in src/game/phoneed.cpp (Phone_Compare 0x6065d0)

















