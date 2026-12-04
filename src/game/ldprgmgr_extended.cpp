// RA2 1.001 module for the mission loading screen.
// The module spans two files because the halves use different declarations of the same classes.
// ldprgmgr.cpp (game headers) has 8 claims (RVAs 0x133c40..0x1350b0).
// ldprgmgr_extended.cpp (reconstructed declarations) has 21 claims (RVAs 0x133980..0x135080).

// C:\RA2\LdPrgMgr.cpp (level-2 reconstruction of GAME.EXE 1.001)
// Load progress manager: builds the loading screen (campaign briefing image and texts, or the
// multiplayer side picture with country, unit and briefing texts) in its own BSurface and copies it to the primary surface when notified. The class name comes from RTTI (.?AVLoadProgressMgr@@ : INoticeSink, vtable 0x79047c); all other names are provisional.
#include "rect.h" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x133980; merge3)
#include "gameconst.h"
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "rect.h"
#include "surface.h"
#include "vector.h"
#include "blit.h"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)

// level-2 1.001: REMOVED (ldprg1) RGBClass, HSVClass, ColorScheme, BlackColor: only the removed drawing code used them























// level-2 1.001: REMOVED (ldprg1) RGB_To_Pixel / Pixel_To_RGB / RGB_Value (BlitFormat): only the removed text code used them





















// level-2 1.001: REMOVED (ldprg1) BitFont: only the removed text code used it







// level-2 1.001: REMOVED (ldprg1) Print_Text: only Draw_Text used it


// level-2 1.001: REMOVED (ldprg1) Fancy_Text_Print: only Draw_It used it


// level-2 1.001: REMOVED (ldprg1) Blend_Rect, Inflate_Rect, Rect_XY: only the removed code used them



// level-2 1.001: REMOVED (ldprg1) CC_Draw_Shape, Load_Alloc_Data: only Draw_It used them







// Mix files (RTTI .?AVMixFileClass@@, vtable 0x791458: scalar deleting destructor).
class PKey;
extern PKey FastKey;                        // 0x821350 (provisional)
class MixFileClass {
public:
    MixFileClass(char const * filename, PKey const * key);  // 0x5920f0
    virtual ~MixFileClass();
    char Unknown04[0x28 - 4];
};

// Loading screen resources (provisional names; module at 0x6e74e0..0x6e76c0).
// level-2 1.001: REMOVED (ldprg1) Get_Title_Bar_File, Get_Splash_Bar_File and the three campaign drawers: only Draw_It used them




void Load_Loading_Screen_Palettes(int flag);                               // 0x6e7580

void Load_MP_Load_Palette();                                             // 0x6e76a0
void Free_Loading_Screen_Palettes();                                       // 0x6e75f0
void Free_MP_Load_Palette();                                             // 0x6e76c0

// level-2 1.001: REMOVED (ldprg1) ProgressScreenClass / Progress: only Draw_It used them








// level-2 1.001: REMOVED (ldprg1) MPPlayers (Session.Players, 0xa27da8): only Draw_It read it






class ScenarioClass {
public:
    char Unknown0[0x2239];
    bool Field2239;                         // +0x2239, meaning unknown
    // level-2 1.001: (ldprg1) the loading-screen fields from +0x2390 (briefing labels, positions, images) were only read by Draw_It






};
extern ScenarioClass * Scen;                // 0xa255c0

class SessionClass {
public:
    int Type;                               // +0x00: 0 = campaign (provisional)
};
extern SessionClass Session;                // 0xa255c8

extern Surface * HiddenSurface;            // 0x821c94
extern int VideoModeWidth;                     // 0x83a710

extern int const LoadScreenWidths[3];       // 0x798bfc {640, 800, 1024} (provisional)


// RTTI .?AVINoticeSink@@ (vtable 0x785e44, one pure slot).
class INoticeSink {
public:
    virtual bool Notice(int id, void * data) = 0;
};

// ---- end of local declarations ----

class LoadProgressMgr : public INoticeSink {
public:
    LoadProgressMgr();

    virtual bool Notice(int id, void * data);

    static LoadProgressMgr * Create();      // 0x133b70 (m85 ldprgmgr.h names; level-2 1.001: one name per function, ldprg1)
    // level-2 1.001: (ldprg1) 0x133bd0 stays the free function Load_Progress_Shutdown: the claimed m85 startup.cpp (WinMain, Prog_End) calls it by that name
    void Compute_Rects();                   // 0x133c40 (m85 ldprgmgr.cpp)
    Point2D Text_Origin();                  // 0x133d10 (m85 ldprgmgr.cpp)
    int Get_Row_Width();                    // 0x133dc0
    void Load_Mixes();                      // 0x133df0
    void Draw();                            // 0x133e50 (m85 ldprgmgr.cpp)
    void Blit_To(::Surface & dest);
    void Release();                         // 0x135000

    static LoadProgressMgr * Instance;      // 0xa563f4

    MixFileClass * LoadMix;         // +0x04
    RectangleStruct TitleRect;      // +0x08
    RectangleStruct ImageRect;      // +0x18
    RectangleStruct BarRect;        // +0x28
    wchar_t const * BriefTitle;     // +0x38
    wchar_t const * BriefText;      // +0x3c
    void * TitleShape;              // +0x40
    void * ImageShape;              // +0x44
    void * BarShape;                // +0x48
    bool TitleAllocated;            // +0x4c
    bool ImageAllocated;            // +0x4d
    bool BarAllocated;              // +0x4e
    int Field50;                    // +0x50
    int Field54;                    // +0x54
    int Field58;                    // +0x58
    BSurface * Surface;             // +0x5c
};

#define NOTICE_LOAD_PROGRESS    0x11ae

LoadProgressMgr * LoadProgressMgr::Instance;     // 0xa563f4

// level-2 1.001: REMOVED (ldprg1) the picture-name strings (.data 0x7c9fc8..0x7c9ff0): only Draw_It read them; m85 ldprgmgr.cpp defines the copies the claimed Draw reads












LoadProgressMgr * LoadProgressMgr::Create()
{
    if (Instance == NULL) {
        Instance = new LoadProgressMgr;
    }
    return Instance;
}

void Load_Progress_Shutdown()
{
    if (LoadProgressMgr::Instance != NULL) {
        LoadProgressMgr::Instance->Release();
        delete LoadProgressMgr::Instance;
    }
    LoadProgressMgr::Instance = NULL;
}

LoadProgressMgr::LoadProgressMgr()
{
    LoadMix = NULL;
    BriefTitle = NULL;
    BriefText = NULL;
    TitleShape = NULL;
    ImageShape = NULL;
    BarShape = NULL;
    TitleAllocated = false;
    ImageAllocated = false;
    BarAllocated = false;
    Field50 = 0;
    Field54 = 0;
    Field58 = 0;
    Surface = NULL;
}

// level-2 1.001: LoadProgressMgr::Compute_Rects (0x133c40) is defined in src/game/ldprgmgr.cpp (ldprg1; this TU's old Calc_Rects copy was removed earlier)




























// level-2 1.001: LoadProgressMgr::Text_Origin (0x133d10) is defined in src/game/ldprgmgr.cpp (ldprg1; this TU's old Bar_Position copy was removed earlier)















int LoadProgressMgr::Get_Row_Width()
{
    int width = -1;
    if (Session.Type != 0) {
        width = (VideoModeWidth == LoadScreenWidths[0]) ? 0x146 : 0x196;
    }
    return width;
}

void LoadProgressMgr::Load_Mixes()
{
    if (LoadMix == NULL) {
        LoadMix = new MixFileClass("LOAD.MIX", &FastKey);
        if (LoadMix == NULL) {
            return;
        }
    }
    if (Session.Type == 0) {
        Load_Loading_Screen_Palettes(!Scen->Field2239);
    } else {
        Load_MP_Load_Palette();
    }
}

// level-2 1.001: REMOVED (ldprg1) Country_Name .. Draw_Text: LoadProgressMgr::Draw_It was the unclaimed twin of the claimed m85 LoadProgressMgr::Draw (src/game/ldprgmgr.cpp, 0x133e50); its file-local helpers went with it, and the claims of Brief_Rect 0x134d60, Loading_Rect 0x134de0, Draw_Text_Box 0x134e50, Draw_Text 0x134f10 and the Pixel_To_RGB copy 0x1350b0 moved to the m85 bodies that the claimed Draw executes (Get_Briefing_Area, Get_Loading_Text_Area, Shade_Text_Area, Draw_Area_Text, DSurface::Deconstruct_Hicolor_Pixel)






























































































































































































































































































































void LoadProgressMgr::Blit_To(::Surface & dest)
{
    if (Surface != NULL) {
        dest.Blit_From(*Surface, false, true);
    }
}

void LoadProgressMgr::Release()
{
    if (TitleAllocated && TitleShape != NULL) {
        delete TitleShape;
    }
    TitleShape = NULL;
    if (ImageAllocated && ImageShape != NULL) {
        delete ImageShape;
    }
    ImageShape = NULL;
    if (BarAllocated && BarShape != NULL) {
        delete BarShape;
    }
    BarShape = NULL;
    Free_Loading_Screen_Palettes();
    Free_MP_Load_Palette();
    if (LoadMix != NULL) {
        delete LoadMix;
        LoadMix = NULL;
    }
    delete Surface;
    Surface = NULL;
}

bool LoadProgressMgr::Notice(int id, void *)
{
    if (id == NOTICE_LOAD_PROGRESS) {
        Blit_To(*HiddenSurface);
        return true;
    }
    return false;
}
