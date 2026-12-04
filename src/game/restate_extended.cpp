// RA2 1.001 module for the mission briefing dialog.
// The module spans two files because the halves use different declarations of the same classes.
// restate.cpp (game headers) has 0 claims (no function RVA). Defines MissionININame and BriefingKey.
// restate_extended.cpp (reconstructed declarations) has 15 claims (RVAs 0x232440..0x232810).

// C:\RA2\Restate.cpp (level-2 reconstruction of GAME.EXE 1.001) Mission briefing ("restate mission") dialog.
#include "rect.h" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x232440; merge3)
#include "gameconst.h"
#include <windows.h>
// ---- local declarations (to be moved to headers by the integrator) ----

// level-2 1.001: file classes from the shared stub CCFILE.H (vtfile1: full overrides, so the emitted
// ??_7CDFileClass / ??_7CCFileClass copies equal the retail tables).
#include "ccfile.h"

// Doubly linked list (RTTI: GenericNode, GenericList, List<T>).
class GenericNode {
public:
    GenericNode * Next() const { return NextNode; }
    bool Is_Valid() const { return this != 0 && NextNode != 0 && PrevNode != 0; }
    void Unlink()
    {
        if (Is_Valid()) {
            PrevNode->NextNode = NextNode;
            NextNode->PrevNode = PrevNode;
            PrevNode = 0;
            NextNode = 0;
        }
    }
    virtual ~GenericNode();
private:
    GenericNode * NextNode;
    GenericNode * PrevNode;
};

class GenericList {
public:
    GenericList();                      // 0x490c60
    virtual ~GenericList() { while (FirstNode.Next()->Is_Valid()) FirstNode.Next()->Unlink(); }
private:
    GenericNode FirstNode;
    GenericNode LastNode;
};

template<class T>
class List : public GenericList {
};

// Sorted index (constructor 0x490ea0 is out of line in GAME.EXE).
template<class INDEX, class DATA>
class IndexClass {
public:
    IndexClass();
    ~IndexClass();
private:
    void * IndexTable;
    int IndexCount;
    int IndexSize;
    bool IsSorted;
    void const * Archive;
};

class INIClass {
public:
    struct INISection;
    struct INIEntry;

    INIClass() : Unknown34(0) {}
    virtual ~INIClass();                // 0x50ad20
    INISection * Find_Section(char const * section) const;                        // 0x50be00
    INIEntry * Find_Entry(char const * section, char const * entry) const;        // 0x50c0f0
    int Get_String(char const * section, char const * entry, char const * defvalue, char * buffer, int size) const;
private:
    List<INISection *> SectionList;                 // +0x04
    IndexClass<int, INISection *> SectionIndex;     // +0x20
    int Unknown34;                                  // +0x34
};

class CCINIClass : public INIClass {
public:
    CCINIClass() : IsDigestPresent(false) {}

    // The existing CCINI.H names 0x50be00 "Is_Present(char const *)". This TU shows that it is
    // the section lookup behind an inline two-argument Is_Present; 0x50c0f0 is the entry lookup.
    bool Is_Present(char const * section, char const * entry = NULL)
    {
        if (entry == NULL) return Find_Section(section) != NULL;
        return Find_Entry(section, entry) != NULL;
    }
    int Load(FileClass & file, bool withdigest, bool merge);                // 0x4692d0
private:
    bool IsDigestPresent;               // +0x38
    unsigned char Digest[20];           // +0x39
};

// Only the fields used here; layout not reconstructed.
class ScenarioClass {
public:
    char Unknown0[0x83C];
    char ScenarioName[0x2306 - 0x83C];  // +0x83c, INI section name of the scenario
    bool Field2306;                     // +0x2306, meaning unknown
};
extern ScenarioClass * Scen;            // 0xa255c0

// Keyboard object (0x530c50 discards pending keys); names provisional.
class WWKeyboardClass {
public:
    void Clear();
};
struct KeyboardClass : public WWKeyboardClass {}; extern KeyboardClass * Keyboard;      // 0x81a7a8
enum GScreenRedrawFlags { GS_REDRAW_DIRTY, GS_REDRAW_TACTICAL, GS_REDRAW_ALL };    // m85 gscreen.h
// The display object at 0x81a820 has the MouseClass vtable; Flag_To_Redraw is the
// GScreenClass virtual 0x4e0030 (not overridden).
class GScreenClass {
public:
    virtual void Flag_To_Redraw(GScreenRedrawFlags flags);
};
class MouseClass : public GScreenClass {
};
extern MouseClass Map;                  // 0x81a820

extern bool ScenarioActive;                // 0xa28944, saved/cleared/restored here; meaning unknown
extern bool IgnoreInput;                // 0xa28984, set while the briefing is shown; meaning unknown
extern char NullString[];              // 0x8248a4 (BSS), shared default string

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
namespace OwnerDraw { HWND Begin_Dialog(int resource_id, DLGPROC proc, LPARAM param); }            // 0x5f72d0
namespace OwnerDraw { void Display_Dialog(HWND dialog); }          // 0x5f7480
namespace OwnerDraw { void End_Dialog(HWND dialog); }           // 0x5f73a0
namespace OwnerDraw { bool Dialog_Message_Handler(); }              // 0x5f7d70, pumps messages, true when the dialog must close
namespace OwnerDraw { BOOL Default_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam); }  // 0x5f77c0

// ---- end of local declarations ----

#define IDD_BRIEFING        0x10C
#define IDC_BRIEFING_OK     0x423
#define IDC_BRIEFING_TEXT   0x6E7
#define WM_BRIEFING_INIT    (WM_USER + 0x97)
#define WM_SET_TEXT_WIDE    (WM_USER + 0xB2)

char const * BriefingININame = "MISSION.INI";       // 0x7d8310
char const * BriefingEntryName = "Briefing";        // 0x7d8314

static wchar_t const * BriefingText;                // 0xa9e230

static BOOL CALLBACK Restate_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam);

void Restate_Mission(ScenarioClass * scenario)
{
    bool oldflag = ScenarioActive;
    ScenarioActive = false;

    CCFileClass file;
    CCINIClass ini;
    file.Close();
    file.Set_Name(BriefingININame);

    if (file.Is_Available()) {
        ini.Load(file, false, false);

        char const * section = scenario->ScenarioName;
        if (ini.Is_Present(section, BriefingEntryName)) {
            char buffer[256];
            ini.Get_String(section, BriefingEntryName, NullString, buffer, sizeof(buffer));
#line 135 "C:\\RA2\\Restate.cpp"
            BriefingText = StringTable::LoadString(buffer, NULL, __FILE__, __LINE__);
        } else {
#line 138
            BriefingText = StringTable::LoadString("Brief:Error", NULL, __FILE__, __LINE__);
        }

        HWND dialog = OwnerDraw::Begin_Dialog(IDD_BRIEFING, Restate_Dialog_Proc, 0);
        IgnoreInput = true;
        Keyboard->Clear();
        if (dialog != NULL) {
            int result;
            SetWindowLongA(dialog, DWL_USER, (LONG)&result);
            OwnerDraw::Display_Dialog(dialog);
            result = 0;
            while (result == 0) {
                if (OwnerDraw::Dialog_Message_Handler()) {
                    result = IDC_BRIEFING_OK;
                }
            }
            OwnerDraw::End_Dialog(dialog);
        }
        Keyboard->Clear();
        IgnoreInput = Scen->Field2306;
        Map.Flag_To_Redraw(GS_REDRAW_ALL);
    }

    ScenarioActive = oldflag;
}

static BOOL CALLBACK Restate_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) return result;

    switch (message) {
        case WM_COMMAND:
            if (GetDlgCtrlID((HWND)lparam) == IDC_BRIEFING_OK && HIWORD(wparam) == BN_CLICKED) {
                *(int *)GetWindowLongA(dialog, DWL_USER) = IDC_BRIEFING_OK;
            }
            break;

        case WM_BRIEFING_INIT:
        {
            HWND text = GetDlgItem(dialog, IDC_BRIEFING_TEXT);
            SendMessageA(text, WM_SET_TEXT_WIDE, 0, (LPARAM)BriefingText);
            return FALSE;
        }
    }
    return FALSE;
}
