// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#pragma once

#include "session.h"

class ModemHostDialogClass // level-2 1.001: the 1.001 class (GAME.EXE decorations; claims split between src/game/modemhst.cpp and src/game/modemhst.cpp; port2)
{
		static BOOL CALLBACK Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
		static bool Message_Callback(void); friend bool Scenario_Select_Callback(void); friend int CreateRandomMap(void);

	public:
		ModemHostDialogClass(void){}
		bool Process(void);

	private:
		void Init_Dialog(void);
		bool Read_Dialog(void);
		void SendCurrentMessage(void);
		void SetHouse(void);
		void SetColor(void);
		void SetName(bool update);
		void SetOther(const wchar_t * name, int color, int house);
		void SetUnitCount(void);
		void Tech_Level_Changed(void);
		void Credits_Changed(void);
		void AI_Players_Changed(void);
		void Game_Speed_Changed(void);
		void AI_Difficulty_Changed(void);
		void SetMCVRedeploy(void);
		void SetBases(void);
		void SetGoodies(void);
		void SetFogOfWar(void);
		void SetBridgeDestruction(void);
		void SetHarvTruce(void);
		void SetShortGame(void);
		void SetSWAllowed(void);
		void SetBuildOffAlly(void);
		void SetCrapEngineers(void);
		void Select_Multi_Map(void);
		void Select_Random_Map(void);
		void Send(bool force);
		bool Receive(bool silent);
		void Send_Game_Options(void);
		void Send_Message(const wchar_t * message);
		void DrawMessage(const wchar_t * name, int color, const wchar_t * message);
		void SignOff(void);
		bool StartGame(bool load_game);
		void SendPreview(void);

	private:

		HWND _Dialog;

		int RC;

		bool Changed;

		bool Transmit;

		unsigned int TransmitTime;

		unsigned int TheirResponseTime;

		unsigned int LastMsgTime;

		unsigned int MsgTimeout;

		unsigned int TimingTime;

		bool GameOptions;

		wchar_t TheirName[21];
		int TheirColor;
		int TheirHouse;

		int CheatCheck;
		int ArtCheatCheck;
		int AICheatCheck;
};

// level-2 1.001: ModemHostCallback is ModemHostDialogClass::Message_Callback 0x599670 (private static, src/game/modemhst.cpp; port2)
// derived from mischa85/RedAlert2 include/modemhst.h
