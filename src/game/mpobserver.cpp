// C:\RA2\MPObserver.cpp (level-2 reconstruction of GAME.EXE 1.001)
// Contents: the Megawealth game mode and the observer team of multiplayer games.
// Class names come from RTTI (.?AVMegawealth@@, .?AVMultiplayerObserverTeam@@); all other names
// (methods, members, the string classes and Map's method) are provisional.
#include <stddef.h>
#include "rect.h"
// Zero rectangle with its own dynamic initializer (0x5a7120, .bss 0xa59198), directly before the GAMECONST.H block; the same form as
// GAUGE.CPP's and GDlgSupp.cpp's ZeroRect. Identical body, placed by source order (TU boundary); name provisional.
static RectangleStruct const ZeroRect(0, 0, 0, 0);

#include "gameconst.h"

// ---- local declarations (to be moved to headers by the integrator) ----

// Identical prototype already in ABSTYPE.H (0x6eeb60, __fastcall); declared here to avoid pulling in
// the AbstractClass headers. Belongs in a string-table header.
#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)

// One-pointer wide string (provisional name). 0x75b300 ctor(const wchar_t *),
// 0x75b350 copy ctor, 0x75b390 dtor.
class WideWstring {
public:
    WideWstring(wchar_t const * string);
    WideWstring(WideWstring const & string);
    ~WideWstring();
private:
    wchar_t * Buffer;
};

// One-pointer narrow string (provisional name). 0x7592c0 copy ctor.
class Wstring {
public:
    Wstring(Wstring const & string);
    ~Wstring();
private:
    char * Buffer;
};

// Global map object at 0x81a820: MouseClass Map (m85 externs.h).
class MapClass {
public:
    void Reveal_The_Map();      // 0x556fe0: marks PlayerPtr+0x188 and reveals every cell to it
};
class DisplayClass : public MapClass { };
class MouseClass : public DisplayClass { };
extern MouseClass Map;

// RTTI .?AVMultiplayerTeam@@, vtable 0x7922e4 (3 slots), size 0xc.
class MultiplayerTeam {
public:
    MultiplayerTeam(WideWstring const & name, int id);   // 0x5b63b0
    virtual ~MultiplayerTeam();                              // 0x5b63e0 (slot 0: 0x1b64b0)
    virtual bool IsTeamIncluded(int index);                  // slot 1: 0x5b63f0, 0 <= index < [0xa27db8]
    virtual bool SetPlayerTeam(int index);                        // slot 2: 0x5b6410

    WideWstring Name;   // +0x04
    int ID;                 // +0x08
};

// RTTI .?AVMultiplayerGameMode@@, vtable 0x792188 (44 slots).
struct MPlayerScoreType; class HouseClass; class MultiMission; struct HWND__; typedef HWND__ * HWND; template<class T> class DynamicVectorClass; class MultiplayerGameMode {
public:
    MultiplayerGameMode(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_name, Wstring const & ini_file, bool flag, int value);  // 0x5b37e0
    virtual ~MultiplayerGameMode();      // 0x5b3930
    virtual bool vt_entry_04();   // slot 1 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_08();   // slot 2 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_0C(WideWstring * text);   // slot 3 (claimed at the vtable 0x792188 target)
    virtual bool AssignTeams();   // slot 4 (claimed at the vtable 0x792188 target)
    virtual bool CheckStartConditions(WideWstring * text);   // slot 5 (claimed at the vtable 0x792188 target)
    virtual bool AssignTeamsAtStart();   // slot 6 (claimed at the vtable 0x792188 target)
    virtual bool IsCountryAllowed(int house);   // slot 7 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_20();   // slot 8 (claimed at the vtable 0x792188 target)
    virtual void Request_Refresh();   // slot 9 (claimed at the vtable 0x792188 target)
    virtual int DefaultCountry();   // slot 10 (claimed at the vtable 0x792188 target)
    virtual bool IsAIAllowed();   // slot 11 (claimed at the vtable 0x792188 target)
    virtual bool IsSkirmishAllowed();   // slot 12 (claimed at the vtable 0x792188 target)
    virtual int FirstValidMapIndex();   // slot 13 (claimed at the vtable 0x792188 target)
    virtual void Fill_Combo(HWND window, DynamicVectorClass<int> const & list, int value);   // slot 14 (claimed at the vtable 0x792188 target)
    virtual void Fill_List_Box(HWND window, DynamicVectorClass<MultiMission const *> * maps, MultiMission const * map);   // slot 15 (claimed at the vtable 0x792188 target); level-2 1.001: mp1: one parameter list for base, override and callers
    virtual void PopulateTeamDropdownForPlayer(HWND window, int value);   // slot 16 (claimed at the vtable 0x792188 target)
    virtual bool Virtual_17(int value, DynamicVectorClass<int> list);   // slot 17 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_48(int value, DynamicVectorClass<int> list, char const * a, char const * b);   // slot 18 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_4C(unsigned a, unsigned b, MPlayerScoreType * score);   // slot 19 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_50();   // slot 20 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_54();   // slot 21 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_58();   // slot 22 (claimed at the vtable 0x792188 target)
    virtual int RandomHumanCountryIndex();   // slot 23 (claimed at the vtable 0x792188 target)
    virtual int RandomAICountryIndex();   // slot 24 (claimed at the vtable 0x792188 target)
    virtual void Decode_Campaign_Option(unsigned a, char * b);   // slot 25 (claimed at the vtable 0x792188 target)
    virtual bool UnfixAlliances();   // slot 26 (claimed at the vtable 0x792188 target)
    virtual bool Assign_Start_Positions(bool flag);   // slot 27 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_70();   // slot 28 (claimed at the vtable 0x792188 target)
    virtual bool OnGameStart();           // slot 29: base 0x5b4d00 returns true
    virtual void vt_entry_78();   // slot 30 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_7C();   // slot 31 (claimed at the vtable 0x792188 target)
    virtual int Player_Limit();   // slot 32 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_84();   // slot 33 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_88(bool flag);   // slot 34 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_8C(bool flag);   // slot 35 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_90();   // slot 36 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_94();   // slot 37 (claimed at the vtable 0x792188 target)
    virtual void vt_entry_98();   // slot 38 (claimed at the vtable 0x792188 target)
    virtual bool vt_entry_9C(DynamicVectorClass<int> list, int * value);   // slot 39 (claimed at the vtable 0x792188 target)
    virtual void Create_Teams(DynamicVectorClass<MultiplayerTeam *> & teams);   // slot 40 (claimed at the vtable 0x792188 target)
    virtual Cell * AssignStartingPositionsToHouse(Cell * result, int house, DynamicVectorClass<Cell> * coords, unsigned char * satisfied);   // slot 41 (claimed at the vtable 0x792188 target); level-2 1.001: high2: the m85 name and form of slot 41 (one decoration for the hierarchy)
    virtual bool SpawnBaseUnits(HouseClass * house, unsigned value);   // slot 42 (claimed at the vtable 0x792188 target)
    virtual bool GenerateStartingUnits(HouseClass * house, int & value);   // slot 43 (claimed at the vtable 0x792188 target)
};

// RTTI .?AVMegawealth@@ : MultiplayerGameMode, vtable 0x791a7c.
class Megawealth : public MultiplayerGameMode {
public:
    Megawealth(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_name, Wstring const & ini_file, bool flag, int value);
    virtual ~Megawealth();
    virtual bool OnGameStart();
};

// RTTI .?AVMultiplayerObserverTeam@@ : MultiplayerTeam, vtable 0x791b30.
class MultiplayerObserverTeam : public MultiplayerTeam {
public:
    MultiplayerObserverTeam();
    virtual bool IsTeamIncluded(int index);
};

// ---- end of local declarations ----

Megawealth::Megawealth(WideWstring const & name, WideWstring const & description,
    Wstring const & ini_name, Wstring const & ini_file, bool flag, int value) :
    MultiplayerGameMode(name, description, ini_name, ini_file, flag, value)
{
}

Megawealth::~Megawealth()
{
}

bool Megawealth::OnGameStart()
{
    Map.Reveal_The_Map();
    return true;
}

#line 3 "C:\\RA2\\MPObserver.cpp"
MultiplayerObserverTeam::MultiplayerObserverTeam() :
    // Original __LINE__ is 5.
    MultiplayerTeam(StringTable::LoadString("MP:ObserverTeam", NULL, __FILE__, __LINE__), -1)
{
}

bool MultiplayerObserverTeam::IsTeamIncluded(int index)
{
    return MultiplayerTeam::IsTeamIncluded(index);
}
