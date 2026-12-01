// C:\RA2\CampScor.cpp (level-2 reconstruction of GAME.EXE 1.001)
// Campaign score screens. Class names come from RTTI (.?AVCampaignScoreClass@@ vtable 0x788724,
// .?AVCampaignEndScoreClass@@ vtable 0x788730); all other names are provisional.
#include "GAMECONST.H"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "RECT.H"
#include "VECTOR.H"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
void DebugString(char const * format, ...);        // 0x4068f0 (empty in this build)

// Per-house build counters (four at HouseClass+0x54a0); see MPScore.cpp.
class CounterClass : public VectorClass<int> {
public:
    int Total() const;                      // 0x491b70
};

// RTTI .?AVHouseTypeClass@@. Only the field used here.
class HouseTypeClass {
public:
    char Unknown0[0x1a6];
    bool IsMultiplayPassive;                // +0x1a6
};

// RTTI .?AVHouseClass@@. Only the fields used here (same as MPScore.cpp).
class HouseClass {
public:
    char Unknown0[0x34];
    HouseTypeClass * Class;                 // +0x34
    char Unknown38[0x13d - 0x38];
    bool IsDefeated;                        // +0x13d
    char Unknown13E[0x5310 - 0x13e];
    int UnitsKilled[20];                    // +0x5310
    int UnitsLost;                          // +0x5360
    int BuildingsKilled[20];                // +0x5364
    int BuildingsLost;                      // +0x53b4
    char Unknown53B8[0x5418 - 0x53b8];
    int Points;                             // +0x5418
    char Unknown541C[0x5460 - 0x541c];
    CounterClass Trackers5460[4];       // +0x5460..+0x5490, meaning unknown (summed into the score line)
    CounterClass AircraftTotals;        // +0x54a0
    CounterClass InfantryTotals;        // +0x54b0
    CounterClass UnitTotals;            // +0x54c0
    CounterClass BuildingTotals;        // +0x54d0
    char Unknown54E0[0x15f16 - 0x54e0];
    wchar_t IniName[21];                    // +0x15f16
    int ColorSchemeIndex;                   // +0x15f40
};
extern DynamicVectorClass<HouseClass *> Houses;   // 0xa1a5c8

// One score line, 0x70 bytes (same record as MPScore.cpp).
struct MPlayerScoreType {   // RTTI name (GAME.EXE .?AV?$DynamicVectorClass@PAUMPlayerScoreType@@@@); exec2: was MPScoreRecord
    wchar_t Name[20];                       // +0x00
    int Scheme;                             // +0x28
    int Wins;                               // +0x2c
    int Lost;                               // +0x30
    int Unknown34[3];
    int Kills;                              // +0x40
    int Unknown44[3];
    int Built;                              // +0x50
    int Unknown54[3];
    int Score;                              // +0x60
    int Unknown64[3];
};

// Defined in MPScore.cpp (0xa27534..0xa278bc); this TU fills the same records.
struct MPScoreData {
    MPlayerScoreType Records[8];               // 0xa27534
    int GameNumber;                         // 0xa278b4
    int PlayerCount;                        // 0xa278b8
    int WinnerIndex;                        // 0xa278bc
};
// ScoreData is Session.Score (member, see SessionClass below): level-2 1.001: the score table is SessionClass::Score..Winner (Session+0x1F6C = 0xa27534; m85 session.h Score[8], GamesPlayed, NumScores, Winner; offsetof probe, fieldtwin1), not a separate ScoreData object

// Colour schemes (see MPScore.cpp).
class RGBClass { public:   // m85 rgb.h class
    unsigned char Red;
    unsigned char Green;
    unsigned char Blue;
};
class HSVClass {
public:
    operator RGBClass () const;             // 0x4fe550 (m85 hsv.h)
    unsigned char Hue;
    unsigned char Saturation;
    unsigned char Value;
};
class ColorScheme {
public:
    char Unknown0[0x308];
    HSVClass BaseColor;                     // +0x308
};
extern DynamicVectorClass<ColorScheme *> ColorSchemes;   // 0xa9ea00

// Network types (see NetDlg.CPP).
#pragma pack(push, 1)
class IPXAddressClass {
private:
    unsigned char NetworkNumber[4];
    unsigned char NodeAddress[6];
};

struct NodeNameType {
    wchar_t Name[20];               // +0x00
    IPXAddressClass Address;        // +0x28
};

// Global (session) packet, 0x1c7 bytes. Only the fields used here.
struct GlobalPacketType {
    int Command;                    // +0x00
    char Name[20];                  // +0x04 (narrow player name; size assumed)
    unsigned char Data[0x1c7 - 0x18];
};
#pragma pack(pop)

// RTTI .?AVIPXManagerClass@@ (vtable 0x78f6d4); only the non-virtual methods used here.
class IPXManagerClass {
public:
    int Send_Global_Message(void * buf, int buflen, int ack_req, IPXAddressClass * address);           // 0x524560
    int Get_Global_Message(void * buf, int * buflen, IPXAddressClass * address, unsigned short * product_id);  // 0x5245e0
    virtual int Service();                                                                              // 0x524890 (virtual: m85 ipxmgr.h)
};
extern IPXManagerClass Ipx;                     // 0xa285c8

class SessionClass {
public:
    int Type;                               // +0x00: 3 = LAN?, 4 = internet game, 5 = skirmish (provisional)
char Unknown_0004[0xa6]; wchar_t ScenarioName[64]; char Unknown_012A[0x1f6c - 0x12a]; MPScoreData Score; char Unknown_22F8[0x239e - 0x22f8]; GlobalPacketType GPacket; char Unknown_239E[0x1ca - sizeof(GlobalPacketType)]; int GPacketLength; IPXAddressClass GAddress; unsigned short GProductID; char Unknown_2578[0x268]; DynamicVectorClass<NodeNameType *> Players; }; // level-2 1.001 (link7): members, not separate globals
extern SessionClass Session;                // 0xa255c8
// SessionScenarioName is Session.ScenarioName (member, see SessionClass above) 0xa25672 (Session + 0xaa, meaning provisional)
// SessionGPacket is Session.GPacket (member, see SessionClass above) 0xa27966 (Session + 0x239e)
// SessionGPacketLength is Session.GPacketLength (member, see SessionClass above) 0xa27b30 (Session + 0x2568)
// SessionGAddress is Session.GAddress (member, see SessionClass above) 0xa27b34 (Session + 0x256c)
// SessionGProductID is Session.GProductID (member, see SessionClass above) 0xa27b3e (Session + 0x2576)
// SessionPlayers is Session.Players (member, see SessionClass above) 0xa27da8 (Session + 0x27e0)

char * Wide_To_Narrow(wchar_t const * string);   // 0x6eedc0, rotating 8 x 1024-byte buffers
void Windows_Message_Handler();                           // 0x5b29f0 (provisional)
bool Process_Global_Packet(GlobalPacketType * packet, IPXAddressClass * address);   // 0x5bb2a0 (provisional)

namespace OwnerDraw { HWND Begin_Dialog(int resource_id, DLGPROC proc, LPARAM param); }   // 0x5f72d0
namespace OwnerDraw { void Display_Dialog(HWND dialog); }              // 0x5f7480
namespace OwnerDraw { void End_Dialog(HWND dialog); }               // 0x5f73a0
namespace OwnerDraw { BOOL Default_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam); }  // 0x5f77c0
void Dialog_On_WM_PAINT(HWND dialog);              // 0x5f6b50 (provisional, WM_PAINT)
void Slide_Pending_Dialog(HWND dialog);              // 0x5de390 (provisional, WM_PAINT)
namespace OwnerDraw { int __stdcall Set_Paint_Disabled(HWND dialog, long disabled); }   // 0x5e5050

class ScenarioClass {
public:
    char Unknown0[0x2239];
    bool Field2239;                         // +0x2239, meaning unknown
};
extern ScenarioClass * Scen;                // 0xa255c0

int Dialog_Box(int resource_id, DLGPROC proc, bool flag = false);   // 0x5e2e40 (m85 ownrdraw.h)
void Load_MP_Score_Art(int flag);           // 0x6e7a20 (m85 name)
void Free_MP_Score_Art();                   // 0x6e7aa0 (m85 name)
void Load_Score_Art(int flag);              // 0x6e7700 (m85 name)
void __cdecl Free_Score_Art();              // 0x6e7740 (m85 name; __cdecl)
class Surface; void Darken_Surface(Surface * surface, bool flag);            // 0x514f50 (m85 init.cpp)
bool Net_Service_Callback();                         // 0x5b6ef0, session type 3 (provisional)
bool WOL_Wait_Callback();                         // 0x732a40, session type 4 (provisional)
void Call_Back();                         // 0x4821e0 (provisional)

class CampaignScoreClass {
public:
    CampaignScoreClass();
    virtual ~CampaignScoreClass();
    virtual void Presentation(DynamicVectorClass<MPlayerScoreType *> records, int time, bool ishost, int difficulty, wchar_t const * name);

    static void Format_Time(wchar_t * buffer, int seconds);
    static void Set_Dialog_Number(HWND dialog, int id, int value);
    void Compute_Scores();
    static void Sort_Scores();
    static int __cdecl Score_Compare(void const * a, void const * b);
    static void Clear_Flags(int count);     // all flags set, then the first count cleared
    static bool All_Flags_Set();
    static BOOL CALLBACK Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam);
    static void Set_Flag(int index, bool value);
    static bool Get_Flag(int index);
    static bool Func_66670();               // no caller found in this TU; meaning unknown

    int Field4;
};

class CampaignEndScoreClass {
public:
    CampaignEndScoreClass();
    virtual ~CampaignEndScoreClass();
    virtual void Presentation(DynamicVectorClass<MPlayerScoreType *> records, int time, int difficulty, int campaign, wchar_t const * name);

    static void Set_Dialog_Number(HWND dialog, int id, int value);
    static void Format_Time(wchar_t * buffer, int seconds);
    static void Sort_Scores();
    static BOOL CALLBACK Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam);
};

// Network campaign score screen (dialog 0xbc6): every human player confirms with OK; the host
// sends PACKET_CAMPAIGN_CONTINUE once all are ready. CampaignEndScoreClass shows the final
// campaign result (dialog 0xbc7).

// ---- end of local declarations ----

#define WM_SET_COLOR            (WM_USER + 0x98)
#define WM_SET_TEXT_WIDE        (WM_USER + 0xB2)
#define WM_CAMPAIGN_HIDE        (WM_USER + 0xED)
#define MAX_SCORE_PLAYERS       8

#define IDD_CAMPAIGN_SCORE      0xbc6
#define IDD_CAMPAIGN_END_SCORE  0xbc7
#define IDC_CAMPAIGN_CANCEL     0x5c0
#define IDC_CAMPAIGN_OK         0x6d1
#define IDC_CAMPAIGN_TIME       0x3ea
#define IDC_CAMPAIGN_SCENARIO   0x71b
#define IDC_CAMPAIGN_DIFFICULTY 0x732
#define IDC_CAMPAIGN_NAME       0x733
#define IDC_CAMPAIGN_LABEL      0x735
#define IDC_END_MOVIE           0x72b
#define IDC_END_SECOND_SCORE    0x738
#define IDC_END_SECOND_NAME     0x739
#define IDC_END_FIRST_NAME      0x73a
#define IDC_END_FIRST_SCORE     0x73b
#define WM_DIALOG_INIT          (WM_USER + 0x97)

enum {
    PACKET_CAMPAIGN_READY = 0x23,
    PACKET_CAMPAIGN_ABORT = 0x24,
    PACKET_CAMPAIGN_WAITING = 0x25,
    PACKET_CAMPAIGN_CONTINUE = 0x26
};
#define CAMPAIGN_PRODUCT_ID     0xaa03

static RectangleStruct ScoreRect(0, 0, 0, 0);       // 0x838780

MPlayerScoreType * CampaignSortedScores[MAX_SCORE_PLAYERS];   // 0x838790
int CampaignTime;                                   // 0x838850, game time in frames
int CampaignDifficulty = -1;                        // 0x7bc418

// Name, kills, lost, built, score and status controls of each line (0x7bc41c).
int CampaignControls[MAX_SCORE_PLAYERS][6] = {
    {0x411, 0x419, 0x6a3, 0x6a5, 0x6a6, 0x70a},
    {0x412, 0x41a, 0x6a4, 0x6a7, 0x6a8, 0x70b},
    {0x413, 0x41b, 0x6a9, 0x6aa, 0x6ab, 0x70c},
    {0x414, 0x41c, 0x6ac, 0x6ad, 0x6ae, 0x70d},
    {0x415, 0x41d, 0x6af, 0x6b0, 0x6b1, 0x70e},
    {0x416, 0x41e, 0x6b2, 0x6b3, 0x6b4, 0x70f},
    {0x417, 0x41f, 0x6b5, 0x6b6, 0x6b7, 0x710},
    {0x418, 0x420, 0x6b8, 0x6b9, 0x6ba, 0x711},
};

bool CampaignFlags[MAX_SCORE_PLAYERS];              // 0x838810, true = player ready (or computer)
bool CampaignScoreDone;                             // 0x83884c, true when the campaign goes on; level-2 1.001: m85 campscor.h name, one definition (datatwin1)
int CampaignRecordCount;                            // 0x838854
bool CampaignIsReady;                               // 0x838858
wchar_t CampaignName[64];                           // 0x83885c (size unknown)

MPlayerScoreType * EndSortedScores[MAX_SCORE_PLAYERS]; // 0x8387f0
int EndScoreCount;                                  // 0x838830
int EndDifficulty;                                  // 0x838818
int EndTime;                                        // 0x8387e4, game time in frames
int EndCampaignNumber;                              // 0x8387d0, shown with GUI:CampaignLabel
wchar_t EndName[34];                                // 0x83889c (size: the next separate retail object, ANGLE_90, starts at 0x8388e0; was 64, linkdefs1)

// 0x465820
CampaignScoreClass::CampaignScoreClass()
{
    Field4 = 0;
    CampaignTime = 0;
    CampaignDifficulty = -1;
}

// 0x465840
CampaignScoreClass::~CampaignScoreClass()
{
}

// 0x465850; the original __LINE__ of the Fetch_String call is 100.
void CampaignScoreClass::Format_Time(wchar_t * buffer, int seconds)
{
    if (buffer != NULL) {
        if (seconds / 3600 > 99) {
            seconds = 99 * 3600 + 59 * 60 + 59;
        }
        int hours = seconds / 3600;
        seconds -= hours * 3600;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
#line 100 "C:\\RA2\\CampScor.cpp"
        swprintf(buffer, StringTable::LoadString("TXT_TIME_FORMAT_HOURS", NULL, __FILE__, __LINE__), hours, minutes, seconds);
    }
}

// 0x4658f0
void CampaignScoreClass::Set_Dialog_Number(HWND dialog, int id, int value)
{
    wchar_t buffer[32];
    swprintf(buffer, L"%d", value);
    HWND item = GetDlgItem(dialog, id);
    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
}

// 0x465940
void CampaignScoreClass::Compute_Scores()
{
    Session.Score.PlayerCount = 0;
    int count = Houses.ActiveCount;
    for (int index = 0; index < count; index++) {
        HouseClass * house = Houses[index];
        if (house == NULL || house->Class->IsMultiplayPassive == true) continue;

        int player = Session.Score.PlayerCount++;
        Session.Score.Records[player].Wins = 0;
        wcscpy(Session.Score.Records[player].Name, house->IniName);
        Session.Score.Records[player].Lost = 0;
        Session.Score.Records[player].Kills = 0;
        Session.Score.Records[player].Built = 0;
        Session.Score.Records[player].Score = 0;
        Session.Score.Records[player].Scheme = house->ColorSchemeIndex;
        if (!house->IsDefeated) {
            Session.Score.Records[player].Wins += 1;
            Session.Score.WinnerIndex = player;
        }

        int kills = 0;
        int i;
        for (i = 0; i < 20; i++) {
            kills += house->UnitsKilled[i];
        }
        for (i = 0; i < count; i++) {
            kills += house->BuildingsKilled[i];
        }
        Session.Score.Records[player].Kills = kills;
        Session.Score.Records[player].Lost = house->UnitsLost + house->BuildingsLost;
        int total = house->Trackers5460[0].Total();
        total += house->Trackers5460[1].Total();
        total += house->Trackers5460[2].Total();
        total += house->Trackers5460[3].Total();
        Session.Score.Records[player].Built = house->UnitsLost + house->BuildingsLost + total;
        if (house->Points > 0) {
            Session.Score.Records[player].Score += house->Points;
        }
        DebugString("%s: %s\n Scheme: %d\n Lost = %d\n Kills = %d\n Built = %d\n Score = %d\n",
            Session.Score.Records[player].Name, Session.Score.Records[player].Wins > 0 ? "Winner" : "Loser",
            Session.Score.Records[player].Scheme, Session.Score.Records[player].Lost, Session.Score.Records[player].Kills,
            Session.Score.Records[player].Built, Session.Score.Records[player].Score);
    }
}

// 0x465b10
void CampaignScoreClass::Sort_Scores()
{
    int count = Session.Score.PlayerCount;
    for (int index = 0; index < count; index++) {
        CampaignSortedScores[index] = &Session.Score.Records[index];
    }
    if (count > 1) {
        qsort(CampaignSortedScores, count, sizeof(CampaignSortedScores[0]), Score_Compare);
    }
}

// 0x465b50: highest score first.
int __cdecl CampaignScoreClass::Score_Compare(void const * a, void const * b)
{
    MPlayerScoreType * record1 = *(MPlayerScoreType **)a;
    MPlayerScoreType * record2 = *(MPlayerScoreType **)b;
    if (record1->Score == record2->Score) return 0;
    return (record1->Score > record2->Score) ? -1 : 1;
}

// 0x465b80
void CampaignScoreClass::Clear_Flags(int count)
{
    memset(CampaignFlags, 1, sizeof(CampaignFlags));
    if (count > 0) {
        memset(CampaignFlags, 0, count);
    }
}

// 0x465bb0
bool CampaignScoreClass::All_Flags_Set()
{
    int index;
    for (index = 0; index < 8; index++) {
        if (!CampaignFlags[index]) break;
    }
    return index == 8;
}

// 0x465bd0
void CampaignScoreClass::Set_Flag(int index, bool value)
{
    CampaignFlags[index] = value;
}

// 0x465be0
bool CampaignScoreClass::Get_Flag(int index)
{
    return CampaignFlags[index];
}

// Sends a campaign score packet from the local player to all other players (always inlined).
static inline void Send_Campaign_Packet(int command)
{
    GlobalPacketType packet;
    memset(&packet, 0, sizeof(packet));
    packet.Command = command;
    strcpy(packet.Name, Wide_To_Narrow(Session.Players[0]->Name));
    for (int index = 1; index < Session.Players.ActiveCount; index++) {
        Ipx.Send_Global_Message(&packet, sizeof(packet), 1, &Session.Players[index]->Address);
        Ipx.Service();
    }
}

// 0x465bf0. The status texts are block-local variables and count is declared before waiting;
// a function-level text variable or the other order permutes the spill slots.
BOOL CALLBACK CampaignScoreClass::Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) return result;

    int * retval = (int *)GetWindowLongA(dialog, DWL_USER);
    HWND item;
    wchar_t const * text;
    switch (message) {
        case WM_INITDIALOG:
        {
            wchar_t buffer[32];

            item = GetDlgItem(dialog, IDC_CAMPAIGN_SCENARIO);

            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)Session.ScenarioName);
#line 281 "C:\\RA2\\CampScor.cpp"
            swprintf(buffer, L"%s: ", StringTable::LoadString("GUI:Difficulty", NULL, __FILE__, __LINE__));
            if (CampaignDifficulty == 0) {
#line 283 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_EASY", NULL, __FILE__, __LINE__));
            } else if (CampaignDifficulty == 1) {
#line 285 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_MEDIUM", NULL, __FILE__, __LINE__));
            } else if (CampaignDifficulty == 2) {
#line 287 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_BRUTAL", NULL, __FILE__, __LINE__));
            }
            item = GetDlgItem(dialog, IDC_CAMPAIGN_DIFFICULTY);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
            item = GetDlgItem(dialog, IDC_CAMPAIGN_NAME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)CampaignName);
            Format_Time(buffer, CampaignTime / 60);
            item = GetDlgItem(dialog, IDC_CAMPAIGN_TIME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);

            Clear_Flags(0);
            for (int index = 0; index < Session.Score.PlayerCount; index++) {
#line 303 "C:\\RA2\\CampScor.cpp"
                if (wcscmp(CampaignSortedScores[index]->Name, StringTable::LoadString("TXT_COMPUTER", NULL, __FILE__, __LINE__)) != 0) {
                    Set_Flag(index, false);
                }
                ColorScheme * scheme = ColorSchemes[CampaignSortedScores[index]->Scheme];
                RGBClass rgb = scheme->BaseColor;
                COLORREF color = RGB(rgb.Red, rgb.Green, rgb.Blue);

                int id = CampaignControls[index][0];
                wchar_t const * name = CampaignSortedScores[index]->Name;
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)name);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][1];
                Set_Dialog_Number(dialog, id, CampaignSortedScores[index]->Kills);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][2];
                Set_Dialog_Number(dialog, id, CampaignSortedScores[index]->Lost);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][3];
                Set_Dialog_Number(dialog, id, CampaignSortedScores[index]->Built);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][4];
                Set_Dialog_Number(dialog, id, CampaignSortedScores[index]->Score);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                int count = Session.Players.ActiveCount;
                bool waiting = false;
                for (int player = 0; player < count; player++) {
                    if (wcscmp(Session.Players[player]->Name, CampaignSortedScores[index]->Name) == 0) {
                        waiting = true;
                        break;
                    }
                }
                id = CampaignControls[index][5];
                if (waiting) {
#line 363 "C:\\RA2\\CampScor.cpp"
                    wchar_t const * text = StringTable::LoadString("TXT_WAITING", NULL, __FILE__, __LINE__);
                    item = GetDlgItem(dialog, id);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                } else if (!Get_Flag(index)) {
#line 366 "C:\\RA2\\CampScor.cpp"
                    wchar_t const * text = StringTable::LoadString("TXT_ABORTED", NULL, __FILE__, __LINE__);
                    item = GetDlgItem(dialog, id);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                    EnableWindow(GetDlgItem(dialog, IDC_CAMPAIGN_OK), FALSE);
                }
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);
            }
            CampaignIsReady = false;
            return FALSE;
        }

        case WM_PAINT:
            Dialog_On_WM_PAINT(dialog);
            Slide_Pending_Dialog(dialog);
            return FALSE;

        case WM_COMMAND:
            switch (LOWORD(wparam)) {
                case IDC_CAMPAIGN_CANCEL:
                    *retval = 2;
                    CampaignScoreDone = false;
                    if (Session.Type == 3 || Session.Type == 4) {
                        Send_Campaign_Packet(PACKET_CAMPAIGN_ABORT);
                    }
                    return TRUE;

                case IDC_CAMPAIGN_OK:
                    if (!CampaignIsReady) {
                        if (Session.Type == 3 || Session.Type == 4) {
                            Send_Campaign_Packet(PACKET_CAMPAIGN_READY);
                        }
                        for (int index = 0; index < Session.Score.PlayerCount; index++) {
                            int id = CampaignControls[index][5];
                            if (wcscmp(Session.Players[0]->Name, CampaignSortedScores[index]->Name) == 0) {
#line 411 "C:\\RA2\\CampScor.cpp"
                                wchar_t const * text = StringTable::LoadString("TXT_READY", NULL, __FILE__, __LINE__);
                                item = GetDlgItem(dialog, id);
                                SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                                break;
                            }
                        }
#line 415 "C:\\RA2\\CampScor.cpp"
                        wchar_t const * text = StringTable::LoadString("GUI:Cancel", NULL, __FILE__, __LINE__);
                        item = GetDlgItem(dialog, IDC_CAMPAIGN_OK);
                        SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                        EnableWindow(GetDlgItem(dialog, IDC_CAMPAIGN_CANCEL), FALSE);
                        *retval = 1;
                        CampaignIsReady = true;
                        InvalidateRect(dialog, NULL, FALSE);
                        return FALSE;
                    } else {
                        if (Session.Type == 3 || Session.Type == 4) {
                            Send_Campaign_Packet(PACKET_CAMPAIGN_WAITING);
                        }
                        for (int index = 0; index < Session.Score.PlayerCount; index++) {
                            int id = CampaignControls[index][5];
                            if (wcscmp(Session.Players[0]->Name, CampaignSortedScores[index]->Name) == 0) {
#line 430 "C:\\RA2\\CampScor.cpp"
                                wchar_t const * text = StringTable::LoadString("TXT_WAITING", NULL, __FILE__, __LINE__);
                                item = GetDlgItem(dialog, id);
                                SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                                break;
                            }
                        }
#line 435 "C:\\RA2\\CampScor.cpp"
                        wchar_t const * text = StringTable::LoadString("GUI:Continue", NULL, __FILE__, __LINE__);
                        item = GetDlgItem(dialog, IDC_CAMPAIGN_OK);
                        SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
                        EnableWindow(GetDlgItem(dialog, IDC_CAMPAIGN_CANCEL), TRUE);
                        *retval = 1;
                        CampaignIsReady = false;
                        InvalidateRect(dialog, NULL, FALSE);
                        return FALSE;
                    }
            }
            break;

        case WM_CAMPAIGN_HIDE:
            Darken_Surface(NULL, true);
            OwnerDraw::Set_Paint_Disabled(dialog, 1);
            ShowWindow(dialog, SW_HIDE);
            break;
    }
    return FALSE;
}
// 0x466670
bool CampaignScoreClass::Func_66670()
{
    if (Session.Type == 3) return Net_Service_Callback();
    if (Session.Type == 4) return WOL_Wait_Callback();
    Call_Back();
    return false;
}

// level-2 1.001: the Set_Text helper follows gibbo101/ra2-decomp src/campscor.cpp _Set_Text
// @94adbad041a96d176a6e5758da3916aa9b60980a (GPL-3.0-or-later, YR 1.001). Writing the three
// GetDlgItem/SendMessageA pairs through this inline (instead of flat) gives 1.001's register choice
// for the GetDlgItem/EnableWindow import pointers in the PACKET_CAMPAIGN_ABORT branch (edi/esi).
static inline void Set_Text(HWND dialog, int id, wchar_t const * text)
{
    HWND item = GetDlgItem(dialog, id);
    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)text);
}

// 0x4666a0
void CampaignScoreClass::Presentation(DynamicVectorClass<MPlayerScoreType *> records, int time, bool ishost, int difficulty, wchar_t const * name)
{
    CampaignRecordCount = records.ActiveCount;
    CampaignTime = time;
    CampaignDifficulty = difficulty;
    wcscpy(CampaignName, name);
    Clear_Flags(MAX_SCORE_PLAYERS);
    for (int index = 0; index < CampaignRecordCount; index++) {
        CampaignSortedScores[index] = records[index];
    }
    Compute_Scores();
    Sort_Scores();
    Load_Score_Art(!Scen->Field2239);
    Darken_Surface(NULL, true);

    HWND dialog = OwnerDraw::Begin_Dialog(IDD_CAMPAIGN_SCORE, Dialog_Proc, 0);
    int result = 0;
    if (dialog != NULL) {
        SetWindowLongA(dialog, DWL_USER, (LONG)&result);
        OwnerDraw::Display_Dialog(dialog);
        while (result == 0 || result == 1) {
            Windows_Message_Handler();
            if (result == 1) {
                int index;
                for (index = 0; index < Session.Score.PlayerCount; index++) {
                    if (wcscmp(Session.Players[0]->Name, CampaignSortedScores[index]->Name) == 0) break;
                }
                if (CampaignIsReady) {
                    Set_Flag(index, true);
                } else {
                    Set_Flag(index, false);
                }
                if (All_Flags_Set() && ishost) {
                    CampaignScoreDone = true;
                    Send_Campaign_Packet(PACKET_CAMPAIGN_CONTINUE);
                    break;
                }
                if (!ishost) {
                    CampaignScoreDone = false;
                    break;
                }
                result = 0;
            }

            Ipx.Service();
            if (Ipx.Get_Global_Message(&Session.GPacket, &Session.GPacketLength, &Session.GAddress, &Session.GProductID)
                && Session.GProductID == CAMPAIGN_PRODUCT_ID && !Process_Global_Packet(&Session.GPacket, &Session.GAddress)) {

                if (Session.GPacket.Command == PACKET_CAMPAIGN_READY) {
                    for (int index = 0; index < Session.Score.PlayerCount; index++) {
                        if (strcmp(Session.GPacket.Name, Wide_To_Narrow(CampaignSortedScores[index]->Name)) == 0) {
                            int id = CampaignControls[index][5];
#line 574 "C:\\RA2\\CampScor.cpp"
                            Set_Text(dialog, id, StringTable::LoadString("TXT_READY", NULL, __FILE__, __LINE__));
                            Set_Flag(index, true);
                            break;
                        }
                    }
                    if (All_Flags_Set() && ishost) {
                        CampaignScoreDone = true;
                        Send_Campaign_Packet(PACKET_CAMPAIGN_CONTINUE);
                        break;
                    }
                } else if (Session.GPacket.Command == PACKET_CAMPAIGN_ABORT) {
                    for (int index = 0; index < Session.Score.PlayerCount; index++) {
                        if (strcmp(Session.GPacket.Name, Wide_To_Narrow(CampaignSortedScores[index]->Name)) == 0) {
                            int id = CampaignControls[index][5];
#line 594 "C:\\RA2\\CampScor.cpp"
                            Set_Text(dialog, id, StringTable::LoadString("TXT_ABORTED", NULL, __FILE__, __LINE__));
                            Set_Flag(index, false);
                            break;
                        }
                    }
                    for (int player = 0; player < Session.Players.ActiveCount; player++) {
                        if (strcmp(Session.GPacket.Name, Wide_To_Narrow(Session.Players[player]->Name)) == 0) {
                            delete Session.Players[player];
                            Session.Players.Delete(Session.Players[player]);
                            break;
                        }
                    }
                    EnableWindow(GetDlgItem(dialog, IDC_CAMPAIGN_OK), FALSE);
                    EnableWindow(GetDlgItem(dialog, IDC_CAMPAIGN_CANCEL), TRUE);
                } else if (Session.GPacket.Command == PACKET_CAMPAIGN_WAITING) {
                    for (int index = 0; index < Session.Score.PlayerCount; index++) {
                        if (strcmp(Session.GPacket.Name, Wide_To_Narrow(CampaignSortedScores[index]->Name)) == 0) {
                            int id = CampaignControls[index][5];
#line 617 "C:\\RA2\\CampScor.cpp"
                            Set_Text(dialog, id, StringTable::LoadString("TXT_WAITING", NULL, __FILE__, __LINE__));
                            Set_Flag(index, false);
                            break;
                        }
                    }
                } else if (Session.GPacket.Command == PACKET_CAMPAIGN_CONTINUE) {
                    CampaignScoreDone = true;
                    break;
                } else {
                    if (All_Flags_Set() && ishost) {
                        CampaignScoreDone = true;
                        Send_Campaign_Packet(PACKET_CAMPAIGN_CONTINUE);
                        break;
                    }
                }
            }
        }
        Darken_Surface(NULL, true);
        OwnerDraw::End_Dialog(dialog);
        Darken_Surface(NULL, true);
    }
    Free_Score_Art();
}

// 0x466e30
CampaignEndScoreClass::CampaignEndScoreClass()
{
    EndDifficulty = -1;
    EndScoreCount = 0;
    EndTime = 0;
}

// 0x466e60
CampaignEndScoreClass::~CampaignEndScoreClass()
{
}

// 0x466e70
void CampaignEndScoreClass::Set_Dialog_Number(HWND dialog, int id, int value)
{
    wchar_t buffer[32];
    swprintf(buffer, L"%d", value);
    HWND item = GetDlgItem(dialog, id);
    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
}

// 0x466ec0; the original __LINE__ of the Fetch_String call is 688.
void CampaignEndScoreClass::Format_Time(wchar_t * buffer, int seconds)
{
    if (buffer != NULL) {
        if (seconds / 3600 > 99) {
            seconds = 99 * 3600 + 59 * 60 + 59;
        }
        int hours = seconds / 3600;
        seconds -= hours * 3600;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
#line 688 "C:\\RA2\\CampScor.cpp"
        swprintf(buffer, StringTable::LoadString("TXT_TIME_FORMAT_HOURS", NULL, __FILE__, __LINE__), hours, minutes, seconds);
    }
}

// 0x466f60. The cases leave with break (single return at the end); with per-case returns VC6
// saves ebp only inside the WM_INITDIALOG branch instead of right after the early return.
BOOL CALLBACK CampaignEndScoreClass::Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) return result;

    int * retval = (int *)GetWindowLongA(dialog, DWL_USER);
    HWND item;

    switch (message) {
        case WM_INITDIALOG:
        {
            wchar_t buffer[32];
            buffer[0] = L'\0';

            item = GetDlgItem(dialog, IDC_CAMPAIGN_NAME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)EndName);
#line 710 "C:\\RA2\\CampScor.cpp"
            swprintf(buffer, StringTable::LoadString("GUI:CampaignLabel", NULL, __FILE__, __LINE__), EndCampaignNumber);
            item = GetDlgItem(dialog, IDC_CAMPAIGN_LABEL);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
            if (EndDifficulty == 0) {
#line 714 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_EASY", NULL, __FILE__, __LINE__));
            } else if (EndDifficulty == 1) {
#line 716 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_MEDIUM", NULL, __FILE__, __LINE__));
            } else if (EndDifficulty == 2) {
#line 718 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:DifficultyString", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_DIFFICULTY_BRUTAL", NULL, __FILE__, __LINE__));
            } else {
#line 720 "C:\\RA2\\CampScor.cpp"
                swprintf(buffer, StringTable::LoadString("GUI:Blank", NULL, __FILE__, __LINE__));
            }
            item = GetDlgItem(dialog, IDC_CAMPAIGN_DIFFICULTY);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
            Format_Time(buffer, EndTime / 60);
            item = GetDlgItem(dialog, IDC_CAMPAIGN_TIME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);

            for (int index = 0; index < EndScoreCount; index++) {
                ColorScheme * scheme = ColorSchemes[EndSortedScores[index]->Scheme];
                RGBClass rgb = scheme->BaseColor;
                COLORREF color = RGB(rgb.Red, rgb.Green, rgb.Blue);

                int id = CampaignControls[index][0];
                wchar_t const * name = EndSortedScores[index]->Name;
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)name);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][1];
                Set_Dialog_Number(dialog, id, EndSortedScores[index]->Kills);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][2];
                Set_Dialog_Number(dialog, id, EndSortedScores[index]->Lost);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][3];
                Set_Dialog_Number(dialog, id, EndSortedScores[index]->Built);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = CampaignControls[index][4];
                Set_Dialog_Number(dialog, id, EndSortedScores[index]->Score);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                if (index == 0) {
                    name = EndSortedScores[index]->Name;
                    item = GetDlgItem(dialog, IDC_END_FIRST_NAME);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)name);
                    item = GetDlgItem(dialog, IDC_END_FIRST_NAME);
                    SendMessageA(item, WM_SET_COLOR, 0, color);
                    swprintf(buffer, L"%d", EndSortedScores[index]->Score);
                    item = GetDlgItem(dialog, IDC_END_FIRST_SCORE);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
                    item = GetDlgItem(dialog, IDC_END_FIRST_SCORE);
                    SendMessageA(item, WM_SET_COLOR, 0, color);
                } else if (index == 1) {
                    name = EndSortedScores[index]->Name;
                    item = GetDlgItem(dialog, IDC_END_SECOND_NAME);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)name);
                    item = GetDlgItem(dialog, IDC_END_SECOND_NAME);
                    SendMessageA(item, WM_SET_COLOR, 0, color);
                    swprintf(buffer, L"%d", EndSortedScores[index]->Score);
                    item = GetDlgItem(dialog, IDC_END_SECOND_SCORE);
                    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
                    item = GetDlgItem(dialog, IDC_END_SECOND_SCORE);
                    SendMessageA(item, WM_SET_COLOR, 0, color);
                }
            }
            break;
        }

        case WM_COMMAND:
            if (LOWORD(wparam) == IDC_CAMPAIGN_OK) {
                *retval = 1;
                break;
            }
            break;

        case WM_PAINT:
            Dialog_On_WM_PAINT(dialog);
            Slide_Pending_Dialog(dialog);
            break;

        case WM_DIALOG_INIT:
            item = GetDlgItem(dialog, IDC_END_MOVIE);
            PostMessageA(item, WM_USER + 0xD7, 0, (LPARAM)dialog);
            break;

        case WM_USER + 0xD8:
            if (wparam == 0) {
                SendDlgItemMessageA(dialog, IDC_END_MOVIE, WM_USER + 0xD5, 0, 0x1d);
            }
            break;

        case WM_USER + 0xEC:
            SendDlgItemMessageA(dialog, IDC_END_MOVIE, WM_USER + 0xD3, 0, 0);
            break;

        case WM_CAMPAIGN_HIDE:
            Darken_Surface(NULL, true);
            ShowWindow(dialog, SW_HIDE);
            OwnerDraw::Set_Paint_Disabled(dialog, 1);
            break;
    }
    return FALSE;
}

// 0x467630
void CampaignEndScoreClass::Sort_Scores()
{
    if (EndScoreCount > 1) {
        qsort(EndSortedScores, EndScoreCount, sizeof(EndSortedScores[0]), CampaignScoreClass::Score_Compare);
    }
}

// 0x467650
void CampaignEndScoreClass::Presentation(DynamicVectorClass<MPlayerScoreType *> records, int time, int difficulty, int campaign, wchar_t const * name)
{
    EndScoreCount = records.ActiveCount;
    wcscpy(EndName, name);
    for (int index = 0; index < EndScoreCount; index++) {
        EndSortedScores[index] = records[index];
    }
    Sort_Scores();
    EndCampaignNumber = campaign;
    EndDifficulty = difficulty;
    EndTime = time;
    int flag = !Scen->Field2239;
    Load_Score_Art(flag);
    Load_MP_Score_Art(flag);
    Darken_Surface(NULL, true);
    Dialog_Box(0xbc7, Dialog_Proc, false);
    Free_MP_Score_Art();
    Free_Score_Art();
}
