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
#pragma once

#include "session.h"

class SerialSettingsDialogClass // level-2 1.001: the GAME.EXE class and member names of the ra2 SerialEd.cpp claims (port3, was SerialEdit; W51)
{
		// level-2 1.001: the dialog procedure is the static member Dialog_Proc (claimed in ra2 SerialEd.cpp; was the friend Com_Settings_Dialog_Proc)
	public:
		// level-2 1.001: no user-declared constructors in 1.001 (the ra2 claims construct the dialog object on the stack)
		// level-2 1.001: (was SerialEdit(SerialSettingsType *))
		bool Process(SerialSettingsType *settings); // was Dialog

	private:
		static BOOL CALLBACK Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam); // was Handle_Message / Com_Settings_Dialog_Proc
		bool Read_Settings(void); // was Save
		void Init(SerialSettingsType *settings);
		void Build_Port_List(void); // was Build_Port_Listbox; claim 0x264190 (this TU)
		void Build_Baud_List(void); // was Build_Baud_Rate_Listbox
		void Build_Call_Wait_List(void); // was Build_Call_Wait_Listbox
		void Build_Init_String_List(void); // was Build_Init_String_Listbox
		void Update_Dial_Method(void); // was Set_Dial_Method
		void Show_Custom_Edit(int id); // was Set_String
		void Port_Edit_Done(void); // was Set_Port
		void Call_Wait_Edit_Done(void); // was Set_Init_String
		void Set_Custom_Item(int id, int port, char *str); // was Set_Custom_Port
		void Add_Init_String(void);
		void Remove_Init_String(void); // was Delete_Init_String

	private:
		/*
		 * This is the window handle of the settings dialog while it is up.
		 */
		HWND _Dialog;

		/*
		 * This is the button the player dismissed the dialog with, IDOK or IDCANCEL. It
		 * stays -1 for as long as the dialog is up, which is what the message pump waits
		 * upon.
		 */
		int RC;

		/*
		 * This is a scratch buffer that the text of a list box or combo box entry is
		 * fetched into before the setting is picked out of it.
		 */
		char TempBuf[128];

		/*
		 * These are the settings being edited. The caller's settings are copied in as the
		 * dialog opens and are only copied back out if the player accepts, so that
		 * cancelling leaves them as they were.
		 */
		SerialSettingsType TempSettings;

		/*
		 * These are the modems found in the registry -- how many there were, and the name
		 * of each. Only the first ten are taken, so anyone with more attached is simply
		 * out of luck.
		 */
		int ModemsFound;
		char ModemNames[10][MODEM_NAME_MAX];
};
// derived from mischa85/RedAlert2 include/serialed.h
