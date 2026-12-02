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
**	RA2: the beacons that players place on the map in a multiplayer game: BeaconClass holds one beacon
**	(its position, owner and text) and BeaconManagerClass keeps three slots per house. TibSun has no such
**	file; the code is the executable's from 0x0042D9E0.
*/
#define RA2_GEO_DROP (GEO_SIZE_CELL_DIAGONAL | GEO_LEPTONS_PER_PIXELS | GEO_PIXELS_PER_LEPTON | GEO_RADIANS45 | GEO_RADIANS_60 | GEO_ANGLE_90 | GEO_LEVEL_LEPTON_H | GEO_CELL_SLOPE_ANGLE | GEO_CELL_DIAG_TILT | GEO_BRIDGE_LEPTON_HEIGHT | GEO_CELL_NONE | GEO_RECT_NONE | GEO_COORD_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h); endD: GEO_COORD_NONE: the module's COORD_NONE is src/ra2/Beacon.CPP's (0x836c98, initialiser 0x2d940), read by its ctor, Place and Set_Coord_And_House
#define RA2_GEOMETRY_H // RA2: geometry.h follows the includes, as its constants take their initializers after those of the other headers
#include "always.h" // RA2: the includes this file needs
#include <string.h> // RA2: the includes this file needs
#include <wchar.h> // RA2: the includes this file needs
#include <windows.h>
#include <mmsystem.h> // RA2: the includes this file needs
#include "beacon.h" // RA2: the includes this file needs
#include "bitfont.h" // RA2: the includes this file needs
#include "bittext.h" // RA2: the includes this file needs
#include "convert.h" // RA2: the includes this file needs
#include "data.h" // RA2: the includes this file needs
#include "draw.h" // RA2: the includes this file needs
#include "dsurface.h" // RA2: the includes this file needs
#include "rect.h" // RA2: the includes this file needs
#include "shapeset.h" // RA2: the includes this file needs
#include "vector.h" // RA2: the includes this file needs
#include "_tactica.h" // RA2: the includes this file needs
#include "globals.h" // RA2: the includes this file needs
#include "house.h" // RA2: the includes this file needs
#include "scheme.h" // RA2: the includes this file needs
#include "session.h" // RA2: the includes this file needs
#include "tactical.h" // RA2: the includes this file needs
#include "mixfile.h" // RA2: the includes this file needs
#include "rawfile.h" // RA2: the includes this file needs
#include "lightcon.h" // RA2: the includes this file needs
#include "radar.h" // RA2: the includes this file needs
#include "mouse.h" // RA2: the includes this file needs
#include "_map.h" // RA2: the includes this file needs
#include "conquer.h" // RA2: the includes this file needs
#include "ipxmgr.h" // RA2: the includes this file needs
#include "revent.h" // RA2: the includes this file needs
#undef LoadString // RA2: as above
#include "stringtable.h" // RA2: the includes this file needs
#include "voc.h" // RA2: the includes this file needs
#include "vox.h" // RA2: the includes this file needs
#include "_rules.h" // RA2: the includes this file needs
#include "rules.h" // RA2: the includes this file needs
#include "dbgprint.h" // RA2: the includes this file needs
#include "geometry.h" // RA2: this module holds its own copy of the geometry constants (initialized first, at 0x0042D770)

extern Rect const __fastcall Intersect(Rect const & bounding_rect, Rect const & draw_rect, int * x, int * y); // RA2: 0x0041FDF0, the compiled copy of rect.h's Intersect that the callers do not expand
extern char * __fastcall Wide_To_Narrow(wchar_t const * wide); // RA2: 0x006FA120, a static buffer
extern wchar_t * __fastcall Narrow_To_Wide(char const * narrow); // RA2: 0x006FA180, a static buffer

ShapeSet const * BeaconArt; // RA2: 0x0084E98C; PBEACON.SHP, the marker on the tactical view
ShapeSet const * RadarBeaconArt; // RA2: 0x0084E990; RDRBEACN.SHP, the marker on the radar

// level-2 1.001: defined in src/ra2/Beacon.CPP (one definition per function)
extern BeaconManagerClass BeaconManager;

/// <summary>
/// The distance between two positions.
/// </summary>
static inline int Beacon_Distance(Coord a, Coord b) // RA2: the executable computes it inline at each caller
{
	return((a - b).Length());
}

#pragma pack(push, 1)
/*
**	RA2: the packet that tells the other players about a beacon (placed: command 0x20, removed: 0x21); sent as 0x3D bytes.
*/
struct BeaconPacket {
	int Command; // RA2: +0x00
	char Name[43]; // RA2: +0x04; the sender's name
	Coord Position; // RA2: +0x2F; where the beacon was placed
	unsigned char ID; // RA2: +0x3B; the slot
	unsigned char House; // RA2: +0x3C
	char Rest[456 - 0x3D]; // RA2: the packet is 456 bytes on the stack
};
#pragma pack(pop)

#pragma pack(push, 1) // RA2: as above
/*
**	RA2: the packet that tells the other players about the text of a beacon (command 0x22); sent as 0x1C7 bytes.
*/
struct BeaconTextPacket { // RA2: as above
	int Command; // RA2: +0x00
	char Name[43]; // RA2: +0x04; the sender's name
	char Slot; // RA2: +0x2F; the slot of the beacon, found in the house's list
	char House; // RA2: +0x30
	wchar_t Text[128]; // RA2: +0x31; the text, or an empty string
	char Rest[456 - 0x131]; // RA2: the packet is 456 bytes on the stack
};
#pragma pack(pop) // RA2: as above



// level-2 1.001: REMOVED Beacon_Stub_Seven - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)






// level-2 1.001: REMOVED BeaconClass::Set_Coord_And_House (0x2dd60) - endD: the claim moves to its twin in src/ra2/Beacon.CPP (same
// text, member Coord::operator == there), which owns the module's COORD_NONE (0x836c98, initialiser 0x2d940) that the ra2 ctor and
// Place also read (W29 / W58 / W61: one owner)











// level-2 1.001: REMOVED BeaconClass::Set_Flashing - twin of the claim ?Set_Selected@BeaconClass@@QAEX_N@Z at 0x2ddb0 (src/ra2/Beacon.CPP); no caller







// level-2 1.001: REMOVED Beacon_Stub - twin of the claim ?Func_42DDD0@BeaconClass@@QAEXXZ at 0x2ddd0 (src/ra2/Beacon.CPP); no caller






// level-2 1.001: REMOVED BeaconClass::Clear_Active - twin of the claim ?Deactivate@BeaconClass@@QAEXXZ at 0x2dde0 (src/ra2/Beacon.CPP); no caller









/// <summary>
/// Draws the beacon's pulsing marker on the radar, or with toclear only restores the background under it.
/// </summary>
void BeaconClass::Draw_On_Radar(Surface * surface, Rect bounds, bool toclear) // RA2: 0x0042DE20
{
	int frame = Frame % BeaconManager.RadarBeaconAnimPeriod; // RA2: as above
	if (frame < BeaconManager.RadarBeaconFrameCount + 1 || toclear) { // RA2: as above
		Point2D pt = Map.Coord_To_Radar_Pixel(BeaconCoord, true); // RA2: as above
		if (frame < BeaconManager.RadarBeaconFrameCount && !toclear) { // RA2: as above
			Draw_Shape(*surface, *ColorSchemes[Houses[HouseID]->Scheme]->Converter, RadarBeaconArt, frame, pt, bounds, (ShapeFlags_Type)0x600); // RA2: as above
		}
		int width = BeaconManager.RadarBeaconSize.X; // RA2: as above
		int height = BeaconManager.RadarBeaconSize.Y; // RA2: as above
		Rect box(pt.X - width / 2, pt.Y - height / 2, width, height); // RA2: the marker's rectangle
		Map.LastDrawRect = Intersect(Union(Map.LastDrawRect, box.Bias_To(Map.RadarRect)), Map.RadarRect, (int *)NULL, (int *)NULL); // RA2: the part of the sidebar the radar has to copy
		for (int y = box.Y; y < box.Y + box.Height; y++) { // RA2: the radar background is redrawn under the marker
			for (int x = box.X; x < box.X + box.Width; x++) { // RA2: as above
				Map.Radar_Pixel(Point2D(x, y)); // RA2: as above
			}
		}
	}
}

/// <summary>
/// Whether the player may see the beacon: it is active and its owner is allied with the player (both ways) and not defeated.
/// </summary>
inline bool BeaconClass::Is_Visible_To_Player(void) const // RA2: 0x0042E080   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	if (IsActive && PlayerPtr->Is_Ally((HousesType)HouseID) && Houses[HouseID]->Is_Ally(PlayerPtr) && !Houses[HouseID]->IsDefeated) { // RA2: as above
		return(true); // RA2: as above
	}
	return(false); // RA2: as above
}





/// <summary>
/// Deletes every beacon and clears the slots.
/// </summary>
// level-2 1.001: twin of 0x2e140 (claimed in src/ra2/Beacon.CPP as Clear_Slots; twins1)














/// <summary>
/// Loads the beacon art for the tactical view and the radar, and keeps the sizes and frame counts.
/// </summary>
// level-2 1.001: twin of 0x2e190 (claimed in src/ra2/Beacon.CPP as Load_Art; twins1)





























/// <summary>
/// Adds a beacon of the house, in its first free slot when id is -1 or else in the given slot (replacing the one there). In a network game it announces the beacon.
/// </summary>
// level-2 1.001: twin of the claimed ra2 BeaconManagerClass::Place 0x42e340 removed (port3, W51)
























































/// <summary>
/// Whether the house has a free beacon slot.
/// </summary>
// level-2 1.001: twin of 0x2e6b0 (claimed in src/ra2/Beacon.CPP as CanPlaceBeacon; twins1)









// level-2 1.001: REMOVED Beacon_Zero_Point - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller







/// <summary>
/// Starts editing the beacon near the position, if there is one.
/// </summary>
// level-2 1.001: twin of 0x2e6f0 (claimed in src/ra2/Beacon.CPP as Select_Beacon; twins1)










/// <summary>
/// Stops editing every beacon.
/// </summary>
// level-2 1.001: BeaconManagerClass::Clear_Selection has the same body as ?Unselect_All@BeaconManagerClass@@QAEXXZ in src/ra2/Beacon.CPP (claimed 0x2e7e0); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Finds a beacon within 128 leptons of the position.
/// </summary>
// level-2 1.001: twin of 0x2e810 (claimed in src/ra2/Beacon.CPP as FindBeaconAt; twins1)













/// <summary>
/// Finds the beacon that is being edited, for the given house or for any house when it is -1.
/// </summary>
// level-2 1.001: twin of 0x2e8f0 (claimed in src/ra2/Beacon.CPP as FindSelected; twins1)



















/// <summary>
/// Removes a beacon: the one in the slot of the house, or with -1 and -1 the beacon that is being edited. A beacon of the player is announced to the other players.
/// </summary>
void BeaconManagerClass::Remove_Beacon(int house, int id) // RA2: 0x0042E990
{
	if (AllocatedCount) { // RA2: as above
		bool selected; // RA2: as above
		BeaconClass * beacon; // RA2: as above
		selected = house == -1 && id == -1; // RA2: as above
		if (selected) { // RA2: as above
			beacon = FindSelected(-1); // RA2: as above
		} else {
			beacon = Beacons[house][id]; // RA2: as above
		}
		if (beacon) { // RA2: as above
			int owner = beacon->HouseID; // RA2: as above
			if (owner != PlayerPtr->HeapID && selected) { // RA2: an ally's beacon is only hidden, not deleted
				beacon->IsActive = 0; // RA2: as above
				beacon->IsFlashing = 0; // RA2: as above
				return; // RA2: as above
			}
			if (beacon->Is_Visible_To_Player()) { // RA2: as above
				beacon->Draw_On_Radar(Map.RadarSurface, Map.RadarSurface->Get_Rect(), true); // RA2: restores the radar under the marker
			}
			delete beacon; // RA2: as above
			for (int slot = 0; slot < 3; slot++) { // RA2: as above
				if (beacon == Beacons[owner][slot]) { // RA2: as above
					Beacons[owner][slot] = NULL; // RA2: as above
					AllocatedCount--; // RA2: as above
					if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH && owner == PlayerPtr->HeapID && selected) { // RA2: the player's own beacon in a network game is announced
						BeaconPacket packet; // RA2: as above
						packet.Command = 0x21; // RA2: as above
						strcpy(packet.Name, Wide_To_Narrow(Session.Players[0]->Name)); // RA2: as above
						packet.House = (unsigned char)owner; // RA2: as above
						packet.ID = (unsigned char)slot; // RA2: as above
						for (int player = 1; player < Session.Players.Count(); player++) { // RA2: as above
							DebugString("Sending beacon delete to %s\n", Session.Players[player]); // RA2: as above
							Ipx.Send_Global_Message(&packet, 0x3D, 1, &Session.Players[player]->Address); // level-2 1.001: no port/packet ID (was RA2: as above)
						}
					}
					return; // RA2: as above
				}
			}
		}
	}
}

// level-2 1.001: REMOVED BeaconManagerClass::Remove_All_Beacons - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller













/// <summary>
/// Sets the text of a beacon: the one being edited when house and slot are both -1, else the one in the slot. A text the player typed is sent to the other players when it is done.
/// </summary>
// level-2 1.001: twin of the claimed ra2 BeaconManagerClass::Set_Text 0x42eb70 removed (port3, W51)










































/// <summary>
/// Marks the beacons of allies on the radar, during the lit phase of the animation.
/// </summary>
// level-2 1.001: twin of the claimed ra2 BeaconManagerClass::Draw_Radar 0x42ee00 removed (port3, W51)













/// <summary>
/// Whether a visible beacon of an ally exists and the radar animation is in its lit phase.
/// </summary>
// level-2 1.001: twin of 0x2eee0 (claimed in src/ra2/Beacon.CPP as Is_Flashing; twins1)




















