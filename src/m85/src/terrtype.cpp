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

/* $Header: /CounterStrike/TDATA.CPP 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : TDATA.CPP                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : May 2, 1994                                                  *
 *                                                                                             *
 *                  Last Update : July 19, 1996 [JLB]                                          *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   TerrainTypeClass::As_Reference -- Fetches a reference to the terrain type object specified*
 *   TerrainTypeClass::Create_And_Place -- Creates and places terrain object on map.           *
 *   TerrainTypeClass::Create_On_Of -- Creates a terrain object from type.                     *
 *   TerrainTypeClass::Display -- Display a generic terrain object.                            *
 *   TerrainTypeClass::From_Name -- Convert name to terrain type.                              *
 *   TerrainTypeClass::Init -- Loads terrain object shape files.                               *
 *   TerrainTypeClass::Init_Heap -- Initialize the terrain object heap.                        *
 *   TerrainTypeClass::Occupy_List -- Returns with the occupy list for the terrain object type.*
 *   TerrainTypeClass::One_Time -- Performs any special one time processing for terrain types. *
 *   TerrainTypeClass::Overlap_List -- Fetches the overlap list for the terrain type.          *
 *   TerrainTypeClass::Prep_For_Add -- Prepares to add terrain object.                         *
 *   TerrainTypeClass::TerrainTypeClass -- The general constructor for the terrain type objects*
 *   TerrainTypeClass::operator delete -- Returns a terrain type object back to the mem pool.  *
 *   TerrainTypeClass::operator new -- Allocates a terrain type object from special pool.      *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#define INCLUDE_COM
#include "always.h"
#include "ccfile.h"
#include "data.h"

#include "terrtype.h"

#include "_map.h"
#include "_mixfile.h"
#include "_rules.h"
#include "_theater.h"
#include "findmake.h"
#include "globals.h"
#include "incdec.h"
#include "mixfile.h"
#include "rules.h"
#include "shapeset.h"
#include "sun.h"
#include "terrain.h"
#include "terrtype.h"
#include "tracker.h"

static Cell const _OccupyLists[BSIZE_COUNT][10] = {
	/* BSIZE_11,	*/	{ Cell(0, 0), REFRESH_EOL },
	/* BSIZE_21,	*/	{ Cell(0, 0), Cell(1, 0), REFRESH_EOL },
	/* BSIZE_12,	*/	{ Cell(0, 0), Cell(0, 1), REFRESH_EOL },
	/* BSIZE_22,	*/	{ Cell(0, 0), Cell(1, 0), Cell(0, 1), Cell(1, 1), REFRESH_EOL },
	/* BSIZE_23,	*/	{ Cell(0, 0), Cell(1, 0), Cell(0, 1), Cell(1, 1), Cell(0, 2), Cell(1, 2), REFRESH_EOL },
	/* BSIZE_32,	*/	{ Cell(0, 0), Cell(1, 0), Cell(2, 0), Cell(0, 1), Cell(1, 1), Cell(2, 1), REFRESH_EOL },
	/* BSIZE_33,	*/	{ Cell(0, 0), Cell(1, 0), Cell(2, 0), Cell(0, 1), Cell(1, 1), Cell(2, 1), Cell(0, 2), Cell(1, 2), Cell(2, 2), REFRESH_EOL },
	/* BSIZE_35,	*/	{ Cell(0, 0), Cell(1, 0), Cell(2, 0), Cell(3, 0), Cell(0, 1), Cell(1, 1), Cell(2, 1), Cell(3, 1), REFRESH_EOL },
	/* BSIZE_42,	*/	/// NOT SET
	/* BSIZE_33_REF	*/	/// NOT SET
	/* BSIZE_13,	*/	/// NOT SET
	/* BSIZE_31,	*/	/// NOT SET
	/* BSIZE_43,	*/	/// NOT SET
	/* BSIZE_14,	*/	/// NOT SET
	/* BSIZE_15,	*/	/// NOT SET
	/* BSIZE_26,	*/	/// NOT SET
	/* BSIZE_25,	*/	/// NOT SET
	/* BSIZE_53,	*/	/// NOT SET
	/* BSIZE_44,	*/	/// NOT SET
	/* BSIZE_34,	*/	/// NOT SET
	/* BSIZE_64,	*/	/// NOT SET
	/* BSIZE_00,	*/	/// NOT SET
};


/***********************************************************************************************
 * TerrainTypeClass::TerrainTypeClass -- The general constructor for the terrain type objects. *
 *                                                                                             *
 *    This is the constructor for terrain type objects. It is only used to construct the       *
 *    static (constant) terrain type objects.                                                  *
 *                                                                                             *
 * INPUT:   see below..                                                                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1994 JLB : Created.                                                                 *
 *=============================================================================================*/



/// <summary>
/// Constructs a terrain type without initializing it.
/// This constructor is used by the load process, which is about to overwrite every
/// member with the data recorded in the save file.
/// </summary>
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2da670, removed (link6)









/***********************************************************************************************
 * TerrainTypeClass::Init -- Loads terrain object shape files.                                 *
 *                                                                                             *
 *    This routine is used to load up the terrain object shape files.                          *
 *    The shape files loaded depends on theater.                                               *
 *                                                                                             *
 * INPUT:   theater  -- The theater to load the terrain shape data for.                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/16/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2da720, removed (link6)





















/***********************************************************************************************
 * TerrainTypeClass::From_Name -- Convert name to terrain type.                                *
 *                                                                                             *
 *    This routine is used to convert a text name into the matching                            *
 *    terrain type number. This is used during scenario initialization.                        *
 *                                                                                             *
 * INPUT:   name  -- The name to convert.                                                      *
 *                                                                                             *
 * OUTPUT:  Returns the TerrainType that matches the name specified. If                        *
 *          no match was found, then TERRAIN_NONE is returned.                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/16/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
TerrainType TerrainTypeClass::From_Name(char const * name)
{
	TerrainType index;

	if (name != NULL) {
		for (index = TERRAIN_FIRST; index < TerrainTypes.Count(); index++) {
			if (stricmp(name, TerrainTypes[index]->Name()) == 0) {
				return(index);
			}
		}
	}
	return(TERRAIN_NONE);
}


/***********************************************************************************************
 * TerrainTypeClass::Create_And_Place -- Creates and places terrain object on map.             *
 *                                                                                             *
 *    This support routine is used by the scenario editor to add a terrain object to the map.  *
 *                                                                                             *
 * INPUT:   cell  -- The cell to place the terrain object in.                                  *
 *                                                                                             *
 * OUTPUT:  bool; Was the placement successful?                                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/28/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2da820, removed (link6)








/***********************************************************************************************
 * TerrainTypeClass::Create_One_Of -- Creates a terrain object from type.                      *
 *                                                                                             *
 *    This is used to create a terrain object by using the terrain type as a guide. This       *
 *    routine is typically used by the scenario editor in order to place a terrain object      *
 *    onto the map.                                                                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the created terrain object or NULL if one couldn't be    *
 *          created.                                                                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1994 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * TerrainTypeClass::Occupy_List -- Returns with the occupy list for the terrain object type.  *
 *                                                                                             *
 *    This routine will return with the occupy list for the terrain object type. If there is   *
 *    no occupy list for this terrain object type, then a special zero length occupy list      *
 *    pointer is returned.                                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the terrain object's occupy list. A zero length list is  *
 *          returned in the case of no occupy list.                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/20/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2da890, removed (link6)










/// <summary>
/// Fetches the terrain type data from the INI database specified.
/// This routine reads the rules that make a terrain object what it is -- whether it is a
/// veinhole, whether it must sit on water, whether it burns or spawns tiberium -- along
/// with the artwork, foundation and animation settings it draws with.
/// </summary>
/// <returns>bool; Was the terrain type data read?</returns>
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2da8f0, removed (link6)











































/// <summary>
/// Adjusts the coordinate so that the object will rest on the ground.
/// This routine is used when a terrain object is placed, so that it never ends up
/// buried in the terrain at that location.
/// </summary>
/// <returns>Returns with the coordinate raised to ground level if it was below it.</returns>
Coord const TerrainTypeClass::Coord_Fixup(Coord const & coord) const
{
	Coord tmp = coord;
	if (tmp.Z < Map.Get_Height_GL(tmp)) {
		tmp.Z = Map.Get_Height_GL(tmp);
	}
	return(tmp);
}


















/// <summary>
/// Fetches the terrain type of the name specified, creating it if necessary.
/// This routine is used while the rules are being parsed, so that a terrain type may be
/// referred to before its own section has been reached.
/// </summary>
/// <returns>Returns with a pointer to the terrain type found or created.</returns>
// level-2 1.001: twin of src/ra2/unnamed/TU_6D9E50.cpp 0x2dace0, removed (link6)





/// <summary>
/// Fetches the RTTI type of this object.
/// </summary>
/// <returns>Returns with RTTI_TERRAINTYPE.</returns>
RTTIType TerrainTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_TERRAINTYPE);
}


/// <summary>
/// Fetches the size of this object as it appears in a save file.
/// This routine is used by the load and save logic. Save games written by an older
/// version of the game predate a couple of the members and are that much smaller.
/// </summary>
/// <param name="oldsave">Should the older save game layout be measured?</param>
/// <returns>Returns with the number of bytes this object occupies in the save file.</returns>
int TerrainTypeClass::Fetch_Object_Size(void) const
{
	return(sizeof(*this));
}


/// <summary>
/// Fetches the heap identifier of this terrain type.
/// </summary>
/// <returns>Returns with the index of this type within the terrain type heap.</returns>
int TerrainTypeClass::Fetch_Heap_ID(void) const
{
	return(HeapID);
}

