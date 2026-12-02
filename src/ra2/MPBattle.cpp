

// MPBattle.cpp (level-2 reconstruction of GAME.EXE 1.001; file name provisional)
// Contents: the Battle multiplayer game mode and its team class, 0x19f0f0..0x19f3cd. The header-inline
// bodies of the MultiplayerGameMode base virtuals (0x19f150..0x19f2a0) are emitted in this file's span as
// well; they stay claimed where they are now (src/m85/src/mpfreeforall.cpp) and are only declared here.
// Class names come from RTTI (.?AVMultiplayerBattle@@ vtable 0x791690, .?AVMultiplayerBattleTeam@@ vtable
// 0x791744); the other names follow src/ra2/Multiplayer.cpp and are provisional.
// Written from the 1.001 disassembly; no m85/gibbo body exists for these functions.
#include <stddef.h>
#include "COORD.H" // level-2 1.001: not GAMECONST.H: the retail module (0x19f0f0..0x19f3cd) has no copies of its statics (no initializer)
#include <windows.h>

// ---- local declarations (to be moved to headers by the integrator; copied from Multiplayer.cpp) ----
#include "VECTOR.H"

// Simple owned narrow string, one pointer (as in Multiplayer.cpp).
class Wstring {
public:
    Wstring(Wstring const & string);            // 0x7592c0
    ~Wstring();                                         // 0x759320
    char * Buffer;
};
class CCINIClass;
class MultiMission;
class HouseClass;

// Simple owned wide string, one pointer (as in Multiplayer.cpp). 0x75b390 destructor.
class WideWstring {
public:
    WideWstring(wchar_t const * string);
    WideWstring(WideWstring const & string);
    ~WideWstring();
    wchar_t * Buffer;
};
WideWstring WideWstring_FromInt(int value);   // 0x75ca00 (swprintf "%d"; as in WOLPersonaInformation.cpp)

// class Cell comes from COORD.H (link5).





// RTTI .?AVMultiplayerTeam@@, vtable 0x7922e4 (3 slots), size 0xc (as in Multiplayer.cpp).
class MultiplayerTeam {
public:
    MultiplayerTeam(WideWstring const & name, int id);   // 0x5b63b0
    virtual ~MultiplayerTeam();                              // 0x5b63e0
    virtual bool IsTeamIncluded(int index);                  // slot 1: 0x5b63f0
    virtual bool SetPlayerTeam(int index);                        // slot 2: 0x5b6410

    WideWstring Name;   // +0x04
    int ID;                 // +0x08
};


// RTTI .?AVMultiplayerGameMode@@, vtable 0x792188 (44 slots), size 0x40. Slot names are provisional
// but derived from the base bodies in this file; slots 1-3, 8, 9, 17-19, 22, 25 and 30-39 have
// their bodies (inline in the header) in another file.
struct MPlayerScoreType; class MultiplayerGameMode {
public:
    // RTTI .?AVInitializerBase@MultiplayerGameMode@@, vtable 0x79227c.
    class InitializerBase {
    public:
        InitializerBase();
        virtual ~InitializerBase();
        virtual MultiplayerGameMode * Create(WideWstring const & name, WideWstring const & description,
            Wstring const & ini_file, Wstring const & key, bool random_maps, int id) const = 0;
    };

    // RTTI .?AV?$Initializer@VT@@@MultiplayerGameMode@@.
    template<class T> class Initializer : public InitializerBase {
    public:
        virtual MultiplayerGameMode * Create(WideWstring const & name, WideWstring const & description,
            Wstring const & ini_file, Wstring const & key, bool random_maps, int id) const
        {
            return new T(name, description, ini_file, key, random_maps, id);
        }
    };

    MultiplayerGameMode(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x5b37e0
    virtual ~MultiplayerGameMode();                                 // 0x5b3930
    virtual bool vt_entry_04();   // slot 1 (claimed at the vtable 0x792188 target; was Virtual_01)
    virtual bool vt_entry_08();   // slot 2 (claimed at the vtable 0x792188 target; was Virtual_02)
    virtual bool vt_entry_0C(WideWstring * text);   // slot 3 (claimed at the vtable 0x792188 target; was Virtual_03)
    virtual bool AssignTeams();
    virtual bool CheckStartConditions(WideWstring * reason);
    virtual bool AssignTeamsAtStart();
    virtual bool IsCountryAllowed(int house);
    virtual void vt_entry_20();   // slot 8 (claimed at the vtable 0x792188 target; was Activate)
    virtual void Request_Refresh();   // slot 9 (claimed at the vtable 0x792188 target; was Request_Refresh)
    virtual int DefaultCountry();
    virtual bool IsAIAllowed();
    virtual bool IsSkirmishAllowed();
    virtual int FirstValidMapIndex();
    virtual void Fill_Combo(HWND combo, DynamicVectorClass<int> const & items, int selected);
    virtual void Fill_List_Box(HWND list, DynamicVectorClass<MultiMission const *> * maps, MultiMission const * map);   // level-2 1.001: mp1: slot 15 parameter list of base, override and callers
    virtual void PopulateTeamDropdownForPlayer(HWND combo, int player);
    virtual bool Virtual_17(int, DynamicVectorClass<int>) { return false; }   // 0x59f1c0: the one base inline body that has no claim yet (mpfreeforall.cpp declares a third int argument for it); given here so that it is emitted
    virtual bool vt_entry_48(int value, DynamicVectorClass<int> list, char const * a, char const * b);   // slot 18 (claimed at the vtable 0x792188 target; was Virtual_18)
    virtual bool vt_entry_4C(unsigned a, unsigned b, MPlayerScoreType * score);   // slot 19 (claimed at the vtable 0x792188 target; was Virtual_19)
    virtual bool vt_entry_50();
    virtual bool vt_entry_54();
    virtual bool vt_entry_58();   // slot 22 (claimed at the vtable 0x792188 target; was Virtual_22)
    virtual int RandomHumanCountryIndex();
    virtual int RandomAICountryIndex();
    virtual void Decode_Campaign_Option(unsigned a, char * b);   // slot 25 (claimed at the vtable 0x792188 target; was Virtual_25)
    virtual bool UnfixAlliances();
    virtual bool Assign_Start_Positions(bool flag);
    virtual bool vt_entry_70();
    virtual bool OnGameStart();
    virtual void vt_entry_78();   // slot 30 (claimed at the vtable 0x792188 target; was Virtual_30)
    virtual void vt_entry_7C();   // slot 31 (claimed at the vtable 0x792188 target; was Virtual_31)
    virtual int Player_Limit();   // slot 32 (claimed at the vtable 0x792188 target; was Virtual_32)
    virtual void vt_entry_84();   // slot 33 (claimed at the vtable 0x792188 target; was Virtual_33)
    virtual void vt_entry_88(bool flag);   // slot 34 (claimed at the vtable 0x792188 target; was Virtual_34)
    virtual void vt_entry_8C(bool flag);   // slot 35 (claimed at the vtable 0x792188 target; was Virtual_35)
    virtual bool vt_entry_90();   // slot 36 (claimed at the vtable 0x792188 target; was Virtual_36)
    virtual void vt_entry_94();   // slot 37 (claimed at the vtable 0x792188 target; was Virtual_37)
    virtual void vt_entry_98();   // slot 38 (claimed at the vtable 0x792188 target; was Virtual_38)
    virtual bool vt_entry_9C(DynamicVectorClass<int> list, int * value);   // slot 39 (claimed at the vtable 0x792188 target; was Virtual_39)
    virtual void Create_Teams(DynamicVectorClass<MultiplayerTeam *> & teams);
    virtual Cell * AssignStartingPositionsToHouse(Cell * result, int house, DynamicVectorClass<Cell> * coords, unsigned char * satisfied);   // level-2 1.001: high2: the m85 name and form of slot 41 (one decoration for the hierarchy)
    virtual bool SpawnBaseUnits(HouseClass * house, unsigned cost);
    virtual bool GenerateStartingUnits(HouseClass * house, int & budget);

    static DynamicVectorClass<MultiplayerGameMode *> & Game_Modes();
    static MultiplayerGameMode * Default_Game_Mode();
    static int Game_Mode_Count();
    static MultiplayerGameMode * Game_Mode_From_ID(int id);
    static void Fill_Game_Mode_Combo(HWND combo, int selected);
    static void Fill_Game_Mode_List(HWND list, int selected);
    static void Read_Game_Modes(Wstring const & section, InitializerBase const & initializer);
    static void Init_Game_Modes();
    static void Free_Game_Modes();

    bool Is_Scenario_Allowed(MultiMission * scenario);
    MultiplayerTeam * Find_Team(int id);
    void Clear_Teams();
    CCINIClass * Get_INI();
    bool Create_Starting_Forces();
    int Player_Team(int id);

    bool Flag04;                                    // +0x04
    DynamicVectorClass<MultiplayerTeam *> Teams;    // +0x08
    WideWstring Name;                           // +0x20
    WideWstring Description;                    // +0x24
    int ID;                                         // +0x28
    Wstring INIFile;                        // +0x2c
    Wstring Key;                            // +0x30
    bool RandomMaps;                                // +0x34
    CCINIClass * INI;                               // +0x38
    int Value3C;                                    // +0x3c, "WonlineTournamentAllowed"
};


// RTTI .?AVMultiplayerBattle@@ : MultiplayerGameMode, vtable 0x791690 (slots 0 and 12 are its own).
class MultiplayerBattle : public MultiplayerGameMode {
public:
    MultiplayerBattle(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x59f0f0
    virtual ~MultiplayerBattle();                           // 0x59f130 (slot 0: 0x59f2c0)
    virtual bool IsSkirmishAllowed();                     // 0x59f140
};

// RTTI .?AVMultiplayerBattleTeam@@ : MultiplayerTeam, vtable 0x791744.
class MultiplayerBattleTeam : public MultiplayerTeam {
public:
    MultiplayerBattleTeam(WideWstring const & name, int id);    // 0x59f2f0
    virtual bool IsTeamIncluded(int index);                 // 0x59f370
    virtual bool SetPlayerTeam(int index);                       // 0x59f390
};

MultiplayerTeam * Create_Battle_Team(int index);    // 0x59f310 (name provisional, as in Multiplayer.cpp)

// ---- end of local declarations ----

MultiplayerBattle::MultiplayerBattle(WideWstring const & name, WideWstring const & description,
    Wstring const & ini_file, Wstring const & key, bool random_maps, int id) :
    MultiplayerGameMode(name, description, ini_file, key, random_maps, id)
{
}

MultiplayerBattle::~MultiplayerBattle()
{
}

bool MultiplayerBattle::IsSkirmishAllowed()
{
    return true;
}

MultiplayerBattleTeam::MultiplayerBattleTeam(WideWstring const & name, int id) :
    MultiplayerTeam(name, id)
{
}

// The team of one player: its name is the player index as text.
MultiplayerTeam * Create_Battle_Team(int index)
{
    return new MultiplayerBattleTeam(WideWstring_FromInt(index), index);
}

bool MultiplayerBattleTeam::IsTeamIncluded(int index)
{
    return MultiplayerTeam::IsTeamIncluded(index) ? true : false;
}

bool MultiplayerBattleTeam::SetPlayerTeam(int index)
{
    return MultiplayerTeam::SetPlayerTeam(index) ? true : false;
}
