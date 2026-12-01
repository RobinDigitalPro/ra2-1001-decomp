// C:\RA2\MPScore.cpp (level-2 reconstruction of GAME.EXE 1.001)
// Multiplayer / skirmish score screen: collects one score record per player house, sorts the
// records by score and shows them in dialog 0x108. Class names come from RTTI where available
// (HouseClass, HouseTypeClass, VectorClass, DynamicVectorClass); all other names are provisional.
#include "RECT.H"
// Zero rectangle with its own dynamic initializer (0x5a7420, .bss 0xa59230), directly before the GAMECONST.H block; the same form as
// GAUGE.CPP's and GDlgSupp.cpp's ZeroRect. Identical body, placed by source order (TU boundary); name provisional.
static RectangleStruct const ZeroRect(0, 0, 0, 0);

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

// Dialog support (see also Restate.cpp).
namespace OwnerDraw { BOOL Default_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam); }  // 0x5f77c0
int Dialog_Box(int resource_id, DLGPROC proc, bool flag = false);   // 0x5e2e40 (m85 ownrdraw.h)
int Get_Display_Rect(HWND window, RECT * rect);                       // 0x72a250
void Inflate_Rect(RectangleStruct & rect, int dx, int dy);            // 0x6e6c10: X+=dx, Y+=dy, W-=2dx, H-=2dy

// Score screen backdrop (names provisional).
class Surface;
extern Surface * HiddenSurface;            // 0x821c94
extern Surface * AlternateSurface;          // 0x821c98
extern int VideoModeWidth;                     // 0x83a710
extern int VideoModeHeight;                    // 0x83a714
void Load_MP_Score_Art(int flag);           // 0x6e7a20 (m85 name)
void Free_MP_Score_Art();                   // 0x6e7aa0 (m85 name)
void Draw_MP_Score_Screen(Surface * surface, RectangleStruct const & rect);   // 0x6e8cc0 (m85 txtlabel2.cpp)
void Update_Visible_Surface(bool flag, Surface * surface, RectangleStruct * rect);  // 0x4e0320 (m85 gscreen.cpp name)
void Blend_Rect(RectangleStruct * rect, Surface * surface, int a, int b);        // 0x5f6840 (m85 ownrdraw.cpp)
enum ThemeType {};                              // m85 theme.h (values passed as numbers)
// Music.
class ThemeClass {
public:
    ThemeType From_Name(char const * name) const;       // 0x6dd7d0
    int Play_Song(ThemeType theme);              // 0x6dd170
};
extern ThemeClass Theme;                    // 0xa1e0a8

// Random number generator inside the scenario.
// level-2 1.001: Random2Class (operator() 0x62FE40, the scenario generator), not RandomClass (0x62FCC0); shown by the P9 link check.
class Random2Class {
public:
    int operator()(int minval, int maxval); // 0x62fe40
};

class SystemTimerClass {
public:
    int operator()() const;                // 0x68fad0
};

template<class T>
class TTimerClass {
public:
    long Value() const
    {
        long value = Accumulated;
        if (Started != -1) {
            value += Timer() - Started;
        }
        return value;
    }
    long Started;
    T Timer;
    long Accumulated;
};

// Only the fields used here; layout not reconstructed.
class ScenarioClass {
public:
    char Unknown0[0x218];
    Random2Class RandomNumber;                       // +0x218
    char Unknown219[0x614 - 0x219];
    TTimerClass<SystemTimerClass> ElapsedTimer;     // +0x614
    char Unknown620[0x2239 - 0x620];
    bool Field2239;                                 // +0x2239, meaning unknown
};
extern ScenarioClass * Scen;                // 0xa255c0

// SessionClass (Session, 0xa255c8) is declared below MPScoreData. level-2 1.001: the score table is
// SessionClass::Score..Winner (Session+0x1F6C = 0xa27534; m85 session.h Score[8], GamesPlayed, NumScores,
// Winner; offsetof probe, fieldtwin1), not a separate ScoreData object: Records = Score[8] (0x70 each =
// sizeof(MPlayerScoreType)), GameNumber = GamesPlayed, PlayerCount = NumScores, WinnerIndex = Winner.
// m85 init.cpp clears GamesPlayed / NumScores and m85 campscor.cpp reads Score through Session.
extern int GameID;                  // 0xb0fcd0 (provisional)

// Colour schemes.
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

// Per-house build counters (four at HouseClass+0x54a0).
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

// RTTI .?AVHouseClass@@. Only the fields used here.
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
    char Unknown541C[0x54a0 - 0x541c];
    CounterClass AircraftTotals;        // +0x54a0
    CounterClass InfantryTotals;        // +0x54b0
    CounterClass UnitTotals;            // +0x54c0
    CounterClass BuildingTotals;        // +0x54d0
    char Unknown54E0[0x15f16 - 0x54e0];
    wchar_t IniName[21];                    // +0x15f16
    int ColorSchemeIndex;                   // +0x15f40
};
extern DynamicVectorClass<HouseClass *> Houses;   // 0xa1a5c8

// One score line, 0x70 bytes.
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

class MPScoreClass {
public:
    MPScoreClass();
    void Presentation();
};

void Format_Time(wchar_t * buffer, int seconds);
void Set_Dialog_Number(HWND dialog, int id, int value);
void Compute_Scores();
void Sort_Scores();
int __cdecl Score_Compare(void const * a, void const * b);
BOOL CALLBACK MPScore_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam);

// ---- end of local declarations ----

#define IDD_MPSCORE             0x108
#define IDC_MPSCORE_OK          0x6d1
#define IDC_MPSCORE_TITLE       0x694
#define IDC_MPSCORE_GAME        0x6d2
#define IDC_MPSCORE_TIME        0x3ea
#define WM_DIALOG_INIT          (WM_USER + 0x97)
#define WM_SET_COLOR            (WM_USER + 0x98)
#define WM_SET_TEXT_WIDE        (WM_USER + 0xB2)
#define MAX_SCORE_PLAYERS       8

// The score data (BSS 0xa27534..0xa278bf; also read by code at 0x4659a7, 0x511b6b, 0x6549e4, 0x737cab).
// One object: Compute_Scores only keeps its Wins/WinnerIndex store order when both are in the same
// aggregate (separate globals let the compiler reorder them). Owner TU and real name not proven.
struct MPScoreData {
    MPlayerScoreType Records[MAX_SCORE_PLAYERS];       // 0xa27534
    int GameNumber;                                 // 0xa278b4
    int PlayerCount;                                // 0xa278b8
    int WinnerIndex;                                // 0xa278bc
};
class SessionClass { public: int Type; char Unknown_0004[0x1f6c - 4]; MPScoreData Score; }; extern SessionClass Session; // 0xa255c8; +0 Type: 4 = internet game, 5 = skirmish (provisional); +0x1F6C Score (see above)
MPlayerScoreType * SortedScores[MAX_SCORE_PLAYERS];    // 0xa59208
int ScoreUnknownA5929C;                             // 0xa5929c, only cleared here
int ScoreUnknownA592A0;                             // 0xa592a0, only cleared here

// Name, kills, lost, built and score controls of each line (0x7cffd0).
int ScoreControls[MAX_SCORE_PLAYERS][5] = {
    {0x411, 0x419, 0x6a3, 0x6a5, 0x6a6},
    {0x412, 0x41a, 0x6a4, 0x6a7, 0x6a8},
    {0x413, 0x41b, 0x6a9, 0x6aa, 0x6ab},
    {0x414, 0x41c, 0x6ac, 0x6ad, 0x6ae},
    {0x415, 0x41d, 0x6af, 0x6b0, 0x6b1},
    {0x416, 0x41e, 0x6b2, 0x6b3, 0x6b4},
    {0x417, 0x41f, 0x6b5, 0x6b6, 0x6b7},
    {0x418, 0x420, 0x6b8, 0x6b9, 0x6ba},
};

// 0x5a7610
MPScoreClass::MPScoreClass()
{
    ScoreUnknownA5929C = 0;
    ScoreUnknownA592A0 = 0;
    memset(SortedScores, 0, sizeof(SortedScores));
}

// 0x5a7630
void MPScoreClass::Presentation()
{
    Load_MP_Score_Art(!Scen->Field2239);
    RectangleStruct rect(0, 0, VideoModeWidth, VideoModeHeight);
    Draw_MP_Score_Screen(HiddenSurface, rect);
    Update_Visible_Surface(true, HiddenSurface, 0);
    Dialog_Box(IDD_MPSCORE, MPScore_Dialog_Proc, false);
    Draw_MP_Score_Screen(HiddenSurface, rect);
    Update_Visible_Surface(true, HiddenSurface, 0);
    Free_MP_Score_Art();
}

// 0x5a76d0 (also inlined into MPScore_Dialog_Proc); the original __LINE__ of the Fetch_String call is 129.
void Format_Time(wchar_t * buffer, int seconds)
{
    if (buffer != NULL) {
        if (seconds / 3600 > 99) {
            seconds = 99 * 3600 + 59 * 60 + 59;
        }
        int hours = seconds / 3600;
        seconds -= hours * 3600;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
#line 129 "C:\\RA2\\MPScore.cpp"
        swprintf(buffer, StringTable::LoadString("TXT_TIME_FORMAT_HOURS", NULL, __FILE__, __LINE__), hours, minutes, seconds);
    }
}

// 0x5a7770 (no direct callers; inlined four times into MPScore_Dialog_Proc)
void Set_Dialog_Number(HWND dialog, int id, int value)
{
    wchar_t buffer[32];
    swprintf(buffer, L"%d", value);
    HWND item = GetDlgItem(dialog, id);
    SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);
}

// 0x5a77c0
void Compute_Scores()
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
        Session.Score.Records[player].Lost = house->BuildingsLost + house->UnitsLost;
        int built = house->AircraftTotals.Total();
        built += house->InfantryTotals.Total();
        built += house->UnitTotals.Total();
        built += house->BuildingTotals.Total();
        Session.Score.Records[player].Built = built;
        if (house->Points > 0) {
            Session.Score.Records[player].Score += house->Points;
        }
        if (!house->IsDefeated) {
            int score = Session.Score.Records[player].Score;
            Session.Score.Records[player].Score = Scen->RandomNumber(score / 2, score) + score / 2 + score;
        }
        DebugString("%s: %s\n Scheme: %d\n Lost = %d\n Kills = %d\n Built = %d\n Score = %d\n",
            Session.Score.Records[player].Name, Session.Score.Records[player].Wins > 0 ? "Winner" : "Loser",
            Session.Score.Records[player].Scheme, Session.Score.Records[player].Lost, Session.Score.Records[player].Kills,
            Session.Score.Records[player].Built, Session.Score.Records[player].Score);
    }
}

// 0x5a79b0 (also inlined into MPScore_Dialog_Proc)
void Sort_Scores()
{
    int count = Session.Score.PlayerCount;
    for (int index = 0; index < count; index++) {
        SortedScores[index] = &Session.Score.Records[index];
    }
    if (count > 1) {
        qsort(SortedScores, count, sizeof(SortedScores[0]), Score_Compare);
    }
}

// 0x5a79f0: highest score first.
int __cdecl Score_Compare(void const * a, void const * b)
{
    MPlayerScoreType * record1 = *(MPlayerScoreType **)a;
    MPlayerScoreType * record2 = *(MPlayerScoreType **)b;
    if (record1->Score == record2->Score) return 0;
    return (record1->Score > record2->Score) ? -1 : 1;
}

// 0x5a7a20; the original __LINE__ values are 280, 282, 286 and 288.
BOOL CALLBACK MPScore_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) return result;

    int * retval = (int *)GetWindowLongA(dialog, DWL_USER);

    switch (message) {
        case WM_PAINT:
        {
            RECT first;
            RECT last;
            HWND item = GetDlgItem(dialog, IDC_MPSCORE_GAME);
            Get_Display_Rect(item, &first);
            int id = ScoreControls[Session.Score.PlayerCount - 1][4];
            item = GetDlgItem(dialog, id);
            Get_Display_Rect(item, &last);
            RectangleStruct rect(first.left, first.top, last.right - first.left, last.bottom - first.top);
            Inflate_Rect(rect, -4, -8);
            Blend_Rect(&rect, AlternateSurface, 0, 0x9f);
            break;
        }

        case WM_COMMAND:
            if (LOWORD(wparam) == IDC_MPSCORE_OK) {
                *retval = 1;
            }
            break;

        case WM_DIALOG_INIT:
        {
            wchar_t buffer[32];

            Theme.Play_Song(Theme.From_Name("SCORE"));
            if (Session.Type == 4) {
#line 280 "C:\\RA2\\MPScore.cpp"
                swprintf(buffer, StringTable::LoadString("TXT_GAME", NULL, __FILE__, __LINE__), GameID);
            } else {
#line 282 "C:\\RA2\\MPScore.cpp"
                swprintf(buffer, StringTable::LoadString("TXT_GAME", NULL, __FILE__, __LINE__), Session.Score.GameNumber);
            }
            wchar_t const * title;
            if (Session.Type == 5) {
#line 286 "C:\\RA2\\MPScore.cpp"
                title = StringTable::LoadString("GUI:SkirmishScore", NULL, __FILE__, __LINE__);
            } else {
#line 288 "C:\\RA2\\MPScore.cpp"
                title = StringTable::LoadString("GUI:MultiplayerScore", NULL, __FILE__, __LINE__);
            }
            HWND item = GetDlgItem(dialog, IDC_MPSCORE_TITLE);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)title);
            item = GetDlgItem(dialog, IDC_MPSCORE_GAME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);

            Format_Time(buffer, Scen->ElapsedTimer.Value() / 60);
            item = GetDlgItem(dialog, IDC_MPSCORE_TIME);
            SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)buffer);

            Compute_Scores();
            Sort_Scores();

            for (int index = 0; index < Session.Score.PlayerCount; index++) {
                ColorScheme * scheme = ColorSchemes[SortedScores[index]->Scheme];
                RGBClass rgb = scheme->BaseColor;
                COLORREF color = RGB(rgb.Red, rgb.Green, rgb.Blue);

                int id = ScoreControls[index][0];
                wchar_t const * name = SortedScores[index]->Name;
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_TEXT_WIDE, 0, (LPARAM)name);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = ScoreControls[index][1];
                Set_Dialog_Number(dialog, id, SortedScores[index]->Kills);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = ScoreControls[index][2];
                Set_Dialog_Number(dialog, id, SortedScores[index]->Lost);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = ScoreControls[index][3];
                Set_Dialog_Number(dialog, id, SortedScores[index]->Built);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);

                id = ScoreControls[index][4];
                Set_Dialog_Number(dialog, id, SortedScores[index]->Score);
                item = GetDlgItem(dialog, id);
                SendMessageA(item, WM_SET_COLOR, 0, color);
            }
            break;
        }
    }
    return FALSE;
}
