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

struct GlobalPacketType;
class IPXAddressClass;

bool Net_Service_Callback(void); // level-2 1.001: the claimed ra2 netdlg2.cpp body 0x5b6ef0 (cleanup1; was Net2Callback)
void Refresh_Player_List(void); // level-2 1.001: the claimed ra2 netdlg2.cpp body 0x5b6fa0 (cleanup1; was Net2DisplayUsers)
bool Net2Init_Network(void);
void Net2Shutdown_Network(void);
void Net2EncodeGameopt(char *out);
void Net2SetAccept(char const *who, int status); // RA2: the name is const
int Net2GetAccept(char const *who); // RA2: the name is const
bool Decrypt_Serial(char *buffer); // RA2: 0x005BCE90, reads the registry itself
bool Guest_Start_Game(int load_game); // level-2 1.001: 0x1b9740, defined and claimed in src/game/netdlg2.cpp (was the 1.006 twin Net2ReadyToGo, twins6)
bool Process_Global_Packet(GlobalPacketType *packet, IPXAddressClass *address);
void Net2DisplayGameList(void);
void Net2ServiceGameList(void);
// derived from mischa85/RedAlert2 include/netdlg2.h
