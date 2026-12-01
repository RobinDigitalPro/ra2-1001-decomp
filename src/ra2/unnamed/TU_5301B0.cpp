// unidentified translation unit (GAMECONST.H initializers at 0x1301b0) (level-2 reconstruction of GAME.EXE 1.001)
// Keyboard input object: a 256-entry circular key buffer filled from the window messages.
// The class has no vtable/RTTI; WWKeyboardClass and all member names are provisional
// (Westwood library style, matching the declarations used in Restate.cpp, UICmnds.cpp, WDTSel.cpp).
#include "../RECT.H"
static RectangleStruct const ZeroRectA(0, 0, 0, 0);
#include "../GAMECONST.H"

// level-2 1.001: inferred from corresponding module order in version 1.006.
void Stop_Execution(void)
{
}
#include <windows.h>
#include <string.h>
#include <stdlib.h>

// ---- local declarations (to be moved to headers by the integrator) ----

void Windows_Message_Handler();                               // 0x5b29f0 (provisional): pumps the window messages
void Set_Key_State(unsigned key, bool release);              // 0x5228e0
short Get_Key_State(unsigned vk);               // 0x522910 (GetKeyState wrapper)
short Get_Async_Key_State(unsigned key); // 0x522930

extern bool IgnoreInput;                        // 0xa28984, set while the briefing is shown; meaning unknown
extern bool Flag_A25FB9;                        // 0xa25fb9, enables WM_CHAR text input (meaning provisional)

// Mouse object (0x821fa8); only the virtual slot used here is named.
class WWMouseClass {
public:
    virtual ~WWMouseClass();
    virtual void Virtual_01();
    virtual void Virtual_02();
    virtual void Hide_Mouse();                  // +0x0c
    virtual void Show_Mouse();                  // +0x10
    virtual void Virtual_05();
    virtual void Virtual_06();
    virtual void Virtual_07();
    virtual void Virtual_08();
    virtual void Virtual_09();
    virtual int Get_Mouse_State();              // +0x28
    virtual int Get_Mouse_X();                  // +0x2c
    virtual int Get_Mouse_Y();                  // +0x30
    virtual void Virtual_0D();
    virtual void Virtual_0E();
    virtual void Virtual_0F();
    virtual void Virtual_10();
    virtual void Convert_Coordinate(int & x, int & y);   // +0x44 (name provisional)
};
extern WWMouseClass * WWMouse;                  // 0x821fa8

enum {
    KN_LMOUSE = 0x01,
    KN_RMOUSE = 0x02,
    KN_MMOUSE = 0x04,
    KN_CHAR = 0x0a,                             // followed by the character in the buffer
    KN_SHIFT_BIT = 0x100,
    KN_CTRL_BIT = 0x200,
    KN_ALT_BIT = 0x400,
    KN_RLSE_BIT = 0x800
};

class WWKeyboardClass {
public:
    WWKeyboardClass();
    unsigned short Buff_Get();
    static bool Is_Mouse_Key(unsigned short key);
    static bool Is_Char_Key(unsigned char key);
    unsigned short Check() const; // level-2 1.001: names4 2026-12-01: one decoration with the m85 keyboard.h callers (GUIDE W57)
    unsigned short Get();
    bool Put(unsigned short key);
private: bool Put_Key_Message(unsigned short vk_key, bool release); public: // level-2 1.001: private, one decoration (AAE) with the claimed m85 keyboard.cpp body 0x130730 (cleanup1)
    bool Put_Mouse_Message(unsigned short vk_key, int x, int y, bool release);
    bool Put_Char_Message(char character);
    char To_ASCII(unsigned short key);
    char To_Char(unsigned short key);
    bool Down(unsigned short key);
    unsigned short Fetch_Element();
private: unsigned short Peek_Element() const; public: // level-2 1.001: names4 2026-12-01: one decoration with the m85 keyboard.h callers (GUIDE W57)
private: bool Put_Element(unsigned short val); public:
private: bool Is_Buffer_Full() const; public:
private: bool Is_Buffer_Empty() const; public:
    void Fill_Buffer_From_System();
    void Clear();
    bool Message_Handler(HWND window, UINT message, UINT wParam, LONG lParam);
    int Available_Buffer_Room();

    int MouseQX;                                // +0x00
    int MouseQY;                                // +0x04
    unsigned short Char;                        // +0x08, character of the last KN_CHAR entry
    int MouseX;                                 // +0x0c
    int MouseY;                                 // +0x10
    unsigned char KeyState[256];                // +0x14
    unsigned short Buffer[256];                 // +0x114
    int Head;                                   // +0x314
    int Tail;                                   // +0x318
};

// ---- end of local declarations ----



// level-2 1.001: REMOVED WWKeyboardClass::Buff_Get - uncalled extra, src/ra2 definition, no 1.001 counterpart (extra1 class 2r); extra2 qualified-name review + whole-object gate














bool WWKeyboardClass::Is_Mouse_Key(unsigned short key)
{
    key = key & 0xff;
    return key == KN_LMOUSE || key == KN_MMOUSE || key == KN_RMOUSE;
}

bool WWKeyboardClass::Is_Char_Key(unsigned char key)
{
    return key == KN_CHAR;
}

unsigned short WWKeyboardClass::Check() const
{
    ((WWKeyboardClass *)this)->Fill_Buffer_From_System();
    if (Is_Buffer_Empty()) return 0;
    return Peek_Element();
}



// level-2 1.001: LINK ?Put@WWKeyboardClass@@QAE_NG@Z is defined out of line once, in src/m85/src/keyboard.cpp (claimed 0x1306f0); this copy is inline so that it only feeds the inline expansions of this TU and emits no second definition (dedupe dup1)
inline bool WWKeyboardClass::Put(unsigned short key)
{
    return Put_Element(key);
}

// level-2 1.001: `pragma auto_inline(off)` removed 2026-11-30 (AGENTS rule 20); the out-of-line call is kept by a STEERING pointer local at its call site
// level-2 1.001: REMOVED WWKeyboardClass::Put_Key_Message - the claim 0x130730 moved to the byte-equal m85 keyboard.cpp body (cleanup1)



















// level-2 1.001: `pragma auto_inline(on)` removed 2026-11-30 (AGENTS rule 20); the out-of-line call is kept by a STEERING pointer local at its call site

// level-2 1.001: REMOVED WWKeyboardClass::Put_Mouse_Message - the claim 0x130820 moved to the byte-equal m85 keyboard.cpp body (one decoration with its claimed caller Message_Handler; cleanup1)











bool WWKeyboardClass::Put_Char_Message(char character)
{
    if (IgnoreInput) return true;
    if (Available_Buffer_Room() >= 2) {
        Put_Key_Message(KN_CHAR, false); // level-2 1.001: out of line (the body is in m85 keyboard.cpp; cleanup1 removed the STEERING member-pointer local)
        Put(character & 0xff);
        return true;
    }
    return false;
}

char WWKeyboardClass::To_ASCII(unsigned short key)
{
    if (key & KN_RLSE_BIT) return 0;
    if ((key & 0xff) == VK_HOME) return 8;
    if ((key & 0xff) == VK_END) return '\\';

    char buffer[10];
    unsigned short shift = key & KN_SHIFT_BIT;
    if (shift) KeyState[VK_SHIFT] = 0x80;
    unsigned short ctrl = key & KN_CTRL_BIT;
    if (ctrl) KeyState[VK_CONTROL] = 0x80;
    unsigned short alt = key & KN_ALT_BIT;
    if (alt) KeyState[VK_MENU] = 0x80;

    unsigned scancode = MapVirtualKeyA(key, 0);
    int result = ToAscii(key, scancode, KeyState, (LPWORD)buffer, 0);

    if (shift) KeyState[VK_SHIFT] = 0;
    if (ctrl) KeyState[VK_CONTROL] = 0;
    if (alt) KeyState[VK_MENU] = 0;

    return (result == 1) ? buffer[0] : (char)0;
}



bool WWKeyboardClass::Down(unsigned short key)
{
    key = key & 0xff;
    if (key == KN_LMOUSE || key == KN_RMOUSE) {
        if (GetSystemMetrics(SM_SWAPBUTTON) == 1) {
            key = (key == KN_LMOUSE) ? KN_RMOUSE : KN_LMOUSE;
        }
    }
    return Get_Async_Key_State(key) != 0;
}

unsigned short WWKeyboardClass::Fetch_Element()
{
    unsigned short val = 0;
    if (Head != Tail) {
        val = Buffer[Head];
        Head = (Head + 1) % 256;
    }
    return val;
}

// level-2 1.001: LINK kbfix1: the claim 0x130b80 is defined out of line once, in src/m85/src/keyboard.cpp (retail has one keyboard module); this same-body copy is inline so that it only feeds the inline expansions of this TU (every call here is inlined, as in retail) and emits no second definition
inline unsigned short WWKeyboardClass::Peek_Element() const
{
    if (!Is_Buffer_Empty()) {
        return Buffer[Head];
    }
    return 0;
}

// level-2 1.001: LINK kbfix1: the claim 0x130ba0 is defined out of line once, in src/m85/src/keyboard.cpp (retail has one keyboard module); this same-body copy is inline so that it only feeds the inline expansions of this TU (every call here is inlined, as in retail) and emits no second definition
inline bool WWKeyboardClass::Put_Element(unsigned short val)
{
    int next = (Tail + 1) % 256;
    if (next != Head) {
        Buffer[Tail] = val;
        Tail = next;
        return true;
    }
    return false;
}

// level-2 1.001: LINK kbfix1: the claim 0x130be0 is defined out of line once, in src/m85/src/keyboard.cpp (retail has one keyboard module); this same-body copy is inline so that it only feeds the inline expansions of this TU (every call here is inlined, as in retail) and emits no second definition
inline bool WWKeyboardClass::Is_Buffer_Full() const
{
    if ((Tail + 1) % 256 == Head) return true;
    return false;
}

// level-2 1.001: LINK kbfix1: the claim 0x130c00 is defined out of line once, in src/m85/src/keyboard.cpp (retail has one keyboard module); this same-body copy is inline so that it only feeds the inline expansions of this TU (every call here is inlined, as in retail) and emits no second definition
inline bool WWKeyboardClass::Is_Buffer_Empty() const
{
    if (Head == Tail) return true;
    return false;
}

void WWKeyboardClass::Fill_Buffer_From_System()
{
    if (!Is_Buffer_Full()) {
        Windows_Message_Handler();
    }
}

void WWKeyboardClass::Clear()
{
    Fill_Buffer_From_System();
    Head = Tail;
    Fill_Buffer_From_System();
    Head = Tail;
}

// level-2 1.001: REMOVED WWKeyboardClass::Message_Handler - uncalled extra, src/ra2 definition, no 1.001 counterpart (extra1 class 2r); extra2 qualified-name review + whole-object gate












































































int WWKeyboardClass::Available_Buffer_Room()
{
    return 256 - abs(Tail - Head);
}
