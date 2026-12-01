// C:\RA2\MPSiege.cpp (level-2 reconstruction of GAME.EXE 1.001); placeholder name TU_5A7F90.
// MultiplayerSiege: the Siege multiplayer game mode (one defender, the other players attack).
// Evidence for the file name: the __FILE__ literal 0x7d012c "C:\RA2\MPSiege.cpp" passed by
// CheckStartConditions; RTTI .?AVMultiplayerSiege@@ (vtable 0x791b64) names the class. All other names are
// provisional.
// TU span: the 12 GAMECONST initializers 0x1a7f90..0x1a8140, the 16-byte zeroing initializer
// 0x1a8160 (.bss 0xa592b0), then the code 0x1a8180..0x1a87a3 in source order followed by the
// deleting destructor. The 16-byte zeroing initializer 0x1a87b0 (.bss 0xa59328, inside the next
// file's GAMECONST .bss) belongs to MPSiegeTeam.cpp.
#include "GAMECONST.H"
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "ABSTRACT.H"

// ---- local declarations (to be moved to headers by the integrator) ----

// Copy of VECTOR.H plus the constructors that VECTOR.H does not have yet (as in WDTSel.cpp).
template<class T> class VectorClass {
public:
    VectorClass(int size = 0, T const * array = 0) :
        Vector(0), VectorMax(size), IsInitialized(true), IsAllocated(false)
    {
        if (size) {
            if (array) {
                Vector = (T *)array;
            } else {
                Vector = new T[size];
                IsAllocated = true;
            }
        }
    }
    virtual ~VectorClass() { VectorClass<T>::Clear(); }
    virtual bool operator == (VectorClass<T> const & vector) const;
    virtual bool Resize(int newsize, T const * array = 0);
    virtual void Clear(void);
    virtual int ID(T const * ptr);
    virtual int ID(T const & object);
    virtual T GetItem(int index) const { return Vector[index]; } // level-2 1.001: m85 name (was Fetch)

    T & operator[](unsigned index) { return Vector[index]; }
    T const & operator[](unsigned index) const { return Vector[index]; }
    int Length() const { return VectorMax; }

    T * Vector;
    int VectorMax;
    bool IsInitialized;
    bool IsAllocated;
};

template<class T> bool VectorClass<T>::operator == (VectorClass<T> const & vector) const
{
    if (VectorMax == vector.VectorMax) {
        for (int index = 0; index < VectorMax; index++) {
            if (Vector[index] != vector.Vector[index]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

template<class T> bool VectorClass<T>::Resize(int newsize, T const * array)
{
    if (newsize) {
        T * newptr;
        IsInitialized = false;
        if (!array) {
            newptr = new T[newsize];
        } else {
            newptr = (T *)array;
        }
        IsInitialized = true;
        if (!newptr) {
            return false;
        }
        if (Vector != NULL) {
            int copycount = (newsize < VectorMax) ? newsize : VectorMax;
            for (int index = 0; index < copycount; index++) {
                newptr[index] = Vector[index];
            }
            if (IsAllocated) {
                delete [] Vector;
                Vector = 0;
            }
        }
        Vector = newptr;
        VectorMax = newsize;
        IsAllocated = (Vector && !array);
    } else {
        Clear();
    }
    return true;
}

template<class T> void VectorClass<T>::Clear(void)
{
    if (Vector && IsAllocated) {
        delete [] Vector;
        Vector = 0;
    }
    IsAllocated = false;
    VectorMax = 0;
}

template<class T> int VectorClass<T>::ID(T const * ptr)
{
    if (!IsInitialized) {
        return 0;
    }
    return ((unsigned long)ptr - (unsigned long)Vector) / sizeof(T);
}

template<class T> int VectorClass<T>::ID(T const & object)
{
    if (!IsInitialized) {
        return 0;
    }
    for (int index = 0; index < VectorMax; index++) {
        if (Vector[index] == object) {
            return index;
        }
    }
    return -1;
}

template<class T> class DynamicVectorClass : public VectorClass<T> {
public:
    DynamicVectorClass(unsigned size = 0, T const * array = 0) : VectorClass<T>(size, array)
    {
        GrowthStep = 10;
        ActiveCount = 0;
    }
    virtual bool Resize(int newsize, T const * array = 0);
    virtual void Clear(void);
    virtual int ID(T const * ptr) { return VectorClass<T>::ID(ptr); }
    virtual int ID(T const & object);

    int Count() const { return ActiveCount; }
    int Add(T const & object);
    int Add_Head(T const & object);
    int Add_After(T const & object, int index);

    int ActiveCount;
    int GrowthStep;
};

template<class T> bool DynamicVectorClass<T>::Resize(int newsize, T const * array)
{
    if (VectorClass<T>::Resize(newsize, array)) {
        if (Length() < ActiveCount) {
            ActiveCount = Length();
        }
        return true;
    }
    return false;
}

template<class T> void DynamicVectorClass<T>::Clear(void)
{
    ActiveCount = 0;
    VectorClass<T>::Clear();
}

template<class T> int DynamicVectorClass<T>::ID(T const & object)
{
    for (int index = 0; index < ActiveCount; index++) {
        if ((*this)[index] == object) {
            return index;
        }
    }
    return -1;
}

template<class T> inline int DynamicVectorClass<T>::Add(T const & object)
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

template<class T> inline int DynamicVectorClass<T>::Add_Head(T const & object)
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
    if (ActiveCount) {
        memmove(&(*this)[1], &(*this)[0], ActiveCount * sizeof(T));
    }
    (*this)[0] = object;
    ActiveCount++;
    return true;
}

// Inserts the object behind position index (name provisional).
template<class T> inline int DynamicVectorClass<T>::Add_After(T const & object, int index)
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
    if (index < ActiveCount - 1) {
        memmove(&(*this)[index + 2], &(*this)[index + 1], (ActiveCount - (index + 1)) * sizeof(T));
    }
    (*this)[index + 1] = object;
    ActiveCount++;
    return true;
}

// Deletes every element and clears the vector (virtual Clear).
template<class T> inline void Delete_All(DynamicVectorClass<T> & vector)
{
    for (int index = 0; index < vector.ActiveCount; index++) {
        delete vector[index];
    }
    vector.Clear();
}

#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
void DebugString(char const * format, ...);    // 0x4068f0, empty in this build (plain ret)

// Simple owned narrow string, one pointer (library code near 0x759250; name provisional).
class Wstring {
public:
    Wstring();                                          // 0x759250
    Wstring(char const * string);                       // 0x759260
    Wstring(Wstring const & string);            // 0x7592c0
    ~Wstring();                                         // 0x759320
    char * get() const;                                         // 0x75a030
    char * text() const;                             // 0x75a070
    unsigned length() const;                                // 0x75a0e0
    int getToken(int start, char const * delimiters, Wstring & token) const;   // 0x75ab40 (name provisional)
    int toInt() const;                                         // 0x75aeb0 (name provisional)
    void trimLeading(Wstring const & characters);         // 0x759e00 (name provisional)
    void trimTrailing(Wstring const & characters);        // 0x759e60 (name provisional)
    char * Buffer;
};
extern char NullString[];                                       // 0x8248a4 (.bss), shared empty string

// Simple owned wide string, one pointer (library code near 0x75b2f0; name provisional).
class WideWstring {
public:
    WideWstring(wchar_t const * string);                    // 0x75b300
    WideWstring(WideWstring const & string);            // 0x75b350
    ~WideWstring();                                         // 0x75b390
    WideWstring & operator = (wchar_t const * string);      // 0x75b4b0
    wchar_t * text() const;                                      // 0x75bd70
    unsigned length() const;                                // 0x75bde0
    wchar_t * Buffer;
};

// File class hierarchy (as in Restate.cpp).
class FileClass {
public:
    virtual ~FileClass();
    virtual char const * File_Name() const = 0;
    virtual char const * Set_Name(char const * filename) = 0;
    virtual int Create() = 0;
    virtual int Delete() = 0;
    virtual bool Is_Available(int forced = false) = 0;
    virtual bool Is_Open() const = 0;
    virtual int Open(char const * filename, int rights = 1) = 0;
    virtual int Open(int rights = 1) = 0;
    virtual int Read(void * buffer, int size) = 0;
    virtual int Seek(int pos, int dir = 1) = 0;
    virtual int Size() = 0;
    virtual int Write(void const * buffer, int size) = 0;
    virtual void Close() = 0;
    virtual unsigned int Get_Date_Time() = 0;
    virtual bool Set_Date_Time(unsigned int datetime) = 0;
    virtual void Error(int error, int canretry = false, char const * filename = NULL) = 0;
};

class RawFileClass : public FileClass {
public:
    virtual char const * File_Name() const;
    virtual char const * Set_Name(char const * filename);
    virtual int Create();
    virtual int Delete();
    virtual bool Is_Available(int forced = false);
    virtual bool Is_Open() const;
    virtual int Open(char const * filename, int rights = 1);
    virtual int Open(int rights = 1);
    virtual int Read(void * buffer, int size);
    virtual int Seek(int pos, int dir = 1);
    virtual int Size();
    virtual int Write(void const * buffer, int size);
    virtual void Close();
    virtual unsigned int Get_Date_Time();
    virtual bool Set_Date_Time(unsigned int datetime);
    virtual void Error(int error, int canretry = false, char const * filename = NULL);
private:
    char RawFileData[0x1C];             // +0x04, layout not reconstructed
};

class BufferIOFileClass : public RawFileClass {
public:
    virtual ~BufferIOFileClass();       // 0x42f250
private:
    char BufferIOData[0x34];            // +0x20, layout not reconstructed
};

class CDFileClass : public BufferIOFileClass {
public:
    virtual ~CDFileClass() {}
    virtual char const * Set_Name(char const * filename);   // 0x46fd50
};

// Owned or borrowed memory block (0x438140 constructor, 0x438290 destructor).
class Buffer {
public:
    Buffer(void * buffer = NULL, int size = 0);
    ~Buffer();
private:
    void * BufferPtr;
    long Size;
    bool IsAllocated;
};

class CCFileClass : public CDFileClass {
public:
    CCFileClass(char const * filename);                     // 0x468b70
    CCFileClass(Wstring const & filename);          // 0x468bb0
    virtual ~CCFileClass() { Position = 0; }
    virtual bool Is_Available(int forced = false);          // 0x468dc0
    virtual void Close();                                   // 0x468e10
private:
    Buffer Data;                        // +0x54
    long Position;                      // +0x60
};

// Doubly linked list (RTTI GenericNode 0x785afc, GenericList 0x785af4, List<INISection *> 0x785aec).
// Out-of-line copies: GenericNode() 0x40e160, Link 0x40e180, GenericList() 0x490c60,
// List<INISection *>() 0x490dd0.
class GenericNode {
public:
    GenericNode() : NextNode(0), PrevNode(0) {}
    virtual ~GenericNode() { Unlink(); }
    bool Is_Valid() const { return this != NULL && NextNode != NULL && PrevNode != NULL; }
    void Unlink()
    {
        if (Is_Valid()) {
            PrevNode->NextNode = NextNode;
            NextNode->PrevNode = PrevNode;
            PrevNode = 0;
            NextNode = 0;
        }
    }
    void Link(GenericNode * node)
    {
        node->Unlink();
        node->PrevNode = this;
        node->NextNode = NextNode;
        if (NextNode) {
            NextNode->PrevNode = node;
        }
        NextNode = node;
    }
protected:
    GenericNode * NextNode;
    GenericNode * PrevNode;
};

class GenericList {
public:
    GenericList() { FirstNode.Link(&LastNode); }
    virtual ~GenericList();
protected:
    GenericNode FirstNode;
    GenericNode LastNode;
};

template<class T>
class List : public GenericList {
};

// Sorted index (out-of-line constructor copy 0x490ea0).
template<class INDEX, class DATA>
class IndexClass {
public:
    IndexClass() : IndexTable(0), IndexCount(0), IndexSize(0), IsSorted(false), Archive(0) {}
    ~IndexClass();
private:
    void * IndexTable;
    int IndexCount;
    int IndexSize;
    bool IsSorted;
    void const * Archive;
};

// RTTI .?AVINIClass@@ (vtable 0x78db34).
class INIClass {
public:
    struct INISection;
    struct INIEntry;

    INIClass() : Unknown34(0) {}
    virtual ~INIClass();                                                        // 0x50ad20
    int Load(FileClass & file, bool withdigest);                                // 0x50b030
    INISection * Find_Section(char const * section) const;                      // 0x50be00
    int Entry_Count(Wstring const & section) const;                     // 0x50c020
    Wstring Get_Entry(Wstring const & section, int index) const;   // 0x50c320
    int Get_Int(char const * section, char const * entry, int defvalue) const;  // 0x50cc40
    int Get_String(Wstring const & section, Wstring const & entry,
        Wstring const & defvalue, Wstring & result) const;    // 0x50df90
    INIEntry * Find_Entry(char const * section, char const * entry) const;    // 0x50c0f0
    bool Is_Present(char const * section, char const * entry = NULL) const
    {
        if (entry == NULL) return Find_Section(section) != NULL;
        return Find_Entry(section, entry) != NULL;
    }
protected:
    List<INISection *> SectionList;                 // +0x04
    IndexClass<int, INISection *> SectionIndex;     // +0x20
    int Unknown34;                                  // +0x34
};

// RTTI .?AVCCINIClass@@ (vtable 0x785ae4), size 0x50.
class CCINIClass : public INIClass {
public:
    CCINIClass() : IsDigestPresent(false) {}
    int Load(FileClass & file, bool withdigest, bool merge);                    // 0x4692d0
private:
    bool IsDigestPresent;               // +0x38
    unsigned char Digest[20];           // +0x39
};

// Multiplayer scenario description (Session scenario list entries).
class MultiMission {
public:
    bool Is_Random_Map() const;                                     // 0x668370 (name provisional)
    bool Is_Game_Mode_Allowed(Wstring const & key) const;   // 0x668390 (name provisional)
};

// Entry of the session player list (0x71 bytes; see ModemGst.cpp, MPCoop.cpp).
#pragma pack(push, 1)
struct NodeNameType {
    wchar_t Name[20];                           // +0x00
    char Unknown28[0x59 - 0x28];
    int Team;                                   // +0x59
    int ID;                                     // +0x5d
    char Unknown61[0x71 - 0x61];
};
#pragma pack(pop)

// Session object at 0xa255c8 (class name provisional; layout as in Skirmish.cpp). Offsets are binary
// evidence, field names provisional.
enum GameEnum {
    GAME_INTERNET = 4,
    GAME_SKIRMISH = 5
};

struct GameOptionsType {
    int GameMode;                               // +0x00 0xa255e0
    int Scenario;                               // +0x04 0xa255e4
    bool Bases;                                 // +0x08 0xa255e8
    int Credits;                                // +0x0c 0xa255ec
    char Unknown10[0x20 - 0x10];
    int UnitCount;                              // +0x20 0xa25600
};

class SessionClass {
public:
    int RandomHumanCountryIndex();                       // 0x668bb0 (name provisional)

    int Type;                                   // +0x000 0xa255c8
    char Unknown004[0x18 - 0x04];
    GameOptionsType Options;                    // +0x018 0xa255e0
    char Unknown03C[0x2C0 - 0x3C];
    int MaxPlayers;                             // +0x2c0 0xa25888 (name provisional)
    char Unknown2C4[0x640 - 0x2C4];
    DynamicVectorClass<MultiMission *> Scenarios;   // +0x640 0xa25c08
    char Unknown658[0x27E0 - 0x658];
    DynamicVectorClass<NodeNameType *> Players; // +0x27e0 0xa27da8
};
extern SessionClass Session;                    // 0xa255c8

// Random number generator inside the scenario.
class RandomClass {
public:
    int operator()(int minval, int maxval);     // 0x62fe40
};

// Only the fields used here; layout not reconstructed.
class ScenarioClass {
public:
    unsigned long Flags;                        // +0x000 (bit 10 cleared by UnfixAlliances)
    char Unknown004[0x218 - 0x004];
    RandomClass RandomNumber;                   // +0x218
};
extern ScenarioClass * Scen;                    // 0xa255c0

bool Is_Tournament_Server();                    // 0x730e40 (meaning provisional)
void Reset_Combo_Box(HWND combo);               // 0x5f8490 (meaning provisional)

// RTTI .?AVMultiplayerTeam@@, vtable 0x7922e4 (3 slots), size 0xc (as in MPObserver.cpp).
class MultiplayerTeam {
public:
    MultiplayerTeam(WideWstring const & name, int id);   // 0x5b63b0
    virtual ~MultiplayerTeam();                              // 0x5b63e0 (slot 0: 0x1b64b0)
    virtual bool Is_Valid_Index(int index);                  // slot 1: 0x5b63f0
    virtual bool Can_Join(int index);                        // slot 2: 0x5b6410

    WideWstring Name;   // +0x04
    int ID;                 // +0x08
};

// RTTI .?AVMultiplayerObserverTeam@@ : MultiplayerTeam (MPObserver.cpp).
class MultiplayerObserverTeam : public MultiplayerTeam {
public:
    MultiplayerObserverTeam();                  // 0x5a73a0
};

// RTTI .?AVMultiplayerSiegeDefenderTeam@@ / .?AVMultiplayerSiegeAttackerTeam@@ (MPSiegeTeam.cpp).
class MultiplayerSiegeDefenderTeam : public MultiplayerTeam {
public:
    MultiplayerSiegeDefenderTeam();             // 0x5a89a0
};
class MultiplayerSiegeAttackerTeam : public MultiplayerTeam {
public:
    MultiplayerSiegeAttackerTeam();             // 0x5a8a40
};

MultiplayerTeam * Create_Battle_Team(int index);    // 0x59f310 (name provisional)

// Cell coordinates (RTTI .?AV?$VectorClass@VCell@@@@, vtable 0x7875e0; as in MPCoop.cpp).
// class Cell comes from COORD.H (link5).









DynamicVectorClass<Cell> Build_Start_Waypoint_List(char flag);    // 0x656fd0 (as in MPCoop.cpp)

inline double Distance(double x, double y)
{
    return fastmath::sqrt(x * x + y * y);
}

// Object hierarchy (as in Event.CPP); only the slots and fields used here are named.
class ObjectClass : public AbstractClass {
public:
    virtual void Slot_024(); virtual void Slot_025(); virtual void Slot_026(); virtual void Slot_027();
    virtual void Slot_028(); virtual void Slot_029(); virtual void Slot_030(); virtual void Slot_031();
    virtual void Slot_032(); virtual void Slot_033(); virtual void Slot_034(); virtual void Slot_035();
    virtual void Slot_036(); virtual void Slot_037(); virtual void Slot_038(); virtual void Slot_039();
    virtual void Slot_040(); virtual void Slot_041(); virtual void Slot_042(); virtual void Slot_043();
    virtual void Slot_044(); virtual void Slot_045(); virtual void Slot_046(); virtual void Slot_047();
    virtual void Slot_048(); virtual void Slot_049(); virtual void Slot_050(); virtual void Slot_051();
    virtual void Slot_052();
    virtual bool Unlimbo(CoordStruct const & coord, int dir);      // slot 53 (+0xd4)
    virtual void Slot_054(); virtual void Slot_055(); virtual void Slot_056(); virtual void Slot_057();
    virtual void Slot_058(); virtual void Slot_059(); virtual void Slot_060(); virtual void Slot_061();
    virtual void Slot_062(); virtual void Slot_063(); virtual void Slot_064(); virtual void Slot_065();
    virtual void Slot_066(); virtual void Slot_067(); virtual void Slot_068(); virtual void Slot_069();
    virtual void Slot_070(); virtual void Slot_071(); virtual void Slot_072(); virtual void Slot_073();
    virtual void Slot_074(); virtual void Slot_075(); virtual void Slot_076(); virtual void Slot_077();
    virtual void Slot_078(); virtual void Slot_079(); virtual void Slot_080(); virtual void Slot_081();
    virtual void Slot_082(); virtual void Slot_083(); virtual void Slot_084(); virtual void Slot_085();
    virtual void Slot_086(); virtual void Slot_087(); virtual void Slot_088(); virtual void Slot_089();
    virtual void Slot_090(); virtual void Slot_091(); virtual void Slot_092(); virtual void Slot_093();
    virtual void Slot_094(); virtual void Slot_095(); virtual void Slot_096(); virtual void Slot_097();
    virtual void Slot_098(); virtual void Slot_099(); virtual void Slot_100(); virtual void Slot_101();
    virtual void Slot_102(); virtual void Slot_103(); virtual void Slot_104(); virtual void Slot_105();
    virtual void Slot_106(); virtual void Slot_107(); virtual void Slot_108(); virtual void Slot_109();
    virtual void Slot_110(); virtual void Slot_111(); virtual void Slot_112(); virtual void Slot_113();
    virtual void Slot_114(); virtual void Slot_115();
};

// Veterancy of a techno object (TechnoClass +0x118); names provisional.
class VeterancyClass {
public:
    void Set_Elite(bool flag);                // 0x708110 (name provisional)
};

class TechnoClass : public ObjectClass {
public:
    virtual void Slot_116(); virtual void Slot_117();
    virtual void Queue_Mission(int mission);    // slot 118 (+0x1d8), name provisional

    char Unknown24[0x118 - 0x24];
    VeterancyClass Veterancy;                   // +0x118
};

class FootClass : public TechnoClass {
};

class UnitTypeClass;
class BuildingTypeClass;
class HouseClass;

// RTTI .?AVUnitClass@@, 0x7d0 bytes.
class UnitClass : public FootClass {
public:
    UnitClass(UnitTypeClass * type, HouseClass * house);   // 0x6ef0a0
    virtual HRESULT __stdcall GetClassID(CLSID * pClassID);
    virtual HRESULT __stdcall Load(IStream * pStm);
    virtual HRESULT __stdcall Save(IStream * pStm, BOOL fClearDirty);
    virtual int Kind_Of() const;
    virtual int Size_Of() const;
    char Unknown11C[0x7D0 - sizeof(FootClass)];
};

// RTTI .?AVBuildingClass@@, 0x5e0 bytes (operator new size here).
class BuildingClass : public TechnoClass {
public:
    BuildingClass(BuildingTypeClass const * type, HouseClass * house);   // 0x438b60
    virtual HRESULT __stdcall GetClassID(CLSID * pClassID);
    virtual HRESULT __stdcall Load(IStream * pStm);
    virtual HRESULT __stdcall Save(IStream * pStm, BOOL fClearDirty);
    virtual int Kind_Of() const;
    virtual int Size_Of() const;
    char Unknown11C[0x5E0 - sizeof(TechnoClass)];
};

// Places an object on or next to a cell (0x657b30, __fastcall). Name provisional.
int Scan_Place_Object(ObjectClass * object, CellStruct const & cell, int flag);

inline CellStruct Coord_Cell(CoordStruct const & coord)
{
    return CellStruct((short)(coord.X / 256), (short)(coord.Y / 256));
}

// RTTI .?AVTechnoTypeClass@@, primary vtable 48 slots (as in Dropship.cpp).
class TechnoTypeClass {
public:
    virtual void Slot_000(); virtual void Slot_001(); virtual void Slot_002(); virtual void Slot_003();
    virtual void Slot_004(); virtual void Slot_005(); virtual void Slot_006(); virtual void Slot_007();
    virtual void Slot_008(); virtual void Slot_009(); virtual void Slot_010(); virtual void Slot_011();
    virtual void Slot_012(); virtual void Slot_013(); virtual void Slot_014(); virtual void Slot_015();
    virtual void Slot_016(); virtual void Slot_017(); virtual void Slot_018(); virtual void Slot_019();
    virtual void Slot_020(); virtual void Slot_021(); virtual void Slot_022(); virtual void Slot_023();
    virtual void Slot_024(); virtual void Slot_025(); virtual void Slot_026(); virtual void Slot_027();
    virtual void Slot_028(); virtual void Slot_029(); virtual void Slot_030(); virtual void Slot_031();
    virtual void Slot_032(); virtual void Slot_033(); virtual void Slot_034();
    virtual ObjectClass * Create_One_Of(HouseClass * house);   // slot 35 (+0x8c)
    virtual void Slot_036(); virtual void Slot_037(); virtual void Slot_038(); virtual void Slot_039();
    virtual void Slot_040(); virtual void Slot_041(); virtual void Slot_042();
    virtual int Cost_Of() const;                // slot 43 (+0xac)

    char Unknown004[0x55C - 0x004];
    int TechLevel;                              // +0x55c
    char Unknown560[0x5E8 - 0x560];
    unsigned int Ownable;                       // +0x5e8, bit per country
    char Unknown5EC[0x5F1 - 0x5EC];
    bool AllowedToStartInMultiplayer;           // +0x5f1
};
class UnitTypeClass : public TechnoTypeClass {
};
class InfantryTypeClass : public TechnoTypeClass {
};
extern DynamicVectorClass<UnitTypeClass *> UnitTypes;          // 0xa1e078
extern DynamicVectorClass<InfantryTypeClass *> InfantryTypes;  // 0xa27fa0
extern int TechLevel;                           // 0x7c3978 (as in ModemHst.cpp)

class RulesClass {
public:
    char Unknown0000[0x7C8];
    DynamicVectorClass<BuildingTypeClass const *> SiegeBase;   // +0x7c8 (the defender's base building list; name provisional)
    char Unknown07E0[0x9D0 - 0x7E0];
    DynamicVectorClass<UnitTypeClass *> BaseUnit;   // +0x9d0 (name provisional)
};
extern RulesClass * Rule;                       // 0x821b88

// RTTI .?AVHouseTypeClass@@; only the fields used here.
class HouseTypeClass {
public:
    char Unknown00[0x24];
    char ID[0x3C];                              // +0x24 (AbstractTypeClass::ID)
    char Unknown60[0xB4 - 0x60];
    int CountryIndex;                           // +0xb4, bit index in TechnoTypeClass::Ownable (provisional)
    char UnknownB8[0x1A6 - 0xB8];
    bool IsMultiplayPassive;                    // +0x1a6
};

// RTTI .?AVHouseClass@@; only the fields used here.
class HouseClass {
public:
    BuildingTypeClass const * Get_First_Ownable(DynamicVectorClass<BuildingTypeClass const *> const & list) const;   // 0x4eeb00 (as in m85 house.cpp)
    void Give_Money(int amount);                // 0x4e4ae0 (name provisional)
    UnitTypeClass * Pick_Unit(DynamicVectorClass<UnitTypeClass *> const & list) const;   // 0x4eebf0 (name provisional)
    bool Func_4F47F0() const;                   // 0x4f47f0 (meaning unknown, see Event.CPP)

    char Unknown0000[0x30];
    int ID;                                     // +0x30 (compared with the player node ID; name provisional)
    HouseTypeClass * Class;                     // +0x34
    char Unknown0038[0x11C - 0x38];
    int TechLevel;                              // +0x11c (name provisional)
    char Unknown0120[0x53BC - 0x120];
    CoordStruct StartCoord;                     // +0x53bc (as in MPCoop.cpp)
    char Unknown53C8[0x54A0 - 0x53C8];
    VectorClass<int> List54A0;                  // +0x54a0 (element types unknown)
    VectorClass<int> List54B0;                  // +0x54b0
    VectorClass<int> List54C0;                  // +0x54c0
    VectorClass<int> List54D0;                  // +0x54d0
    char Unknown54E0[0x15EE0 - 0x54E0];
    char IniName[0x36];                         // +0x15ee0 (name and length provisional)
};
extern DynamicVectorClass<HouseClass *> Houses; // 0xa1a5c8

enum {
    MISSION_5 = 5,                              // given to the units of human players (name unknown)
    MISSION_11 = 11                             // given to the units of computer players (name unknown)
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
    virtual void vt_entry_24();   // slot 9 (claimed at the vtable 0x792188 target; was Request_Refresh)
    virtual int DefaultCountry();
    virtual bool IsAIAllowed();
    virtual bool IsSkirmishAllowed();
    virtual int FirstValidMapIndex();
    virtual void Fill_Combo(HWND combo, DynamicVectorClass<int> const & items, int selected);
    virtual void Fill_List_Box(HWND list, DynamicVectorClass<int> const & items, int selected);
    virtual void PopulateTeamDropdownForPlayer(HWND combo, int player);
    virtual bool Virtual_17(int, DynamicVectorClass<int>);          // 0x59f1c0 (signature as in MPCoop.cpp)
    virtual bool vt_entry_48(int value, DynamicVectorClass<int> list, char const * a, char const * b);   // slot 18 (claimed at the vtable 0x792188 target; was Virtual_18)
    virtual bool vt_entry_4C(unsigned a, unsigned b, MPlayerScoreType * score);   // slot 19 (claimed at the vtable 0x792188 target; was Virtual_19)
    virtual bool vt_entry_50();
    virtual bool vt_entry_54();
    virtual bool vt_entry_58();   // slot 22 (claimed at the vtable 0x792188 target; was Virtual_22)
    virtual int RandomHumanCountryIndex();
    virtual int RandomAICountryIndex();
    virtual void vt_entry_64(unsigned a, char * b);   // slot 25 (claimed at the vtable 0x792188 target; was Virtual_25)
    virtual bool UnfixAlliances();
    virtual bool Assign_Start_Positions(bool flag);
    virtual bool vt_entry_70();
    virtual bool OnGameStart();
    virtual void vt_entry_78();   // slot 30 (claimed at the vtable 0x792188 target; was Virtual_30)
    virtual void vt_entry_7C();   // slot 31 (claimed at the vtable 0x792188 target; was Virtual_31)
    virtual int vt_entry_80();   // slot 32 (claimed at the vtable 0x792188 target; was Virtual_32)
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

// Game modes created by the registry (constructors in their own files).
class MultiplayerBattle : public MultiplayerGameMode {
public:
    MultiplayerBattle(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x59f0f0
};
class MultiplayerManBattle : public MultiplayerGameMode {
public:
    MultiplayerManBattle(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x5a40a0
};
// RTTI .?AVMultiplayerSiege@@ : MultiplayerGameMode, vtable 0x791b64 (slots 0, 4, 5, 6, 11, 26, 27,
// 40 and 42 overridden).
class MultiplayerSiege : public MultiplayerGameMode {
public:
    MultiplayerSiege(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x5a8180
    virtual ~MultiplayerSiege();
    virtual bool AssignTeams();
    virtual bool CheckStartConditions(WideWstring * reason);
    virtual bool AssignTeamsAtStart();
    virtual bool IsAIAllowed();
    virtual bool UnfixAlliances();
    virtual bool Assign_Start_Positions(bool flag);
    virtual void Create_Teams(DynamicVectorClass<MultiplayerTeam *> & teams);
    virtual bool SpawnBaseUnits(HouseClass * house, unsigned cost);
};
class UnholyAlliance : public MultiplayerGameMode {
public:
    UnholyAlliance(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x5a8f10
};
class FreeForAll : public MultiplayerGameMode {
public:
    FreeForAll(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x5a3c60
};
class MPCooperative : public MultiplayerGameMode {
public:
    MPCooperative(WideWstring const & name, WideWstring const & description,
        Wstring const & ini_file, Wstring const & key, bool random_maps, int id);  // 0x59f720
    char Unknown40[0x268 - 0x40];
};

// ---- end of local declarations ----

#include "RECT.H"
static RectangleStruct const RECT_NONE(0, 0, 0, 0);

MultiplayerSiege::MultiplayerSiege(WideWstring const & name, WideWstring const & description,
    Wstring const & ini_file, Wstring const & key, bool random_maps, int id) :
    MultiplayerGameMode(name, description, ini_file, key, random_maps, id)
{
}

MultiplayerSiege::~MultiplayerSiege()
{
}

// The first player defends (team 1); the others attack (team 2).
// The original loop stores into player 1 on every pass (it never uses the loop index).
bool MultiplayerSiege::AssignTeams()
{
    if (!MultiplayerGameMode::AssignTeams()) {
        return false;
    }
    if (Session.Players.ActiveCount > 0) {
        Session.Players[0]->Team = 1;
        for (int index = 1; index < Session.Players.ActiveCount; index++) {
            Session.Players[1]->Team = 2;
        }
    }
    return true;
}

// Exactly one defender and at least one attacker; observers (team 0) are allowed.
bool MultiplayerSiege::CheckStartConditions(WideWstring * reason)
{
    if (!MultiplayerGameMode::CheckStartConditions(reason)) {
        return false;
    }
    bool defender = false;
    int attackers = 0;
    for (int index = 0; index < Session.Players.ActiveCount; index++) {
        switch (Session.Players[index]->Team) {
            case 0:
                break;

            case 1:
                if (defender) {
#line 51 "C:\\RA2\\MPSiege.cpp"
                    *reason = StringTable::LoadString("MP:OnlyOneBeseiged", NULL, __FILE__, __LINE__);
                    return false;
                }
                defender = true;
                break;

            case 2:
                attackers++;
                break;

            default:
#line 60 "C:\\RA2\\MPSiege.cpp"
                *reason = StringTable::LoadString("MP:IllegalTeam", NULL, __FILE__, __LINE__);
                return false;
        }
    }
    if (!defender) {
#line 65 "C:\\RA2\\MPSiege.cpp"
        *reason = StringTable::LoadString("MP:NoDefender", NULL, __FILE__, __LINE__);
        return false;
    }
    if (attackers < 1) {
#line 70 "C:\\RA2\\MPSiege.cpp"
        *reason = StringTable::LoadString("MP:NoAttackers", NULL, __FILE__, __LINE__);
        return false;
    }
    return true;
}

bool MultiplayerSiege::AssignTeamsAtStart()
{
    return MultiplayerGameMode::AssignTeamsAtStart();
}

bool MultiplayerSiege::IsAIAllowed()
{
    return false;
}

bool MultiplayerSiege::UnfixAlliances()
{
    return MultiplayerGameMode::UnfixAlliances();
}

// level-2 1.001: INFERRED conversion from a cell component to its center in leptons.
static inline int Siege_Cell_Center_Lepton(short component)
{
    return component * 256 + 128;
}

// The defender gets the first start cell; every other active house picks one of the rest.
bool MultiplayerSiege::Assign_Start_Positions(bool flag)
{
    DynamicVectorClass<Cell> cells = Build_Start_Waypoint_List(flag);
    unsigned char used[16];
    Cell result;
    memset(used, 0, sizeof(used));

    int index;
    for (index = 0; index < Session.Players.Count(); index++) {
        if (Session.Players[index]->Team == 1) {
            break;
        }
    }
    if (index >= Session.Players.Count()) {
        return false;
    }

    int id = Session.Players[index]->ID;
    if (id < 0 || id >= Houses.Count()) {
        return false;
    }
    HouseClass * defender = Houses[id];
    if (defender->Class->IsMultiplayPassive) {
        return false;
    }
    DebugString("Assigning Starting Points for Defending house %d (%s)\n", id, defender->Class->ID);
    Cell cell = cells[0];
    used[0] = true;
    defender->StartCoord = CoordStruct(Siege_Cell_Center_Lepton(cell.X), Siege_Cell_Center_Lepton(cell.Y), 0);

    for (int house = 0; house < Houses.Count(); house++) {
        HouseClass * attacker = Houses[house];
        if (!attacker->Class->IsMultiplayPassive && attacker != defender) {
            DebugString("Assigning Starting Points for Attacking house %d (%s)\n", house, attacker->Class->ID);
            Cell start = *AssignStartingPositionsToHouse(&result, house, &cells, used);
            attacker->StartCoord = CoordStruct(Siege_Cell_Center_Lepton(start.X), Siege_Cell_Center_Lepton(start.Y), 0);
        }
    }
    return true;
}

void MultiplayerSiege::Create_Teams(DynamicVectorClass<MultiplayerTeam *> & teams)
{
    teams.Add(new MultiplayerObserverTeam);
    teams.Add(new MultiplayerSiegeDefenderTeam);
    teams.Add(new MultiplayerSiegeAttackerTeam);
}

// The defender starts with the first ownable building of the siege base list instead of the
// normal base unit. The original returns false after the normal base of a house without a
// player node.
bool MultiplayerSiege::SpawnBaseUnits(HouseClass * house, unsigned cost)
{
    int index;
    for (index = 0; index < Session.Players.Count(); index++) {
        if (Session.Players[index]->ID == house->ID) {
            break;
        }
    }
    if (index >= Session.Players.Count()) {
        MultiplayerGameMode::SpawnBaseUnits(house, cost);
        return false;
    }
    if (Session.Players[index]->Team != 1) {
        return MultiplayerGameMode::SpawnBaseUnits(house, cost);
    }

    BuildingTypeClass const * type = house->Get_First_Ownable(Rule->SiegeBase);
    if (type) {
        BuildingClass * building = new BuildingClass(type, house);
        if (building) {
            if (building->Unlimbo(house->StartCoord, 0) || Scan_Place_Object(building, Coord_Cell(house->StartCoord), 1)) {
                return true;
            }
            delete building;
        }
    }
    return false;
}
