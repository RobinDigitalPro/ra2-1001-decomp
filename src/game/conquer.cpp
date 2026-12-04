// C:\RA2\Conquer.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Main game helpers: the game loop driver, special dialogs, the network call-backs, the
// global packet dispatcher, name/enum conversions, free disk space and the mpstats.txt dump.
// Class names come from RTTI; all other names are provisional.
#include "rect.h"
static RectangleStruct const RECT_NONE(0, 0, 0, 0);    // 0x8390d0, initializer 0x81890 (the rect header's internal-linkage copy, as in every module that included it)
#include "gameconst.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "vector.h"

// ---- local declarations (to be moved to headers by the integrator) ----

void DebugString(char const * format, ...);    // 0x4068f0, empty in this build (plain ret)

enum SourceType { SOURCE_NONE = -1, SOURCE_FIRST = 0, SOURCE_COUNT = 5 };
enum TheaterType { THEATER_NONE = -1, THEATER_FIRST = 0, THEATER_COUNT = 3 };
enum FacingType { FACING_NONE = -1, FACING_N, FACING_NE, FACING_E, FACING_SE, FACING_S,
    FACING_SW, FACING_W, FACING_NW };
enum CrateType { CRATE_MONEY = 0, CRATE_COUNT = 19 };
enum HousesType { HOUSE_NONE = -1 };
enum LandType { LAND_NONE = -1, LAND_FIRST = 0, LAND_COUNT = 12 };
enum SpeedType { SPEED_NONE = -1, SPEED_FIRST = 0, SPEED_COUNT = 8 };
enum LayerType { LAYER_NONE = -1, LAYER_FIRST = 0, LAYER_COUNT = 5 }; enum VQType { VQ_NONE = -1 };   // VQType: m85 defines.h (level-2 1.001: names5 2026-12-01: VQ_From_Name)

// Key number modifier bits (masked off by KN_To_Facing).
enum {
    KN_SHIFT_BIT = 0x100, KN_CTRL_BIT = 0x200, KN_ALT_BIT = 0x400,
    KN_PGUP = 0x21, KN_PGDN = 0x22, KN_END = 0x23, KN_HOME = 0x24,
    KN_LEFT = 0x25, KN_UP = 0x26, KN_RIGHT = 0x27, KN_DOWN = 0x28
};

// Theater description, 0x68 bytes (table at 0x785b68, three entries). Only the name is used here.
struct TheaterDataType {
    char Name[16];                              // +0x00 "TEMPERATE", "SNOW", "URBAN"
    char Unknown10[0x68 - 0x10];
};

extern char const * const SourceName[SOURCE_COUNT];   // 0x785b50 North/East/South/West/Air
extern TheaterDataType const Theaters[THEATER_COUNT];  // 0x785b68
extern char const * const CrateNames[CRATE_COUNT];    // 0x788e54 Money..Pod
extern char const * LandNames[LAND_COUNT];      // 0x7be9ac Clear..Weeds
extern char const * SpeedNames[SPEED_COUNT];    // 0x7be9dc Foot..FloatBeach
extern char const * LayerNames[LAYER_COUNT];    // 0x7be9fc Underground..Top
extern DynamicVectorClass<char const *> Movies;  // 0xa58c68, the movie names (m85 movies.cpp)

class HouseTypeClass {
public:
    static HousesType From_Name(char const * name);    // 0x4f89d0
};

// RTTI ids used by Fetch_Techno_Type (values from the switch; names provisional).
enum RTTIType {
    RTTI_UNIT = 1, RTTI_AIRCRAFT = 2, RTTI_AIRCRAFTTYPE = 3, RTTI_BUILDING = 6,
    RTTI_BUILDINGTYPE = 7, RTTI_INFANTRY = 15, RTTI_INFANTRYTYPE = 16, RTTI_UNITTYPE = 40
};
class TechnoTypeClass {
};
class UnitTypeClass : public TechnoTypeClass {
};
class AircraftTypeClass : public TechnoTypeClass {
};
class BuildingTypeClass : public TechnoTypeClass {
};
class InfantryTypeClass : public TechnoTypeClass {
};
extern DynamicVectorClass<UnitTypeClass *> UnitTypes;          // 0xa1e078
extern DynamicVectorClass<AircraftTypeClass *> AircraftTypes;  // 0xa255a8
extern DynamicVectorClass<BuildingTypeClass *> BuildingTypes;  // 0xa1e008
extern DynamicVectorClass<InfantryTypeClass *> InfantryTypes;  // 0xa27fa0

// Elements of the list at 0xa288a0; virtual slot 81 (+0x144) removes the object from that list.
class ObjectClass {
public:
    virtual void Slot_00(); virtual void Slot_01(); virtual void Slot_02(); virtual void Slot_03();
    virtual void Slot_04(); virtual void Slot_05(); virtual void Slot_06(); virtual void Slot_07();
    virtual void Slot_08(); virtual void Slot_09(); virtual void Slot_10(); virtual void Slot_11();
    virtual void Slot_12(); virtual void Slot_13(); virtual void Slot_14(); virtual void Slot_15();
    virtual void Slot_16(); virtual void Slot_17(); virtual void Slot_18(); virtual void Slot_19();
    virtual void Slot_20(); virtual void Slot_21(); virtual void Slot_22(); virtual void Slot_23();
    virtual void Slot_24(); virtual void Slot_25(); virtual void Slot_26(); virtual void Slot_27();
    virtual void Slot_28(); virtual void Slot_29(); virtual void Slot_30(); virtual void Slot_31();
    virtual void Slot_32(); virtual void Slot_33(); virtual void Slot_34(); virtual void Slot_35();
    virtual void Slot_36(); virtual void Slot_37(); virtual void Slot_38(); virtual void Slot_39();
    virtual void Slot_40(); virtual void Slot_41(); virtual void Slot_42(); virtual void Slot_43();
    virtual void Slot_44(); virtual void Slot_45(); virtual void Slot_46(); virtual void Slot_47();
    virtual void Slot_48(); virtual void Slot_49(); virtual void Slot_50(); virtual void Slot_51();
    virtual void Slot_52(); virtual void Slot_53(); virtual void Slot_54(); virtual void Slot_55();
    virtual void Slot_56(); virtual void Slot_57(); virtual void Slot_58(); virtual void Slot_59();
    virtual void Slot_60(); virtual void Slot_61(); virtual void Slot_62(); virtual void Slot_63();
    virtual void Slot_64(); virtual void Slot_65(); virtual void Slot_66(); virtual void Slot_67();
    virtual void Slot_68(); virtual void Slot_69(); virtual void Slot_70(); virtual void Slot_71();
    virtual void Slot_72(); virtual void Slot_73(); virtual void Slot_74(); virtual void Slot_75();
    virtual void Slot_76(); virtual void Slot_77(); virtual void Slot_78(); virtual void Slot_79();
    virtual void Slot_80();
    virtual void Remove_This();                 // slot 81 (+0x144), meaning provisional
};
extern DynamicVectorClass<ObjectClass *> CurrentObject;  // 0xa288a0
void Set_Last_Command(int value);                    // 0x6eb5e0 (meaning unknown)

// Beacon manager at 0x836c18 (defined in Beacon.CPP); methods called from this TU.
class BeaconManagerClass {
public:
    void Place(int owner, CoordStruct coord, int slot);  // 0x42e340
    void Unselect_All();                        // 0x42e7e0
    void Delete(int owner, int slot);           // 0x42e940
    void Set_Text(wchar_t const * text, int owner, int slot, bool send); // 0x42eb70
};
extern BeaconManagerClass BeaconManager;       // 0x836c18

// RTTI .?AVWinsockInterfaceClass@@ (vtable 0x79a8b4); slots up to 19.
class WinsockInterfaceClass {
public:
    virtual ~WinsockInterfaceClass();
    virtual void Slot_01(); virtual void Slot_02(); virtual void Slot_03(); virtual void Slot_04();
    virtual void Slot_05(); virtual void Slot_06(); virtual void Slot_07(); virtual void Slot_08();
    virtual void Slot_09(); virtual void Slot_10(); virtual void Slot_11(); virtual void Slot_12();
    virtual void Slot_13(); virtual void Slot_14(); virtual void Slot_15(); virtual void Slot_16();
    virtual void Slot_17();
    virtual int Get_Num_Local_Addresses();      // slot 18 (+0x48), meaning provisional
    virtual unsigned char * Get_Local_Address(int index);  // slot 19 (+0x4c), meaning provisional
};
extern WinsockInterfaceClass * PacketTransport; // 0x821f90

typedef unsigned char NetNumType[4];
typedef unsigned char NetNodeType[6];
#pragma pack(push, 1)
class IPXAddressClass {
public:
    void Get_Address(NetNumType net, NetNodeType node);    // 0x522a60
    bool operator == (IPXAddressClass & address);          // 0x522ae0
private:
    NetNumType NetworkNumber;
    NetNodeType NodeAddress;
};
#pragma pack(pop)

// Per-player network statistics, 0x68 bytes, eight entries at Session + 0x2ec (0xa258b4).
struct NetStatsType {
    char Name[0x40];                            // +0x00 (size assumed)
    int MaxRoundTrip;                           // +0x40
    int Resends;                                // +0x44
    int Lost;                                   // +0x48
    int PercentLost;                            // +0x4c
    int MaxAvgRoundTrip;                        // +0x50
    int FrameSyncStalls;                        // +0x54
    int CommandCountStalls;                     // +0x58
    IPXAddressClass Address;                    // +0x5c
    char Unknown66[0x68 - 0x66];
};

enum GameEnum { GAME_NORMAL = 0, GAME_MODEM = 1, GAME_NULL_MODEM = 2, GAME_IPX = 3,
    GAME_INTERNET = 4, GAME_SKIRMISH = 5 };     // values from usage; names provisional
// SessionMaxMaxAhead is Session.MaxMaxAhead (member, see SessionClass above) 0xa258a8  (Session + 0x2e0)
// SessionNetStats is Session.NetStats (member, see SessionClass above) 0xa258b4  (Session + 0x2ec)
// SessionLatency is Session.Latency (member, see SessionClass above) 0xa27ed0  (Session + 0x2908)

extern int Frame;                    // 0xa2896c, printed as the frame count

class OptionsClass {
public:
    bool Keyboard_Options();                    // 0x5d29e0, options dialog (m85 name)

    int GameSpeed;                              // +0x00
    char Unknown04[0x1C - 0x04];
    bool ToolTips;                              // +0x1c (see GameDlg.CPP)
};
extern OptionsClass Options;                    // 0xa28758

// Frame rate counters (0xa56750 total frames, 0xa56754 seconds; meaning provisional).
extern unsigned TotalFrames;                 // 0xa56750
extern unsigned SecondsPassed;                 // 0xa56754
inline unsigned Average_FPS()
{
    return SecondsPassed ? TotalFrames / SecondsPassed : 0;
}

struct SessionModemFlagsType {
    unsigned ModemService : 1;
};
// SessionModemFlags is Session.ModemFlags (member, see SessionClass above) 0xa27dec  (Session + 0x2824), see NullDlg.CPP
enum ModemGameType { MODEM_NULL_HOST, MODEM_NULL_JOIN, MODEM_DIALER, MODEM_ANSWERER };
// SessionModemGameToPlay is Session.ModemGameToPlay (member, see SessionClass above) 0xa27e64  (Session + 0x289c), see NullDlg.CPP

// Null-modem manager at 0xa28668 (class not bound).
class NullModemClass {
public:
    int Get_Message(void * buf, int * buflen);  // 0x5c8cc0
    virtual int Service();                              // 0x5c8cf0 (virtual: claim in NullMgr.CPP)
};
extern NullModemClass NullModem;                // 0xa28668

// Serial packet as received from NullModem.Get_Message (layout partly known).
#pragma pack(push, 1)
struct SerialPacketType {
    int Command;                                // +0x00
    char Unknown04[0x18 - 0x04];
    unsigned char ID;                           // +0x18
    int Value;                                  // +0x19
    char Unknown1D[0xFC - 0x1D];
};
#pragma pack(pop)
enum { SERIAL_COMMAND_6C = 0x6C };              // provisional name

// Two ints passed by value (meaning provisional).
// Point2D (two ints passed by value) comes from POINT.H (link5).





// Progress screen object 0xa5e540 (m85 progress.h).
class ProgressScreenClass {
public:
    void Set_Progress_Percent(int index, double value, Point2D point = Point2D(-1, -1));  // 0x617d70
};
extern ProgressScreenClass Progress;            // 0xa5e540

class ScenarioClass {
public:
    // 0x632630: Restate_Mission(ScenarioClass *) (below Scen)

    char Unknown0[0x22FC];
    bool Field22FC;                             // +0x22fc, meaning unknown
    char Unknown22FD[0x2306 - 0x22FD];
    bool Field2306;                             // +0x2306, meaning unknown
};
extern ScenarioClass * Scen; void Restate_Mission(ScenarioClass * scenario);   // 0xa255c0; 0x632630 (Restate.cpp claim)

// COM objects at 0xa5a874 / 0xa5a878 (Westwood Online; interfaces not bound).
struct IChat : public IUnknown {
    virtual HRESULT __stdcall PumpMessages() = 0;   // slot 3
};
struct INetUtil : public IUnknown {
    virtual HRESULT __stdcall Slot_03() = 0;
    virtual HRESULT __stdcall Slot_04() = 0;
    virtual HRESULT __stdcall Slot_05() = 0;
    virtual HRESULT __stdcall Slot_06() = 0;
    virtual HRESULT __stdcall PumpMessages() = 0;   // slot 7
};
extern IChat * g_pChat;                     // 0xa5a874
extern INetUtil * g_pNetUtil;             // 0xa5a878
extern bool g_ConnectionLost;                   // 0xb100a2
extern int g_SuspendChatPump;                   // 0xb100ac, set while the chat is not pumped (m85 wonline.h)
time_t LastPumpTime; // 0x839140; level-2 1.001 (dat1): defined in its module (retail 0x839140; was src/game/linkglobals.cpp; owner evidence A (cdfile < conquer < const); R)

// Global (session) packet, 0x1c7 bytes. Only the fields used here; the union members are
// named after the commands that read them (meanings provisional).
#pragma pack(push, 1)
struct GlobalPacketType {
    int Command;                                // +0x00
    char Name[0x2F - 0x04];                     // +0x04 narrow player name (size assumed)
    union {
        int ID;                                 // +0x2f
        struct {
            int X;                              // +0x2f
            int Y;                              // +0x33
            int Z;                              // +0x37
            char B;                             // +0x3b
            char A;                             // +0x3c
        } Location;
        struct {
            char B;                             // +0x2f
            char A;                             // +0x30
            unsigned char Data[1];              // +0x31
        } Raw;
        struct {
            unsigned char Recipients;           // +0x2f, mask tested against the host manager
            wchar_t Text[0x70];                 // +0x30
            int ID;                             // +0x110
            int NameCRC;                        // +0x114
        } Message;
        struct {
            unsigned char Recipients;           // +0x2f
            char Value;                         // +0x30
            char Unknown31[4];
            int NameCRC;                        // +0x35
        } Signal;
    };
    unsigned char Unknown[0x1C7 - 0x118];
};
#pragma pack(pop)

// Global packet commands handled here (values from the switch; names provisional except
// NET_IM_STILL_HERE, which the debug string names).
enum NetCommandType {
    NET_COMMAND_10 = 10, NET_MESSAGE = 12, NET_COMMAND_15 = 15, NET_COMMAND_16 = 16,
    NET_COMMAND_19 = 19, NET_COMMAND_28 = 28, NET_COMMAND_29 = 29, NET_COMMAND_32 = 32,
    NET_COMMAND_33 = 33, NET_COMMAND_34 = 34, NET_IM_STILL_HERE = 39
};
enum { GLOBAL_PRODUCT_ID = 0xAA03 };

// RTTI .?AVIPXManagerClass@@ (vtable 0x78f6d4); only the non-virtual methods used here.
class IPXManagerClass {
public:
    virtual int Num_Connections();              // 0x524450 (virtual: m85 ipxmgr.h)
    virtual int Connection_ID(int index);       // 0x524460 (virtual: m85 ipxmgr.h)
    wchar_t * Connection_Name(int id);          // 0x524480
    IPXAddressClass * Connection_Address(int id);   // 0x5244c0
    int Get_Global_Message(void * buf, int * buflen, IPXAddressClass * address, unsigned short * product_id);  // 0x5245e0
    virtual int Service();                      // 0x524890 (virtual: m85 ipxmgr.h)
};
extern IPXManagerClass Ipx;                     // 0xa285c8

struct NodeNameType {
    wchar_t Name[20];                           // +0x00 (assumed)
    IPXAddressClass Address;                    // +0x28
};

// SessionFlag2373 is Session.Flag2373 (member, see SessionClass above) 0xa2793b  (Session + 0x2373, meaning unknown)
// SessionFlag2374 is Session.Flag2374 (member, see SessionClass above) 0xa2793c  (Session + 0x2374, meaning unknown)
// SessionName2376 is Session.Name2376 (member, see SessionClass above) 0xa2793e  (Session + 0x2376); same address as SessionWord2376
// SessionGPacket is Session.GPacket (member, see SessionClass above) 0xa27966  (Session + 0x239e)
// SessionGPacketLength is Session.GPacketLength (member, see SessionClass above) 0xa27b30  (Session + 0x2568)
// SessionGAddress is Session.GAddress (member, see SessionClass above) 0xa27b34  (Session + 0x256c)
// SessionGProductID is Session.GProductID (member, see SessionClass above) 0xa27b3e  (Session + 0x2576)
// SessionFlag1E86 is Session.Flag1E86 (member, see SessionClass above) 0xa2744e  (Session + 0x1e86, meaning unknown)
// SessionFlag1E87 is Session.Flag1E87 (member, see SessionClass above) 0xa2744f  (Session + 0x1e87, meaning unknown)
// SessionLastMessage is Session.LastMessage (member, see SessionClass above) 0xa27450  (Session + 0x1e88, meaning provisional)
// SessionPlayers is Session.Players (member, see SessionClass above) 0xa27da8 (Session + 0x27e0)
// SessionHostMigration is Session.HostMigration (member, see SessionClass above) 0xa27ed4  (Session + 0x290c, meaning provisional)
class TextLabelClass; enum TextPrintType {};    // m85 txtlabel.h, dialog.hh (flag values passed as numbers)
class MessageListClass {
public:
    TextLabelClass * Add_Message(wchar_t const * name, int id, wchar_t const * text, int color,
        TextPrintType style, int timeout, bool flag);     // 0x5b1980
};
// SessionMessages is Session.Messages (member, see SessionClass above) 0xa25fa0  (Session + 0x9d8)

// Object at 0xa9e820 (m85 ownertalk.cpp).
class OwnerTalkClass {
public:
    char Mask_From_Address(IPXAddressClass * address);  // 0x6367f0
};
extern OwnerTalkClass OwnerTalk;            // 0xa9e820

class RulesClass {
public:
    char Unknown00[0x5CC];
    int IncomingMessage;                        // +0x5cc, sound played for a message (provisional)
    char Unknown5D0[0x1128 - 0x5D0];
    double MessageDelay;                        // +0x1128, minutes
};
extern RulesClass * Rule;                       // 0x821b88
enum GScreenRedrawFlags { GS_REDRAW_DIRTY, GS_REDRAW_TACTICAL, GS_REDRAW_ALL };    // m85 gscreen.h
class GScreenClass {
public:
    virtual void Flag_To_Redraw(GScreenRedrawFlags flags);  // 0x4e0030
};
class MouseClass : public GScreenClass {
public:
    // 0x62bfa0: Diplomacy_Dialog(MouseClass *) (below Map)
};
extern MouseClass Map; void Diplomacy_Dialog(MouseClass * map);   // 0x81a820; 0x62bfa0 (m85 radar.cpp claim)

void Windows_Message_Handler();                               // 0x5b29f0 (provisional)
bool Process_Global_Packet(GlobalPacketType * packet, IPXAddressClass * address);   // 0x5bb2a0 (provisional)
char * Wide_To_Narrow(wchar_t const * string);       // 0x6eedc0
wchar_t * Narrow_To_Wide(char const * string);         // 0x6eee20, rotating buffers (name provisional)
unsigned long Compute_Name_CRC(wchar_t * name);       // 0x5b6c30
void Kick_Packet_Received(GlobalPacketType & packet, IPXAddressClass & address);  // 0x61e9d0
void Mark_Player_Heard(int index);                    // 0x61ae90, stores timeGetTime per connection
void Destroy_Connection(int id, int flag);             // 0x5b6760
int Play_Taunt(char value);                     // 0x70ab70 (m85 name)
struct AudioController;
class VocClass { public: static void * PlayGlobal(int voc, float volume, int flags, AudioController * controller); };  // 0x708970 (m85 voc.cpp)

void Audio_Service();                             // 0x406ea0 (meaning unknown)

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)

// Mouse (RTTI .?AVMouse@@, 18 slots; only the first eleven are needed here).
class Mouse {
public:
    virtual ~Mouse();
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Hide_Mouse() = 0;              // slot 3
    virtual void Show_Mouse() = 0;              // slot 4
    virtual void Release_Mouse() = 0;           // slot 5 (meaning provisional)
    virtual void Capture_Mouse() = 0;           // slot 6 (meaning provisional)
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual int Get_Mouse_State() = 0;          // slot 10, hide count (meaning provisional)
};
extern Mouse * MouseCursor;                         // 0x821fa8

// Mode for Special_Dialog (values from its switch; names provisional).
enum SpecialDialogType {
    SDLG_NONE = 0, SDLG_1 = 1, SDLG_SURRENDER = 2, SDLG_3 = 3, SDLG_OPTIONS = 4,
    SDLG_GAME_CONTROLS = 5, SDLG_6 = 6, SDLG_7 = 7, SDLG_8 = 8, SDLG_9 = 9
};
extern SpecialDialogType SpecialDialog;         // 0xa28988, the Special_Dialog mode

// RTTI .?AVHouseClass@@; only the fields used here.
class HouseClass {
public:
    char Unknown00[0x30];
    int ArrayIndex;                             // +0x30
    char Unknown34[0x13D - 0x34];
    bool IsDefeated;                            // +0x13d
    bool Field13E;                              // +0x13e (meaning unknown)
    bool Field13F;                              // +0x13f (meaning unknown)
    bool Field140;                              // +0x140 (meaning unknown)
};
extern HouseClass * PlayerPtr;                  // 0xa1e0e4

// Event record, 0x6f bytes. Layout not reconstructed.
#pragma pack(push, 1)
class EventClass {
public:
    EventClass(int house, unsigned char type);  // 0x4b5ce0
private:
    unsigned char Data[0x6F];
};
#pragma pack(pop)
enum { EVENT_8 = 8 };                           // event type sent on surrender/abort (name provisional)

// Fixed-size ring buffer with time stamps (OutList at 0xa1a668: Count, Head, Tail, Array, Timings).
template<class T, int size> class QueueClass {
public:
    int Add(T const & q)
    {
        if (Count < size) {
            Array[Tail] = q;
            Timings[Tail] = timeGetTime();
            Tail = (Tail + 1) & (size - 1);
            Count = Count + 1;
            return 1;
        }
        return 0;
    }

    int Count;
    int Head;
    int Tail;
    T Array[size];
    int Timings[size];
};
extern QueueClass<EventClass, 128> OutList;     // 0xa1a668

class GameControlsClass {
public:
    void Process();                             // 0x4cf500 (see GameDlg.CPP)

    HWND Dialog;
};

// One-byte dialog object whose Process is 0x67e400 (name provisional).
class SoundControlsClass {
public:
    void Dialog();                              // 0x67e400 (m85 name)
};

extern bool _special_dialog_flag;                        // 0x7c3980 (meaning unknown; cleared after an abort event)
extern bool PlayerRestarts;                        // 0x84e580 (meaning unknown)
extern HWND MainWindow;                         // 0xb0de50 (name provisional)

void Pause_Scenario();                             // 0x6530d0 (meaning unknown)
void Resume_Scenario();                             // 0x6531c0 (meaning unknown)
void Game_Options_Dialog();                             // 0x4dcea0 (dialog, meaning unknown)
int Abort_Dialog();                              // 0x4dd5b0 (dialog 0xb6, returns the button)
void DoFindPage();                             // 0x730d00 (dialog 0xcf)
bool Queue_Exit();                              // 0x61b240 (m85 name)
int OK_Cancel_Box(wchar_t const * text);  // 0x5a4020 (name provisional)
void Process_Global_Packets();                  // 0x482440, defined below
void Write_MPStats();                           // 0x482d80, defined below

// Recording state at 0xa27928 (Session + 0x2360).
struct SessionRecordType {
    unsigned IsRecording : 1;                   // bit 0 (meaning provisional)
    unsigned IsPlayback : 1;                    // bit 1 (meaning provisional)
};
// SessionRecord is Session.Record (member, see SessionClass above) 0xa27928  (Session + 0x2360)

// level-2 1.001: file classes from the shared stub CCFILE.H (vtfile1; Session.RecordFile is a full 0x64-byte CCFileClass).
#include "ccfile.h"
class SessionClass {
public:
    int Color_Index_To_Scheme(int id);                   // 0x667a20 (meaning provisional)
    void Resume();                         // 0x669010 (meaning unknown)
    void Leave_Game();                         // 0x6690a0 (meaning unknown)
    void Write_Chat_Settings();                         // 0x667120 (meaning unknown)

    int Type;                                   // +0x0000
char Unknown_0004[0x2dc]; int MaxMaxAhead; char Unknown_02E4[0x8]; NetStatsType NetStats[8]; char Unknown_02EC[0x6ec - sizeof(NetStatsType) * 8]; MessageListClass Messages; char Unknown_09D8[0x14ae - sizeof(MessageListClass)]; bool Flag1E86; bool Flag1E87; wchar_t LastMessage[64]; char Unknown_1F08[0x3f4]; CCFileClass RecordFile; SessionRecordType Record; char Unknown_2360[0x13 - sizeof(SessionRecordType)]; bool Flag2373; bool Flag2374; char Unknown_2375[0x1]; wchar_t Name2376[20]; GlobalPacketType GPacket; char Unknown_239E[0x1ca - sizeof(GlobalPacketType)]; int GPacketLength; IPXAddressClass GAddress; unsigned short GProductID; char Unknown_2578[0x268]; DynamicVectorClass<NodeNameType *> Players; char Unknown_27F8[0x2c]; SessionModemFlagsType ModemFlags; char Unknown_2824[0x78 - sizeof(SessionModemFlagsType)]; ModemGameType ModemGameToPlay; char Unknown_28A0[0x68]; int Latency; bool HostMigration; }; // level-2 1.001 (link7): members, not separate globals
extern SessionClass Session;                    // 0xa255c8
// SessionRecordFile is Session.RecordFile (member, see SessionClass above) 0xa278c4  (Session + 0x22fc)

class WWKeyboardClass {
public:
    void Clear();                               // 0x530c50
};
struct KeyboardClass : public WWKeyboardClass {};   // m85 keyboard.h
extern KeyboardClass * Keyboard;              // 0x81a7a8

class ToolTipManager {
public:
    virtual ~ToolTipManager();
    void Activate(bool on);                     // 0x6e0740
};
class CCToolTip : public ToolTipManager {};      // m85 cctooltip.h
extern CCToolTip * ToolTips;         // 0x821cf0

class PaletteClass {
};
extern PaletteClass GamePalette;             // 0x820150 (meaning unknown)
extern PaletteClass BlackPalette;               // 0x81f850
void Set_Palette(PaletteClass const & palette, int delay, void (* callback)());   // 0x4953b0

extern HINSTANCE ProgramInstance;               // 0xb0dbf8 (name provisional)
extern unsigned int ExceptionReturnStack;             // 0x84df44
extern unsigned int ExceptionReturnAddress;           // 0x84df48
extern unsigned int ExceptionReturnFrame;             // 0x84df4c

extern int ScenarioInit;                       // 0xa283c4 (meaning unknown)
extern int TeamEvent;                           // 0xa567ec; level-2 1.001: the one retail object, defined in m85 mainloop.cpp (datatwin1: was a LinkGlobals twin)
extern int TeamNumber;                          // 0xa567f0; level-2 1.001: the one retail object, defined in m85 mainloop.cpp (datatwin1: was a LinkGlobals twin)
extern bool GameStatisticsPacketSent;                        // 0xa29408 (meaning unknown)
extern int Global_AA5038;                       // 0xaa5038 (meaning unknown)
extern bool ConnectionLost;                     // 0xaa5008
extern bool IgnoreInput;                        // 0xa28984 (see Restate.cpp)
extern bool ScenarioActive;                        // 0xa28944 (see Restate.cpp)
extern bool TacticalActive;                        // 0xa27fd0 (meaning unknown)
extern bool HicolorFlag;                        // 0x7b8f98 (initially true, meaning unknown)

int Init_Game(int argc, char * argv[]);         // 0x510af0 (m85 init.h): <0 failed, >0 quit
bool Select_Game(bool fade);                    // 0x512e00 (name provisional)
bool Main_Loop();                             // 0x53dc10 (meaning unknown)
bool Process_Game_End();                               // 0x53d940 (name provisional), true when the game ends
void Register_Game_Start_Time();                             // 0x68f7d0 (meaning unknown)
void Reload_Art_Set();                             // 0x6e81a0 (meaning unknown)
void Modem_Signoff();                             // 0x5c7120 (modem game end, meaning provisional)
void Shutdown_Network();                             // 0x5b6730 (IPX game end, meaning provisional)
void Title_Screen_Restore(bool flag);               // 0x5168e0 (see GameDlg.CPP)

// ---- end of local declarations ----

// 0x481a80: unreferenced empty function.
void Conquer_Stub_481A80()
{
}

void Special_Dialog()
{
    if (SpecialDialog == SDLG_NONE) {
        return;
    }

    if (Session.Type != GAME_NORMAL) {
        if (PlayerPtr->Field140 || PlayerPtr->Field13F || PlayerPtr->Field13E
            || (!_special_dialog_flag && !PlayerPtr->IsDefeated)) {
            SpecialDialog = SDLG_NONE;
            return;
        }
        if (!_special_dialog_flag) {
            _special_dialog_flag = true;
        }
    }

    Pause_Scenario();
    MouseCursor->Release_Mouse();
    while (MouseCursor->Get_Mouse_State()) {
        MouseCursor->Show_Mouse();
    }

    while (SpecialDialog != SDLG_NONE) {
        switch (SpecialDialog) {
            case SDLG_9:
                Restate_Mission(Scen);
                if (SpecialDialog == SDLG_9) {
                    SpecialDialog = SDLG_NONE;
                }
                break;

            case SDLG_8:
                Diplomacy_Dialog(&Map);
                if (SpecialDialog == SDLG_8) {
                    SpecialDialog = SDLG_NONE;
                }
                break;

            case SDLG_1:
                Game_Options_Dialog();
                if (SpecialDialog == SDLG_1) {
                    SpecialDialog = SDLG_NONE;
                }
                break;

            case SDLG_GAME_CONTROLS: {
                GameControlsClass().Process();
                if (SpecialDialog == SDLG_GAME_CONTROLS) {
                    SpecialDialog = SDLG_1;
                }
                break;
            }

            case SDLG_6: {
                SoundControlsClass().Dialog();
                SpecialDialog = SDLG_GAME_CONTROLS;
                break;
            }

            case SDLG_OPTIONS:
                Options.Keyboard_Options();
                SpecialDialog = SDLG_GAME_CONTROLS;
                break;

            case SDLG_3:
                switch (Abort_Dialog()) {
                    case 3:
                        OutList.Add(EventClass(PlayerPtr->ArrayIndex, EVENT_8));
                        _special_dialog_flag = false;
                        // fall through

                    case 2:
                        Queue_Exit();
                        break;

                    case 4:
                        OutList.Add(EventClass(PlayerPtr->ArrayIndex, EVENT_8));
                        _special_dialog_flag = false;
                        break;

                    case 5:
                        PlayerRestarts = true;
                        break;
                }
                SpecialDialog = SDLG_NONE;
                break;

            case SDLG_SURRENDER:
                if (!PlayerPtr->IsDefeated && !PlayerPtr->Field13F && !PlayerPtr->Field140 && !PlayerPtr->Field13E) {
#line 470 "C:\\RA2\\Conquer.CPP"
                    if (OK_Cancel_Box(StringTable::LoadString("TXT_SURRENDER", NULL, __FILE__, __LINE__))) {
                        OutList.Add(EventClass(PlayerPtr->ArrayIndex, EVENT_8));
                        _special_dialog_flag = false;
                    }
                }
                SpecialDialog = SDLG_NONE;
                break;

            case SDLG_7:
                DoFindPage();
                SpecialDialog = SDLG_NONE;
                break;
        }
    }

    UpdateWindow(MainWindow);
    if (Scen->Field2306) {
        MouseCursor->Hide_Mouse();
    }
    MouseCursor->Capture_Mouse();
    Session.Resume();
    Resume_Scenario();
}

void Main_Game(int argc, char * argv[])   // m85 conquer.h; argc/argv stay in ECX/EDX for Init_Game
{
    static bool fade = true;

    int init = Init_Game(argc, argv);
    if (init != 0) {
        if (init < 0) {
            char text[0x1400];
            char title[0x800];
#line 545 "C:\\RA2\\Conquer.CPP"
            WideCharToMultiByte(CP_ACP, 0, StringTable::LoadString("TXT_INITGAME_FAILED", NULL, __FILE__, __LINE__), -1, text, sizeof(text), NULL, NULL);
            WideCharToMultiByte(CP_ACP, 0, StringTable::LoadString("TXT_SHORT_TITLE", NULL, __FILE__, __LINE__), -1, title, sizeof(title), NULL, NULL);

            MSGBOXPARAMSA params;
            params.cbSize = sizeof(params);
            params.hwndOwner = MainWindow;
            params.hInstance = ProgramInstance;
            params.lpszText = text;
            params.lpszCaption = title;
            params.dwStyle = MB_ICONHAND | MB_SETFOREGROUND | MB_TOPMOST;
            params.lpszIcon = NULL;
            params.dwContextHelpId = 0;
            params.lpfnMsgBoxCallback = NULL;
            params.dwLanguageId = MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT);
            MessageBoxIndirectA(&params);
        }
        return;
    }

    // Remember where to continue after an exception.
    __asm {
        mov ExceptionReturnStack, esp
        mov ExceptionReturnFrame, ebp
        lea eax, ExceptionReturn
        mov ExceptionReturnAddress, eax
    }
ExceptionReturn:
    DebugString("ExceptionReturnStack = %08X\n", ExceptionReturnStack);
    DebugString("ExceptionReturnAddress = %08X\n", ExceptionReturnAddress);

    while (Select_Game(fade)) {
        ScenarioInit = 0;
        fade = true;
        Set_Palette(GamePalette, 15, NULL);
        Keyboard->Clear();

        if (Session.Record.IsPlayback) {
            MouseCursor->Hide_Mouse();
            TeamEvent = 0;
            TeamNumber = 0;
        }

        if (Session.Type == GAME_INTERNET) {
            Register_Game_Start_Time();
            GameStatisticsPacketSent = false;
            Global_AA5038 = 0;
            ConnectionLost = false;
        }

        if (ToolTips != NULL) {
            ToolTips->Activate(Options.ToolTips);
        }

        IgnoreInput = Scen->Field2306;
        SpecialDialog = SDLG_NONE;
        _special_dialog_flag = true;
        Session.Resume();

        for (;;) {
            if (Main_Loop() && Process_Game_End()) {
                break;
            }
            Special_Dialog();
            if (Process_Game_End()) {
                break;
            }
        }

        Reload_Art_Set();
        Session.Leave_Game();
        ScenarioActive = false;
        TacticalActive = false;
        DebugString("Game loop finished. Average FPS = %d\n", Average_FPS());
        Write_MPStats();

        if (!HicolorFlag) {
            Set_Palette(BlackPalette, 30, NULL);
        }
        Title_Screen_Restore(true);

        if (Session.Record.IsRecording || Session.Record.IsPlayback) {
            Session.RecordFile.Close();
        }

        if (Session.Type == GAME_NULL_MODEM || Session.Type == GAME_MODEM) {
            if (!Session.Record.IsPlayback) {
                Modem_Signoff();
            }
        } else if (Session.Type == GAME_IPX) {
            if (!Session.Record.IsPlayback) {
                Shutdown_Network();
            }
        }

        if (Session.Type == GAME_IPX || Session.Type == GAME_INTERNET || Session.Type == GAME_NULL_MODEM
            || Session.Type == GAME_MODEM) {
            if (!Session.Record.IsPlayback) {
                Session.Write_Chat_Settings();
            }
        }

        if (Session.Record.IsPlayback) {
            Session.Record.IsPlayback = false;
            Session.Type = GAME_NORMAL;
            MouseCursor->Show_Mouse();
        }
    }

    if (MouseCursor != NULL) {
        MouseCursor->Release_Mouse();
    }
}

void Modem_Call_Back()
{
    SerialPacketType packet;
    int packetlen;

    if (Session.Type == GAME_NULL_MODEM || Session.ModemFlags.ModemService) {
        NullModem.Service();
        if (Scen->Field22FC) {
            while (NullModem.Get_Message(&packet, &packetlen) > 0) {
                if (packet.Command == SERIAL_COMMAND_6C && packet.ID != Session.ModemGameToPlay) {
                    Progress.Set_Progress_Percent(1, packet.Value);
                }
            }
        }
    }
}

void Call_Back()
{
    Audio_Service();

    if (Session.Type == GAME_IPX || Session.Type == GAME_INTERNET) {
        Process_Global_Packets();
    }

    if (Session.Type == GAME_MODEM || Session.Type == GAME_NULL_MODEM) {
        Modem_Call_Back();
    }

    if (Session.Type == GAME_INTERNET && !g_ConnectionLost) {
        if (time(NULL) != LastPumpTime) {
            if (g_pChat != NULL && !g_SuspendChatPump) {
                g_pChat->PumpMessages();
            }
            if (g_pNetUtil != NULL) {
                g_pNetUtil->PumpMessages();
            }
            LastPumpTime = time(NULL);
        }
    }
}

bool MapGen_Call_Back()
{
    Call_Back();
    return false;
}

// True when the local player (first player entry) is among the packet's recipients; always
// true without host migration.
inline bool Is_Recipient(unsigned char const & recipients)
{
    if (Session.HostMigration) {
        return (recipients & OwnerTalk.Mask_From_Address(&Session.Players[0]->Address)) != 0;
    }
    return true;
}

void Process_Global_Packets()
{
    Windows_Message_Handler();
    Ipx.Service();

    if (Session.Flag2374) {
        return;
    }

    while (Ipx.Get_Global_Message(&Session.GPacket, &Session.GPacketLength, &Session.GAddress, &Session.GProductID)) {
        if (Session.GProductID == GLOBAL_PRODUCT_ID) {
            switch (Session.GPacket.Command) {
                case NET_COMMAND_28:
                    Kick_Packet_Received(Session.GPacket, Session.GAddress);
                    break;

                case NET_IM_STILL_HERE: {
                    for (int index = 0; index < Ipx.Num_Connections(); index++) {
                        if (Ipx.Connection_ID(index) == Session.GPacket.ID) {
                            DebugString("Got NET_IM_STILL_HERE packet from %s\n",
                                Wide_To_Narrow(Ipx.Connection_Name(Session.GPacket.ID)));
                            Mark_Player_Heard(index);
                            break;
                        }
                    }
                    break;
                }

                case NET_COMMAND_32:
                    BeaconManager.Place(Session.GPacket.Location.A,
                        CoordStruct(Session.GPacket.Location.X, Session.GPacket.Location.Y, Session.GPacket.Location.Z),
                        Session.GPacket.Location.B);
                    break;

                case NET_COMMAND_33:
                    BeaconManager.Delete(Session.GPacket.Location.A, Session.GPacket.Location.B);
                    break;

                case NET_COMMAND_34:
                    BeaconManager.Set_Text((wchar_t const *)Session.GPacket.Raw.Data, Session.GPacket.Raw.A,
                        Session.GPacket.Raw.B, false);
                    break;

                case NET_COMMAND_10: {
                    for (int index = 0; index < Ipx.Num_Connections(); index++) {
                        int id = Ipx.Connection_ID(index);
                        if (Session.GAddress == *Ipx.Connection_Address(id)) {
                            Destroy_Connection(id, 0);
                        }
                    }
                    break;
                }

                case NET_MESSAGE:
                    if (Session.Flag2373 && Session.GPacket.Message.NameCRC != Compute_Name_CRC(Session.Name2376)) {
                        break;
                    }
                    if (!Is_Recipient(Session.GPacket.Message.Recipients)) {
                        break;
                    }
                    Session.Messages.Add_Message(Narrow_To_Wide(Session.GPacket.Name), Session.GPacket.Message.ID,
                        Session.GPacket.Message.Text, Session.Color_Index_To_Scheme(Session.GPacket.Message.ID), TextPrintType(0x4046),
                        Rule->MessageDelay * 900.0, false);
                    VocClass::PlayGlobal(Rule->IncomingMessage, 1.0f, 0x2000, NULL);
                    Map.Flag_To_Redraw(GS_REDRAW_ALL);
                    wcscpy(Session.LastMessage, Session.GPacket.Message.Text);
                    break;

                case NET_COMMAND_29:
                    if (Session.Flag2373 && Session.GPacket.Signal.NameCRC != Compute_Name_CRC(Session.Name2376)) {
                        break;
                    }
                    if (!Is_Recipient(Session.GPacket.Signal.Recipients)) {
                        break;
                    }
                    if ((Session.Flag1E86 && Session.Type == GAME_IPX) || (Session.Flag1E87 && Session.Type == GAME_INTERNET)) {
                        Play_Taunt(Session.GPacket.Signal.Value);
                    }
                    break;

                case NET_COMMAND_15: {
                    for (int index = 0; index < Session.Players.ActiveCount; index++) {
                        if (Session.Players[index]->Address == Session.GAddress) {
                            Progress.Set_Progress_Percent(index, Session.GPacket.ID);
                            break;
                        }
                    }
                    break;
                }

                case NET_COMMAND_16:
                case NET_COMMAND_19:
                    break;

                default:
                    Process_Global_Packet(&Session.GPacket, &Session.GAddress);
                    break;
            }
        }
        Windows_Message_Handler();
        Ipx.Service();
    }
}

SourceType Source_From_Name(char const * name)
{
    if (name != NULL) {
        for (SourceType source = SOURCE_FIRST; source < SOURCE_COUNT; source = SourceType(source + 1)) {
            if (stricmp(SourceName[source], name) == 0) {
                return source;
            }
        }
    }
    return SOURCE_NONE;
}

char const * Name_From_Source(SourceType source)
{
    if ((unsigned)source < SOURCE_COUNT) {
        return SourceName[source];
    }
    return "None";
}

TheaterType Theater_From_Name(char const * name)
{
    for (TheaterType theater = THEATER_FIRST; theater < THEATER_COUNT; theater = TheaterType(theater + 1)) {
        if (stricmp(name, Theaters[theater].Name) == 0) {
            return theater;
        }
    }
    return THEATER_NONE;
}

FacingType KN_To_Facing(int input)
{
    input &= ~(KN_ALT_BIT | KN_SHIFT_BIT | KN_CTRL_BIT);
    switch (input) {
        case KN_LEFT:
            return FACING_W;

        case KN_RIGHT:
            return FACING_E;

        case KN_UP:
            return FACING_N;

        case KN_DOWN:
            return FACING_S;

        case KN_HOME:
            return FACING_NW;

        case KN_PGUP:
            return FACING_NE;

        case KN_END:
            return FACING_SW;

        case KN_PGDN:
            return FACING_SE;
    }
    return FACING_NONE;
}

void Unselect_All()                 // 0x482960 (Westwood RA1 conquer.cpp / m85 conquer.h name)
{
    while (CurrentObject.ActiveCount) {
        CurrentObject[0]->Remove_This();
    }
    Set_Last_Command(0);
    BeaconManager.Unselect_All();
}

TechnoTypeClass const * Fetch_Techno_Type(RTTIType type, int id)   // const result: the m85 / claimed callers' decoration (exec2)
{
    switch (type) {
        case RTTI_UNIT:
        case RTTI_UNITTYPE:
            return UnitTypes[id];

        case RTTI_BUILDING:
        case RTTI_BUILDINGTYPE:
            return BuildingTypes[id];

        case RTTI_INFANTRY:
        case RTTI_INFANTRYTYPE:
            return InfantryTypes[id];

        case RTTI_AIRCRAFT:
        case RTTI_AIRCRAFTTYPE:
            return AircraftTypes[id];
    }
    return NULL;
}

typedef bool (__stdcall * GetDiskFreeSpaceExType)(char const * dir, ULARGE_INTEGER * avail,
    ULARGE_INTEGER * total, ULARGE_INTEGER * free);

unsigned Disk_Space_Available()
{
    DebugString("Checking available disk space\n");

    HMODULE kernel = GetModuleHandleA("KERNEL32.DLL");
    if (kernel != NULL) {
        GetDiskFreeSpaceExType get_free = (GetDiskFreeSpaceExType)GetProcAddress(kernel, "GetDiskFreeSpaceExA");
        if (get_free != NULL) {
            DebugString("Using GetDiskFreeSpaceEx\n");
            ULARGE_INTEGER avail;
            ULARGE_INTEGER total;
            ULARGE_INTEGER free;
            if (!get_free(NULL, &avail, &total, &free)) {
                DebugString("GetDiskFreeSpaceEx failed with error code %d - %s\n", GetLastError(), NULL);
            } else {
                unsigned kbytes = (unsigned)(((int)avail.HighPart * 4294967296.0 + (int)avail.LowPart) / 1024.0);
                DebugString("Free disk space is %d Mb\n", kbytes >> 10);
                return kbytes;
            }
        } else {
            DebugString("GetProcAddress failed with error code %d - %s\n", GetLastError(), NULL);
        }
    } else {
        DebugString("Failed to get module handle for KERNEL32.DLL\n");
    }

    DWORD sectors_per_cluster;
    DWORD bytes_per_sector;
    DWORD free_clusters;
    DWORD total_clusters;
    if (GetDiskFreeSpaceA(NULL, &sectors_per_cluster, &bytes_per_sector, &free_clusters, &total_clusters)) {
        unsigned kbytes = ((sectors_per_cluster * bytes_per_sector) >> 10) * free_clusters;
        DebugString("Free disk space is %d Mb\n", kbytes >> 10);
        return kbytes;
    }
    return 0;
}

CrateType Crate_From_Name(char const * name)
{
    if (name != NULL) {
        for (CrateType crate = CRATE_MONEY; crate < CRATE_COUNT; crate = CrateType(crate + 1)) {
            if (stricmp(name, CrateNames[crate]) == 0) {
                return crate;
            }
        }
    }
    return CRATE_MONEY;
}

int Owner_From_Name(char const * text)
{
    int ownable = 0;
    HousesType house = HouseTypeClass::From_Name(text);
    if (house != HOUSE_NONE) {
        ownable |= (1 << house);
    }
    return ownable;
}

// 0x482ba0: empty in this build (called with a shake count).
void Shake_The_Screen(int shakes)
{
}

void List_Copy(CellStruct const * source, int len, CellStruct * dest)
{
    if (source == NULL || dest == NULL) {
        return;
    }
    while (len > 0) {
        *dest = *source;
        if (dest->X == 0x7FFF && dest->Y == 0x7FFF) {
            return;
        }
        dest++;
        source++;
        len--;
    }
    *(dest - 1) = CellStruct(0x7FFF, 0x7FFF);
}

VQType VQ_From_Name(char const * name)   // level-2 1.001: names5 2026-12-01: one decoration with the m85 conquer.h callers (ccini, intro, rules; was Name_Index_482C00)
{
    if (name != NULL && stricmp("<none>", name) != 0) {
        for (int index = 0; index < Movies.ActiveCount; index++) {
            if (stricmp(name, Movies[index]) == 0) {
                return VQType(index);
            }
        }
    }
    return VQ_NONE;
}

LandType Land_From_Name(char const * name)
{
    if (stricmp("<none>", name) != 0 && name != NULL) {
        for (LandType land = LAND_FIRST; land < LAND_COUNT; land = LandType(land + 1)) {
            if (stricmp(LandNames[land], name) == 0) {
                return land;
            }
        }
    }
    return LAND_NONE;
}

char const * Name_From_Land(LandType land)
{
    if ((unsigned)land < LAND_COUNT) {
        return LandNames[land];
    }
    return "<none>";
}

SpeedType Speed_From_Name(char const * name)
{
    if (name != NULL) {
        for (SpeedType speed = SPEED_FIRST; speed < SPEED_COUNT; speed = SpeedType(speed + 1)) {
            if (stricmp(SpeedNames[speed], name) == 0) {
                return speed;
            }
        }
    }
    return SPEED_NONE;
}

char const * Name_From_Speed(SpeedType speed)
{
    if ((unsigned)speed < SPEED_COUNT) {
        return SpeedNames[speed];
    }
    return "<none>";
}

LayerType Layer_From_Name(char const * name)
{
    if (name != NULL) {
        for (LayerType layer = LAYER_FIRST; layer < LAYER_COUNT; layer = LayerType(layer + 1)) {
            if (stricmp(LayerNames[layer], name) == 0) {
                return layer;
            }
        }
    }
    return LAYER_NONE;
}

char const * Name_From_Layer(LayerType layer)
{
    if ((unsigned)layer < LAYER_COUNT) {
        return LayerNames[layer];
    }
    return "<none>";
}

void Write_MPStats()
{
    if (Session.Type == GAME_INTERNET) {
        FILE * fp = fopen("mpstats.txt", "wt");
        if (fp != NULL) {
            fprintf(fp, "Frames: %d\n", Frame);
            fprintf(fp, "Average FPS: %d\n", Average_FPS());
            fprintf(fp, "Max MaxAhead: %d\n", Session.MaxMaxAhead);
            fprintf(fp, "Latency setting: %d\n", Session.Latency);
            fprintf(fp, "Game speed setting: %d\n", Options.GameSpeed);

            if (PacketTransport != NULL) {
                for (int index = 0; index < PacketTransport->Get_Num_Local_Addresses(); index++) {
                    unsigned char * address = PacketTransport->Get_Local_Address(index);
                    if (address != NULL) {
                        unsigned long ip = *(unsigned long *)address;
                        fprintf(fp, "Local address: %d.%d.%d.%d\n", ip & 0xFF, (ip >> 8) & 0xFF,
                            (ip >> 16) & 0xFF, ip >> 24);
                    }
                }
            }

            for (int player = 0; player < 8; player++) {
                NetStatsType & stats = Session.NetStats[player];
                if (stats.Name[0] != '\0') {
                    NetNumType net;
                    NetNodeType node;
                    stats.Address.Get_Address(net, node);
                    fprintf(fp, "\nName: %s\n", stats.Name);
                    fprintf(fp, "Address: %d.%d.%d.%d\n", node[0], node[1], node[2], node[3]);
                    fprintf(fp, "Max avg round trip: %d\n", stats.MaxAvgRoundTrip);
                    fprintf(fp, "Max round trip: %d\n", stats.MaxRoundTrip);
                    fprintf(fp, "Resends: %d\n", stats.Resends);
                    fprintf(fp, "Frame sync stalls: %d\n", stats.FrameSyncStalls);
                    fprintf(fp, "Command cound stalls: %d\n", stats.CommandCountStalls);
                    fprintf(fp, "Lost: %d\n", stats.Lost);
                    fprintf(fp, "Percent lost: %d\n", stats.PercentLost);
                }
            }
            fclose(fp);
        }
    }
}
