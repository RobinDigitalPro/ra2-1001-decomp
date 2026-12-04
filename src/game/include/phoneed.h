// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#pragma once

#include "phone.h"

class PhoneBookDialogClass // level-2 1.001: the 1.001 class (GAME.EXE decorations; claims split between src/game/phoneed.cpp and src/game/phoneed.cpp; port2)
{
	public:
		static BOOL CALLBACK Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
		PhoneBookDialogClass(void) {}
		bool Process(void);

	public:
		bool Accept_Number(void);
		void Fill_List(void);
		void Selection_Changed(void);
		void New_Entry(void);
		void Edit_Entry(void);
		void Delete_Entry(void);

	public:

		HWND _Dialog;

		int RC;

		bool Changed;

		char Number[PhoneEntryClass::PHONE_MAX_NUM];
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
		int : 32;
};
// derived from mischa85/RedAlert2 include/phoneed.h
