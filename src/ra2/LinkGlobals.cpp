// SPDX-License-Identifier: GPL-3.0-or-later
// level-2 1.001 end phase (agent link7, 2026-11-30): globals that no translation unit defined
// Placement is free (user 2026-11-30); every definition decorates exactly as its references (generated from the
// decorated name by agents/link7/scripts/gendefs.py); .data/.rdata values are the GAME.EXE bytes at the retail address.
// dat1 (2026-12-02): 225 of these globals now live in their owning 1.001 modules (pointer comments below); what remains is listed with
// its reason in the dat1 ENTITIES.md (owner held by another job, owner not proven, owner module without a TU, layout-held, library GUID).

struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
namespace ATL { template <class T> class CComObject; class CComModule { public: unsigned char Storage[0x84]; }; } // CComModule: storage-only stub, sizeof(ATL::CComModule) = 0x84 in the VC6 ATL (link9 probe)
class CCINIClass;
class CChatEventSink;
class CDownloadEventSink;
class CNetUtilEventSink;
class ConvertClass;
class HouseClass;
class MixFileClass;
class SchemeLibrary;
class ShapeSet;
enum AnimType {};
enum SuperWeaponType {};
struct AudioStreamer;
struct ChannelUserInfo { char name[20]; int color; int house; int Unknown_1C; int accepted; char pad[0x70]; }; // the m85 wonline.cpp record (0x94 bytes)
struct DebugPage;
struct HINSTANCE__;
struct HWND__;
struct PixelFXTypeStruct { int Red1; int Green1; int Blue1; int Red2; int Green2; int Blue2; int RandomBits; int LifeMask; unsigned MaxRate; unsigned MinRate; }; // ra2 PIXELFX.CPP layout (0x28 bytes)
struct SerialSettingsType;
struct TheaterDataType { char Name[16]; char UIName[32]; char Root[10]; char IsoRoot[10]; char Suffix[4]; char MMExtension[4]; char Letter[2]; float RadarTerrainBrightness; float Unknown_54; double Unknown_58; int Unknown_60; int Unknown_64; }; // the game TheaterDataType (m85 theater.h, 0x68 bytes; Suffix at +0x44)
struct TheaterSuffixStruct;
struct VQHandle;
struct ZGradStruct { int BaseIncrement; int LineIncrement; int StepDenominator; int StepNumerator; int WrapIncrement; bool IsTopDown; }; // m85 _zbuffer.h layout (0x18 bytes)
template <class T> class TRect { public: T X; T Y; T Width; T Height; }; // storage-only stub of the game TRect<int>
class RGBClass { public: unsigned char Storage[4]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct AudioController { public: unsigned char Storage[20]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct Channel { public: unsigned char Storage[268]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct GroundType { public: unsigned char Storage[36]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size = the game GroundType (float Cost[SPEED_COUNT 8]; bool Build) = 36, also 12 x 36 = the retail spacing of Ground (linkdefs1)
struct Server { public: unsigned char Storage[248]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct User { public: unsigned char Storage[112]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct WSDialogStruct { public: unsigned char Storage[8]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct tagTEXTMETRICA { public: unsigned char Storage[56]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size = the Win32 TEXTMETRICA (11 LONG + 4 BYTE chars + 5 BYTE, padded) = 56; no definition here uses it (linkdefs1)
class AudioIDXData { public: static AudioIDXData * Instance; }; // class statics only (the full class is in the game headers)
class BitFont { public: static BitFont * Instance; }; // class statics only (the full class is in the game headers)
class BitText { public: static BitText * Instance; }; // class statics only (the full class is in the game headers)
class UDPInterfaceClass { public: static int UDPListenPort; }; // class statics only (the full class is in the game headers)

extern char const Keys[] = "[PublicKey]\n1=AihRvNoIbTn85FZRYNZRcT+i6KpU+maCsEqr3Q5q+LDB5tH7Tz2qQ38V\n\n"; // level-2 1.001: retail 0x785a70 (.rdata), referenced 1; string only (Init_Keys uses strlen(Keys)); the bytes after its terminator belong to other objects
extern char const * const SourceName[6] = {"North", "East", "South", "West", "Air", 0}; // level-2 1.001: retail 0x785b50 (.rdata), referenced 2
extern TheaterDataType const Theaters[3] = {{"TEMPERATE", "Name:Temperate", "TEMPERAT", "ISOTEMP", "TEM", "MMT", "T", 1.0f, 1.6f, 1.0, -1, 0}, {"SNOW", "Name:Snow", "SNOW", "ISOSNOW", "SNO", "MMS", "A", 0.8f, 1.1f, 0.75, -1, 0}, {"URBAN", "Name:Urban", "URBAN", "ISOURB", "URB", "MMU", "U", 1.0f, 1.6f, 1.0, 0, 0}}; // level-2 1.001 (link9): retail 0x785b68 (.rdata), referenced 32 claims; THEATER_COUNT 3 x 0x68 = 0x138 bytes up to the next retail object 0x785ca0 (GUIDE W34/W45); values = the GAME.EXE bytes; TheaterSuffixes (0x785bac) is its Suffix member
// level-2 1.001: ArmorName (retail 0x788e28) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: CrateNames (retail 0x788e54) is defined in src/m85/src/const.cpp, its module (dat1)
extern int const LoadScreenWidths[3] = {640, 800, 1024}; // level-2 1.001: retail 0x798bfc (.rdata), referenced 4
int Base_Screen_Width = 800; // level-2 1.001: retail 0x798c00 (.rdata), referenced 1
int WideScreenThreshold = 1024; // level-2 1.001: retail 0x798c04 (.rdata), referenced 1
extern int const LoadScreenHeights[3] = {480, 600, 768}; // level-2 1.001: retail 0x798c08 (.rdata), referenced 4
int Base_Screen_Height = 600; // level-2 1.001: retail 0x798c0c (.rdata), referenced 1
int SidebarWidth = 168; // level-2 1.001: retail 0x798c14 (.rdata), referenced 6
int TabBarHeight = 32; // level-2 1.001: retail 0x798c18 (.rdata), referenced 2
// level-2 1.001: IID_IChat (retail 0x79a430) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IID_IChatEvent (retail 0x79a440) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IID_IDownload (retail 0x79a450) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IID_IDownloadEvent (retail 0x79a460) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IID_INetUtil (retail 0x79a470) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IID_INetUtilEvent (retail 0x79a480) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: CLSID_Chat (retail 0x79a4d0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: CLSID_Download (retail 0x79a4e0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: CLSID_NetUtil (retail 0x79a4f0) is defined in src/m85/src/wonline.cpp, its module (dat1)
bool HicolorFlag = true; // level-2 1.001: retail 0x7b8f98 (.data), referenced 4
// level-2 1.001: BuildingRunAwayOnDamage (retail 0x7ba600) is defined in src/m85/src/building.cpp, its module (dat1)
// level-2 1.001: LandNames (retail 0x7be9ac) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: SpeedNames (retail 0x7be9dc) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: LayerNames (retail 0x7be9fc) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: CrateShares (retail 0x7bea10) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: CrateAnims (retail 0x7bea5c) is defined in src/m85/src/const.cpp, its module (dat1)
// level-2 1.001: GameSpeedNames (retail 0x7c34b0) is defined in GameDlg.CPP, its module (endF)
// level-2 1.001: Difficulty_Labels (retail 0x7c34f4) is defined in GameDlg.CPP, its module (endF)
// level-2 1.001: MinFrameRate (retail 0x7ca76c) is defined in src/m85/src/logic.cpp, its module (dat1)
// level-2 1.001: BufferZoneWidth (retail 0x7ca770) is defined in src/m85/src/logic.cpp, its module (dat1)
char const * Dialog_Back_Name = "dbak6440.pcx"; // level-2 1.001: retail 0x7d2e84 (.data), referenced 2
char const * Listed_Kind_Art_Name = "SDWRNANM.SHP"; // level-2 1.001: retail 0x7d2ea4 (.data), referenced 1
// level-2 1.001: PaletteExtension (retail 0x7d55ec) is defined in src/m85/src/palette.cpp, its module (dat1)
unsigned int DebugTime = -1; // level-2 1.001: retail 0x7d64a0 (.data), referenced 2
// level-2 1.001: BriefingButtonShapeName (retail 0x7d7de8) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: OptionsButtonShapeName (retail 0x7d7dec) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: SavedSpeechVolume (retail 0x7dba04) is defined in src/m85/src/scenario.cpp, its module (dat1)
// level-2 1.001: SavedGameSpeed (retail 0x7dcd14) is defined in src/m85/src/session.cpp, its module (dat1)
// level-2 1.001: AudioAllowed (retail 0x7de560) is defined in src/m85/src/startup.cpp, its module (dat1)
int UDPInterfaceClass::UDPListenPort = 1234; // level-2 1.001: retail 0x7df968 (.data), referenced 2
int AlternateSendPort = 1235; // level-2 1.001: retail 0x7df96c (.data), referenced 2
int AlternateListenPort = 1236; // level-2 1.001: retail 0x7df970 (.data), referenced 2
int LoopbackPort = 1237; // level-2 1.001: retail 0x7df974 (.data), referenced 2
// level-2 1.001: ActionLineDash (retail 0x7e09c0) is defined in src/m85/src/techno.cpp, its module (dat1)
char const * FlagImageNames[10] = {"rani.pcx", "usai.pcx", "japi.pcx", "frai.pcx", "geri.pcx", "gbri.pcx", "djbi.pcx", "arbi.pcx", "lati.pcx", "rusi.pcx"}; // level-2 1.001: retail 0x7e1f28 (.data), referenced 1
// level-2 1.001: g_ShowMOTD (retail 0x7e6b64) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_ServerType (retail 0x7e6b68) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_ListIconHeight (retail 0x7e6b6c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SliderMin_7E6B70 (retail 0x7e6b70) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SliderMax_7E6B74 (retail 0x7e6b74) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BuddyColumn_7E6B78 (retail 0x7e6b78) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BuddyColumn_7E6B7C (retail 0x7e6b7c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SliderMin_7E6B80 (retail 0x7e6b80) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SliderMax_7E6B84 (retail 0x7e6b84) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameSKU (retail 0x7e6ba0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_PlaintextPassword (retail 0x7e6ba4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastJoinRow_7E6BA8 (retail 0x7e6ba8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastGameRow_7E6BAC (retail 0x7e6bac) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WaitDialogDelay (retail 0x7e6bb4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: AudioIDXData::Instance (retail 0x8192ec) is defined in src/m85/src/audevent.cpp, its module (dat1)
// level-2 1.001: GameMix (retail 0x81f7f8) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: Mix_81F7FC (retail 0x81f7fc) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: TheaterData (retail 0x81f800) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: TheaterDat (retail 0x81f804) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: GenericMix (retail 0x81f808) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: IsometricTheaterData (retail 0x81f80c) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: IsoGenericMix (retail 0x81f810) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: MoviesMix (retail 0x81f814) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: Mix_81F818 (retail 0x81f818) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: MainMix (retail 0x81f81c) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: ConquerMix (retail 0x81f820) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: CameoMix (retail 0x81f824) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: CacheMix (retail 0x81f828) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: LocalMix (retail 0x81f82c) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: NeutralMix (retail 0x81f830) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: MapsMix (retail 0x81f834) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: SideCDMix (retail 0x81f838) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: Mix_81F83C (retail 0x81f83c) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: SideCMix (retail 0x81f840) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: SideNCMix (retail 0x81f844) is defined in src/m85/src/_mixfile.cpp, its module (dat1)
// level-2 1.001: RuleINI (retail 0x821a10) is defined in src/m85/src/_rules.cpp, its module (dat1)
unsigned short NullWString[2]; // level-2 1.001: retail 0x82208c (.data), referenced 12; size proven by the next separate retail object (TU_410A40 _ZeroRect at 0x822090, content-verified by claim 0x10a40): was 170 (linkdefs1)
// level-2 1.001: AircraftRearmWhenEmpty (retail 0x824814) is defined in src/m85/src/aircraft.cpp, its module (dat1)
// level-2 1.001: AircraftRearmWhenHalf (retail 0x824815) is defined in src/m85/src/aircraft.cpp, its module (dat1)
char NullString[4]; // level-2 1.001: retail 0x8248a4 (.data), referenced 14; size proven by the next separate retail object (aitrig _ANGLE_90 at 0x8248a8, content-verified by claim 0x1c4a0): was 236 (linkdefs1)
// level-2 1.001: BitText::Instance (retail 0x836d18) is defined in src/m85/src/bittext.cpp, its module (dat1)
// level-2 1.001: retail 0x836d30 is BitFont::Instance, defined in ra2 unnamed/BitText.cpp (datatwin1 moved it there: one object with the former file static Font)
// level-2 1.001: LastPumpTime (retail 0x839140) is defined in src/ra2/Conquer.CPP, its module (dat1)
GroundType Ground[12]; // level-2 1.001: retail 0x8391d0 (.data), referenced 7; LAND_COUNT 12 (globals.h) x 36 ends at the next separate retail object (const.cpp _CELL_DIAG_TILT at 0x839380, claim 0x830e0): was 12 x 40 (linkdefs1)
double CrateData[19]; // level-2 1.001: retail 0x8393b0 (.data), referenced 3
bool CrateWater[19]; // level-2 1.001: retail 0x839448 (.data), referenced 3
// level-2 1.001: ExceptionReturnStack (retail 0x84df44) is the m85 except.cpp definition (unsigned int, except.h); ra2 Conquer.CPP now declares that decoration (dat1: was a void * twin written by Conquer)
// level-2 1.001: ExceptionReturnAddress (retail 0x84df48) is the m85 except.cpp definition (unsigned int, except.h); ra2 Conquer.CPP now declares that decoration (dat1: was a void * twin written by Conquer)
// level-2 1.001: ExceptionReturnFrame (retail 0x84df4c) is the m85 except.cpp definition (unsigned int, except.h); ra2 Conquer.CPP now declares that decoration (dat1: was a void * twin written by Conquer)
// level-2 1.001: SideSound (retail 0xa28e28) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: RecordPlayRequest (retail 0xa292a4) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: LoadingScreenHoldUntil (retail 0xa292a8) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: EndGameGraphicsPalette (retail 0xa292b0) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: EndGameGraphicsShape (retail 0xa292b4) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: EndGameGraphicsConvert (retail 0xa292b8) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: SideSoundTime (retail 0xa292c0) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: HoveredSideButton (retail 0xa292c8) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: NoExceptionHandler (retail 0xa292cc) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: CampaignListShown (retail 0xa292cd) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: PressedSideButton (retail 0xa292d0) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: IPPoolCount (retail 0xa292d4) is defined in src/m85/src/init.cpp, its module (dat1)
// level-2 1.001: TrailerMovieIndex (retail 0xa292d8) is defined in src/m85/src/init.cpp, its module (dat1)
bool GameStatisticsPacketSent; // level-2 1.001: retail 0xa29408 (.data), referenced 5
int MessageLoopCount; // level-2 1.001: retail 0xa39ed8 (.data), referenced 7
// level-2 1.001: FPSCounter::ReducedEffects (retail 0xa56758) is defined in src/m85/src/logic.cpp, its module (dat1)
// level-2 1.001: retail 0xa567ec is ?TeamEvent@@3HA, defined in m85 mainloop.cpp (datatwin1 removed the twin Global_A567EC)
// level-2 1.001: retail 0xa567f0 is ?TeamNumber@@3HA, defined in m85 mainloop.cpp (datatwin1 removed the twin Global_A567F0)
// level-2 1.001: LastNetFrameTimer (retail 0xa567f4) is defined in src/m85/src/mainloop.cpp, its module (dat1)
// level-2 1.001: ScenarioSaveNameSet (retail 0xa567f8) is defined in src/m85/src/mainloop.cpp, its module (dat1)
// level-2 1.001: ChatTarget (retail 0xa56804) is defined in src/m85/src/mainloop.cpp, its module (dat1)
// level-2 1.001: DebugStreams (retail 0xa58a04) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugPages (retail 0xa58a58) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugAudioControllerObject (retail 0xa58a88) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugToggle (retail 0xa58b04) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugEventCursor (retail 0xa58b08) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugAudioController (retail 0xa58b0c) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugStreamCount (retail 0xa58b10) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugEventChannel (retail 0xa58b14) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugInstance (retail 0xa58b18) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugParentWindow (retail 0xa58b1c) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugEnabled (retail 0xa58b20) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: DebugShowPending (retail 0xa58b21) is defined in src/m85/src/mono.cpp, its module (dat1)
// level-2 1.001: MovieAudioSuspended (retail 0xa58c34) is defined in src/m85/src/movie.cpp, its module (dat1)
// level-2 1.001: CurrentVQ (retail 0xa58cc4) is defined in src/m85/src/movies.cpp, its module (dat1)
// level-2 1.001: retail 0xa5974c is ?SerialNumber@@3PADA, defined in m85 netdlg2.cpp (datatwin1 removed the twin NetPassword)
// level-2 1.001: retail 0xa59a0c is ?_netresponse@@3HA, defined in m85 netdlg2.cpp (datatwin1 removed the twin NetDialogResult)
// level-2 1.001: retail 0xa59a14 is ?JoinState@@3W4JoinStateType@@A, defined in m85 netdlg2.cpp (datatwin1 removed the twin NetState)
// level-2 1.001: retail 0xa59a18 is ?Net2OptionsLocked@@3_NA, defined in m85 netdlg2.cpp (datatwin1 removed the twin OptionsLocked)
bool Flag_A5A8BE; // level-2 1.001: retail 0xa5a8be (.data), referenced 3
// level-2 1.001: DialString (retail 0xa5a8e0) is defined in src/ra2/NullDlg.CPP, its module (dat1)
// level-2 1.001: DialSettings (retail 0xa5a92c) is defined in src/ra2/NullDlg.CPP, its module (dat1)
int White_Color; // level-2 1.001: retail 0xa5aeec (.data), referenced 1
int Glow_Color; // level-2 1.001: retail 0xa5af30 (.data), referenced 1
int Text_Color; // level-2 1.001: retail 0xa5af44 (.data), referenced 2
int Brown_Color; // level-2 1.001: retail 0xa5b230 (.data), referenced 1
int Frame_Color; // level-2 1.001: retail 0xa5b340 (.data), referenced 1
int Visible_Free_Buttons; // level-2 1.001: retail 0xa5b344 (.data), referenced 1
int Disabled_Text_Color; // level-2 1.001: retail 0xa5b348 (.data), referenced 1
unsigned short Edit_Buffer[5120]; // level-2 1.001: retail 0xa5b470 (.data), referenced 1
int Border_Width; // level-2 1.001: retail 0xa5dc80 (.data), referenced 1
int Fill_Color; // level-2 1.001: retail 0xa5dc98 (.data), referenced 1
int Olive_Color; // level-2 1.001: retail 0xa5dc9c (.data), referenced 1
int Tab_Text_Color; // level-2 1.001: retail 0xa5dca8 (.data), referenced 1
int Default_Frame_Color; // level-2 1.001: retail 0xa5dcac (.data), referenced 1
int Grey_Color; // level-2 1.001: retail 0xa5dcb0 (.data), referenced 1
int Visible_Default_Buttons; // level-2 1.001: retail 0xa5df08 (.data), referenced 1
int Dim_Alpha; // level-2 1.001: retail 0xa5df0c (.data), referenced 1
HWND__ * Current_Dialog; // level-2 1.001: retail 0xa5df20 (.data), referenced 1
int Dark_Brown_Color; // level-2 1.001: retail 0xa5df28 (.data), referenced 1
int Surface_Count; // level-2 1.001: retail 0xa5df2c (.data), referenced 1
namespace OwnerDraw { int Caret_Hidden; } // level-2 1.001: retail 0xa5df40 (.data), referenced 1
int Classes_Registered; // level-2 1.001: retail 0xa5df44 (.data), referenced 1
namespace OwnerDraw { int Masks_Ready; } // level-2 1.001: retail 0xa5df4c (.data), referenced 1
namespace OwnerDraw { long ODLastTooltipTime; } // level-2 1.001: retail 0xa5df50 (.data), referenced 1
int Mouse_Release_Depth; // level-2 1.001: retail 0xa5df64 (.data), referenced 1
SchemeLibrary * TheSchemeLibrary; // level-2 1.001: retail 0xa5df68 (.data), referenced 1
// level-2 1.001: OptionsButtonShape (retail 0xa9de60) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: BriefingButtonShape (retail 0xa9de98) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: IsOptionsButtonShapeLoaded (retail 0xa9deb0) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: IsBriefingButtonShapeLoaded (retail 0xa9deb1) is defined in src/m85/src/radar.cpp, its module (dat1)
// level-2 1.001: IsReadingAudioFile (retail 0xa9e184) is defined in src/m85/src/rawfile.cpp, its module (dat1)
// level-2 1.001: InputLockedBeforeHold (retail 0xa9e9fc) is defined in src/m85/src/scenario.cpp, its module (dat1)
int UnlockInputFrame; // level-2 1.001: retail 0xaa0c7c (.data), referenced 4
// level-2 1.001: PowerBarHeight (retail 0xaa4878) is defined in src/m85/src/sidebar.cpp, its module (dat1)
// level-2 1.001: MouseShapes (retail 0xaa4f90) is defined in src/m85/src/startup.cpp, its module (dat1)
// level-2 1.001: MouseShapesAllocated (retail 0xaa4f94) is defined in src/m85/src/startup.cpp, its module (dat1)
int Global_AA5038; // level-2 1.001: retail 0xaa5038 (.data), referenced 1
// level-2 1.001: ScoreAudio (retail 0xaa51a8) is defined in src/ra2/unnamed/TU_68FB10.cpp, its module (dat1)
// level-2 1.001: ScoreAudioInitialized (retail 0xaa51dc) is defined in src/ra2/unnamed/TU_68FB10.cpp, its module (dat1)
// level-2 1.001: TargetScanDelay (retail 0xaa7cd4) is defined in src/m85/src/techno.cpp, its module (dat1)
// level-2 1.001: ?TealColor@@3VRGBClass@@A is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Allied_Disabled_Color@@3VRGBClass@@A)
// level-2 1.001: ?DarkRedColor1@@3VRGBClass@@A is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Menu_Disabled_Color@@3VRGBClass@@A)
// level-2 1.001: ?ArtMainButton@@3PAXA is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Cancel_Button_Shape@@3PAVShapeSet@@A)
// level-2 1.001: ?DarkRedColor2@@3VRGBClass@@A is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Soviet_Disabled_Color@@3VRGBClass@@A)
// level-2 1.001: ?ArtPopupBack@@3PAXA is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Art_Popup_Back@@3PAXA)
// level-2 1.001: ?ArtPopupBackAllied@@3PAXA is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Art_Popup_Back_Allied@@3PAXA)
// level-2 1.001: ?ArtPopupBackSoviet@@3PAXA is defined in m85 txtlabel2.cpp (datatwin1 removed the twin ?Art_Popup_Back_Soviet@@3PAXA)
// level-2 1.001: ?AudioEventTypeCount@@3HA (0xab83c0) is Voxs.ActiveCount (m85 vox.cpp Voxs 0xab83b0 + 0x10; twins5 removed the field twin)
// level-2 1.001: g_Dialogs (retail 0xb0d630) is defined in src/m85/src/windlg.cpp, its module (dat1)
// level-2 1.001: g_TopWindow (retail 0xb0d84c) is defined in src/m85/src/windlg.cpp, its module (dat1)
// level-2 1.001: g_TopWindowID (retail 0xb0d850) is defined in src/m85/src/windlg.cpp, its module (dat1)
// level-2 1.001: g_LastResponse (retail 0xb0d854) is defined in src/m85/src/windlg.cpp, its module (dat1)
// level-2 1.001: g_DialogCount (retail 0xb0d858) is defined in src/m85/src/windlg.cpp, its module (dat1)
// level-2 1.001: g_WaitEventHandles (retail 0xb0df70) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: WDT_TERRITORY_LOBBY_INDEXES (retail 0xb0dfb8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_pNetUtilSink (retail 0xb0dfd0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SelectedLadderSKU (retail 0xb0dfd4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_ServerPingsReceived (retail 0xb0dfd8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Chanop (retail 0xb0dfec) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_MatchStartOptions (retail 0xb0dffc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WDTGameSKU (retail 0xb0e0fc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BirthMonth (retail 0xb0e304) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_MatchState (retail 0xb0e308) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Losses (retail 0xb0e39c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BirthDay (retail 0xb0e3a0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GamePing (retail 0xb0e3bc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WDTHost (retail 0xb0e40c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_PendingChannel (retail 0xb0e4a0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Name (retail 0xb0e5c0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Lobbies (retail 0xb0e5d4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_TerritoryName (retail 0xb0e600) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameServer (retail 0xb0e608) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameServerPort2 (retail 0xb0e704) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_pDownloadSink (retail 0xb0e710) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastChannelLocaleRequestTime (retail 0xb0e714) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastWDTUserTeamRequestTime (retail 0xb0e718) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameServerPort (retail 0xb0e71c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LadderAddress (retail 0xb0e738) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BirthCheck (retail 0xb0e7b8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_AllowPage (retail 0xb0e7c0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Rank (retail 0xb0e7c4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GamePingTime (retail 0xb0e7c8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_CurrentServerIndex (retail 0xb0e7d8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NextWDTStatePollTime (retail 0xb0e7dc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_House (retail 0xb0e7e0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewAllowPage (retail 0xb0e7e4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: Squad2Names (retail 0xb0e8c8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewAllowFind (retail 0xb0e9d8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Accept (retail 0xb0ec98) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Points (retail 0xb0eca0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LobbyMusic (retail 0xb0eca8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewLobbyMusic (retail 0xb0ecac) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: mp1: g_NewLangFilter (retail 0xb0ecf0) is defined in src/m85/src/wonline.cpp, the module that uses it
// level-2 1.001: g_WDTServer (retail 0xb0ed60) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Disconnects (retail 0xb0ee7c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GameObserver (retail 0xb0ee80) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WDTPort (retail 0xb0ee9c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_CurrentChannel (retail 0xb0eea0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_ChanName (retail 0xb0efac) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewNickCheck (retail 0xb0efb0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LadderPos (retail 0xb0f1c0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_PingsSent (retail 0xb0fb08) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_ShowAllChannels (retail 0xb0fb0c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: GameStartTime (retail 0xb0fb10) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewShowAllChannels (retail 0xb0fb1c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_OwnerUser (retail 0xb0fb30) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BirthYear (retail 0xb0fbac) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: PlayerNickname (retail 0xb0fbb0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BuddyRefreshTime (retail 0xb0fbc8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GamePrivate (retail 0xb0fbcc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GameIcon (retail 0xb0fbd0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_pChatSink (retail 0xb0fbf4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: PlayerPings (retail 0xb0fc0c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameServerHost (retail 0xb0fc2c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LangFilter (retail 0xb0fcbc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: WestwoodOnline_Tournament (retail 0xb0fcc0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_InstalledLadderSKU (retail 0xb0fcc4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_TargetServerIndex (retail 0xb0fcc8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_BuddyFindTime (retail 0xb0fccc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: GameID (retail 0xb0fcd0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Rung (retail 0xb0fcd8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: WestwoodOnline_UserName (retail 0xb0fcdc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_AllowFind (retail 0xb0fcec) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Username (retail 0xb0fcf0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: Squad1Names (retail 0xb0fcf4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_MatchStartTime (retail 0xb0fd78) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_GameName (retail 0xb0fd7c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LadderPort (retail 0xb0fd80) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_OwnSquadName (retail 0xb0fd84) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastErrorMessage (retail 0xb0fdb0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_PingsReceived (retail 0xb0ffc0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Wins (retail 0xb0ffc4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameServerHost2 (retail 0xb0ffc8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_Col_Gameinfo (retail 0xb10048) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: GameProduct (retail 0xb1004c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_MatchTimeout (retail 0xb10050) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: WDTUnknownB100A4 (retail 0xb100a4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_SuspendChatPump (retail 0xb100ac) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LobbyNumber (retail 0xb100b4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LastIgnoredNetStatus (retail 0xb100c8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_OnNewNickResult (retail 0xb100d0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_AgeCheckResult (retail 0xb100d4) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_OnConnectionResult (retail 0xb100d8) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WDTSoundsInited (retail 0xb100f0) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_ReceivingHostPreview (retail 0xb100fc) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_RememberLogin (retail 0xb1011c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_WOLInitialized (retail 0xb10128) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_NewNickTabCount (retail 0xb1012c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_OptionsData (retail 0xb10134) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_LoginControlsUpdating (retail 0xb1013c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: g_GameIconsLoaded (retail 0xb1015c) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: prev_stat (retail 0xb10160) is defined in src/m85/src/wonline.cpp, its module (dat1)
// level-2 1.001: IsMalformedIPXPacketReported (retail 0xb102bc) is defined in src/m85/src/wspipx.cpp, its module (dat1)
// level-2 1.001: IsPacketLossReported (retail 0xb10334) is defined in src/m85/src/wsproto.cpp, its module (dat1)
// level-2 1.001: PacketLossPercent (retail 0xb10338) is defined in src/m85/src/wsproto.cpp, its module (dat1)
// level-2 1.001: IsMalformedPacketReported (retail 0xb103b4) is defined in src/m85/src/wspudp.cpp, its module (dat1)
char _kickmessage[64]; // level-2 1.001: retail 0xb10840 (.data), referenced 1
extern "C" const _GUID IID_IDirectDraw4 = {0x9c59509a, 0x39bd, 0x11d1, {0x8c, 0x4a, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5}}; // level-2 1.001: retail 0x79c568 (.rdata); DirectX 6 SDK GUID, not in the VC6 DXGUID.LIB
// level-2 1.001: _Module (retail 0xb0e7e8) is defined in src/m85/src/wonline.cpp, its module (dat1)
ChannelUserInfo g_UserInfo[16]; // level-2 1.001 (link9): retail 0xb0f1c8 (.data, zero), referenced 38 claims (wonline); 16 x 0x94 = 0x940 = the retail spacing to g_PingsSent (0xb0fb08)
// level-2 1.001: Missions (retail 0x7b8704) is defined in src/m85/src/mission.cpp, its module (dat1)
// level-2 1.001: ZGradients (retail 0x7b90f8) is defined in src/m85/src/_zbuffer.cpp, its module (dat1)
// level-2 1.001: PixelFXTypes (retail 0x7d5958) is defined in src/ra2/PIXELFX.CPP, its module (dat1)
