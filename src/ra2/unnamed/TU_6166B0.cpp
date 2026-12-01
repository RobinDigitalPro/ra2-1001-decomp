// unidentified translation unit (GAMECONST.H initializers at 0x2166b0) (level-2 reconstruction of GAME.EXE 1.001)
// Loading-screen progress display: ProgressScreenClass (RTTI name, one virtual slot inherited from
// INoticeSource) and its global instance. All other names are provisional.
#include "../RECT.H"
static RectangleStruct const ZeroRectA(0, 0, 0, 0);
#include "../GAMECONST.H"
#include "../VECTOR.H"
#include "../SURFACE.H"
#include <string.h>

// ---- local declarations (to be moved to headers by the integrator) ----

class ColorScheme {
public:
    // 0x65ace0 Fetch_Scheme_By_Name (a free function in m85 scheme.cpp) is declared after the class
};
extern DynamicVectorClass<ColorScheme *> ColorSchemes;   // 0xa9ea00
ColorScheme * Fetch_Scheme_By_Name(char const * name, int shades);    // 0x65ace0
extern Surface * HiddenSurface;                         // 0x821c94
void * Load_Alloc_Data(char const * name, bool & allocated);   // 0x495050
Surface * Country_Flag(int side);                        // 0x4d0b50 (m85 name)
class ConvertClass; void Load_Title_Page(char const * name, bool visible);  // 0x515020 (m85 init.cpp; Set_Graphic_Data passes its background argument)

struct NodeNameType {
    int Get_Color();                                         // 0x664e90
};

class SessionClass {
public:
    int Color_Index_To_Scheme(int color);                         // 0x667a20
    char Pad[0x27e0];
    DynamicVectorClass<NodeNameType *> Players;          // +0x27e0 (0xa27da8)
};
extern SessionClass Session;                             // 0xa255c8

// Shape file header: frame count at +6, 24-byte frame records from +8.
struct ShapeFrameStruct {
    short X;
    short Y;
    short Width;
    short Height;
    char Pad[16];
};

struct ShapeFileStruct {
    short Unknown0;
    short Width;
    short Height;
    short Frames;
    ShapeFrameStruct * Get_Frame_Data(int frame)          // 0x217fa0
    {
        if ((unsigned)frame < (unsigned)Frames) {
            return &((ShapeFrameStruct *)(this + 1))[frame];
        }
        return 0;
    }
};

// INoticeSource's single slot here is a thiscall with one argument (0x217f90), unlike the
// __stdcall no-argument declaration in COM.H.
class INoticeSource { public: virtual void Unknown_Virtual_0(int value) = 0; }; class ProgressScreenClass : public INoticeSource { // level-2 1.001: the vptr is the INoticeSource base (m85 progress.h), so the double at +0x48 needs no padding (port2)
public:
    ProgressScreenClass();
    ~ProgressScreenClass();
    virtual void Unknown_Virtual_0(int value);

    void Initialize(double progress, int count, struct HWND__ * dialog); // level-2 1.001: the m85 declaration (progress.h) of the claimed callers; count is an int (cmp eax,1; port2)
    void End(void);
    void Free_Shape(void);
    void Set_Side(int side);
    int Get_Side(void) const;
    ColorScheme * Text_Scheme(void) const;
    ColorScheme * Bar_Scheme(void) const;
    ColorScheme * Player_Scheme(int index);
    void Set_Graphic_Data(char const * progbar, char const * background, ConvertClass * drawer);   // level-2 1.001: the m85 typed form (cleanup1; was Set_Shape(name, palette, x74))
    void Set_Row_Width(int value);
    void Shape_Size(int & width, int & height);
    void Flag_Size(int & width, int & height);
    bool Has_X64(void) const;
    void Clear_X64(void);

    int Notice;                     // +0x04
    struct BarStruct {
        int A;
        int B;
    } Bars[8];                      // +0x08
    double Progress;                // +0x48 (m85 MainProgress)
                                    // level-2 1.001: was int X48 / X4C (port2)
    int X50;                        // +0x50
    ShapeFileStruct * Shape;        // +0x54
    bool IsShapeAllocated;          // +0x58
    char const * Background;        // +0x5c (cleanup1: was void * Palette)
    bool IsActive;                  // +0x60
    char Count;                     // +0x61
    char X62;                       // +0x62
    void * X64;                     // +0x64
    int X68;                        // +0x68
    int X6C;                        // +0x6c
    bool X70;                       // +0x70
    bool X71;                       // +0x71
    ConvertClass * Drawer;          // +0x74 (cleanup1: was int X74)
    int X78;                        // +0x78
    int X7C;                        // +0x7c
    int Side;                       // +0x80
};

// ---- end of local declarations ----

// level-2 1.001: 0xa5e540 is Progress, constructed in m85 progress.cpp (claims 0x216880 + 0x2168a0; datatwin1 removed this second constructed copy and moved the destructor claim 0x2168a0 to progress.cpp's identical _$E48)



ProgressScreenClass::~ProgressScreenClass()
{
    Free_Shape();
}

void ProgressScreenClass::Initialize(double progress, int count, struct HWND__ * dialog)
{
    Progress = progress;

    Count = (char)(count > 1 ? count : 1);
    for (int index = 0; index < Count; index++) {
        BarStruct & bar = Bars[index];
        bar.A = 0;
        bar.B = 0;
    }
    IsActive = true;
    if (dialog != 0) {
        X64 = dialog;
    } else {
        HiddenSurface->Fill(0);
    }
    X50 = 0;
    X7C = -1;
}

void ProgressScreenClass::End(void)
{
    IsActive = false;
}

void ProgressScreenClass::Free_Shape(void)
{
    if (IsShapeAllocated) {
        delete Shape;
        IsShapeAllocated = false;
    }
    Shape = 0;
}

void ProgressScreenClass::Set_Side(int side)
{
    Side = side;
}

int ProgressScreenClass::Get_Side(void) const
{
    return Side;
}

ColorScheme * ProgressScreenClass::Text_Scheme(void) const
{
    if (Side == 0) {
        return Fetch_Scheme_By_Name("AlliedLoad", 1);
    }
    return Fetch_Scheme_By_Name("SovietLoad", 1);
}

ColorScheme * ProgressScreenClass::Bar_Scheme(void) const
{
    if (Side == 0) {
        return Fetch_Scheme_By_Name("AlliedLoad", 1);
    }
    return Fetch_Scheme_By_Name("SovietLoad", 1);
}

ColorScheme * ProgressScreenClass::Player_Scheme(int index)
{
    ColorScheme * scheme = 0;
    if (index >= 0 && index < 8) {
        scheme = ColorSchemes[Session.Color_Index_To_Scheme(Session.Players[index]->Get_Color())];
    }
    return scheme;
}

void ProgressScreenClass::Set_Graphic_Data(char const * progbar, char const * background, ConvertClass * drawer)
{
    if (progbar != 0) {
        if (Shape != 0) {
            Free_Shape();
        }
        Shape = (ShapeFileStruct *)Load_Alloc_Data(progbar, IsShapeAllocated);
        if (Shape != 0) {
            if (background != 0) {
                Background = background;
                Load_Title_Page(background, false);
            }
            Drawer = drawer;
        }
    }
}

void ProgressScreenClass::Set_Row_Width(int value)
{
    X78 = value;
}

void ProgressScreenClass::Shape_Size(int & width, int & height)
{
    RectangleStruct rect;
    ShapeFrameStruct * frame = Shape->Get_Frame_Data(0);
    if (frame != 0) {
        rect = RectangleStruct(frame->X, frame->Y, frame->Width, frame->Height);
    } else {
        rect = ZeroRectA;
    }
    width = rect.Width + 6;
    height = rect.Height + 6;
}

// level-2 1.001: REMOVED (ldprg1) ProgressScreenClass::Flag_Size: its claim 0x216d70 moved to the byte-identical m85 body (src/m85/src/progress.cpp, (int *, int *)), which the claimed m85 Box_Size, Flag_Offset and Draw_Flag inline and the claimed Draw_Player calls











// level-2 1.001: REMOVED ProgressScreenClass::Has_X64 - no 1.001 counterpart (every 1.001 function of this range is claimed); no caller




// level-2 1.001: REMOVED ProgressScreenClass::Clear_X64 - no 1.001 counterpart (every 1.001 function of this range is claimed); no caller




void ProgressScreenClass::Unknown_Virtual_0(int value)
{
    Notice = value;
}
