// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// Adapted from gibbo101/ra2-decomp src/const.cpp (commit in W/analysis/references_gpl_20261118/provenance.json)
#define RA2_GEO_DROP (GEO_NONE_REDECL) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h) // level-2 1.001: MERGED module start: the initializers of TU_482FA0.cpp are this module's own
#include "always.h"
#include "rect.h" // level-2 1.001: before geometry.h: this module's zero rectangle opens its initializers (merge4)
#include "geometry.h"
#include <math.h>
#include "coord.h"
#include "globals.h"

// level-2: adopted from gibbo101 const.cpp (1.001 initializer 0x483170)
Coord const StoppingCoordAbs[5] = {
	Coord(CELL_LEPTON_W / 2,     CELL_LEPTON_H / 2, 0),
	Coord(CELL_LEPTON_W / 4,     CELL_LEPTON_H / 4, 0),
	Coord(3 * CELL_LEPTON_W / 4, CELL_LEPTON_H / 4, 0),
	Coord(CELL_LEPTON_W / 4,     3 * CELL_LEPTON_H / 4, 0),
	Coord(3 * CELL_LEPTON_W / 4, 3 * CELL_LEPTON_H / 4, 0)
};
extern char const * const ArmorName[ARMOR_COUNT] = {"none", "flak", "plate", "light", "medium", "heavy", "wood", "steel", "concrete", "special_1", "special_2"}; // level-2 1.001 (dat1): retail 0x788e28, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.rdata ccini < const < drive); M)
extern char const * const CrateNames[CRATE_COUNT] = {"Money", "Unit", "HealBase", "Cloak", "Explosion", "Napalm", "Squad", "Darkness", "Reveal", "Armor", "Speed", "Firepower", "ICBM", "Invulnerability", "Veteran", "IonStorm", "Gas", "Tiberium", "Pod"}; // level-2 1.001 (dat1): retail 0x788e54, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.rdata ccini < const < drive); M)
char const * LandNames[LAND_COUNT] = {"Clear", "Road", "Water", "Rock", "Wall", "Tiberium", "Beach", "Rough", "Ice", "Railroad", "Tunnel", "Weeds"}; // level-2 1.001 (dat1): retail 0x7be9ac, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims))
char const * SpeedNames[SPEED_COUNT] = {"Foot", "Track", "Wheel", "Hover", "Winged", "Float", "Amphibious", "FloatBeach"}; // level-2 1.001 (dat1): retail 0x7be9dc, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims))
char const * LayerNames[5] = {"Underground", "Surface", "Ground", "Air", "Top"}; // level-2 1.001 (dat1): retail 0x7be9fc, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims))
int CrateShares[CRATE_COUNT] = {50, 20, 1, 3, 5, 5, 20, 1, 1, 10, 10, 10, 1, 3, 1, 1, 1, 1, 1}; // level-2 1.001 (dat1): retail 0x7bea10, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims))
AnimType CrateAnims[CRATE_COUNT] = {ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE, ANIM_NONE}; // level-2 1.001 (dat1): retail 0x7bea5c, defined in its module (was src/game/linkglobals.cpp; owner evidence A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims))

#include "ground.hh"
GroundType Ground[LAND_COUNT];
