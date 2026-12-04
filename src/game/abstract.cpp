// RA2 1.001 module for the base class for game objects.
// The module spans two files because the halves use different declarations of the same classes.
// abstract.cpp (game headers) has 13 claims (RVAs 0xacb0..0xae80).
// abstract_extended.cpp (reconstructed declarations) has 45 claims (RVAs 0xfd20..0x103a0).
// derived from mischa85/RedAlert2 src/abstract.cpp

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

/* $Header: /CounterStrike/ABSTRACT.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : ABSTRACT.CPP                                                 *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 01/26/95                                                     *
 *                                                                                             *
 *                  Last Update : July 10, 1996 [JLB]                                          *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   AbstractClass::Debug_Dump -- Display debug information to mono screen.                    *
 *   AbstractClass::Distance -- Determines distance to target.                                 *
 *   AbstractTypeClass::AbstractTypeClass -- Constructor for abstract type objects.            *
 *   AbstractTypeClass::Coord_Fixup -- Performs custom adjustments to location coordinate.     *
 *   AbstractTypeClass::Full_Name -- Returns the full name (number) of this object type.       *
 *   AbstractTypeClass::Get_Ownable -- Fetch the ownable bits for this object.                 *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
#define RA2_GEO_DROP (GEO_NONE_REDECL) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: MERGED module start: the initializers of TU_40ACB0.cpp are this module's own
#include "always.h"
#include "geometry.h" // level-2 1.001: MERGED module start: the own geometry constants of this module (were TU_40ACB0.cpp)
#include "rect.h" // level-2 1.001: MERGED module start: this module's RECT_NONE copy follows COORD_NONE (merge2)

// The remaining definitions in this translation unit are the geometry constants.





// AbstractClass::AbstractClass(NoInitClass const &) 0x40ff60 is defined (and claimed) in src/game/abstract.cpp: one definition per function (end phase, link3).



































/// <summary>
/// Determines if this object is inactive.
/// The bare abstract object is never a participant in the game, so it always
/// reports inactive. Objects that can be placed in the world override this.
/// </summary>
/// <returns>bool; Is the object inactive?</returns>
// level-2 1.001: REMOVED AbstractClass::Is_Inactive - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim







// RA2: Is_Techno is not defined here: Is_Inactive (0x004101E0) is directly followed by IsDirty (0x004101F0).








/// <summary>
/// Severs any references this object holds to the target.
/// This routine is called on every object when one of them is about to be
/// destroyed, so that nothing is left pointing at the corpse.
/// </summary>
/// <param name="target">The object that is about to disappear.</param>
/// <param name="all">Should every reference be severed, including cargo and radio links?</param>
// level-2 1.001: REMOVED AbstractClass::Detach - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim






// RA2: Get_Object_Size_Delta is not in RA2's vtables (see abstract.h).


/// <summary>
/// Fetches the house that owns this object.
/// The bare abstract object belongs to nobody. Ownable objects override this.
/// </summary>
/// <returns>Returns with the owning house, or HOUSE_NONE when the object is unowned.</returns>
// level-2 1.001: REMOVED AbstractClass::Owner - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim







/// <summary>
/// Fetches the house object that owns this object.
/// </summary>
/// <returns>Returns with a pointer to the owning house, or NULL when the object
/// is unowned.</returns>
// level-2 1.001: REMOVED AbstractClass::Owner_HouseClass - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim







/// <summary>
/// Fetches this object's index within its heap.
/// </summary>
/// <returns>Returns with the heap index, or zero for an object that does not
/// live in a heap.</returns>
// level-2 1.001: REMOVED AbstractClass::Fetch_Heap_ID - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim







/***********************************************************************************************
 * ObjectClass::Center_Coord -- Fetches the center coordinate for the object.                  *
 *                                                                                             *
 *    This routine will return the center coordinate for the object. The center coordinate is  *
 *    typically the coordinate recorded in the object structure. Exceptions to this include    *
 *    the trees and other terrain elements.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the coordinate that is considered the center point of this object.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/21/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
// level-2 1.001: AbstractClass::Center_Coord has the same 1.001 decoration as ?Center_Coord@AbstractClass@@UBE?AVCoord@@XZ in src/game/abstract.cpp (claimed 0x10260); this unclaimed second copy is removed (dedupe link5)


/// <summary>
/// Fetches the coordinate that others should move toward.
/// Objects with a distinguished approach point -- a building's entry cell, say --
/// override this. By default an object is approached at its center.
/// </summary>
/// <returns>Returns with the coordinate another object should head for.</returns>
// level-2 1.001: AbstractClass::Destination_Coord has the same 1.001 decoration as ?Destination_Coord@AbstractClass@@UBE?AVCoord@@PAVTechnoClass@@@Z in src/game/abstract.cpp (claimed 0x10290); this unclaimed second copy is removed (dedupe link5)


/// <summary>
/// Determines if this object is resting on the ground.
/// </summary>
/// <returns>bool; Is the object on the ground?</returns>
// level-2 1.001: REMOVED AbstractClass::On_Ground - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim





/// <summary>
/// Determines if this object is airborne.
/// </summary>
/// <returns>bool; Is the object in the air?</returns>
// level-2 1.001: REMOVED AbstractClass::In_Air - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim





/// <summary>
/// Fetches this object's coordinate.
/// Defaults to the center coordinate; objects that are located by some other
/// reference point override this.
/// </summary>
/// <returns>Returns with the object's coordinate.</returns>
// level-2 1.001: REMOVED AbstractClass::As_Coord - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim










// level-2 1.001: REMOVED AbstractClass::Unknown_Virtual_0 - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim





// level-2 1.001: REMOVED AbstractClass::Set_Notice - virt1: twin of the claimed src/game/abstract.cpp body; the ra2 AbstractClass view now uses this m85 name, so every vtable slot reaches the claim


