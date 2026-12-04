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
#ifndef RA2_GEO_BITS // level-2 1.001: per-module header statics; a module without a retail copy defines RA2_GEO_DROP
#define RA2_GEO_BITS // (an OR of these bits) before its first #include (evidence: agents/extra3 geoclass.json)
#define GEO_ZERO 0x1
#define GEO_SIZE_CELL_DIAGONAL 0x2
#define GEO_LEPTONS_PER_PIXELS 0x4
#define GEO_PIXELS_PER_LEPTON 0x8
#define GEO_RADIANS45 0x10
#define GEO_RADIANS_60 0x20
#define GEO_ANGLE_90 0x40
#define GEO_LEVEL_LEPTON_H 0x80
#define GEO_CELL_SLOPE_ANGLE 0x100
#define GEO_CELL_DIAG_TILT 0x200
#define GEO_BRIDGE_LEPTON_HEIGHT 0x400
#define GEO_CELL_NONE 0x800
#define GEO_COORD_NONE 0x1000
#define GEO_RECT_NONE 0x2000
#define GEO_NONE_REDECL 0x4000 // level-2 1.001: RA2_GEO_DROP bit: no extern redeclaration of CELL_NONE / COORD_NONE after their definition (globals.h; merge3)
#ifndef RA2_GEO_DROP
#define RA2_GEO_DROP 0
#endif
#endif

#include "coord.h"
#include "ftimer.h"

#include "action.hh"
#include "anim.hh"
#include "armor.hh"
#include "crate.hh"
#include "ground.hh"
#include "house.hh"
#include "land.hh"
#include "mission.hh"
#include "source.hh"
#include "special.hh"
#include "speed.hh"
#include "theater.hh"
#include "vox.hh"

/*
**	Forward declarations.
*/
template<class T> class DynamicVectorClass;
template<class I, class T> class IndexClass;
template<class T, int> class QueueClass;
template<class T> class CDTimerClass;
class AITriggerTypeClass;
class AbstractTypeClass;
class AircraftClass;
class AircraftTypeClass;
class AnimClass;
class AnimTypeClass;
class BuildingClass;
class BuildingLightClass;
class BuildingTypeClass;
class BulletClass;
class BulletTypeClass;
class CampaignClass;
class FactoryClass;
class HouseClass;
class HouseTypeClass;
class InfantryClass;
class InfantryTypeClass;
class IsometricTileTypeClass;
class ObjectClass;
class OverlayClass;
class OverlayTypeClass;
class ParticleClass;
class ParticleSystemClass;
class ParticleSystemTypeClass;
class ParticleTypeClass;
class ScriptTypeClass;
class SideClass;
class SmudgeClass;
class SmudgeTypeClass;
class SuperClass;
class SuperWeaponTypeClass;
class TaskForceClass;
class TeamClass;
class TeamTypeClass;
class TechnoClass;
class TechnoTypeClass;
class TerrainClass;
class TerrainTypeClass;
class TriggerClass;
class TriggerTypeClass;
class TubeClass;
class UnitClass;
class UnitTypeClass;
class VoxelAnimTypeClass;
class WaveClass;
class MissionControlClass;
class RulesClass;
class TagClass;
class ScenarioClass;

class GetCDClass;
class RandomStraw;
class VersionClass;
class OptionsClass;
class ThemeClass;
class SessionClass;
class NullModemClass;
class IPXManagerClass;
class Buffer;
class TiberianSunClassFactory;
class SpecialClass;
class EventClass;
class FrameTimerClass;

extern bool ScenarioActive;
extern bool Debug_ForceScenario;
extern bool Debug_Create_Maps;
extern bool Debug_SpeedBuild;
extern bool Debug_Inert;
extern bool Debug_MotionCapture;
extern bool Debug_IngameModeChange;
extern bool Debug_Quiet;
extern bool Debug_Cheat;
extern bool Debug_Remap;
extern bool Debug_Flag;
extern bool Debug_Lose;
extern bool Debug_Map;
extern bool Debug_Win;
extern bool Debug_Icon;
extern bool Debug_Passable;
extern bool Debug_Unshroud;
extern bool Debug_Threat;
extern bool Debug_Find_Path;
extern bool Debug_Check_Map;
extern bool Debug_Playtest;
extern bool Debug_Trap_Check_Heap;
extern bool Debug_Modem_Dump;
extern bool Debug_Print_Events;
extern bool Debug_Console;

extern ParticleSystemClass *GasSystem;

extern int NewINIFormat;

/*
**	Dynamic global variables (these change or are initialized at run time).
*/
extern MissionControlClass			MissionControl[MISSION_COUNT];
extern IndexClass<int, char *> 		TutorialText;
extern GetCDClass					CDList;
extern int							MapTagID;
extern int							LogicTagID;
extern RandomStraw					CryptRandom;
extern ScenarioClass *				Scen;
extern VersionClass					VerNum;
extern bool							ScoresPresent;
extern bool							DrawShapeShadows;
extern int							TournamentTime;
extern bool							AllowVoice;
extern VoxType						SpeakQueue;
extern bool							PlayerWins;
extern bool							PlayerLoses;
extern bool							PlayerRestarts;
extern bool							PlayerAborts;
extern int							Frame;
extern VoxType						SpeechRecord[1];
extern void *						SpeechBuffer[1];
extern OptionsClass 			Options;
extern ThemeClass 					Theme;
extern SpecialClass 				Special;

/*
**	Game object allocation and tracking classes.
*/
extern DynamicVectorClass<AITriggerTypeClass *>			AITriggerTypes;
extern DynamicVectorClass<TriggerTypeClass *>			TriggerTypes;
extern DynamicVectorClass<TriggerClass *>				Triggers;
extern DynamicVectorClass<BuildingLightClass *>			BuildingLights;
extern DynamicVectorClass<ParticleSystemClass *>		ParticleSystems;
extern DynamicVectorClass<TubeClass *>					Tubes;
extern DynamicVectorClass<WaveClass *>					Waves;
extern DynamicVectorClass<BulletClass *>				Bullets;
extern DynamicVectorClass<OverlayClass *>				Overlays;
extern DynamicVectorClass<ParticleClass *>				Particles;
extern DynamicVectorClass<SmudgeClass *>				Smudges;
extern DynamicVectorClass<TerrainClass *>				Terrains;
extern DynamicVectorClass<InfantryClass *>				Infantry;
extern DynamicVectorClass<BuildingClass *>				Buildings;
extern DynamicVectorClass<AircraftClass *>				Aircraft;
extern DynamicVectorClass<UnitClass *>					Units;
extern DynamicVectorClass<HouseClass *>					Houses;
extern DynamicVectorClass<AnimClass *>					Anims;
extern DynamicVectorClass<TeamClass *>					Teams;
extern DynamicVectorClass<FactoryClass *>				Factories;
extern DynamicVectorClass<CampaignClass *>				Campaigns;
extern DynamicVectorClass<SideClass *>					Sides;
extern DynamicVectorClass<HouseTypeClass *>				HouseTypes;
extern DynamicVectorClass<TaskForceClass *>				TaskForces;
extern DynamicVectorClass<TeamTypeClass *>				TeamTypes;
extern DynamicVectorClass<ScriptTypeClass *>			ScriptTypes;
extern DynamicVectorClass<OverlayTypeClass *>			OverlayTypes;
extern DynamicVectorClass<SmudgeTypeClass *>			SmudgeTypes;
extern DynamicVectorClass<TerrainTypeClass *>			TerrainTypes;
extern DynamicVectorClass<BuildingTypeClass *>			BuildingTypes;
extern DynamicVectorClass<AircraftTypeClass *>			AircraftTypes;
extern DynamicVectorClass<UnitTypeClass *>				UnitTypes;
extern DynamicVectorClass<AnimTypeClass *>				AnimTypes;
extern DynamicVectorClass<InfantryTypeClass *>			InfantryTypes;
extern DynamicVectorClass<BulletTypeClass *>			BulletTypes;
extern DynamicVectorClass<VoxelAnimTypeClass *>			VoxelAnimTypes;
extern DynamicVectorClass<IsometricTileTypeClass *>		IsometricTileTypes;
extern DynamicVectorClass<ParticleTypeClass *>			ParticleTypes;
extern DynamicVectorClass<ParticleSystemTypeClass *>	ParticleSystemTypes;
extern DynamicVectorClass<SuperWeaponTypeClass *>		SuperWeaponTypes;
extern DynamicVectorClass<SuperClass *>					Supers;
extern DynamicVectorClass<TechnoClass *>				Technos;
extern DynamicVectorClass<TechnoTypeClass *>			TechnoTypes;
extern DynamicVectorClass<ObjectClass *>				Objects;
extern DynamicVectorClass<AbstractTypeClass *>			AbstractTypes;

extern DynamicVectorClass<AnimClass *>					MarkerOrderFlashes;

extern QueueClass<EventClass, MAX_EVENTS>				OutList;
extern QueueClass<EventClass, (MAX_EVENTS * 128)>		DoList; // RA2: 16384 events

#ifdef MIRROR_QUEUE
extern QueueClass<EventClass, (MAX_EVENTS * 2)>		MirrorEventQueue; // RA2: 256 events
#endif

extern DynamicVectorClass<ObjectClass *>				CurrentObject;
extern DynamicVectorClass<TagClass *>					LogicTags;
extern DynamicVectorClass<TagClass *>					MapTags;

/*
**	Miscellaneous globals.
*/
extern HousesType					Whom;

//extern _VQAConfig					AnimControl;
extern int							SpareTicks;
extern int							PathCount;
extern int							CellCount;
extern int							TargetScan;
extern int							SidebarRedraws;
//extern DMonoType					MonoPage;
extern bool							GameActive;
extern bool							SpecialFlag;
extern int							ScenarioInit;
extern HouseClass *					PlayerPtr;

extern int							BuildLevel;
extern unsigned int				ScenarioCRC;

#ifdef _DEBUG
extern Cell 						CurrentCell;
#endif

extern SessionClass				Session;
extern NullModemClass			NullModem;
extern IPXManagerClass			Ipx;

#if (TIMING_FIX)
extern int										NewMaxAheadFrame1;
extern int										NewMaxAheadFrame2;
#endif

extern bool VisceroidsAsSnoBees;
extern bool Just4Fun;

extern int 							_dialog_count;
extern int							Seed;
extern int							CustomSeed;
extern bool							IgnoreInput;
extern bool							drag_select_aborted;

extern GroundType  				Ground[LAND_COUNT];

extern int LParam;

/*
**	Constant externs (data is not modified during game play).
*/
extern char const *							LandName[LAND_COUNT];
extern char const *							SpeedName[SPEED_COUNT];
extern double								CrateData[CRATE_COUNT];
extern char const * const					CrateNames[CRATE_COUNT];
extern int									CrateShares[CRATE_COUNT];
extern AnimType								CrateAnims[CRATE_COUNT];
extern char const * const					ArmorName[ARMOR_COUNT];
extern char const * const					ActionName[ACTION_COUNT];
extern Coord const 							StoppingCoordAbs[5];

extern SpecialDialogType	SpecialDialog;

extern int LogLevel;
extern unsigned int LogLevelTime[ MAX_LOG_LEVEL ];
extern unsigned int LogLastTime;

extern TheaterType LastTheater;

extern bool _special_dialog_flag;

/*
 * These used to be defined in the header, polluting every module. Moved to globals.cpp to not do that.
 */
// level-2 1.001: the geometry constants are per module in the executable: a module that holds its own copy (geometry.h,
// whose modules define RA2_GEOMETRY_H before their first include, or geoconst1.h + geoconst2.h, where geoconst1.h or the
// module defines RA2_GEOCONST_LOCAL) reads that copy at its own address. An external declaration that precedes the
// definition makes the copy an external definition (LNK2005 in the final link), so these declarations are left out
// there. The one module that defines RA2_GEOCONST_OWNER (wolstart.cpp) keeps them external for the modules that only
// reference them (LEVEL_LEPTON_H below, aircraft.cpp). CELL_NONE and COORD_NONE stay declared everywhere: the default
// arguments and inlines of later headers name them before their definition (open item, see data1 report).
#if !defined(RA2_GEOMETRY_H) || defined(RA2_GEOCONST_OWNER)
extern const double ONE_RAD;
extern const double Radians45;
extern const double RADIANS_60;
extern const double ANGLE_90;

extern const double SIZE_CELL_DIAGONAL;

extern const double ISO_TILE_SIZE;
#endif
#ifndef RA2_GEOMETRY_H // geometry.h defines these itself
const int ISO_TILE_PIXEL_W = 60; // RA2: fixed tile size, folded into the code
const int ISO_TILE_PIXEL_H = 30;

#if RA2_GEO_DROP & GEO_LEVEL_LEPTON_H
extern const int LEVEL_LEPTON_H; // level-2 1.001: no copy in this module (RA2_GEO_DROP)
#else
const int LEVEL_LEPTON_H = (int)(fastmath::tan(ANGLE_90 - RADIANS_60) * SIZE_CELL_DIAGONAL * 0.5); // RA2: computed in every module, as in the original
#endif
#endif
extern const int LEVEL_PIXEL_H;
#if !(defined(RA2_GEOMETRY_H) || defined(RA2_GEOCONST_LOCAL)) || defined(RA2_GEOCONST_OWNER) // level-2 1.001: see above
extern const double CellSlopeAngle;
extern const double CELL_DIAG_TILT;
#endif
extern const int LEVEL_PIXEL_H_1;
#if !(defined(RA2_GEOMETRY_H) || defined(RA2_GEOCONST_LOCAL)) || defined(RA2_GEOCONST_OWNER) // level-2 1.001: see above
extern const int BRIDGE_LEPTON_HEIGHT;
#endif

#if !(RA2_GEO_DROP & GEO_NONE_REDECL) // level-2 1.001: a module whose geometry.h copy precedes this header sets the bit (1.001 has no empty initializers there)
extern const Cell CELL_NONE;
extern const Coord COORD_NONE;
#endif

extern char BuildNumber[64];
extern char BuildDate[64];

/************************************************************
**	Win32 specific externs
*/
extern int ReadyToQuit;							//Are we about to exit cleanly
extern bool IsOldSaveGame;
void Memory_Error_Handler(void);				//Memory error handler function

extern bool TacticalActive;
struct IDirect3DDevice2;
extern bool UseDirect3D; // RA2: a Direct3D device is in use
extern IDirect3DDevice2 * Direct3DDevice; // RA2
void Release_Direct3D(void); // RA2: releases the viewport and the device that Init_Direct3D (0x004B1340) created, at 0x004B1470

extern CDTimerClass<FrameTimerClass> TournamentTimer;

extern char Debug_ScenarioName[];

extern Buffer * UnkBuffer;

extern TiberianSunClassFactory TiberianSunFactory;

extern "C"{
	extern int FPU_FLAG;
}

extern bool CursorCheat; // RA2: toggled by the CursorCheat debug command; tooltips then show without delay
// derived from mischa85/RedAlert2 include/globals.h
