// C:\RA2\MapSel.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Campaign map selection between missions. In this build the selection runs without user
// interaction: it looks up the current stage of the player's side and picks a follow-up scenario.
// Class names come from RTTI (.?AVMapSelect@@ vtable 0x791074 : .?AVMSEngine@@ vtable 0x791ffc; MapStage, MapSelection, MSSfxEntry, MSFont from vector/RTTI type names); all other names (methods, members, the string classes and globals) are provisional.
#include "RECT.H" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x18c120; merge3)
#include "GAMECONST.H"
#include <string.h>
#include "VECTOR.H"
#include "SURFACE.H"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
void DebugString(char const * format, ...);        // 0x4068f0 (empty in this build)

// Simple owned narrow string, one pointer (library code near 0x759250; RTTI of its vectors calls it
// Wstring; provisional name as in WDTTerr.cpp).
class Wstring {
public:
    Wstring();                                          // 0x759250
    Wstring(char const * string);                       // 0x759260
    Wstring(Wstring const & string);            // 0x7592c0
    ~Wstring();                                         // 0x759320
    bool operator == (char const * string) const;               // 0x759340
    bool operator == (Wstring const & string) const;    // 0x7593b0
    bool operator != (char const * string) const;               // 0x759420
    Wstring & operator = (char const * string);         // 0x759500
    Wstring & operator = (Wstring const & string);   // 0x759570
    char * get() const;                           // 0x75a030 (Buffer or NullString)
    char * text() const;                             // 0x75a070 (same code as 0x75a030)
    unsigned length() const;                                // 0x75a0e0
    void toLower();                                            // 0x75a760
    char * Buffer;
};

// Simple owned wide string, one pointer (library code near 0x75b2f0; provisional name).
class WideWstring {
public:
    WideWstring(WideWstring const & string);            // 0x75b350
    ~WideWstring();                                         // 0x75b390
    wchar_t * Buffer;
};

// Message box with an inline constructor that stores the caption (L" " at 0x7c1624); see NullDlg.CPP.
class WWMessageBox {
public:
    WWMessageBox(wchar_t const * caption = L" ") : Caption(caption) {}
    int Process(wchar_t const * msg, wchar_t const * b1, wchar_t const * b2 = NULL,
        wchar_t const * b3 = NULL, bool flag = false);     // 0x5b1290
    wchar_t const * Caption;
};

class SystemTimerClass {
public:
    int operator()() const;                    // 0x68fad0
};

// Count-down timer (start, timer source, delay); same as Power.CPP.
template<class T>
class CDTimerClass {
public:
    CDTimerClass(long set = 0) : Started(Timer()), DelayTime(set) {}
    operator long() const
    {
        long remain = DelayTime;
        if (Started != -1) {
            long elapsed = Timer() - Started;
            if (elapsed < remain) {
                remain -= elapsed;
            } else {
                remain = 0;
            }
        }
        return remain;
    }

    long Started;
    T Timer;
    long DelayTime;
};
enum ThemeType {};                              // m85 theme.h (values passed as numbers)
// Music.
class ThemeClass {
public:
    ThemeType From_Name(char const * name) const;       // 0x6dd7d0
    int Play_Song(ThemeType theme);              // 0x6dd170
};
extern ThemeClass Theme;                    // 0xa1e0a8

extern Surface * HiddenSurface;            // 0x821c94

// RTTI .?AV?$TRect@H@@: TRect<T> comes from RECT.H.










// RTTI .?AVHouseTypeClass@@. Only the field used here.
class HouseTypeClass {
public:
    char Unknown00[0xbc];
    int Side;                               // +0xbc, index into Sides
};
extern DynamicVectorClass<HouseTypeClass *> HouseTypes;     // 0xa1e038

// RTTI .?AVSideClass@@ (AbstractTypeClass). Only the ID used here.
class SideClass {
public:
    char Unknown00[0x24];
    char ID[0x18];                          // +0x24 (AbstractTypeClass::ID)
};
extern DynamicVectorClass<SideClass *> Sides;               // 0x84e4e0

// Only the fields used here; layout not reconstructed (see Restate.cpp).
class ScenarioClass {
public:
    void Set_Scenario_Name(char const * name);  // 0x655760, copies at most 0x104 chars to ScenarioName
    char Unknown0[0x83c];
    char ScenarioName[0x104];               // +0x83c
    char Unknown940[0x11fc - 0x940];
    int HouseType;                          // +0x11fc, player's house type index (provisional)
    char Unknown1200[0x2304 - 0x1200];
    unsigned short Stage;                   // +0x2304, campaign stage index (provisional)
};

extern char NullString[];                   // 0x8248a4 (.bss), shared empty string
extern bool ScenarioSaveNameSet;                  // 0xa567f8 (.bss), cleared by MapSelect::Run; meaning unknown

// Fastcall helper that prepares a stage text for the given font and width (0x5ab580).
class MSFont;
class MSPrintAnim { public: static int Word_Wrap(WideWstring & text, MSFont * font, int width); };   // level-2 1.001: names5 2026-12-01: the claim 0x1ab580 in m85 msanim.cpp (was Format_Stage_Text, void)

// RTTI .?AVMSFont@@, vtable 0x79208c (5 slots), size 0x20.
class MSFont {
public:
    MSFont(bool style);                     // 0x5b0b20 (m85 msfont.h)
    virtual ~MSFont();                      // slot 0: 0x5b1250
    char Unknown04[0x20 - 0x04];
};

// Objects owned by MapSelect at +0xac/+0xb0; only the virtual destructor is used here.
class MSAnim {
public:
    virtual ~MSAnim();
};

// Sound entry of a stage list (RTTI name from DynamicVectorClass<MSSfxEntry *>).
class MSSfxEntry {
public:
    void Play();                            // 0x5ae2b0
};

// One follow-up choice of a stage (RTTI name from DynamicVectorClass<MapSelection *>).
class MapSelection {
public:
    Wstring Stage;                  // +0x00, name of the target stage
};

// One campaign stage (RTTI name from DynamicVectorClass<MapStage *>). Layout partial.
class MapStage {
public:
    Wstring Name;                   // +0x00
    Wstring Scenario;               // +0x04
    Wstring Field08;                // +0x08, non-empty: select automatically (meaning provisional)
    int Unknown0C;
    WideWstring Description;            // +0x10
    char Unknown14[0x54 - 0x14];
    DynamicVectorClass<MapSelection *> Selections;   // +0x54
};

// Stage list of one side, 0x5c bytes; code in MSChoice.cpp (m85 mschoice.cpp names).
class MapChoice {
public:
    MapChoice();                                                // 0x5acaf0
    ~MapChoice();                                               // 0x5acb80
    bool Initialize(Wstring const & side);              // 0x5acc10
    void Deinit();                                              // 0x5ad310
    MapStage * Find_Stage_By_Name(Wstring const & name);        // 0x5ad3d0, by MapStage::Name
    MapStage * Find_Stage_By_Scenario(Wstring const & scenario); // 0x5ad480, by MapStage::Scenario
    MapStage * Find_Stage_By_ID(unsigned short index);          // 0x5ad530
    short Get_Stage_ID(MapStage * stage);                       // 0x5ad550 (level-2 1.001: names5 2026-12-01: the m85 mschoice.cpp claim; was int Stage_Index)
    MSSfxEntry * Find_Sound(Wstring const & name);      // 0x5ad560
    TRect<int> Get_Rect() const { return Rect; }

    DynamicVectorClass<MapStage *> Stages;  // +0x00
    TRect<int> Rect;                        // +0x18
    char Unknown28[0x5c - 0x28];
};

// RTTI .?AVMSEngine@@, vtable 0x791ffc (3 slots). Code in MSChoice.cpp.
class MSEngine {
public:
    MSEngine();                                     // 0x5af7c0
    virtual ~MSEngine();                            // 0x5af850 (deleting 0x5b0420)
    virtual void Do_Custom_Draw(Surface * surface) {} // slot 1: 0x58cb90 (emitted here) // level-2 1.001: virt1 m85 msengine.h name (was Virtual_01(int))
    virtual void Virtual_02();                      // slot 2: 0x5b0410
    char Unknown04[0x48 - 0x04];
    int XOffset;                                    // +0x48
    int YOffset;                                    // +0x4c
};

// RTTI .?AVMapSelect@@, vtable 0x791074 (3 slots), size 0xdc.
class MapSelect : public MSEngine {
public:
    MapSelect() {}
    virtual void Virtual_02();                      // slot 2: 0x58cac0

    bool Select_Scenario(ScenarioClass * scen, Wstring const & scenario);
    bool Run(ScenarioClass * scen);
    bool Init(ScenarioClass * scen);
    void Cleanup();
    int Unknown_58CAF0(int value);
    void Play_Sound(Wstring const & name);
    void Queue_Sound(Wstring const & name, long delay);
    void Unknown_58CB70(int value);
    void Unknown_58CB80(int value);

    MapChoice Choices;                              // +0x50
    MSAnim * Anim1;                                 // +0xac
    MSAnim * Anim2;                                 // +0xb0
    MSFont * Font;                                  // +0xb4
    TRect<int> Rect;                                // +0xb8
    Wstring SoundName;                      // +0xc8
    CDTimerClass<SystemTimerClass> SoundTimer;      // +0xcc
    int FieldD8;                                    // +0xd8
};

// ---- end of local declarations ----

// Chooses the scenario that follows the current campaign stage. Returns its name or NULL.
char const * Map_Selection(ScenarioClass * scen)
{
    if (!MapSelect().Run(scen)) {
#line 134 "C:\\RA2\\MapSel.CPP"
        WWMessageBox().Process(StringTable::LoadString("MSG:UnableMapSelect", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
        return NULL;
    }
    DebugString("MapSelect: Scenario - %s, Stage - %ld\n", scen->ScenarioName, scen->Stage);
    return strlen(scen->ScenarioName) ? scen->ScenarioName : NULL;
}

// Selects the given follow-up scenario of the current stage. Returns the name or NULL.
char const * Map_Select_Advance(ScenarioClass * scen, char const * scenario) // level-2 1.001: the m85 name of the claimed Do_Win caller (cleanup1; was the Map_Selection overload)
{
    bool failed;
    {
        Wstring name(scenario);
        failed = !MapSelect().Select_Scenario(scen, name);
    }
    if (failed) {
#line 152 "C:\\RA2\\MapSel.CPP"
        WWMessageBox().Process(StringTable::LoadString("MSG:UnableMapSelect", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
        return NULL;
    }
    return scenario;
}

bool MapSelect::Select_Scenario(ScenarioClass * scen, Wstring const & scenario)
{
    if (scen == NULL || scenario == NULL) {
        return false;
    }

    SideClass * side = Sides[HouseTypes[scen->HouseType]->Side];
    if (side == NULL) {
        DebugString("MapSelect: Invalid side!\n");
        return false;
    }
    DebugString("MapSelect: Side %s\n", side->ID);

    if (!Choices.Initialize(side->ID)) {
        Choices.Deinit();
        DebugString("MapSelect: Unable to initialize choices!\n");
        return false;
    }

    MapStage * stage = Choices.Find_Stage_By_ID(scen->Stage);
    if (stage == NULL) {
        Choices.Deinit();
        DebugString("MapSelect: Invalid stage!\n");
        return false;
    }

    scen->Set_Scenario_Name(NullString);
    for (int index = 0; index < stage->Selections.ActiveCount; index++) {
        MapSelection * selection = stage->Selections[index];
        if (selection != NULL) {
            MapStage * next = Choices.Find_Stage_By_Name(selection->Stage);
            Wstring name = next->Scenario;
            name.toLower();
            Wstring wanted = scenario;
            wanted.toLower();
            if (next != NULL && name == wanted) {
                scen->Set_Scenario_Name(next->Scenario.text());
                scen->Stage = Choices.Get_Stage_ID(next);
                break;
            }
        }
    }
    Choices.Deinit();
    return strlen(scen->ScenarioName) > 0;
}

bool MapSelect::Run(ScenarioClass * scen)
{
    if (!Init(scen)) {
        return false;
    }

    ScenarioSaveNameSet = false;
    MapStage * stage = Choices.Find_Stage_By_Scenario(scen->ScenarioName);
    DebugString("MapSelect: Stage: %s\n", stage->Name);
    if (stage->Field08 != NULL) {
        Theme.Play_Song(Theme.From_Name("LOADING"));
        char const * selected = stage->Selections[0]->Stage.text();
        if (selected != NULL) {
            DebugString("Selected %s\n", selected);
            MapStage * next = Choices.Find_Stage_By_Name(selected);
            Wstring name = next->Scenario;
            if (name.length()) {
                scen->Set_Scenario_Name(name.get());
                scen->Stage = Choices.Get_Stage_ID(next);
            }
        }
    }
    Cleanup();
    return true;
}

bool MapSelect::Init(ScenarioClass * scen)
{
    Anim1 = NULL;
    Anim2 = NULL;
    Font = NULL;

    if (scen == NULL) {
        DebugString("MapSelect: Invalid Scenario pointer!\n");
        return false;
    }

    SideClass * side = Sides[HouseTypes[scen->HouseType]->Side];
    if (side == NULL) {
        DebugString("MapSelect: Invalid side!\n");
        return false;
    }
    DebugString("MapSelect: Side %s\n", side->ID);

    if (!Choices.Initialize(side->ID)) {
        Choices.Deinit();
        DebugString("MapSelect: Unable to initialize choices!\n");
        return false;
    }

    MapStage * stage = Choices.Find_Stage_By_Scenario(scen->ScenarioName);
    if (stage == NULL) {
        DebugString("MapSelect: Invalid stage!\n");
        Cleanup();
        return false;
    }

    Font = new MSFont(true);
    if (Font == NULL) {
        DebugString("MapSelect: Unable to create font!\n");
        Cleanup();
        return false;
    }

    XOffset = (HiddenSurface->Get_Width() - 640) / 2;
    YOffset = (HiddenSurface->Get_Height() - 400) / 2;
    Rect = Choices.Get_Rect();
    Rect.X += XOffset;
    Rect.Y += YOffset;

    int index = 0;
    do {
        WideWstring text = stage->Description;
        MSPrintAnim::Word_Wrap(text, Font, Rect.Width);
        stage = Choices.Find_Stage_By_ID(++index);
    } while (stage != NULL);

    SoundName = NULL;
    SoundTimer = 0;
    FieldD8 = -1;
    return true;
}

void MapSelect::Cleanup()
{
    if (Font != NULL) {
        delete Font;
        Font = NULL;
    }
    if (Anim2 != NULL) {
        delete Anim2;
        Anim2 = NULL;
    }
    if (Anim1 != NULL) {
        delete Anim1;
        Anim1 = NULL;
    }
    Choices.Deinit();
}

void MapSelect::Virtual_02()
{
    if (SoundName != NULL && !SoundTimer) {
    }
}

int MapSelect::Unknown_58CAF0(int)
{
    return 0;
}

void MapSelect::Play_Sound(Wstring const & name)
{
    if (name != NULL) {
        MSSfxEntry * sfx = Choices.Find_Sound(name);
        if (sfx != NULL) {
            sfx->Play();
        }
    }
}

void MapSelect::Queue_Sound(Wstring const & name, long delay)
{
    SoundName = name;
    SoundTimer = delay;
}

void MapSelect::Unknown_58CB70(int)
{
}

void MapSelect::Unknown_58CB80(int)
{
}
