/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/*
**	RA2: the firewall helper: finds out how the player's router (NAT) rewrites the source ports of UDP packets
**	by sending probes to the mangler servers, and works out which port a peer behind it will be seen on.
**	TibSun has no such file; the code is the executable's from 0x005B9C50.
*/

#define RA2_GEO_DROP (GEO_ANGLE_90 | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_DIAG_TILT | GEO_CELL_NONE | GEO_CELL_SLOPE_ANGLE | GEO_COORD_NONE | GEO_LEPTONS_PER_PIXELS | GEO_LEVEL_LEPTON_H | GEO_NONE_REDECL | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_RECT_NONE | GEO_SIZE_CELL_DIAGONAL) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#define RA2_FIREWALL_NO_CTOR // level-2 1.001: init1 2026-12-01: FirewallHelperClass has no constructor in 1.001 (firewall.h)
#include "geometry.h" // RA2: the geometry constants come before the rectangle of rect.h (the executable initializes them first)
#include "always.h" // RA2: the includes this file needs
#include <string.h> // RA2: the includes this file needs
#include "_rules.h" // RA2: the includes this file needs
#include "_timer.h" // RA2: the includes this file needs
#include "conquer.h" // RA2: the includes this file needs
#include "dbgprint.h" // RA2: the includes this file needs
#include "globals.h" // RA2: the includes this file needs
#include "ipxmgr.h" // RA2: the includes this file needs
#include "rawfile.h" // RA2: the includes this file needs
#include "session.h" // RA2: the includes this file needs
#include "stimer.h" // RA2: the includes this file needs
#include "timer.h" // RA2: the includes this file needs
#include "wsproto.h" // RA2: the includes this file needs
#include "wspudp.h" // RA2: the includes this file needs
#include "firewall.h" // RA2: FirewallHelperClass
#include "rect.h" // RA2: the includes this file needs


extern int ManglerCount; // RA2: 0x00B2AC34, how many mangler servers the WOL server list gave
extern int ManglerIndex; // RA2: 0x00B2AC38, the one picked from them at random
extern int RouterType; // RA2: 0x00B2AC30, 1 with -DLINK1, 2 with -NETGEAR
extern char ManglerAddresses[64][128]; // RA2: 0xB26CBC, WOL mangler server addresses (filled from the server list)
extern int ManglerPorts[64]; // RA2: 0xB291A4, their ports

FirewallHelperClass FirewallHelper; // RA2: 0x00A71B18, its initializer is the last one before the first function (0x005B9E40)

/// <summary>
/// Starts with nothing detected and the settings not read yet.
/// </summary>
// level-2 1.001: init1 2026-12-01: the 1.006 constructor (it zeroed Detected, Settings, Delta and ReadDelta of the .bss global) is
// removed with its declaration: GAME.EXE 1.001 has no dynamic initializer for FirewallHelper (every CRT table entry is claimed,
// none is in this module; GUIDE W56).





/// <summary>
/// Forgets what was detected, so the next Save_Detected runs the detection again.
/// </summary>
void FirewallHelperClass::Clear(void) // RA2: 0x005B9E70
{
	Detected = 0; // RA2: as above
}

/// <summary>
/// Runs the detection when it has not run yet, and writes the result to RA2.INI when it is reliable.
/// </summary>
// level-2 1.001: extra (no retail evidence; W26) ?Save_Detected@FirewallHelperClass@@QAEXXZ removed (link7)













// level-2 1.001: REMOVED FirewallHelperClass::Next_Port - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)






















// level-2 1.001: REMOVED FirewallHelperClass::Send_Probe - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)


























/// <summary>
/// Waits for the mangler's answer to a probe and returns the port it saw the probe come from, or 0 when none came in time.
/// </summary>
// level-2 1.001: extra (no retail evidence; W26) ?Find_Mangled_Port@FirewallHelperClass@@QAEGHH@Z removed (link7)


































// level-2 1.001: REMOVED FirewallHelperClass::Write_Settings - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)










/// <summary>
/// Reads the saved detection result (what Detect found last time) from RA2.INI's [MultiPlayer] section.
/// </summary>
void FirewallHelperClass::Read_Settings(void) // RA2: 0x005BA280
{
	Settings = ConfigINI.Get_Int("MultiPlayer", "FirewallSettings", 0); // RA2: as above
	ReadDelta = ConfigINI.Get_Int("MultiPlayer", "FirewallDelta", 1); // RA2: as above
}

/// <summary>
/// Probes the mangler servers to find out how the router rewrites source ports. The result is a set of flags (1 no
/// translation, 2 the same port for every destination, 4 a different one, 8 the Netgear bug, 0x10 an absolute and
/// 0x20 a relative port delta, 0x40 a port that depends on the destination port); detected is set when it is reliable.
/// </summary>
// level-2 1.001: extra (no retail evidence; W26) ?Detect@FirewallHelperClass@@QAEHPA_N@Z removed (link7)






















































































































































































































































// level-2 1.001: REMOVED FirewallHelperClass::Analyse_Ports - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)





































































































/// <summary>
/// Rates a detection result by how awkward the connection it describes is (the higher, the worse).
/// </summary>
int FirewallHelperClass::Rank_A(int flags) // RA2: 0x005BAEE0
{
	int rank = 0; // RA2: as above
	if (flags & 1) { // RA2: as above
		rank = 1; // RA2: as above
	}
	if (flags & 2) { // RA2: as above
		rank += 2; // RA2: as above
	}
	if (flags & 4) { // RA2: as above
		rank += 3; // RA2: as above
	}
	if (flags & 8) { // RA2: as above
		rank += 10; // RA2: as above
	}
	if (flags & 0x10) { // RA2: as above
		rank++; // RA2: as above
	}
	if (flags & 0x20) { // RA2: as above
		rank += 2; // RA2: as above
	}
	return rank;
}

/// <summary>
/// Rates a detection result by the number of connection attempts it takes (the higher, the more).
/// </summary>
int FirewallHelperClass::Rank_B(int flags) // RA2: 0x005BAF20
{
	int rank = 2; // RA2: as above
	if (flags & 1) { // RA2: as above
		rank = 3; // RA2: as above
	}
	if (flags & 2) { // RA2: as above
		rank++; // RA2: as above
	}
	if (flags & 4) { // RA2: as above
		rank++; // RA2: as above
	}
	if (flags & 0x20) { // RA2: as above
		rank += 5; // RA2: as above
	}
	return rank;
}

/// <summary>
/// Works out the port a peer will be seen on for a connection from the given source port, from the detection result
/// and a probe to one mangler server.
/// </summary>
// level-2 1.001: extra (no retail evidence; W26) ?Get_Next_Mangled_Source_Port@FirewallHelperClass@@QAEGG@Z removed (link7)






























































































