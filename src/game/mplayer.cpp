// C:\RA2\MPLayer.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Contents: a small multiplayer dialog procedure, an OK/Cancel question box, a helper that deletes
// every element of a pointer vector, and the "Man Battle" multiplayer game mode.
// Class names come from RTTI (.?AVMultiplayerManBattle@@ : .?AVMultiplayerGameMode@@); all other
// names (functions, the string classes, the vector element type) are provisional.
// TU extent: header initializers 0x1a3e00..0x1a3fc1, functions 0x1a3fd0..0x1a4111. The code from 0x1a4120 to 0x1a711a is the multi-precision math module (prime table 0x7ce3ec, DER encoders, bignum arithmetic) of a separate translation unit without static initializers.
#include "rect.h" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x1a3de0; merge3)
#include "gameconst.h"
#include <windows.h>
#include "vector.h"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)

// Dialog support (see also MPScore.cpp / NullDlg.CPP).
namespace OwnerDraw { BOOL Default_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam); }  // 0x5f77c0

// Message box with an inline constructor that stores the caption (L" " at 0x7c1624); see NullDlg.CPP.
class WWMessageBox {
public:
    WWMessageBox(wchar_t const * caption = L" ") : Caption(caption) {}
    int Process(wchar_t const * msg, wchar_t const * b1, wchar_t const * b2 = NULL,
        wchar_t const * b3 = NULL, bool flag = false);     // 0x5b1290
    wchar_t const * Caption;
};

// One-pointer wide string (provisional name). 0x75b350 copy ctor, 0x75b390 dtor.
class WideWstring {
public:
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

// RTTI .?AVMultiplayerGameMode@@, vtable 0x792188 (44 slots); same declaration as MPObserver.cpp.
struct MPlayerScoreType; class MultiplayerTeam; class HouseClass; class MultiMission; class MultiplayerGameMode {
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

// RTTI .?AVMultiplayerManBattle@@ : MultiplayerGameMode, vtable 0x7919b4 (only slot 0 overridden).
class MultiplayerManBattle : public MultiplayerGameMode {
public:
    MultiplayerManBattle(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_name, Wstring const & ini_file, bool flag, int value);
    virtual ~MultiplayerManBattle();
};

// Element type of the global pointer vectors 0xa27d78, 0xa27d90 and 0xa27da8 (0xa27da8 is the
// player list used by MultiplayerTeam::Is_Valid_Index); deleted without a destructor call.
// Provisional name and contents.
struct NodeNameType {
    int Unknown;
};

int OK_Cancel_Box(wchar_t const * message);
void Clear_Vector(DynamicVectorClass<NodeNameType *> * vector);

// ---- end of local declarations ----

// 0x5a3fd0: stores the id of the pressed control into the int that the dialog's DWL_USER points to.
BOOL CALLBACK MPLayer_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) {
        return result;
    }

    if (message == WM_COMMAND) {
        *(int *)GetWindowLongA(dialog, DWL_USER) = LOWORD(wparam);
    }
    return FALSE;
}

// 0x5a4020: true when the user answers OK.
#line 106 "C:\\RA2\\MPLayer.CPP"
int OK_Cancel_Box(wchar_t const * message)
{
    return WWMessageBox().Process(message, StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_CANCEL", NULL, __FILE__, __LINE__)) == 0;
}

// 0x5a4070: deletes every element, then clears the vector (virtual Clear); Westwood RA1 name and pointer form (m85 mplayer.h).
void Clear_Vector(DynamicVectorClass<NodeNameType *> * vector)
{
    for (int index = 0; index < vector->ActiveCount; index++) {
        delete (*vector)[index];
    }
    vector->Clear();
}

MultiplayerManBattle::MultiplayerManBattle(WideWstring const & name, WideWstring const & description,
    Wstring const & ini_name, Wstring const & ini_file, bool flag, int value) :
    MultiplayerGameMode(name, description, ini_name, ini_file, flag, value)
{
}

MultiplayerManBattle::~MultiplayerManBattle()
{
}
