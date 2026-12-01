/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/
#define RA2_GEO_DROP (GEO_ZERO | GEO_CELL_NONE | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: MERGED (merge5): this module-start block 0x11e450..0x11e600 is this file's except CELL_NONE (ra2 Ion.cpp's copy, read by its code)
#include "always.h"
#include "geoconst1.h" // level-2 1.001: per-module geometry constants

#include "ion.h"

#include "_convert.h"
#include "_map.h"
#include "_mixfile.h"
#include "_rect.h"
#include "_rules.h"
#include "_surface.h"
#include "aircraft.h"
#include "anim.h"
#include "building.h"
#include "ccrand.h"
#include "cell.h"
#include "combat.h"
#include "convert.h"
#include "data.h"
#include "draw.h"
#include "foot.h"
#include "globals.h"
#include "gscreen.h"
#include "house.h"
#include "language\language.h"
#include "laser.h"
#include "lightcon.h"
#include "mixfile.h"
#include "mouse.h"
#include "rules.h"
#include "scenario.h"
#include "scheme.h"
#include "session.h"
#include "sun.h"
#include "theme.h"
#include "shapeset.h" // RA2: the image data
#include "tactical.h" // RA2: Pixel_To_Z_Lepton
#include "_tactica.h" // RA2: TacticalMap
#include "vector.h" // RA2: the lists
#include "revent.h" // RA2: the radar event
#include "voc.h" // RA2: the sounds
#include "stringtable.h" // RA2: the text comes from the string table
#include "swizzle.h" // RA2: Swizzle_Pointer
#include "vox.h"

#include "color.hh"
#include "ftimer.h"
#include "geoconst2.h" // level-2 1.001: this module holds its own copy (per-TU constant addresses)


extern int MuteSWLaunches; // RA2: 0x00A3D548

void Combat_Lighting(Coord coord, int damage, WarheadTypeClass const * warhead, int forced, int flags); // RA2: 0x0047F600; combat.h declares the call with one argument less (bool forced)

enum { RADAREVENT_SUPERWEAPON_ACTIVATED = 13 }; // RA2: the radar event of a storm that has broken

/*
**	RA2: the color scheme lists the storm tints (0x00603640 walks them, 0x00603C10 counts the schemes of a list).
**	The color scheme table is not reconstructed yet.
*/
struct SchemeListIterator { // RA2: as above
	DynamicVectorClass<ColorScheme *> * Next(void); // RA2: 0x00603640; the next list, NULL at the end
	int Bucket; // RA2: +0x0
	int Index; // RA2: +0x4
	bool Done; // RA2: +0x8
	SchemeListIterator(void) : Bucket(0), Index(0), Done(false) {} // RA2: as above
};
int Scheme_List_Count(void); // RA2: 0x00603C10

/*
**	RA2: the nuke flash is the storm's lighting state (0x0051FC60 and 0x0051FC70 read it).
*/
struct NukeFlash { // RA2: as above
	static bool IsFadingIn(void); // RA2: 0x0051FC60
	static bool IsFadingOut(void); // RA2: 0x0051FC70
};

// level-2 1.001: the storm statics are defined once, in src/ra2/Ion.cpp (twins1)














/// <summary>
/// Clears the ion storm state back to its dormant condition.
/// This routine is called as a scenario is being set up, so that no storm or pending
/// storm is carried over from the previous mission.
/// </summary>
// level-2 1.001: twin of 0x11e830; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)


















/// <summary>
/// Saves the ion storm state to the save game stream.
/// </summary>
/// <returns>Returns with the result of the last stream operation attempted.</returns>
// level-2 1.001: twin of 0x11e930; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)

































































/// <summary>
/// Loads the ion storm state from the save game stream.
/// </summary>
/// <returns>Returns with the result of the last stream operation attempted.</returns>
/// <remarks>Only the bookkeeping is restored here. Post_Load_Game must still call
/// Apply_Secondary_Effect to put the world back into its storm bound state.</remarks>
// level-2 1.001: twin of 0x11eb20; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)
















































































// level-2 1.001: REMOVED IonStormClass::Set_Ion_Storm_Active - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller












/// <summary>
/// Starts an ion storm, or schedules one to arrive later.
/// When a warning period is asked for, this routine merely arms the countdown and
/// returns; the storm itself begins when the AI process works the countdown down to
/// zero. Otherwise the storm breaks immediately -- ion sensitive locomotors lose power
/// (aircraft rather dramatically), the world takes on the ion tint, and the storm theme
/// replaces whatever was playing. A storm already in progress is left undisturbed.
/// </summary>
/// <param name="duration">The number of game frames the storm should last.</param>
/// <param name="warning">The number of game frames to wait before the storm breaks. Use
/// zero to start it right now.</param>
// level-2 1.001: twin of 0x11ee70; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)



















































/// <summary>
/// Brings the ion storm to an end.
/// This routine restores everything the storm took away -- power comes back to the ion
/// sensitive locomotors, the ambient light and the color tinting return to normal, and
/// the music that was playing when the storm rolled in is resumed. The screen static is
/// shown while the palettes are rebuilt, since that is a lengthy business.
/// </summary>
// level-2 1.001: twin of 0x11f0f0; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)







// level-2 1.001: LINK IonStormClass::Ion_Storm_Stop is defined out of line once, as ?Ion_Storm_Stop@IonStormClass@@SIXXZ in src/ra2/Ion.cpp (claimed 0x11f110); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void IonStormClass::Ion_Storm_Stop(void) // RA2: the storm is over (0x51FBD0)
{
	if (IsActive) { // RA2: as above
		IsActive = false; // RA2: as above
		Coords = CELL_NONE; // RA2: as above
		Owner = NULL; // RA2: as above
		if (NukeFlashState != 1) { // RA2: as above
			Scen->DesiredAmbientLight = Scen->AmbientLight; // RA2: as above
			Set_Lighting(-1, -1, -1, false); // RA2: as above
			Map.Flag_To_Redraw(GS_REDRAW_TACTICAL); // RA2: as above
		}
	}
}


// level-2 1.001: declared bool (its caller SuperClass::Discharged 0x292730 tests al). VC6 evaluates the
// returned || expression as int, so this still emits the original xor eax,eax / mov eax,1 at 0x51F170;
// an if/return(1)/return(0) form in a bool function would give xor al,al / mov al,1 instead.
// level-2 1.001: twin of 0x11f170; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)





/// <summary>
/// Determines if an ion storm is currently raging.
/// </summary>
/// <returns>bool; Is an ion storm in progress?</returns>
// level-2 1.001: twin of 0x11f190; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)





// level-2 1.001: twin of 0x11f1a0; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)





// level-2 1.001: REMOVED NukeFlash::IsFadingOut - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller





// level-2 1.001: twin of 0x11f1c0; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)





/// <summary>
/// Strikes the specified cell with a bolt of lightning.
/// This routine handles the whole spectacle -- the thunderclap, the explosion animation,
/// the combat lighting flash, and the damage inflicted on whatever was unlucky enough to
/// be standing there. Debris is thrown up if something was destroyed or the terrain was
/// altered, and a jagged laser trail is drawn from the strike point up into the sky.
/// </summary>
void IonStormClass::Lightning_Bolt(Cell cell)
{
	CellClass & cellptr = Map[cell]; // RA2: Lightning_Bolt at 0x51FC90 matches only so
	int half = ((ShapeSet const *)Rule->WeatherConBolts[0]->Get_Image_Data())->Get_Height() / 2; // RA2: as above
	int height = TacticalMap->Pixel_To_Z_Lepton(half); // RA2: as above
	Coord coord(cell, cellptr.Height * LEVEL_LEPTON_H + height + (cellptr.IsUnderBridge ? BRIDGE_LEPTON_HEIGHT : 0)); // RA2: as above
	if (coord == COORD_NONE) { // RA2: as above
		return; // RA2: as above
	}
	int pick = Scen->RandomNumber(); // RA2: as above
	AnimTypeClass const * type = Rule->WeatherConClouds[(unsigned)pick % Rule->WeatherConClouds.Count()]; // RA2: as above
	AnimClass * anim = new AnimClass(type, coord, 0, 1, ShapeFlags_Type(0x600), 0); // RA2: as above
	CloudsManifesting.Add(anim); // RA2: as above
	CloudsPresent.Add(anim); // RA2: as above
} // RA2: Lightning_Bolt at 0x51FC90 has no Rule, IonStormWarhead, Height and 6 more


void IonStormClass::Lightning_Strike(Coord coord) // RA2: the bolt of a cloud lands (0x51FE50)
{
	CellClass & cellptr = Map[coord]; // RA2: as above
	Coord center = Coord(cellptr.Cell_Coord()); // RA2: as above
	int pick = Scen->RandomNumber(); // RA2: as above
	AnimTypeClass const * type = Rule->WeatherConBolts[(unsigned)pick % Rule->WeatherConBolts.Count()]; // RA2: as above
	AnimClass * bolt = new AnimClass(type, center, 0, 1, ShapeFlags_Type(0x600), 0); // RA2: as above
	BoltsPresent.Add(bolt); // RA2: as above

	Cell cell = cellptr.Fetch_CellID(); // RA2: as above
	int level = cellptr.Height; // RA2: as above
	Coord where(cell, (cellptr.IsUnderBridge ? BRIDGE_LEPTON_HEIGHT : 0) + level * LEVEL_LEPTON_H); // RA2: as above
	if (where == COORD_NONE) { // RA2: as above
		return; // RA2: as above
	}
	if (Rule->LightningSounds.Count() > 0) { // RA2: as above
		int sound = Scen->RandomNumber(); // RA2: as above
		VocClass::PlayAt(Rule->LightningSounds[(unsigned)sound % Rule->LightningSounds.Count()], where, NULL); // RA2: as above
	}
	LandType land = cellptr.Land_Type(); // RA2: as above
	int damage = Rule->LightningDamage; // RA2: as above
	AnimTypeClass const * anim = Combat_Anim(damage, Rule->LightningWarhead, land, where); // RA2: as above
	new AnimClass(anim, where, 0, 1, ShapeFlags_Type(0x2600), Get_Explosion_Z(where)); // RA2: as above

	bool changed = false; // RA2: as above
	ObjectClass * building = cellptr.Cell_Building(); // RA2: as above
	ObjectClass * object = cellptr.Cell_Techno(); // RA2: as above
	bool sheltered = object != NULL && object->Fetch_RTTI() == RTTI_INFANTRY; // RA2: as above
	if (building == NULL && object == NULL) { // RA2: as above
		switch (cellptr.Land_Type()) { // RA2: as above
			case LAND_ROAD: // RA2: as above
			case LAND_ROCK: // RA2: as above
			case LAND_WALL: // RA2: as above
			case LAND_WEEDS: // RA2: as above
				changed = true; // RA2: as above
				break; // RA2: as above
		}
	}
	Combat_Lighting(where, damage, Rule->LightningWarhead, 0, 0); // RA2: 0x0047F600 takes the forced flag as an int and a fifth argument, the flags
	Explosion_Damage(where, damage, NULL, Rule->LightningWarhead, true); // RA2: as above
	if (building != cellptr.Cell_Building() || object != cellptr.Cell_Techno() || cellptr.Height != level) { // RA2: as above
		changed = true; // RA2: as above
	}
	if (!sheltered && changed) { // RA2: as above
		int count = Random_Pick(2, 4); // RA2: as above
		for (int index = 0; index < count; index++) { // RA2: as above
			new AnimClass(Rule->MetallicDebris[Random_Pick(0, Rule->MetallicDebris.Count() - 1)], where, 0, 1, ShapeFlags_Type(0x600), 0); // RA2: as above
		}
	}
}


// level-2 1.001: REMOVED IonStormClass::AI - uncalled extra, m85 1.006 definition, no 1.001 counterpart (extra1 class 2m); extra2 qualified-name review + whole-object gate










































































































/// <summary>
/// Re-applies the visible effects of an ion storm.
/// This routine is used to put the world back into the state a raging storm leaves it
/// in -- ion sensitive locomotors shut down, the ambient light dimmed, and every tile
/// drawer and color scheme tinted. The save game loader calls this after restoring a
/// scenario that was saved while a storm was in progress.
/// </summary>
/// <param name="do_static">Should the screen static be shown while the tinting proceeds?</param>
// level-2 1.001: twin of 0x11fcb0; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)
















// level-2 1.001: IonStormClass::Start_Nuke_Flash has the same body as ?Start_Nuke_Flash@IonStormClass@@SIXXZ in src/ra2/Ion.cpp (claimed 0x11fde0); this unreferenced second copy is removed (dedupe twin1)


// level-2 1.001: LINK IonStormClass::End_Nuke_Flash is defined out of line once, as ?End_Nuke_Flash@IonStormClass@@SIXXZ in src/ra2/Ion.cpp (claimed 0x11fec0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void IonStormClass::End_Nuke_Flash(void) // RA2: back to the storm light or the scenario light for 15 frames (0x520980)
{
	NukeFlashState = 2; // RA2: as above
	NukeFlashStart = Frame; // RA2: as above
	NukeFlashDelay = 15; // RA2: as above
	if (IsActive) { // RA2: as above
		Scen->DesiredAmbientLight = Scen->IonAmbientLight; // RA2: as above
		Set_Lighting(Scen->IonRedTint * 1000 / 100, // RA2: as above
			Scen->IonGreenTint * 1000 / 100, // RA2: as above
			Scen->IonBlueTint * 1000 / 100, true); // RA2: as above
	} else {
		Scen->DesiredAmbientLight = Scen->AmbientLight; // RA2: as above
		Set_Lighting(-1, -1, -1, false); // RA2: as above
	}
	Map.Flag_To_Redraw(GS_REDRAW_TACTICAL); // RA2: as above
}


// level-2 1.001: LINK IonStormClass::Set_Scheme_Lighting is defined out of line once, as ?Adjust_Scheme_Set_Tints@@YIXHHH_N@Z in src/ra2/Ion.cpp (claimed 0x11ffc0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void IonStormClass::Set_Scheme_Lighting(int red, int green, int blue, bool unknown4) // RA2: tints the converters of the color scheme lists (0x520A80)
{
	SchemeListIterator iterator; // RA2: as above
	for (DynamicVectorClass<ColorScheme *> * list = iterator.Next(); list != NULL; list = iterator.Next()) { // RA2: as above
		int count = Scheme_List_Count(); // RA2: as above
		for (int index = 0; index < count; index++) { // RA2: as above
			((LightConvertClass *)(*list)[index]->Converter)->Apply_Tint(red, green, blue, unknown4); // RA2: as above
		}
	}
}


void IonStormClass::Set_Lighting(int red, int green, int blue, bool unknown4) // RA2: tints every tile drawer and color scheme (0x520B00)
{
	int index; // RA2: as above
	for (index = 0; index < TileDrawers.Count(); index++) { // RA2: as above
		TileDrawers[index]->Apply_Tint(red, green, blue, unknown4); // RA2: as above
	}
	for (index = 0; index < ColorSchemes.Count(); index++) { // RA2: as above
		if (ColorSchemes[index]->IntensityLevels > 1) { // RA2: as above
			((LightConvertClass *)ColorSchemes[index]->Converter)->Apply_Tint(red, green, blue, unknown4); // RA2: as above
		}
	}
	Set_Scheme_Lighting(red, green, blue, unknown4); // RA2: as above
	Map.Update_Cell_Colors(); // RA2: as above
}


// level-2 1.001: twin of 0x120130; the 1.001 body is claimed in src/ra2/Ion.cpp (one definition, twins1)








