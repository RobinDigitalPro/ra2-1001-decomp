// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _mixfile.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: ExpandMix 0x81f790 (0xd210/0xd250), ScenarioMixFiles 0x81f7c0 (0xd290/0xd2d0; startup.cpp calls it MixList_81F7C0), MapsMixLocal 0x81f7a8 (0xd310/0xd350), MoviesMixLocal 0x81f7e0 (0xd390/0xd3d0), in the 1.001 initializer order

#include "always.h"
#include "vector.h"
#include "_mixfile.h"

DynamicVectorClass<MFCD *> ExpandMix;
DynamicVectorClass<MFCD *> ScenarioMixFiles;
DynamicVectorClass<MFCD *> MapsMixLocal;
MFCD * MultiMix; // level-2 1.001: .bss 0x81f7d8, this module by retail data order (end phase, data2)
DynamicVectorClass<MFCD *> MoviesMixLocal;
MixFileClass * GameMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f7f8; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * Mix_81F7FC; // level-2 1.001 (dat1): defined in its module (retail 0x81f7fc; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * TheaterData; // level-2 1.001 (dat1): defined in its module (retail 0x81f800; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * TheaterDat; // level-2 1.001 (dat1): defined in its module (retail 0x81f804; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * GenericMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f808; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * IsometricTheaterData; // level-2 1.001 (dat1): defined in its module (retail 0x81f80c; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * IsoGenericMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f810; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * MoviesMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f814; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * Mix_81F818; // level-2 1.001 (dat1): defined in its module (retail 0x81f818; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * MainMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f81c; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * ConquerMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f820; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * CameoMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f824; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * CacheMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f828; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * LocalMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f82c; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * NeutralMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f830; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * MapsMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f834; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * SideCDMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f838; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * Mix_81F83C; // level-2 1.001 (dat1): defined in its module (retail 0x81f83c; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * SideCMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f840; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
MixFileClass * SideNCMix; // level-2 1.001 (dat1): defined in its module (retail 0x81f844; was src/game/linkglobals.cpp; owner evidence A (_mixfile MoviesMixLocal < _palette); M)
