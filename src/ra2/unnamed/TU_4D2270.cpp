// unidentified translation unit (GAMECONST.H initializers at 0xd2270) (level-2 reconstruction of GAME.EXE 1.001)
// This is the GLOBALS translation unit: after the shared header initializers it defines the game's global
// object lists and objects (0xd2460..0xd4040: one dynamic initializer and one atexit destructor per object).
// The definition order follows the 1.001 disassembly; it mirrors gibbo101/ra2-decomp src/globals.cpp
// (Yuri's Revenge 1.001, GPL-3.0-or-later), without its YR-only lists (the Buildings list at 0x8B41E0 in YR,
// the RGBClass colour globals) that 1.001 does not have here.
#include <windows.h>
#include <unknwn.h>
#include "../GAMECONST.H"
#include "../RECT.H"
#include "../VECTOR.H"
static RectangleStruct const RECT_NONE(0, 0, 0, 0);   // 1.001 name (TS _rect.cpp RECT_NONE), bucket 213 fits the retail .bss order

// ---- local declarations (to be moved to headers by the integrator) ----

class AITriggerTypeClass;
class TriggerTypeClass;
class TriggerClass;
class BuildingLightClass;
class ParticleSystemClass;
class TubeClass;
class WaveClass;
class BulletClass;
class OverlayClass;
class ParticleClass;
class SmudgeClass;
class TerrainClass;
class InfantryClass;
class BuildingClass;
class AircraftClass;
class UnitClass;
class HouseClass;
class AnimClass;
class TeamClass;
class FactoryClass;
class CampaignClass;
class SideClass;
class HouseTypeClass;
class TaskForceClass;
class TeamTypeClass;
class ScriptTypeClass;
class OverlayTypeClass;
class SmudgeTypeClass;
class TerrainTypeClass;
class BuildingTypeClass;
class AircraftTypeClass;
class UnitTypeClass;
class AnimTypeClass;
class InfantryTypeClass;
class BulletTypeClass;
class VoxelAnimTypeClass;
class IsometricTileTypeClass;
class ParticleTypeClass;
class ParticleSystemTypeClass;
class SuperWeaponTypeClass;
class SuperClass;
class TechnoClass;
class TechnoTypeClass;
class ObjectClass;
class AbstractTypeClass;
class TagClass;
struct ThemeControl;
class VoxelLibrary;
class MotionLibrary;

// COM class factory of the game (vtable 0x78daa4). AddRef 0xd4020, Release 0xd4030, LockServer 0xd4040;
// QueryInterface 0x426b10 and CreateInstance 0x426b70 live in app.cpp.
class TiberianSunClassFactory : public IClassFactory
{
    public:
        virtual LONG STDMETHODCALLTYPE QueryInterface(REFIID riid, LPVOID * ppvObject);
        virtual ULONG STDMETHODCALLTYPE AddRef(void);
        virtual ULONG STDMETHODCALLTYPE Release(void);

        virtual HRESULT STDMETHODCALLTYPE CreateInstance(LPUNKNOWN pUnkOuter, REFIID riid, LPVOID * ppvObject);
        virtual HRESULT STDMETHODCALLTYPE LockServer(BOOL fLock);
};

// 0x20 bytes per mission; constructor 0x591bd0 (mission.cpp).
class MissionControlClass
{
    public:
        MissionControlClass(void);

        int Data[8];
};

enum { MISSION_COUNT = 30 };

// constructor 0x6346c0, destructor 0x634710 (rndstraw.cpp).
class RandomStraw
{
    public:
        RandomStraw(void);
        virtual ~RandomStraw(void);

        unsigned char Data[0x114 - 4];   // level-2 1.001: sizeof 0x114 (m85 rndstraw.h; retail spacing 0xa283c8 .. 0xa284dc)
};

// constructor 0x7076e0 (version.cpp); one virtual slot (??_G 0xd4050).
class VersionClass
{
    public:
        VersionClass(void);
        virtual ~VersionClass(void);

        unsigned char Data[0x48 - 4];   // level-2 1.001: sizeof 0x48 (m85 version.h; retail spacing 0xa288c8 .. 0xa28910)
};

// destructor 0x5cd0f0 (object.cpp).
struct VoxelDataStruct
{
    VoxelDataStruct(void)
    {
        VoxLib = NULL;
        MotLib = NULL;
    }
    ~VoxelDataStruct(void);

    VoxelLibrary * VoxLib;
    MotionLibrary * MotLib;
};

// constructor 0x5d0ed0 (Options.CPP).
class OptionsClass
{
    public:
        OptionsClass(void);

        unsigned char Data[0xac];   // level-2 1.001: sizeof 0xac (m85 options.h; retail spacing 0xa28758 .. 0xa28808)
};

// First declarations of the lists in the GLOBALS include closure. These declarations
// establish the observed specialization order before ThemeClass instantiates its list.
extern DynamicVectorClass<TagClass *> MapTags;
extern DynamicVectorClass<BuildingClass *> Buildings;
extern DynamicVectorClass<SuperClass *> Supers;
extern DynamicVectorClass<AITriggerTypeClass *> AITriggerTypes;
extern DynamicVectorClass<BuildingLightClass *> BuildingLights;
extern DynamicVectorClass<ParticleClass *> Particles;
extern DynamicVectorClass<TeamClass *> Teams;

// constructor 0x6dcf20 (theme.cpp); the theme list is at +0x14.
class ThemeClass
{
    public:
        ThemeClass(void);

        int Data[5];
        DynamicVectorClass<ThemeControl *> Themes;
};

// constructor 0x4942f0 (credits.cpp).
class CreditClass
{
    public:
        CreditClass(void);

        unsigned char Data[0x10];   // level-2 1.001: sizeof 0x10 (m85 credits.h; retail spacing 0xa1e1a8 .. 0xa1e1c0)
};

// 0x6f bytes; only the event type at +0 is set by the constructor.
#pragma pack(push, 1)
class EventClass
{
    public:
        EventClass(void) {Type = 0;};

        unsigned char Type;
        unsigned char Data[0x6e];
};
#pragma pack(pop)

enum { MAX_EVENTS = 128 };

template<class T, int size>
class QueueClass
{
    public:
        const int Count;

        QueueClass(void);
        void Init(void);

        int Head;
        int Tail;

        T Array[size];
        unsigned long Timings[size];
};

template<class T, int size>
inline QueueClass<T,size>::QueueClass(void) : Count(0)
{
    Init();
}

template<class T, int size>
inline void QueueClass<T,size>::Init(void)
{
    ((int &)Count) = 0;
    Head = 0;
    Tail = 0;
}

// constructor 0x664f70, destructor 0x665630 (session.cpp).
class SessionClass
{
    public:
        SessionClass(void);
        ~SessionClass(void);

        unsigned char Data[0x29a0];   // level-2 1.001: the 1.001 constructor 0x264f70 ends at CurrentlyInGame +0x299C; SpareTicks follows at 0xa27f68 (link10; was 0x29a8 from the spacing to TerrainTypes 0xa27f70; 1.006 m85: 0x2fac)
};

// constructor 0x5c8650, destructor 0x5c86e0.
class NullModemClass
{
    public:
        NullModemClass(int numsend, int numreceive, int maxlen, unsigned short magicnum);
        virtual ~NullModemClass(void);

        unsigned char Data[0x74 - 4];   // level-2 1.001: sizeof 0x74 (m85 nullmgr.h; retail spacing 0xa28668 .. 0xa286e0)
};

// constructor 0x523e20, destructor 0x523f20.
class IPXManagerClass
{
    public:
        IPXManagerClass(int glb_maxlen, int pvt_maxlen, int glb_num_packets, int pvt_num_packets, unsigned short socket, unsigned short product_id);
        virtual ~IPXManagerClass(void);

        unsigned char Data[0xa0 - 4];   // level-2 1.001: sizeof 0xa0 (m85 ipxmgr.h; retail spacing 0xa285c8 .. 0xa28668)
};

// constructor 0x4d2010, destructor 0x4d20e0 (playcd.cpp).
class GetCDClass
{
    public:
        GetCDClass(void);
        ~GetCDClass(void);

        int CDDrives[26];   // level-2 1.001: 0x70 bytes as RA1 cdfile.h GetCDClass (retail spacing 0xa284f8 .. 0xa28568)
        int CDCount;
        int CDIndex;
};

// ---- end of local declarations ----

extern DynamicVectorClass<TriggerClass *> Triggers;
extern DynamicVectorClass<TriggerTypeClass *> TriggerTypes;
extern DynamicVectorClass<TubeClass *> Tubes;
DynamicVectorClass<AITriggerTypeClass *> AITriggerTypes;              // 0xa25590
DynamicVectorClass<TriggerTypeClass *> TriggerTypes;                  // 0x84e538
DynamicVectorClass<TriggerClass *> Triggers;                          // 0xa286e0
DynamicVectorClass<BuildingLightClass *> BuildingLights;              // 0x84e550
DynamicVectorClass<ParticleSystemClass *> ParticleSystems;            // 0xa1a5b0
DynamicVectorClass<TubeClass *> Tubes;                                // 0x84e4f8
DynamicVectorClass<WaveClass *> Waves;                                // 0xa28828
DynamicVectorClass<BulletClass *> Bullets;                            // 0xa28928
DynamicVectorClass<OverlayClass *> Overlays;                          // 0xa28840
DynamicVectorClass<ParticleClass *> Particles;                        // 0xa1e158
DynamicVectorClass<SmudgeClass *> Smudges;                            // 0xa25570
DynamicVectorClass<TerrainClass *> Terrains;                          // 0xa28590
DynamicVectorClass<InfantryClass *> Infantry;                         // 0xa1e178
DynamicVectorClass<BuildingClass *> Buildings;                        // 0xa28738
DynamicVectorClass<AircraftClass *> Aircraft;                         // 0xa27fe8
DynamicVectorClass<UnitClass *> Units;                                // 0x84e4c8
DynamicVectorClass<HouseClass *> Houses;                              // 0xa1a5c8
DynamicVectorClass<AnimClass *> Anims;                                // 0xa285b0
DynamicVectorClass<TeamClass *> Teams;                                // 0x84e4a8
DynamicVectorClass<FactoryClass *> Factories;                         // 0xa1e1c0
DynamicVectorClass<CampaignClass *> Campaigns;                        // 0xa1e090
DynamicVectorClass<SideClass *> Sides;                                // 0x84e4e0
DynamicVectorClass<HouseTypeClass *> HouseTypes;                      // 0xa1e038
DynamicVectorClass<TaskForceClass *> TaskForces;                      // 0xa284e0
DynamicVectorClass<TeamTypeClass *> TeamTypes;                        // 0xa28888
DynamicVectorClass<ScriptTypeClass *> ScriptTypes;                    // 0x84e588
DynamicVectorClass<OverlayTypeClass *> OverlayTypes;                  // 0xa1e118
DynamicVectorClass<SmudgeTypeClass *> SmudgeTypes;                    // 0xa28808
DynamicVectorClass<TerrainTypeClass *> TerrainTypes;                  // 0xa27f70
DynamicVectorClass<BuildingTypeClass *> BuildingTypes;                // 0xa1e008
DynamicVectorClass<AircraftTypeClass *> AircraftTypes;                // 0xa255a8
DynamicVectorClass<UnitTypeClass *> UnitTypes;                        // 0xa1e078
DynamicVectorClass<AnimTypeClass *> AnimTypes;                        // 0x84e510
DynamicVectorClass<InfantryTypeClass *> InfantryTypes;                // 0xa27fa0
DynamicVectorClass<BulletTypeClass *> BulletTypes;                    // 0xa1e020
DynamicVectorClass<VoxelAnimTypeClass *> VoxelAnimTypes;              // 0xa28720
DynamicVectorClass<IsometricTileTypeClass *> IsometricTileTypes;      // 0xa28910
DynamicVectorClass<ParticleTypeClass *> ParticleTypes;                // 0xa1e130
DynamicVectorClass<ParticleSystemTypeClass *> ParticleSystemTypes;    // 0xa1e100
DynamicVectorClass<SuperWeaponTypeClass *> SuperWeaponTypes;          // 0xa27f88
DynamicVectorClass<SuperClass *> Supers;                              // 0xa1e058
DynamicVectorClass<SuperClass *> SuperShowTimers;                          // 0xa1e0e8
DynamicVectorClass<TechnoClass *> Technos;                            // 0xa28860
DynamicVectorClass<TechnoTypeClass *> TechnoTypes;                    // 0xa286f8
DynamicVectorClass<ObjectClass *> Objects;                            // 0xa27fb8
DynamicVectorClass<AbstractTypeClass *> AbstractTypes;                // 0xa28578
DynamicVectorClass<AnimClass *> MarkerOrderFlashes;                          // 0xa1e190

TiberianSunClassFactory TiberianSunFactory;                                // 0xa284dc
MissionControlClass MissionControl[MISSION_COUNT];                    // 0xa28000
RandomStraw CryptRandom;                                              // 0xa283c8
DynamicVectorClass<ObjectClass *> CurrentObject;                      // 0xa288a0
VersionClass VerNum;                                                  // 0xa288c8
VoxelDataStruct DropPod;                                         // 0xa288c0
OptionsClass Options;                                                 // 0xa28758
ThemeClass Theme;                                                     // 0xa1e0a8
CreditClass CreditDisplay;                                            // 0xa1e1a8
QueueClass<EventClass, MAX_EVENTS> OutList;                           // 0xa1a668
QueueClass<EventClass, (MAX_EVENTS * 128)> DoList;                    // 0x84e5a0
QueueClass<EventClass, 256> MegaMissionQueue;                         // 0xa1e260
DynamicVectorClass<TagClass *> MapTags;                               // 0x84e568
DynamicVectorClass<TagClass *> LogicTags;                             // 0x84e490
SessionClass Session;                                                 // 0xa255c8
NullModemClass NullModem(16, 16, 0xE6, 0x1234);                       // 0xa28668
IPXManagerClass Ipx(0x1C7, 0x234, 0xA0, 0x20, 0x8813, 0xAA03);       // 0xa285c8
GetCDClass CDList;                                                    // 0xa284f8
// level-2 1.001: plain globals of this module (.bss, retail address order; end phase, data2). Types from the callers' decorated names.
class ScenarioClass; enum HousesType {};
bool PlayerRestarts;                     // 0x84e580
bool PlayerAborts;                       // 0xa1e0e0
bool PlayerWins;                         // 0xa1e0e1
int NewMaxAheadFrame1;                   // 0xa25588
ScenarioClass * Scen;                    // 0xa255c0
int SpareTicks;                          // 0xa27f68 level-2 1.001 (link10): TS globals.cpp name; .bss bucket 570, between Session (558) and TerrainTypes (574)
bool TacticalActive;                     // 0xa27fd0
unsigned ScenarioCRC;                    // 0xa283c0
int ScenarioInit;                        // 0xa283c4
bool GameActive;                         // 0xa285a8
int LParam;                              // 0xa28820
int TargetScan;                          // 0xa28824
bool ScoresPresent;                      // 0xa28858
HousesType Whom;                         // 0xa28878
bool PlayerLoses;                        // 0xa288b8

// level-2 1.001: further plain globals of this module (end phase, data4). Each sorts into its retail slot by the .bss name hash (GUIDE W22).
class HouseClass; class Buffer;
// bit-field flags only (m85 special.h: sizeof 4, no constructor; it lives in a union)
class SpecialClass
{
    public:
        unsigned Flags;
};
HouseClass * PlayerPtr;                  // 0xa1e0e4
Buffer * UnkBuffer;                      // 0xa1e150
char Debug_ScenarioName[0x80];           // 0xa1e1d8 (slot 0x80 to CellCount)
int CellCount;                           // 0xa1e258
int NewMaxAheadFrame2;                   // 0xa2556c
SpecialClass Special;                    // 0xa28570
int LogicTagID;                          // 0xa1e074 level-2 1.001: COUNT ANCHOR hash-slot name 273 (end phase); TS name LogicTriggerID
int MapTagID;                            // 0xa1e154 level-2 1.001: COUNT ANCHOR hash-slot name 411 (end phase); TS name MapTriggerID

// level-2 1.001: the .bss Z run 0xa28944..0xa289c3 (explicit zero, definition order); order and names as TS globals.cpp,
// offsets checked against every bound 1.001 address of the run and against YR 1.001 (link6)
enum SpecialDialogType { SDLG_NONE };
bool ScenarioActive = false;             // 0xa28944
bool Debug_ForceScenario = false;        // 0xa28945
bool Debug_Create_Maps = false;          // 0xa28946
bool Debug_SpeedBuild = false;           // 0xa28947
bool Debug_Inert = false;                // 0xa28948
bool Debug_MotionCapture = false;        // 0xa28949
bool Global_A2894A = false;              // 0xa2894a level-2 1.001: provisional name, a 1.001 addition (not in TS), not read by claimed code
bool Debug_IngameModeChange = false;     // 0xa2894b
bool Debug_Quiet = false;                // 0xa2894c
bool Debug_Cheat = false;                // 0xa2894d
bool Debug_Remap = false;                // 0xa2894e
bool Debug_Icon = false;                 // 0xa2894f
bool Debug_Flag = false;                 // 0xa28950
bool Debug_Lose = false;                 // 0xa28951
bool Debug_Win = false;                  // 0xa28952
bool Debug_Map = false;                  // 0xa28953
bool Debug_Passable = false;             // 0xa28954
bool Debug_Unshroud = false;             // 0xa28955
bool Debug_Threat = false;               // 0xa28956
bool Debug_Find_Path = false;            // 0xa28957
bool Debug_Check_Map = false;            // 0xa28958
bool Debug_Playtest = false;             // 0xa28959
bool Debug_Trap_Check_Heap = false;      // 0xa2895a
bool Debug_Modem_Dump = false;           // 0xa2895b
bool Debug_Print_Events = false;         // 0xa2895c
bool Debug_Console = false;              // 0xa2895d
ParticleSystemClass * GasSystem = NULL;  // 0xa28960 (TS: no initialiser; in 1.001 it is part of the zero run)
int NewINIFormat = 0;                    // 0xa28964
bool GameInFocus = false;                // 0xa28968
int Frame = 0;                           // 0xa2896c
int Global_A28970 = 0;                   // 0xa28970 level-2 1.001: provisional name, a 1.001 addition (not in TS), not read by claimed code
int _dialog_count = 0;                   // 0xa28974
bool VisceroidsAsSnoBees = false;        // 0xa28978
bool Just4Fun = false;                   // 0xa28979
int Seed = 0;                            // 0xa2897c
int CustomSeed = 0;                      // 0xa28980
bool IgnoreInput = false;                // 0xa28984
bool drag_select_aborted = false;        // 0xa28985
SpecialDialogType SpecialDialog = SDLG_NONE;   // 0xa28988
int LogLevel = 0;                        // 0xa2898c
unsigned int LogLevelTime[10] = { 0 };   // 0xa28990 (TS MAX_LOG_LEVEL 10)
unsigned int LogLastTime = 0;            // 0xa289b8
bool LogDump_Print = false;              // 0xa289bc
int ReadyToQuit = 0;                     // 0xa289c0

// level-2 1.001: the .data run 0x7c3974..0x7c3a07 (non-zero initialisers, definition order as TS globals.cpp; values = GAME.EXE bytes)
enum TheaterType { THEATER_NONE = -1 };
bool UnknownGlobalBool = true;           // 0x7c3974 level-2 1.001: OpenTS name, not read by claimed code
bool DrawShapeShadows = true;            // 0x7c3975
bool AllowVoice = true;                  // 0x7c3976
int BuildLevel = 10;                     // 0x7c3978 (MPLAYER_BUILD_LEVEL_MAX; some TUs call it TechLevel)
TheaterType LastTheater = THEATER_NONE;  // 0x7c397c
bool _special_dialog_flag = true;        // 0x7c3980
char BuildNumber[64] = {"Insert1Build2Number3Here4   " "\xE9" "\x00" "\x00" "\x00" "hyu" "\x00" "                           "};   // 0x7c3984 (build stamp bytes of GAME.EXE)
char BuildDate[64] = {"Insert1Build2Date3Here4     " "\x00" "\x9E" "\xE0" "Z" "\xD5" ">" "\xC0" "\x01" "                           "};   // 0x7c39c4 (build stamp bytes of GAME.EXE)
extern "C" int FPU_FLAG = 0x00000E7F;    // 0x7c3a04 (read by cmathstuff.asm; double precision, chop)

inline ULONG STDMETHODCALLTYPE TiberianSunClassFactory::AddRef(void)
{return(1);}

inline ULONG STDMETHODCALLTYPE TiberianSunClassFactory::Release(void)
{return(1);}

inline HRESULT STDMETHODCALLTYPE TiberianSunClassFactory::LockServer(BOOL fLock)
{return(S_OK);}

inline VersionClass::~VersionClass(void)
{}
