// C:\RA2\Init.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Reconstructed so far: the shared header initializers and the keyboard command classes
// (CommandClass and its 56 subclasses) with the function that creates them (0x516930).
//
// The command classes are defined in Init.CPP itself: their string lookups pass "C:\RA2\Init.CPP"
// (0x7c69f0) and __LINE__ values 5689..7799. Their methods are inline (defined in the class
// bodies); the compiler emits them after Init.CPP's own functions, at 0x51a3e0..0x51d5df, together
// with the other inline/template functions that Init.CPP uses (0x51a280..0x51a3db CDFileClass,
// CCFileClass, INIClass, CCINIClass; 0x51d5e0.. vector and index templates). Execute bodies call
// the helpers of UICmnds.cpp.
//
// Generated file: edit W/analysis/level2/commands/Init.tmpl.cpp or members.cpp and run gen.py there.
// (level-2 1.001, merge1 2026-11-29: P is ahead of the template; apply claude_agents/merge1/result/commands/Init.tmpl.cpp
// and the 2026-11-18 #line note before regenerating.)
// Class names come from RTTI; all other names (slots 5..7, globals, helpers) are provisional.
#include "GAMECONST.H"
#include <stdio.h>
#include <wchar.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "ABSTRACT.H"
#include "POINT.H"
#include "SURFACE.H"
#include "BUFFER.H"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
wchar_t * Narrow_To_Wide(char const * text);    // 0x6eee20 (name provisional)

// Copy of the UICmnds.cpp vector templates (Add returns bool: 0x51d8a0 returns al).
template<class T> class VectorClass {
public:
    virtual ~VectorClass();
    virtual bool operator == (VectorClass<T> const & vector) const;
    virtual bool Resize(int newsize, T const * array = 0);
    virtual void Clear(void);
    virtual int ID(T const * ptr);
    virtual int ID(T const & object);
    virtual T GetItem(int index) const { return Vector[index]; } // level-2 1.001: m85 name (was Fetch)

    T & operator[](unsigned index) { return Vector[index]; }
    T const & operator[](unsigned index) const { return Vector[index]; }
    // level-2 1.001: the int overloads, as in Westwood VECTOR.H (src/m85/include/vector.h): Add's (*this)[ActiveCount++]
    // then needs no int -> unsigned conversion, which keeps Add at 141 front-end units; with 142 the 52 inline Add
    // expansions of Init_Commands left too little inline growth for the ScreenCapture constructor (merge1).
    T & operator[](int index) { return Vector[index]; }
    T const & operator[](int index) const { return Vector[index]; }
    int Length() const { return VectorMax; }

    T * Vector;
    int VectorMax;
    bool IsInitialized;
    bool IsAllocated;
};

template<class T> class DynamicVectorClass : public VectorClass<T> {
public:
    virtual bool Resize(int newsize, T const * array = 0);
    virtual void Clear(void);
    virtual int ID(T const * ptr) { return VectorClass<T>::ID(ptr); }
    virtual int ID(T const & object);

    int Count() const { return ActiveCount; }
    bool Add(T const & object);

    int ActiveCount;
    int GrowthStep;
};

template<class T> inline bool DynamicVectorClass<T>::Add(T const & object)
{
    if (ActiveCount >= Length()) {
        if ((IsAllocated || !VectorMax) && GrowthStep > 0) {
            if (!Resize(Length() + GrowthStep)) {
                return false;
            }
        } else {
            return false;
        }
    }
    (*this)[ActiveCount++] = object;
    return true;
}

// Index of (key, command) pairs: the Westwood INDEX.H / BSEARCH.H templates (text as in src/m85/include/index.h
// and bsearch.h, EA GPL release). level-2 1.001: merge1 2026-11-29: Init_Commands is defined in this TU, so its
// out-of-line IndexClass<int, CommandClass const *> members (Add_Index 0x51d8f0 and 0x510150, Remove_Index 0x51d9c0,
// Is_Present 0x51daa0) are emitted here as COMDATs, as in the executable.
template<class T>
T * Binary_Search(T * A, int n, T const & target)
{
    const T * pointer = A;
    int stride = n;

    while (0 < stride) {
        int const pivot = stride / 2;
        T const * const tryptr = pointer + pivot;

        if (target < *tryptr) {
            stride = pivot;
        } else {
            if (*tryptr == target) {
                return((T *) tryptr);
            }
            pointer = tryptr + 1;
            stride -= pivot + 1;
        }
    }
    return(NULL);
}

template<class INDEX, class T>
class IndexClass {
public:
    bool Add_Index(INDEX const & id, T const & data);
    bool Remove_Index(INDEX const & id);
    bool Is_Present(INDEX const & id) const;

private:
    struct NodeElement {
        NodeElement(void) {}        // Default constructor does nothing (by design).
        INDEX ID;                   // ID number (must be first element in this structure).
        T Data;                     // Data element assigned to this ID number.
        bool operator == (NodeElement const & rvalue) const {return(ID == rvalue.ID);}
        bool operator < (NodeElement const & rvalue) const {return(ID < rvalue.ID);}
    };

    NodeElement * IndexTable;
    int IndexCount;
    int IndexSize;
    mutable bool IsSorted;
    mutable NodeElement const * Archive;

    bool Increase_Table_Size(int amount);
    bool Is_Archive_Same(INDEX const & id) const;
    void Invalidate_Archive(void) const;
    void Set_Archive(NodeElement const * node) const;
    NodeElement const * Search_For_Node(INDEX const & id) const;
    static int __cdecl search_compfunc(void const * ptr, void const * ptr2);
};

template<class INDEX, class T>
bool IndexClass<INDEX, T>::Increase_Table_Size(int amount)
{
    if (amount < 0) return(false);

    NodeElement * table = new NodeElement[IndexSize + amount];
    if (table) {
        for (int index = 0; index < IndexCount; index++) {
            table[index] = IndexTable[index];
        }
        delete [] IndexTable;
        IndexTable = table;
        IndexSize += amount;
        Invalidate_Archive();
        return(true);
    }
    return(false);
}

template<class INDEX, class T>
bool IndexClass<INDEX, T>::Is_Present(INDEX const & id) const
{
    if (IndexCount == 0) {
        return(false);
    }
    if (Is_Archive_Same(id)) {
        return(true);
    }
    NodeElement const * nodeptr = Search_For_Node(id);
    if (nodeptr != 0) {
        Set_Archive(nodeptr);
        return(true);
    }
    return(false);
}

template<class INDEX, class T>
bool IndexClass<INDEX, T>::Is_Archive_Same(INDEX const & id) const
{
    if (Archive != 0 && Archive->ID == id) {
        return(true);
    }
    return(false);
}

template<class INDEX, class T>
void IndexClass<INDEX, T>::Invalidate_Archive(void) const
{
    Archive = 0;
}

template<class INDEX, class T>
void IndexClass<INDEX, T>::Set_Archive(NodeElement const * node) const
{
    Archive = node;
}

template<class INDEX, class T>
bool IndexClass<INDEX, T>::Add_Index(INDEX const & id, T const & data)
{
    if (IndexCount + 1 > IndexSize) {
        if (!Increase_Table_Size(IndexSize == 0 ? 10 : IndexSize)) {
            return(false);
        }
    }
    IndexTable[IndexCount].ID = id;
    IndexTable[IndexCount].Data = data;
    IndexCount++;
    IsSorted = false;
    return(true);
}

template<class INDEX, class T>
bool IndexClass<INDEX, T>::Remove_Index(INDEX const & id)
{
    NodeElement const * nodeptr = Search_For_Node(id);
    if (!nodeptr) {
        return(false);
    }
    int found_index = nodeptr - IndexTable;

    if (found_index != -1) {
        for (int index = found_index+1; index < IndexCount; index++) {
            IndexTable[index-1] = IndexTable[index];
        }
        IndexCount--;
        NodeElement fake;
        fake.ID = 0;
        fake.Data = T();
        IndexTable[IndexCount] = fake;      // zap last (now unused) element
        Invalidate_Archive();
        return(true);
    }
    return(false);
}

template<class INDEX, class T>
int __cdecl IndexClass<INDEX, T>::search_compfunc(void const * ptr1, void const * ptr2)
{
    if (*(int const *)ptr1 == *(int const *)ptr2) {
        return(0);
    }
    if (*(int const *)ptr1 < *(int const *)ptr2) {
        return(-1);
    }
    return(1);
}

template<class INDEX, class T>
typename IndexClass<INDEX, T>::NodeElement const * IndexClass<INDEX, T>::Search_For_Node(INDEX const & id) const
{
    if (IndexCount == 0) {
        return(0);
    }
    if (!IsSorted) {
        qsort(&IndexTable[0], IndexCount, sizeof(IndexTable[0]), search_compfunc);
        Invalidate_Archive();
        IsSorted = true;
    }
    NodeElement node;
    node.ID = id;
    return(Binary_Search(IndexTable, IndexCount, node));
}

class TechnoTypeClass;
class ObjectTypeClass;

// level-2 1.001 (link9): the Session stub (0xa255c8) is declared below NodeNameType: its members Messages / Players need
// MessageListClass and DynamicVectorClass<NodeNameType *> (the old separate globals SessionMessages, Players, Session_A256E4,
// TauntFlags and Session_A2793E were Session members, GUIDE W35 / W46; offsets probed in m85 session.h).







inline CoordStruct & operator -= (CoordStruct & a, CoordStruct const & b)
{
    a.X -= b.X;
    a.Y -= b.Y;
    a.Z -= b.Z;
    return a;
}

class CellClass { public:
    char Unknown0[0x11B];
    signed char Level;                          // +0x11b, height level (name provisional)
};

class ScenarioClass {
public:
    char Unknown0[0x2214];
    CellStruct Views[4];                        // +0x2214, view bookmarks (name provisional)
};
extern ScenarioClass * Scen;                    // 0xa255c0

// Object hierarchy (as in UICmnds.cpp); only the slots used here are named.
class ObjectClass : public AbstractClass {
public:
    virtual void Slot_024(); virtual void Slot_025(); virtual void Slot_026(); virtual void Slot_027();
    virtual void Slot_028(); virtual void Slot_029(); virtual void Slot_030(); virtual void Slot_031();
    virtual TechnoTypeClass * Techno_Type_Class() const;    // slot 32 (+0x80)
    virtual ObjectTypeClass * Class_Of() const;             // slot 33 (+0x84)
    virtual void Slot_034(); virtual void Slot_035(); virtual void Slot_036(); virtual void Slot_037();
    virtual bool Slot_038_Query() const;                    // slot 38 (+0x98), meaning unknown
    virtual bool Slot_039_Query() const;                    // slot 39 (+0x9c), meaning unknown
    virtual void Slot_040(); virtual void Slot_041(); virtual void Slot_042(); virtual void Slot_043();
    virtual void Slot_044(); virtual void Slot_045(); virtual void Slot_046(); virtual void Slot_047();
    virtual void Slot_048(); virtual void Slot_049(); virtual void Slot_050(); virtual void Slot_051();
    virtual void Slot_052(); virtual void Slot_053(); virtual void Slot_054(); virtual void Slot_055();
    virtual void Slot_056(); virtual void Slot_057(); virtual void Slot_058(); virtual void Slot_059();
    virtual void Slot_060(); virtual void Slot_061(); virtual void Slot_062(); virtual void Slot_063();
    virtual void Slot_064(); virtual void Slot_065(); virtual void Slot_066(); virtual void Slot_067();
    virtual void Slot_068(); virtual void Slot_069(); virtual void Slot_070(); virtual void Slot_071();
    virtual void Slot_072(); virtual void Slot_073(); virtual void Slot_074(); virtual void Slot_075();
    virtual void Slot_076(); virtual void Slot_077(); virtual void Slot_078(); virtual void Slot_079();
    virtual bool Select();                                  // slot 80 (+0x140)
    virtual void Unselect();                                // slot 81 (+0x144)
    virtual void Slot_082(); virtual void Slot_083(); virtual void Slot_084(); virtual void Slot_085();
    virtual void Slot_086(); virtual void Slot_087(); virtual void Slot_088(); virtual void Slot_089();
    virtual void Slot_090(); virtual void Slot_091(); virtual void Slot_092(); virtual void Slot_093();
    virtual void Slot_094(); virtual void Slot_095(); virtual void Slot_096(); virtual void Slot_097();
    virtual void Slot_098(); virtual void Slot_099(); virtual void Slot_100(); virtual void Slot_101();
    virtual void Slot_102(); virtual void Slot_103(); virtual void Slot_104(); virtual void Slot_105();
    virtual void Slot_106();
    virtual int Slot_107(int a, int b);                    // slot 107 (+0x1ac), meaning unknown
    virtual void Slot_108(); virtual void Slot_109(); virtual void Slot_110(); virtual void Slot_111();
    virtual void Slot_112(); virtual void Slot_113(); virtual void Slot_114(); virtual void Slot_115();

    char Unknown24[0x76 - 0x24];
    bool IsInLimbo;                             // +0x76 (name provisional)
    char Unknown77[0xAC - 0x77];
};

class TechnoClass : public ObjectClass {
public:
    char UnknownAC[0x1B4 - 0xAC];
    HouseClass * House;                         // +0x1b4
};

class BuildingTypeClass {
public:
    char Unknown0[0x1353];
    bool IsBaseCenter;                          // +0x1353, construction yard (name provisional)
};

class BuildingClass : public TechnoClass {
public:
    char Unknown1B8[0x32B - 0x1B8];
    bool Field_32B;                             // +0x32b (meaning unknown)
    char Unknown32C[0x418 - 0x32C];
    BuildingTypeClass * Class;                  // +0x418
};

class UnitTypeClass;
class UnitClass : public TechnoClass {
public:
    char Unknown1B8[0x5AC - 0x1B8];
    UnitTypeClass * Class;                      // +0x5ac
};

extern DynamicVectorClass<BuildingClass *> Buildings;  // 0xa28738 (name provisional)
extern DynamicVectorClass<UnitClass *> Units;          // 0x84e4c8 (name provisional)

struct TypeListStruct {
    int Unknown0;                               // layout unknown
};
class RulesClass {
public:
    char Unknown0[0x9D0];
    TypeListStruct BaseUnit;                    // +0x9d0 (name provisional)
};
extern RulesClass * Rule;                       // 0x821b88

inline bool operator == (CoordStruct const & a, CoordStruct const & b)
{
    return a.X == b.X && a.Y == b.Y && a.Z == b.Z;
}

inline bool operator != (CoordStruct const & a, CoordStruct const & b)
{
    return a.X != b.X || a.Y != b.Y || a.Z != b.Z;
}
class TextLabelClass; enum TextPrintType {};    // m85 txtlabel.h, dialog.hh (flag values passed as numbers)
class MessageListClass {
public:
    TextLabelClass * Add_Message(wchar_t const * name, int id, wchar_t const * text, int color,
        TextPrintType style, int timeout, bool flag);     // 0x5b1980
};
// level-2 1.001 (link9): SessionMessages (0xa25fa0) is Session.Messages (Session + 0x9d8, m85 session.h)

// Sidebar strip (column) of 0xe64 bytes; four of them at Map + 0x1540.
class StripClass {
public:
    bool Is_Tab_Enabled() const;                // 0x676e90 (name provisional)
    char Data[0xE64];
};

class Object_A28E20;
extern Object_A28E20 Object_A28E20_Instance;    // 0xa28e20 (meaning unknown)
enum GScreenRedrawFlags { GS_REDRAW_DIRTY, GS_REDRAW_TACTICAL, GS_REDRAW_ALL };    // m85 gscreen.h
class GScreenClass {
public:
    virtual void Flag_To_Redraw(GScreenRedrawFlags flags);  // 0x4e0030
};
class MapClass : public GScreenClass { public: CellClass & operator [] (CoordStruct const & coord) const; int Get_Height_GL(CoordStruct const & coord); }; class DisplayClass : public MapClass { public: ObjectClass * Next_Object(ObjectClass * object) const; ObjectClass * Prev_Object(ObjectClass * object) const;   // m85 map.h / display.h; only the methods called here (Next/Prev_Object 0x49a3b0 / 0x49a450)
    void Sell_Mode_Control(int control);        // 0x49c560 (-1 toggles sell mode)
    void Waypoint_Mode_Control(int control, bool flag);   // 0x49c600
    ObjectClass * Object_To_Follow() const;     // 0x49e970
    void Power_Mode_Control(int control);       // 0x49c720
    void Repair_Mode_Control(int control);      // 0x49c7c0 (-1 toggles repair mode)
    void Center_Map();                          // 0x49e0e0
    void Set_To_Follow(ObjectClass * object);   // 0x49e990
    Cell Set_Cursor_Pos(Cell const & pos);      // 0x4992b0 (m85 display.h; Init passes the object at 0xa28e20 as the cell)
}; class SidebarClass : public DisplayClass { public: void Select_Tab(int tab); bool Scroll(bool up, int column); bool Page(bool up, int column); }; class MouseClass : public SidebarClass { public:   // Select_Tab 0x673150 (m85 sidebar.h)
    // 0x49a3b0 / 0x49a450: DisplayClass::Next_Object / Prev_Object (above)

    // 0x49e970 / 0x49e990 / 0x673150: DisplayClass::Object_To_Follow, Set_To_Follow and SidebarClass::Select_Tab (above)
    // 0x4992b0: DisplayClass::Set_Cursor_Pos (above)
    // 0x545490 / 0x557070: MapClass::operator [] and Get_Height_GL (above)

    // 0x672590 / 0x672650: SidebarClass::Scroll / Page (above), column -1 = both


    char Unknown4[0x11A4 - 0x4];
    int Field_11A4;                             // +0x11a4 (meaning unknown)
    char Unknown11A8[0x1540 - 0x11A8];
    StripClass Column[4];                       // +0x1540
};
extern MouseClass Map;                          // 0x81a820

class Tactical {
public:
    void Set_Tactical_Position(CoordStruct const & coord);  // 0x69bcf0 (name provisional)
    Point2D Get_Relative_Tactical_Position();   // 0x69be10 (m85 tactical.h)
    CellStruct Pixel_To_Cell(Point2D const & pixel);        // 0x69c210 (m85 tactical.h)
};
extern Tactical * TacticalMap;             // 0x821cac

extern DynamicVectorClass<ObjectClass *> CurrentObject;    // 0xa288a0 (name provisional)
extern CellStruct LastRadarEventCell;               // 0xa9e2e0, last radar event (name provisional)
extern bool ExtraSyncInfo;                      // 0xa9de44 (name provisional)
extern bool CursorCheat;                        // 0xa292fc (name provisional)
void Unselect_All();                            // 0x482960 (Conquer.CPP)
bool Queue_Options();                           // 0x61b0e0 (m85 name)
bool Queue_PageUser();                          // 0x61b190 (m85 name)
bool Init_Hotkeys();                            // 0x5187b0, reads KEYBOARD.INI (src/m85/src/init.cpp)

// Network game data used by the Taunt command: the session player list entry and the Session object.
struct NodeNameType {
    wchar_t Name[0x24];                         // +0x00
    unsigned char Color;                        // +0x48 (name provisional)
    unsigned char Field_49;                     // +0x49, house colour index (name provisional)
};
class SessionClass { public: int Type; /* +0x000, 0 = single player, 3/4 = network games */ char Unknown4[0x11C - 0x4]; int PrefColor; /* +0x11c, was Session_A256E4 */ char Unknown120[0x62C - 0x120]; bool IsDebugAllowed; /* +0x62c (name provisional) */ bool IsDebugInfo; /* +0x62d, multiplayer debug display (name provisional) */
    char Unknown62E[0x9D8 - 0x62E]; MessageListClass Messages; /* +0x9d8, was SessionMessages */ char Unknown9D9[0x1E7E - 0x9D9]; bool PlayerChatEnabled[8]; bool LANTaunts; bool WOLTaunts; /* +0x1e7e..0x1e87, was TauntFlags[10] */
    char Unknown1E88[0x2376 - 0x1E88]; wchar_t GameName[20]; /* +0x2376, was Session_A2793E */ char Unknown239E[0x27E0 - 0x239E]; DynamicVectorClass<NodeNameType *> Players; /* +0x27e0 */
};  extern SessionClass Session;                // 0xa255c8 (see Event.CPP and UICmnds.cpp)
unsigned long Compute_Name_CRC(wchar_t * name);  // 0x5b6c30 (NetDlg.CPP)
char * Wide_To_Narrow(wchar_t const * text);    // 0x6eedc0 (name provisional)
int Play_Taunt(char taunt);                     // 0x70ab70 (m85 vox.cpp)

class HouseTypeClass {
public:
    char Unknown0[0x1A5];
    bool Field_1A5;                             // +0x1a5 (meaning unknown)
};

class HouseClass : public AbstractClass {
public:
    bool Is_Player_Control() const;             // 0x4f47b0 (name provisional)
    UnitTypeClass * Func_4EEBF0(TypeListStruct & list) const;   // 0x4eebf0 (meaning unknown)

    char Unknown24[0x34 - 0x24];
    HouseTypeClass * Class;                     // +0x34
    char Unknown38[0x228 - 0x38];
    int CurUnits;                               // +0x228 (name provisional)
    char Unknown22C[0x230 - 0x22C];
    int CurBuildings;                           // +0x230 (name provisional)
    char Unknown234[0x15F16 - 0x234];
    wchar_t IniName[1];                         // +0x15f16, player name (name provisional)
};
extern DynamicVectorClass<HouseClass *> Houses; // 0xa1a5c8 (name provisional)
extern HouseClass * PlayerPtr;                  // 0xa1e0e4

// Network connection manager at 0xa285c8 (class name unknown; methods as in Westwood's IPX manager).
class IPXManagerClass {
public:
    virtual int Num_Connections();              // 0x524450 (virtual: m85 ipxmgr.h)
    virtual int Connection_ID(int index);       // 0x524460 (virtual: m85 ipxmgr.h)
    wchar_t * Connection_Name(int id);          // 0x524480
    class IPXAddressClass * Connection_Address(int id);   // 0x5244c0
    int Send_Global_Message(void * buf, int buflen, int ack_req, IPXAddressClass * address);  // 0x524560
    virtual int Service();                      // 0x524890 (virtual: m85 ipxmgr.h)
};
extern IPXManagerClass Ipx;              // 0xa285c8

// Part of the network packet built by the Taunt command (0x39 bytes are sent).
#pragma pack(push, 1)
struct TauntPacketType {
    int Command;                                // +0x00, 0x1d = taunt
    char Name[0x2C];                            // +0x04, sender name
    union {
        struct {
            unsigned char Number:4;             // +0x30, taunt 1..8
            unsigned char Color:4;
        } Bits;
        unsigned char Value;
    } Taunt;
    int Field_31;                               // +0x31
    int Field_35;                               // +0x35
    char Unknown39[0x1C8 - 0x39];
};
#pragma pack(pop)

// File classes (RTTI: CCFileClass : CDFileClass : BufferIOFileClass : RawFileClass : FileClass,
// 17 slots). Only what the screen capture uses; slot names follow the Westwood FileClass.
class BufferIOFileClass {
public:
    virtual ~BufferIOFileClass();               // 0x42f250
    virtual char const * File_Name() const;
    virtual char const * Set_Name(char const * filename);
    virtual int Create();
    virtual int Delete();
    virtual bool Is_Available(int forced = 0);  // slot 5
    char Unknown4[0x54 - 0x4];
};

class CDFileClass : public BufferIOFileClass {
public:
    virtual ~CDFileClass() {}                   // out-of-line copy 0x51a280
};

class CCFileClass : public CDFileClass {
public:
    CCFileClass(char const * filename);         // 0x468b70
    virtual ~CCFileClass() { Position = 0; }    // out-of-line copy 0x51a290

    Buffer Data;                           // +0x54
    long Position;                              // +0x60
};

class PaletteClass;
extern PaletteClass GamePalette;                // 0x820150 (name provisional)
int Write_PCX_File(CCFileClass & file, Surface & pic, PaletteClass * palette);   // 0x755a60 (name provisional)

class Mouse {
public:
    virtual void Slot_0(); virtual void Slot_1(); virtual void Slot_2();
    virtual void Hide_Mouse();                  // slot 3 (name provisional)
    virtual void Show_Mouse();                  // slot 4 (name provisional)
};
extern Mouse * MouseCursor;                     // 0x821fa8 (ra2 TU_40FD00.cpp)
extern Surface * HiddenSurface;                // 0x821c94 (name provisional)
extern Surface * VisibleSurface;                 // 0x821c90 (name provisional)
extern HWND MainWindow;                         // 0xb0de50 (name provisional)

// UICmnds.cpp helpers called by the Execute bodies.
void Deploy_Command();                          // 0x6ea930
void Guard_Command();                           // 0x6eab00
void Stop_Command();                            // 0x6eabb0
void All_To_Cheer_Command();                    // 0x6eac40
void Scatter_Command();                         // 0x6eacf0
void Create_Team_Command(int team);             // 0x6ead70
void Select_Team_Command(int team);             // 0x6eae60
void Center_Team_Command(int team);             // 0x6eaf40
void Add_Team_Command(int team);                // 0x6eb060
void Alliance_Command();                        // 0x6eb1f0
void Delete_Command();                          // 0x6eb300
void Place_Beacon_Command();                    // 0x6eb320
void Planning_Mode_Begin(bool flag);            // 0x6eb330
void Planning_Mode_End(bool flag);              // 0x6eb350
void Combatant_Select_Command(bool clear);      // 0x6ebb60
void Type_Select_Key_Down();                    // 0x6ec490
void Type_Select_Key_Up();                      // 0x6ec4b0
void Health_Nav_Command(bool clear);            // 0x6ec9c0
void Veterancy_Nav_Command(bool clear);         // 0x6eccf0

// ---- end of local declarations ----

// Key number modifier bits (WWKeyboardClass key numbers).
enum {
    KN_SHIFT_BIT = 0x100,
    KN_CTRL_BIT = 0x200,
    KN_ALT_BIT = 0x400,
    KN_RLSE_BIT = 0x800
};

// .bss
static char NameBuffer[0x84];                   // 0xa290dc (size: the next separate retail object, this module's COORD_NONE copy, starts at 0xa29160; was 0xA0, linkdefs1)
static wchar_t UINameBuffer[0x82];              // 0xa2917c (size: the next separate retail object, Radians45, starts at 0xa29280; was 0xC0, linkdefs1)

// .data
static int LastTauntTime = -1;                  // 0x7c666c

/*
**  Keyboard command (RTTI .?AVCommandClass@@, vtable 0x78f3ec, 9 slots). The pure slots point
**  to 0x4b85d0. Slot names provisional.
*/
class CommandClass {
public:
    virtual ~CommandClass() {}
    virtual char const * Get_Name() const = 0;              // slot 1, INI entry name
    virtual wchar_t const * Get_UI_Name() const { return Get_Description(); }   // slot 2
    virtual wchar_t const * Get_Category() const = 0;       // slot 3
    virtual wchar_t const * Get_Description() const = 0;    // slot 4
    virtual bool Uses_Modifiers(int key) const { return false; }                // slot 5
    virtual bool Accepts_Key(int key) const { return (key & KN_RLSE_BIT) == 0; } // slot 6
    virtual bool Virtual_07(int key) const { return false; }                    // slot 7
    virtual void Execute(int key) const = 0;                // slot 8
};

// Shared bodies of the View and SetView commands (the original repeats them per class).
inline void Jump_To_View(int index)
{
    CellStruct const & cell = Scen->Views[index];
    CoordStruct coord(cell.X * 256 + 128, cell.Y * 256 + 128, 0);
    coord.Z = Map.Get_Height_GL(coord);
    TacticalMap->Set_Tactical_Position(coord);
    if (Map.Field_11A4) {
        Map.Set_Cursor_Pos((Cell const &)Object_A28E20_Instance);
    }
}

inline void Set_View(int index)
{
    Point2D pixel = TacticalMap->Get_Relative_Tactical_Position();
    Scen->Views[index] = TacticalMap->Pixel_To_Cell(pixel);
}

// RTTI .?AVCreateTeamCommandClass@@, vtable 0x78ec6c
class CreateTeamCommandClass : public CommandClass {
public:
    CreateTeamCommandClass(int number) : Number(number) {}
    virtual char const * Get_Name() const
    {
        sprintf(NameBuffer, "TeamCreate_%d", Number);
        return NameBuffer;
    }
    virtual wchar_t const * Get_UI_Name() const
    {
#line 5689 "C:\\RA2\\Init.CPP"
        swprintf(UINameBuffer, StringTable::LoadString("TXT_CREATE_TEAM", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
#line 5691
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_TEAM", NULL, __FILE__, __LINE__); }
    virtual wchar_t const * Get_Description() const
    {
#line 5693
        swprintf(UINameBuffer, StringTable::LoadString("TXT_CREATE_TEAM_DESC", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
    virtual void Execute(int) const { Create_Team_Command(Number); }

    int Number;                                 // +0x04, team or taunt number 1..10
};

// RTTI .?AVSetStructureTabCommandClass@@, vtable 0x78ed0c
class SetStructureTabCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "StructureTab"; }
#line 5710
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_STRUCTURE_TAB", NULL, __FILE__, __LINE__); }
#line 5712
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 5714
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_STRUCTURE_TAB_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { if (Map.Column[0].Is_Tab_Enabled()) Map.Select_Tab(0); }
};

// RTTI .?AVSetDefenseTabCommandClass@@, vtable 0x78ece4
class SetDefenseTabCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "DefenseTab"; }
#line 5731
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_DEFENSE_TAB", NULL, __FILE__, __LINE__); }
#line 5733
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 5735
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_DEFENSE_TAB_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { if (Map.Column[1].Is_Tab_Enabled()) Map.Select_Tab(1); }
};

// RTTI .?AVSetInfantryTabCommandClass@@, vtable 0x78ec94
class SetInfantryTabCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "InfantryTab"; }
#line 5752
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_INFANTRY_TAB", NULL, __FILE__, __LINE__); }
#line 5754
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 5756
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_INFANTRY_TAB_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { if (Map.Column[2].Is_Tab_Enabled()) Map.Select_Tab(2); }
};

// RTTI .?AVSetUnitTabCommandClass@@, vtable 0x78ecbc
class SetUnitTabCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "UnitTab"; }
#line 5773
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_UNIT_TAB", NULL, __FILE__, __LINE__); }
#line 5775
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 5777
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_UNIT_TAB_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { if (Map.Column[3].Is_Tab_Enabled()) Map.Select_Tab(3); }
};

// RTTI .?AVSelectTeamCommandClass@@, vtable 0x78f414
class SelectTeamCommandClass : public CommandClass {
public:
    SelectTeamCommandClass(int number) : Number(number) {}
    virtual char const * Get_Name() const
    {
        sprintf(NameBuffer, "TeamSelect_%d", Number);
        return NameBuffer;
    }
    virtual wchar_t const * Get_UI_Name() const
    {
#line 5806
        swprintf(UINameBuffer, StringTable::LoadString("TXT_SELECT_TEAM", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
#line 5808
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_TEAM", NULL, __FILE__, __LINE__); }
    virtual wchar_t const * Get_Description() const
    {
#line 5810
        swprintf(UINameBuffer, StringTable::LoadString("TXT_SELECT_TEAM_DESC", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
    virtual void Execute(int) const { Select_Team_Command(Number); }

    int Number;                                 // +0x04, team or taunt number 1..10
};

// RTTI .?AVAddTeamCommandClass@@, vtable 0x78f43c
class AddTeamCommandClass : public CommandClass {
public:
    AddTeamCommandClass(int number) : Number(number) {}
    virtual char const * Get_Name() const
    {
        sprintf(NameBuffer, "TeamAddSelect_%d", Number);
        return NameBuffer;
    }
    virtual wchar_t const * Get_UI_Name() const
    {
#line 5840
        swprintf(UINameBuffer, StringTable::LoadString("TXT_ADD_SELECT_TEAM", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
#line 5842
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_TEAM", NULL, __FILE__, __LINE__); }
    virtual wchar_t const * Get_Description() const
    {
#line 5844
        swprintf(UINameBuffer, StringTable::LoadString("TXT_ADD_SELECT_TEAM_DESC", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
    virtual void Execute(int) const { Add_Team_Command(Number); }

    int Number;                                 // +0x04, team or taunt number 1..10
};

// RTTI .?AVCenterTeamCommandClass@@, vtable 0x78f464
class CenterTeamCommandClass : public CommandClass {
public:
    CenterTeamCommandClass(int number) : Number(number) {}
    virtual char const * Get_Name() const
    {
        sprintf(NameBuffer, "TeamCenter_%d", Number);
        return NameBuffer;
    }
    virtual wchar_t const * Get_UI_Name() const
    {
#line 5875
        swprintf(UINameBuffer, StringTable::LoadString("TXT_CENTER_TEAM", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
#line 5877
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_TEAM", NULL, __FILE__, __LINE__); }
    virtual wchar_t const * Get_Description() const
    {
#line 5879
        swprintf(UINameBuffer, StringTable::LoadString("TXT_CENTER_TEAM_DESC", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
    virtual void Execute(int) const { Center_Team_Command(Number); }

    int Number;                                 // +0x04, team or taunt number 1..10
};

// RTTI .?AVTauntCommandClass@@, vtable 0x78f48c
class TauntCommandClass : public CommandClass {
public:
    TauntCommandClass(int number) : Number(number) {}
    virtual char const * Get_Name() const
    {
        sprintf(NameBuffer, "Taunt_%d", Number);
        return NameBuffer;
    }
    virtual wchar_t const * Get_UI_Name() const
    {
#line 5914
        swprintf(UINameBuffer, StringTable::LoadString("TXT_TAUNT_NUMBER", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
#line 5919
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_TAUNT", NULL, __FILE__, __LINE__); }
    virtual wchar_t const * Get_Description() const
    {
#line 5923
        swprintf(UINameBuffer, StringTable::LoadString("TXT_TAUNT_DESC", NULL, __FILE__, __LINE__), Number);
        return UINameBuffer;
    }
    virtual void Execute(int key) const;

    int Number;                                 // +0x04, team or taunt number 1..10
};

// RTTI .?AVNextObjectCommandClass@@, vtable 0x78edfc
class NextObjectCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "NextObject"; }
#line 6010
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_NEXT_OBJECT", NULL, __FILE__, __LINE__); }
#line 6012
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6014
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_NEXT_OBJECT_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        Map.Power_Mode_Control(0);
        Map.Waypoint_Mode_Control(0, 0);
        Map.Repair_Mode_Control(0);
        Map.Sell_Mode_Control(0);
        ObjectClass * object = Map.Next_Object(CurrentObject.Count() ? CurrentObject[0] : NULL);
        if (object) {
            Unselect_All();
            object->Select();
            Map.Center_Map();
            Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
        }
    }
};

// RTTI .?AVPlanningModeCommandClass@@, vtable 0x78edd4
class PlanningModeCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "PlanningMode"; }
#line 6064
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:PlanningMode", NULL, __FILE__, __LINE__); }
#line 6066
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6068
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:PlanningModeDesc", NULL, __FILE__, __LINE__); }
    virtual bool Uses_Modifiers(int key) const { return (key & KN_SHIFT_BIT) || (key & KN_CTRL_BIT) || (key & KN_ALT_BIT); }
    virtual bool Accepts_Key(int) const { return true; }
    virtual bool Virtual_07(int key) const { return (key & KN_RLSE_BIT) == 0; }
    virtual void Execute(int key) const
    {
        if (key & KN_RLSE_BIT) {
            Planning_Mode_End(false);
        } else {
            Planning_Mode_Begin(false);
        }
    }
};

// RTTI .?AVCombatantSelectCommandClass@@, vtable 0x78edac
class CombatantSelectCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "CombatantSelect"; }
#line 6148
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:CombatantSelect", NULL, __FILE__, __LINE__); }
#line 6150
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6152
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:CombatantSelectDesc", NULL, __FILE__, __LINE__); }
    virtual bool Uses_Modifiers(int key) const { return (key & KN_SHIFT_BIT) != 0; }
    virtual void Execute(int key) const { Combatant_Select_Command((key & KN_SHIFT_BIT) == 0); }
};

// RTTI .?AVTypeSelectCommandClass@@, vtable 0x78ed84
class TypeSelectCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "TypeSelect"; }
#line 6174
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:TypeSelect", NULL, __FILE__, __LINE__); }
#line 6176
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6178
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:TypeSelectDesc", NULL, __FILE__, __LINE__); }
    virtual bool Uses_Modifiers(int key) const { return (key & KN_SHIFT_BIT) != 0; }
    virtual bool Accepts_Key(int) const { return true; }
    virtual bool Virtual_07(int key) const { return (key & KN_RLSE_BIT) == 0; }
    virtual void Execute(int key) const
    {
        if (key & KN_RLSE_BIT) {
            Type_Select_Key_Up();
        } else {
            Type_Select_Key_Down();
        }
    }
};

// RTTI .?AVHealthNavCommandClass@@, vtable 0x78ed5c
class HealthNavCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "HealthNav"; }
#line 6212
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:HealthNavigation", NULL, __FILE__, __LINE__); }
#line 6214
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6216
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:HealthNavigationDesc", NULL, __FILE__, __LINE__); }
    virtual bool Uses_Modifiers(int key) const { return (key & KN_SHIFT_BIT) != 0; }
    virtual void Execute(int key) const { Health_Nav_Command((key & KN_SHIFT_BIT) == 0); }
};

// RTTI .?AVVeterancyNavCommandClass@@, vtable 0x78ed34
class VeterancyNavCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "VeterancyNav"; }
#line 6238
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:VetNavigation", NULL, __FILE__, __LINE__); }
#line 6240
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6242
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:VetNavigationDesc", NULL, __FILE__, __LINE__); }
    virtual bool Uses_Modifiers(int key) const { return (key & KN_SHIFT_BIT) != 0; }
    virtual void Execute(int key) const { Veterancy_Nav_Command((key & KN_SHIFT_BIT) == 0); }
};

// RTTI .?AVPrevObjectCommandClass@@, vtable 0x78ee24
class PrevObjectCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "PreviousObject"; }
#line 6301
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_PREV_OBJECT", NULL, __FILE__, __LINE__); }
#line 6303
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6305
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_PREV_OBJECT_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        Map.Power_Mode_Control(0);
        Map.Waypoint_Mode_Control(0, 0);
        Map.Repair_Mode_Control(0);
        Map.Sell_Mode_Control(0);
        ObjectClass * object = Map.Prev_Object(CurrentObject.Count() ? CurrentObject[0] : NULL);
        if (object) {
            Unselect_All();
            object->Select();
            Map.Center_Map();
            Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
        }
    }
};

// RTTI .?AVStopCommandClass@@, vtable 0x78ee9c
class StopCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "StopObject"; }
#line 6342
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_STOP_OBJECT", NULL, __FILE__, __LINE__); }
#line 6344
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6346
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_STOP_OBJECT_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Stop_Command(); }
};

// RTTI .?AVAllToCheerCommandClass@@, vtable 0x78ee74
class AllToCheerCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "AllToCheer"; }
#line 6360
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:AllCheer", NULL, __FILE__, __LINE__); }
#line 6362
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6364
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:AllCheerDesc", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { All_To_Cheer_Command(); }
};

// RTTI .?AVDeployCommandClass@@, vtable 0x78ee4c
class DeployCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "DeployObject"; }
#line 6387
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_DEPLOY_OBJECT", NULL, __FILE__, __LINE__); }
#line 6389
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6391
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_DEPLOY_OBJECT_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Deploy_Command(); }
};

// RTTI .?AVGuardCommandClass@@, vtable 0x78eec4
class GuardCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "GuardObject"; }
#line 6415
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_GUARD", NULL, __FILE__, __LINE__); }
#line 6417
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6419
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_GUARD_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Guard_Command(); }
};

// RTTI .?AVScatterCommandClass@@, vtable 0x78eeec
class ScatterCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ScatterObject"; }
#line 6444
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SCATTER", NULL, __FILE__, __LINE__); }
#line 6446
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6448
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SCATTER_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Scatter_Command(); }
};

// RTTI .?AVCenterViewCommandClass@@, vtable 0x78ef14
class CenterViewCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "CenterView"; }
#line 6471
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_CENTER_VIEW", NULL, __FILE__, __LINE__); }
#line 6473
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6475
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_CENTER_VIEW_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        if (CurrentObject.Count() > 0) {
            Map.Center_Map();
            Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
        }
    }
};

// RTTI .?AVCenterBaseCommandClass@@, vtable 0x78ef3c
class CenterBaseCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "CenterBase"; }
#line 6502
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_CENTER_BASE", NULL, __FILE__, __LINE__); }
#line 6504
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_SELECTION", NULL, __FILE__, __LINE__); }
#line 6506
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_CENTER_BASE_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int key) const;
};

// RTTI .?AVAllianceCommandClass@@, vtable 0x78ef64
class AllianceCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ToggleAlliance"; }
#line 6587
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_ALLIANCE", NULL, __FILE__, __LINE__); }
#line 6589
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_CONTROL", NULL, __FILE__, __LINE__); }
#line 6591
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_ALLIANCE_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Alliance_Command(); }
};

// RTTI .?AVToggleRepairCommandClass@@, vtable 0x78ef8c
class ToggleRepairCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ToggleRepair"; }
#line 6646
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_REPAIR_MODE", NULL, __FILE__, __LINE__); }
#line 6648
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6650
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_REPAIR_MODE_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Repair_Mode_Control(-1); }
};

// RTTI .?AVToggleSellCommandClass@@, vtable 0x78efb4
class ToggleSellCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ToggleSell"; }
#line 6672
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SELL_MODE", NULL, __FILE__, __LINE__); }
#line 6674
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6676
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SELL_MODE_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Sell_Mode_Control(-1); }
};

// RTTI .?AVBeaconPlacementCommandClass@@, vtable 0x78efdc
class BeaconPlacementCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "PlaceBeacon"; }
#line 6715
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_PLACE_BEACON", NULL, __FILE__, __LINE__); }
#line 6717
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6719
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_PLACE_BEACON_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        if (Session.Type != 0 && Session.Type != 5) {
            Place_Beacon_Command();
        }
    }
};

// RTTI .?AVCenterREventCommandClass@@, vtable 0x78f004
class CenterREventCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "CenterOnRadarEvent"; }
#line 6738
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_RADAR_EVENT", NULL, __FILE__, __LINE__); }
#line 6740
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6742
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_RADAR_EVENT_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        CellStruct cell = LastRadarEventCell;
        if (cell.X || cell.Y) {
            CoordStruct coord(cell.X * 256 + 128, cell.Y * 256 + 128, 0);
            int height = (Map[coord].Level * 256) / 2;
            coord -= CoordStruct(height, height, 0);
            TacticalMap->Set_Tactical_Position(coord);
            if (Map.Field_11A4) {
                Map.Set_Cursor_Pos((Cell const &)Object_A28E20_Instance);
            }
        }
    }
};

// RTTI .?AVSidebarUpCommandClass@@, vtable 0x78f1e4
class SidebarUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SidebarUp"; }
#line 6809
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SIDEBAR_UP", NULL, __FILE__, __LINE__); }
#line 6811
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6813
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SIDEBAR_UP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(true, -1); }
};

// RTTI .?AVLSidebarUpCommandClass@@, vtable 0x78f1bc
class LSidebarUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "LeftSidebarUp"; }
#line 6835
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_LSIDEBAR_UP", NULL, __FILE__, __LINE__); }
#line 6837
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6839
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_LSIDEBAR_UP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(true, 0); }
};

// RTTI .?AVRSidebarUpCommandClass@@, vtable 0x78f194
class RSidebarUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "RightSidebarUp"; }
#line 6862
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_RSIDEBAR_UP", NULL, __FILE__, __LINE__); }
#line 6864
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6866
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_RSIDEBAR_UP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(true, 1); }
};

// RTTI .?AVSidebarPageUpCommandClass@@, vtable 0x78f0f4
class SidebarPageUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SidebarPageUp"; }
#line 6888
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SIDEBAR_PGUP", NULL, __FILE__, __LINE__); }
#line 6890
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6892
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SIDEBAR_PGUP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(true, -1); }
};

// RTTI .?AVLSidebarPageUpCommandClass@@, vtable 0x78f0cc
class LSidebarPageUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "LeftSidebarPageUp"; }
#line 6906
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_LSIDEBAR_PGUP", NULL, __FILE__, __LINE__); }
#line 6908
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6910
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_LSIDEBAR_PGUP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(true, 0); }
};

// RTTI .?AVRSidebarPageUpCommandClass@@, vtable 0x78f0a4
class RSidebarPageUpCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "RightSidebarPageUp"; }
#line 6924
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_RSIDEBAR_PGUP", NULL, __FILE__, __LINE__); }
#line 6926
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6928
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_RSIDEBAR_PGUP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(true, 1); }
};

// RTTI .?AVSidebarDownCommandClass@@, vtable 0x78f16c
class SidebarDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SidebarDown"; }
#line 6950
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SIDEBAR_DOWN", NULL, __FILE__, __LINE__); }
#line 6952
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6954
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SIDEBAR_DOWN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(false, -1); }
};

// RTTI .?AVLSidebarDownCommandClass@@, vtable 0x78f144
class LSidebarDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "LeftSidebarDown"; }
#line 6976
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_LSIDEBAR_DOWN", NULL, __FILE__, __LINE__); }
#line 6978
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6980
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_LSIDEBAR_DOWN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(false, 0); }
};

// RTTI .?AVRSidebarDownCommandClass@@, vtable 0x78f11c
class RSidebarDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "RightSidebarDown"; }
#line 7003
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_RSIDEBAR_DOWN", NULL, __FILE__, __LINE__); }
#line 7005
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7007
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_RSIDEBAR_DOWN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Scroll(false, 1); }
};

// RTTI .?AVSidebarPageDownCommandClass@@, vtable 0x78f07c
class SidebarPageDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SidebarPageDown"; }
#line 7029
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SIDEBAR_PGDN", NULL, __FILE__, __LINE__); }
#line 7031
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7033
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SIDEBAR_PGDN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(false, -1); }
};

// RTTI .?AVLSidebarPageDownCommandClass@@, vtable 0x78f054
class LSidebarPageDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "LeftSidebarPageDown"; }
#line 7047
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_LSIDEBAR_PGDN", NULL, __FILE__, __LINE__); }
#line 7049
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7051
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_LSIDEBAR_PGDN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(false, 0); }
};

// RTTI .?AVRSidebarPageDownCommandClass@@, vtable 0x78f02c
class RSidebarPageDownCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "RightSidebarPageDown"; }
#line 7065
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_RSIDEBAR_PGDN", NULL, __FILE__, __LINE__); }
#line 7067
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7069
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_RSIDEBAR_PGDN_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Map.Page(false, 1); }
};

// RTTI .?AVOptionsCommandClass@@, vtable 0x78f20c
class OptionsCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "Options"; }
#line 7092
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_OPTIONS", NULL, __FILE__, __LINE__); }
#line 7094
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7096
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_OPTIONS_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Queue_Options(); }
};

// RTTI .?AVView1CommandClass@@, vtable 0x78f34c
class View1CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "View1"; }
#line 7269
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK1", NULL, __FILE__, __LINE__); }
#line 7271
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7273
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK1_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Jump_To_View(0); }
};

// RTTI .?AVView2CommandClass@@, vtable 0x78f324
class View2CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "View2"; }
#line 7305
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK2", NULL, __FILE__, __LINE__); }
#line 7307
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7309
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK2_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Jump_To_View(1); }
};

// RTTI .?AVView3CommandClass@@, vtable 0x78f2fc
class View3CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "View3"; }
#line 7341
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK3", NULL, __FILE__, __LINE__); }
#line 7343
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7345
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK3_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Jump_To_View(2); }
};

// RTTI .?AVView4CommandClass@@, vtable 0x78f2d4
class View4CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "View4"; }
#line 7377
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK4", NULL, __FILE__, __LINE__); }
#line 7379
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7381
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_VIEW_BOOKMARK4_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Jump_To_View(3); }
};

// RTTI .?AVSetView1CommandClass@@, vtable 0x78f2ac
class SetView1CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SetView1"; }
#line 7413
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SET_BOOKMARK1", NULL, __FILE__, __LINE__); }
#line 7415
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7417
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SET_BOOKMARK1_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Set_View(0); }
};

// RTTI .?AVSetView2CommandClass@@, vtable 0x78f284
class SetView2CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SetView2"; }
#line 7440
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SET_BOOKMARK2", NULL, __FILE__, __LINE__); }
#line 7442
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7444
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SET_BOOKMARK2_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Set_View(1); }
};

// RTTI .?AVSetView3CommandClass@@, vtable 0x78f25c
class SetView3CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SetView3"; }
#line 7467
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SET_BOOKMARK3", NULL, __FILE__, __LINE__); }
#line 7469
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7471
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SET_BOOKMARK3_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Set_View(2); }
};

// RTTI .?AVSetView4CommandClass@@, vtable 0x78f234
class SetView4CommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "SetView4"; }
#line 7494
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SET_BOOKMARK4", NULL, __FILE__, __LINE__); }
#line 7496
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7498
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SET_BOOKMARK4_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Set_View(3); }
};

// RTTI .?AVFollowCommandClass@@, vtable 0x78f374
class FollowCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "Follow"; }
#line 7521
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_FOLLOW", NULL, __FILE__, __LINE__); }
#line 7523
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7525
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_FOLLOW_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        if (CurrentObject.Count() && !Map.Object_To_Follow()) {
            Map.Set_To_Follow(CurrentObject[0]);
        } else {
            Map.Set_To_Follow(NULL);
        }
    }
};

// RTTI .?AVScreenCaptureCommandClass@@, vtable 0x78ec44
class ScreenCaptureCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ScreenCapture"; }
#line 7633
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7634
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_SCRNCAP", NULL, __FILE__, __LINE__); }
#line 7635
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_SCRNCAP_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int key) const;
};

// RTTI .?AVMultiplayerDebugCommandClass@@, vtable 0x78f3c4
class MultiplayerDebugCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "MultiplayerDebug"; }
    virtual wchar_t const * Get_Category() const { return L"Debug"; }
    virtual wchar_t const * Get_UI_Name() const { return L"Multiplayer debug info"; }
    virtual wchar_t const * Get_Description() const { return L"Turns multiplayer debug on or off."; }
    virtual void Execute(int) const
    {
        if (Session.IsDebugAllowed) {
            Session.IsDebugInfo = !Session.IsDebugInfo;
        }
    }
};

// RTTI .?AVMultiplayerSyncCommandClass@@, vtable 0x78f39c
class MultiplayerSyncCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "ExtraSyncChecking"; }
    virtual wchar_t const * Get_Category() const { return L"Debug"; }
    virtual wchar_t const * Get_UI_Name() const { return L"Game sync logging"; }
    virtual wchar_t const * Get_Description() const { return L"Turns extra game sync logging on or off."; }
    virtual void Execute(int) const
    {
        ExtraSyncInfo = !ExtraSyncInfo;
        if (ExtraSyncInfo) {
            Session.Messages.Add_Message(NULL, 0, Narrow_To_Wide("Extra sync info ON"), 3, TextPrintType(0x4046), 150, false);
        } else {
            Session.Messages.Add_Message(NULL, 0, Narrow_To_Wide("Extra sync info OFF"), 3, TextPrintType(0x4046), 150, false);
        }
    }
};

// RTTI .?AVPageUserCommandClass@@, vtable 0x78f4b4
class PageUserCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "PageUser"; }
#line 7125
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("TXT_PAGEUSER", NULL, __FILE__, __LINE__); }
#line 7127
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 7129
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("TXT_PAGEUSER_DESC", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const
    {
        if (Session.Type == 4) {
            Queue_PageUser();
        }
    }
};

// RTTI .?AVCursorPositionCommandClass@@, vtable 0x78f4dc
class CursorPositionCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "CursorCheat"; }
#line 7797
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("GUI:CursorCheat", NULL, __FILE__, __LINE__); }
#line 7798
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("GUI:Debug", NULL, __FILE__, __LINE__); }
#line 7799
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("DESC:CursorCheat", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { CursorCheat = !CursorCheat; }
};

// RTTI .?AVDeleteCommandClass@@, vtable 0x78f504
class DeleteCommandClass : public CommandClass {
public:
    virtual char const * Get_Name() const { return "Delete"; }
#line 6043
    virtual wchar_t const * Get_UI_Name() const { return StringTable::LoadString("Cmnd:Delete", NULL, __FILE__, __LINE__); }
#line 6045
    virtual wchar_t const * Get_Category() const { return StringTable::LoadString("TXT_INTERFACE", NULL, __FILE__, __LINE__); }
#line 6047
    virtual wchar_t const * Get_Description() const { return StringTable::LoadString("Cmnd:DeleteDesc", NULL, __FILE__, __LINE__); }
    virtual void Execute(int) const { Delete_Command(); }
};

// 0x51b5d0: centres the view on the construction yard, another building or the base unit.
void CenterBaseCommandClass::Execute(int) const
{
    CoordStruct center = COORD_NONE;
    CoordStruct other = COORD_NONE;
    if (PlayerPtr->CurBuildings) {
        for (int index = 0; index < Buildings.Count(); index++) {
            BuildingClass * building = Buildings[index];
            if (building && !building->IsInLimbo && building->House->Is_Player_Control()) {
                if (building->Class->IsBaseCenter) {
                    center = building->Center_Coord();
                    if (building->Field_32B) {
                        break;
                    }
                } else if (other == COORD_NONE) {
                    other = building->Center_Coord();
                }
            }
        }
    }
    if (other == COORD_NONE && center == COORD_NONE && PlayerPtr->CurUnits) {
        for (int index = 0; index < Units.Count(); index++) {
            UnitClass * unit = Units[index];
            if (unit && !unit->IsInLimbo && unit->House->Is_Player_Control() && unit->Class == PlayerPtr->Func_4EEBF0(Rule->BaseUnit)) {
                center = unit->Center_Coord();
                break;
            }
        }
    }
    if (center != COORD_NONE) {
        TacticalMap->Set_Tactical_Position(center);
    } else if (other != COORD_NONE) {
        TacticalMap->Set_Tactical_Position(other);
    }
    if (Map.Field_11A4) {
        Map.Set_Cursor_Pos((Cell const &)Object_A28E20_Instance);
    }
    Map.Set_To_Follow(NULL);
    Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
}

// 0x51cab0: copies the game window to the primary surface and saves it as the next free SCRNnnnn.pcx.
void ScreenCaptureCommandClass::Execute(int) const
{
    RECT rect;
    if (GetClientRect(MainWindow, &rect)) {
        POINT topleft;
        topleft.x = rect.left;
        topleft.y = rect.top;
        if (ClientToScreen(MainWindow, &topleft)) {
            POINT bottomright;
            bottomright.x = rect.right;
            bottomright.y = rect.bottom;
            if (ClientToScreen(MainWindow, &bottomright)) {
                RectangleStruct area(topleft.x, topleft.y, rect.right + 1, rect.bottom + 1);
                if (area.Width >= HiddenSurface->Get_Width()) {
                    area.Width = HiddenSurface->Get_Width();
                }
                if (area.Height >= HiddenSurface->Get_Height()) {
                    area.Height = HiddenSurface->Get_Height();
                }
                MouseCursor->Hide_Mouse();
                int width = HiddenSurface->Get_Width();
                int height = HiddenSurface->Get_Height();
                RectangleStruct full(0, 0, width, height);
                HiddenSurface->Copy_From(full, *VisibleSurface, area, false, true);
                MouseCursor->Show_Mouse();

                char filename[0x80];
                int index = -1;
                do {
                    index++;
                    sprintf(filename, "SCRN%04d.pcx", index);
                } while (CCFileClass(filename).Is_Available());

                CCFileClass file(filename);
                Write_PCX_File(file, *HiddenSurface, &GamePalette);
            }
        }
    }
}

// 0x51ab00: sends the taunt to the other players of an internet or LAN game, at most every five seconds.
void TauntCommandClass::Execute(int) const
{
    if (Session.Type == 3 || Session.Type == 4) {
        int time = timeGetTime();
        if (LastTauntTime == -1 || time - LastTauntTime > 5000) {
            if ((Session.LANTaunts && Session.Type == 3) || (Session.WOLTaunts && Session.Type == 4)) {
                LastTauntTime = time;
                TauntPacketType packet;
                packet.Command = 0x1d;
                strcpy(packet.Name, Wide_To_Narrow(Session.Players[0]->Name));
                packet.Field_31 = Session.PrefColor;
                packet.Field_35 = Compute_Name_CRC(Session.GameName);
                unsigned char house = Session.Players[0]->Field_49 << 4;
                packet.Taunt.Value = house ^ ((house ^ Number) & 0x0f);
                Play_Taunt(packet.Taunt.Value);
                int count = Houses.Count();
                for (int i = 0; i < count; i++) {
                    HouseClass * house = Houses[i];
                    if (house && house->Class->Field_1A5 && Session.PlayerChatEnabled[i]) {
                        int connections = Ipx.Num_Connections();
                        for (int j = 0; j < connections; j++) {
                            int id = Ipx.Connection_ID(j);
                            if (wcscmp(house->IniName, Ipx.Connection_Name(id)) == 0) {
                                Ipx.Send_Global_Message(&packet, 0x39, 1, Ipx.Connection_Address(id));
                                Ipx.Service();
                            }
                        }
                    }
                }
            }
        }
    }
}

extern DynamicVectorClass<CommandClass const *> AllCommands;   // 0x81a698 (defined in src/m85/src/_command.cpp)
extern IndexClass<int, CommandClass const *> HotkeyCommands;  // 0x81a6c0, key number -> command (src/m85/src/_command.cpp)

// 0x516930: creates the keyboard commands and binds the fixed keys.
// level-2 1.001: the one definition of Init_Commands (merge1 2026-11-29; src/m85/src/init.cpp only declares it): this TU
// also emits the command classes' methods and the out-of-line Add/Add_Index/Remove_Index/Is_Present it calls.
void Init_Commands()
{
    if (Session.IsDebugAllowed) {
        AllCommands.Add(new MultiplayerDebugCommandClass);
        AllCommands.Add(new MultiplayerSyncCommandClass);
    }
    AllCommands.Add(new FollowCommandClass);
    AllCommands.Add(new View1CommandClass);
    AllCommands.Add(new View2CommandClass);
    AllCommands.Add(new View3CommandClass);
    AllCommands.Add(new View4CommandClass);
    AllCommands.Add(new SetView1CommandClass);
    AllCommands.Add(new SetView2CommandClass);
    AllCommands.Add(new SetView3CommandClass);
    AllCommands.Add(new SetView4CommandClass);
    CommandClass const * options = new OptionsCommandClass;
    AllCommands.Add(options);
    AllCommands.Add(new SidebarUpCommandClass);
    AllCommands.Add(new LSidebarUpCommandClass);
    AllCommands.Add(new RSidebarUpCommandClass);
    AllCommands.Add(new SidebarDownCommandClass);
    AllCommands.Add(new LSidebarDownCommandClass);
    AllCommands.Add(new RSidebarDownCommandClass);
    AllCommands.Add(new SidebarPageUpCommandClass);
    AllCommands.Add(new LSidebarPageUpCommandClass);
    AllCommands.Add(new RSidebarPageUpCommandClass);
    AllCommands.Add(new SidebarPageDownCommandClass);
    AllCommands.Add(new LSidebarPageDownCommandClass);
    AllCommands.Add(new RSidebarPageDownCommandClass);
    CommandClass const * radar = new CenterREventCommandClass;
    AllCommands.Add(radar);
    AllCommands.Add(new BeaconPlacementCommandClass);
    AllCommands.Add(new ToggleSellCommandClass);
    AllCommands.Add(new ToggleRepairCommandClass);
    AllCommands.Add(new AllianceCommandClass);
    AllCommands.Add(new CenterBaseCommandClass);
    AllCommands.Add(new CenterViewCommandClass);
    AllCommands.Add(new ScatterCommandClass);
    AllCommands.Add(new GuardCommandClass);
    AllCommands.Add(new StopCommandClass);
    AllCommands.Add(new AllToCheerCommandClass);
    AllCommands.Add(new DeployCommandClass);
    AllCommands.Add(new PrevObjectCommandClass);
    AllCommands.Add(new NextObjectCommandClass);
    AllCommands.Add(new PlanningModeCommandClass);
    AllCommands.Add(new CombatantSelectCommandClass);
    AllCommands.Add(new TypeSelectCommandClass);
    AllCommands.Add(new HealthNavCommandClass);
    AllCommands.Add(new VeterancyNavCommandClass);
    AllCommands.Add(new SetStructureTabCommandClass);
    AllCommands.Add(new SetDefenseTabCommandClass);
    AllCommands.Add(new SetUnitTabCommandClass);
    AllCommands.Add(new SetInfantryTabCommandClass);
    AllCommands.Add(new CreateTeamCommandClass(1));
    AllCommands.Add(new CreateTeamCommandClass(2));
    AllCommands.Add(new CreateTeamCommandClass(3));
    AllCommands.Add(new CreateTeamCommandClass(4));
    AllCommands.Add(new CreateTeamCommandClass(5));
    AllCommands.Add(new CreateTeamCommandClass(6));
    AllCommands.Add(new CreateTeamCommandClass(7));
    AllCommands.Add(new CreateTeamCommandClass(8));
    AllCommands.Add(new CreateTeamCommandClass(9));
    AllCommands.Add(new CreateTeamCommandClass(10));
    AllCommands.Add(new SelectTeamCommandClass(1));
    AllCommands.Add(new SelectTeamCommandClass(2));
    AllCommands.Add(new SelectTeamCommandClass(3));
    AllCommands.Add(new SelectTeamCommandClass(4));
    AllCommands.Add(new SelectTeamCommandClass(5));
    AllCommands.Add(new SelectTeamCommandClass(6));
    AllCommands.Add(new SelectTeamCommandClass(7));
    AllCommands.Add(new SelectTeamCommandClass(8));
    AllCommands.Add(new SelectTeamCommandClass(9));
    AllCommands.Add(new SelectTeamCommandClass(10));
    AllCommands.Add(new AddTeamCommandClass(1));
    AllCommands.Add(new AddTeamCommandClass(2));
    AllCommands.Add(new AddTeamCommandClass(3));
    AllCommands.Add(new AddTeamCommandClass(4));
    AllCommands.Add(new AddTeamCommandClass(5));
    AllCommands.Add(new AddTeamCommandClass(6));
    AllCommands.Add(new AddTeamCommandClass(7));
    AllCommands.Add(new AddTeamCommandClass(8));
    AllCommands.Add(new AddTeamCommandClass(9));
    AllCommands.Add(new AddTeamCommandClass(10));
    AllCommands.Add(new CenterTeamCommandClass(1));
    AllCommands.Add(new CenterTeamCommandClass(2));
    AllCommands.Add(new CenterTeamCommandClass(3));
    AllCommands.Add(new CenterTeamCommandClass(4));
    AllCommands.Add(new CenterTeamCommandClass(5));
    AllCommands.Add(new CenterTeamCommandClass(6));
    AllCommands.Add(new CenterTeamCommandClass(7));
    AllCommands.Add(new CenterTeamCommandClass(8));
    AllCommands.Add(new CenterTeamCommandClass(9));
    AllCommands.Add(new CenterTeamCommandClass(10));
    AllCommands.Add(new TauntCommandClass(1));
    AllCommands.Add(new TauntCommandClass(2));
    AllCommands.Add(new TauntCommandClass(3));
    AllCommands.Add(new TauntCommandClass(4));
    AllCommands.Add(new TauntCommandClass(5));
    AllCommands.Add(new TauntCommandClass(6));
    AllCommands.Add(new TauntCommandClass(7));
    AllCommands.Add(new TauntCommandClass(8));
    AllCommands.Add(new ScreenCaptureCommandClass);
    AllCommands.Add(new PageUserCommandClass);
    AllCommands.Add(new CursorPositionCommandClass);
    CommandClass const * del = new DeleteCommandClass;
    AllCommands.Add(del);

    Init_Hotkeys();

    if (HotkeyCommands.Is_Present(VK_DELETE)) {
        HotkeyCommands.Remove_Index(VK_DELETE);
    }
    HotkeyCommands.Add_Index(VK_DELETE, del);
    if (HotkeyCommands.Is_Present(VK_ESCAPE)) {
        HotkeyCommands.Remove_Index(VK_ESCAPE);
    }
    HotkeyCommands.Add_Index(VK_ESCAPE, options);
    if (HotkeyCommands.Is_Present(VK_SPACE)) {
        HotkeyCommands.Remove_Index(VK_SPACE);
    }
    HotkeyCommands.Add_Index(VK_SPACE, radar);
}
