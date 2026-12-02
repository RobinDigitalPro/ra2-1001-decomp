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

/*
**	RA2: the network setup helpers of Tiberian Sun's NETDLG.CPP that RA2 still has at 0x005BB540:
**	starting and stopping the packet transport, dropping a player's connection, the CRC of a game
**	name and clearing a list box. RA2 moved the dialogs of that file to netdlg2.cpp.
*/

#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h" // RA2: the includes this file needs
#include <string.h> // RA2: the includes this file needs
#include <stdio.h> // RA2: the includes this file needs
#include <wchar.h> // RA2: the includes this file needs
#undef LoadString // RA2: as above
#include "_map.h" // RA2: the includes this file needs
#include "_rules.h" // RA2: the includes this file needs
#include "dbgprint.h" // RA2: the includes this file needs
#include "event.h" // RA2: the includes this file needs
#include "globals.h" // RA2: the includes this file needs
#include "house.h" // RA2: the includes this file needs
#include "houstype.h" // RA2: the includes this file needs
#include "ipxmgr.h" // RA2: the includes this file needs
#include "list.h" // RA2: the includes this file needs
#include "msglist.h" // RA2: the includes this file needs
#include "netdlg.h"
#include "ownertalk.h" // RA2: OwnerTalk
#include "queue.h" // RA2: Add_CRC and OutList
#include "rules.h" // RA2: the includes this file needs
#include "session.h" // RA2: the includes this file needs
#include "stringtable.h" // RA2: the includes this file needs
#include "wonline.h" // RA2: WestwoodOnline_Tournament
#include "wsproto.h" // RA2: PacketTransport, deleted by Shutdown_Network







// level-2 1.001: REMOVED Compute_Name_CRC - dead2: unreached in the level-2 link, no 1.001 address (1.006 / TibSun body; W26) (narrow TibSun form)


















// level-2 1.001: REMOVED Compute_Name_CRC - dead2: unreached twin of claim 0x5b6c30 Compute_Name_CRC(wchar_t *) in src/ra2/NetDlg.CPP (merge leftover; W26)



















