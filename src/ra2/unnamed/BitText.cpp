// BitText translation unit 0x432130..0x432c8f (level-2 reconstruction of GAME.EXE 1.001)
// file name inferred from class name; not proven by a C:\RA2 string
//
// Contents: text output helpers on top of BitFont (word wrapping, alignment, bold, shadow and
// fade-out). The class name comes from RTTI (.?AVBitText@@ vtable 0x787790, one slot: the scalar
// deleting destructor 0x432be0); all method, member and variable names are provisional. The
// shared font object (GAME.FNT) is the file static Font (0x836d30).
//
// TU span: 0x32130 (16-byte zeroing header initializer, .bss 0x836d20) .. 0x32c8f. 0x32c30
// (RGBClass constructor) and 0x32c50 (RGB_To_Pixel) are out-of-line inline functions that GAME.EXE
// shares with many other TUs; they are emitted here because they are defined at the end.
#include <windows.h>
#include "../RECT.H"
#include "../SURFACE.H"
#include "../BLIT.H"

// ---- local declarations (to be moved to headers by the integrator) ----

// Colours (see Beacon.CPP / unnamed/BitFont.cpp).
class RGBClass { public:
    RGBClass() {}
    RGBClass(unsigned char red, unsigned char green, unsigned char blue);  // 0x432c30
    void Adjust(int ratio, RGBClass const & rgb);   // 0x634310
    unsigned char Red;
    unsigned char Green;
    unsigned char Blue;
};
extern RGBClass const WhiteColor;                  // 0xa9e369 (fade target; name provisional)
int RGB_To_Pixel(int red, int green, int blue);     // 0x432c50

// BitFont (unnamed/BitFont.cpp), only what is used here.
class BitFont {
public:
    BitFont(char const * filename);                                         // 0x430f00
    virtual ~BitFont(); static BitFont * Instance;   // 0x836d30: the shared GAME.FNT font (m85 bittext.h BitFont::Instance)
    int Print_Char(wchar_t c, int x, int y, int color);                     // 0x4317a0
    int Print_Typed(wchar_t const * text, int x, int y, int maxchars, int fade);  // 0x431b80 (src/m85/src/bitfont.cpp)
    unsigned char * Char_Data(wchar_t c);                                   // 0x431d40 (level-2 1.001: names5 2026-12-01: the claim name; was Get_Char_Data const, unused here)
    unsigned short Set_Color(unsigned short color);                         // 0x4312f0
    void Set_Tab_Origin(int x);                                             // 0x431790
    void Lock(Surface * surface);                                           // 0x431f70
    void Unlock(Surface * surface);                                         // 0x432010

    void * Header;              // +0x04
    unsigned char * Missing;    // +0x08
    unsigned short * Buffer;    // +0x0c
    int Pitch;                  // +0x10
    int Unknown14;              // +0x14
    int BytesPerRow;            // +0x18
    int LineHeight;             // +0x1c
    int TabOrigin;              // +0x20
    unsigned short Color;       // +0x24
    unsigned short Background;  // +0x26
    int TabWidth;               // +0x28
    int Spacing;                // +0x2c
    RECT Bounds;                // +0x30
    bool IsBold;                // +0x40
    bool IsClipping;            // +0x41
};

// ---- end of local declarations ----

static RectangleStruct const ZeroRect(0, 0, 0, 0);
BitFont * BitFont::Instance;    // 0x836d30; level-2 1.001: one definition of the shared font (datatwin1: was the file static Font + a LinkGlobals twin)

class BitText {
public:
    BitText();
    virtual ~BitText();

    int Print_Char(BitFont * font, Surface * surface, wchar_t c, int x, int y);
    int Print(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int maxchars, int fade); // level-2 1.001: m85 name, the decoration of the claimed m85 callers (port2)
    int Print_Bold(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int maxchars);
    bool Print_Wrapped(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int width, int maxheight, int flags, int fadecount, int fadelen);
    bool Print_Shadow(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int width, int maxheight, int flags, int fadecount, int fadelen);
    bool Print_Wrapped_Bold(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int width, int maxheight, int flags, int fadecount, int fadelen);
    void Load_Font();
    void Free_Font();
    void Delete_Font(BitFont * font);
};

inline RGBClass Pixel_To_RGB(unsigned short pixel)
{
    return RGBClass(
        (unsigned char)((unsigned short)(pixel >> BlitFormat.RedShiftRight) << BlitFormat.RedShiftLeft),
        (unsigned char)((unsigned short)(pixel >> BlitFormat.GreenShiftRight) << BlitFormat.GreenShiftLeft),
        (unsigned char)((unsigned short)(pixel >> BlitFormat.BlueShiftRight) << BlitFormat.BlueShiftLeft));
}

// 0x432150
BitText::BitText()
{
    BitFont::Instance = new BitFont("GAME.FNT");
}



// 0x4321c0
int BitText::Print_Char(BitFont * font, Surface * surface, wchar_t c, int x, int y)
{
    int result = x;
    if (font) {
        font->Lock(surface);
        font->Set_Tab_Origin(x);
        result = font->Print_Char(c, x, y, -1);
        font->Unlock(surface);
    }
    return result;
}

// 0x432210
int BitText::Print(BitFont * font, Surface * surface, wchar_t const * text, int x, int y, int maxchars, int fade)
{
    int result = x;
    if (font) {
        font->Lock(surface);
        font->Set_Tab_Origin(x);
        result = font->Print_Typed(text, x, y, maxchars, fade);
        font->Unlock(surface);
    }
    return result;
}



// Prints the characters from start up to end with the line alignment; the fade-out darkens the
// last fadelen characters before fadecount and stops at fadecount.
#define PRINT_LINE() \
    { \
        int offset = 0; \
        if (width > linewidth) { \
            if (flags & 1) { \
                offset = (width - linewidth) / 2; \
            } else if (flags & 2) { \
                offset = width - linewidth; \
            } \
        } \
        int px = x + offset; \
        while (start < text) { \
            int pixel = color; \
            printed++; \
            if (fadecount) { \
                if (printed >= fadecount) { \
                    font->Unlock(surface); \
                    return true; \
                } \
                if (fadecount - printed - 1 < fadelen) { \
                    RGBClass rgb = Pixel_To_RGB(color); \
                    rgb.Adjust((255 / fadelen) * (printed - fadecount + fadelen + 1), WhiteColor); \
                    pixel = RGB_To_Pixel(rgb.Red, rgb.Green, rgb.Blue); \
                } \
            } \
            if (pixel == -1) { \
                font->Unlock(surface); \
                return true; \
            } \
            px = font->Print_Char(*start++, px, y, pixel); \
        } \
    }

// 0x432350: prints text wrapped at width (0 = no wrapping) and aligned (flags 1 = centre,
// 2 = right); stops below maxheight (0 = none).
// level-2 1.001: REMOVED BitText::Print_Wrapped - no 1.001 counterpart (every 1.001 function of this range is claimed); its only callers are removed with it






























































































// level-2 1.001: REMOVED BitText::Print_Shadow - twin of the claim ?Draw_Shadow@BitText@@QAE_NPAVBitFont@@PAVSurface@@PBGHHHHHHH@Z at 0x329c0 (src/m85/src/bittext.cpp); no caller












// level-2 1.001: REMOVED BitText::Print_Wrapped_Bold - twin of the claim ?Draw_Bold@BitText@@QAE_NPAVBitFont@@PAVSurface@@PBGHHHHHHH@Z at 0x32a70 (src/m85/src/bittext.cpp); no caller

















// 0x432b50
void BitText::Load_Font()
{
    BitFont::Instance = new BitFont("GAME.FNT");
}

// level-2 1.001: REMOVED BitText::Free_Font - dead2: unreached in the level-2 link, no 1.001 address (1.006 / TibSun body; W26)





// 0x432bb0
void BitText::Delete_Font(BitFont * font)
{
    if (font) {
        delete font;
    }
    if (font == BitFont::Instance) {
        BitFont::Instance = NULL;
    }
}

// 0x432c30 (shared out-of-line copy)
inline RGBClass::RGBClass(unsigned char red, unsigned char green, unsigned char blue) :
    Red(red),
    Green(green),
    Blue(blue)
{
}

// 0x432c50 (shared out-of-line copy, fastcall)
inline int RGB_To_Pixel(int red, int green, int blue)
{
    return ((red >> BlitFormat.RedShiftLeft) << BlitFormat.RedShiftRight)
        | ((green >> BlitFormat.GreenShiftLeft) << BlitFormat.GreenShiftRight)
        | ((blue >> BlitFormat.BlueShiftLeft) << BlitFormat.BlueShiftRight);
}
