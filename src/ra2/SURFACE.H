// Surface hierarchy (RTTI .?AVSurface@@ 34 slots, .?AVXSurface@@ / .?AVBSurface@@ 36 slots).
// Inline methods are emitted in the first translation unit that uses them; method names provisional.
#pragma once
#include <stddef.h>
#include "RECT.H"
#include "BUFFER.H"
#include "POINT.H"
class RGBClass; // level-2 1.001: virt1 for the m85 xsurface.h decorations below
class Surface {
public:
    Surface(int width, int height) : Width(width), Height(height) {}
    virtual ~Surface() {}

    // overloaded virtuals: VC6 places them in reverse declaration order
    virtual bool Blit_From(RectangleStruct const & toclip, RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromclip, RectangleStruct const & fromarea, bool trans, bool unknown) = 0; // level-2 1.001: names5 2026-12-01: m85 surface.h decoration (Blit_From / const references / int colour)
    virtual bool Blit_From(RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromarea, bool trans, bool unknown) = 0;
    virtual bool Blit_From(Surface const & from, bool trans, bool unknown) = 0;
    virtual bool Fill_Rect(RectangleStruct const & area, int color) = 0;
    virtual bool Fill_Rect(RectangleStruct const & cliprect, RectangleStruct const & area, int color) = 0;
    virtual bool Fill(int color) = 0;
    virtual bool Fill_Rect_Trans(RectangleStruct const & area, RGBClass const & color, unsigned opacity) = 0; // level-2 1.001: virt1 m85 decoration, slot 7 (was (RectangleStruct &, unsigned, unsigned))
    virtual bool Draw_Ellipse(Point2D point, int radius_x, int radius_y, RectangleStruct clip, int color) = 0; // level-2 1.001: virt1 m85 decoration, slot 8 (was void (int, int, int, int, RectangleStruct, unsigned)); claimed m85 0x360000
    virtual bool Put_Pixel(Point2D const & point, int color) = 0;
    virtual int Get_Pixel(Point2D const & point) const = 0;
    virtual bool Draw_Line(Point2D const & start, Point2D const & end, int color) = 0;
    virtual bool Draw_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int color) = 0;
    virtual bool Draw_Depth_Shaded_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, unsigned color, int start_depth, int end_depth, bool write_depth) = 0; // level-2 1.001: virt1 m85 decoration, slot 13 (was Slot13)
    virtual bool Draw_Depth_Glow_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int glow_strength, int start_depth, int end_depth, bool write_depth) = 0; // level-2 1.001: virt1 m85 decoration, slot 14 (was Slot14)
    virtual bool Draw_Depth_Antialiased_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, RGBClass & color, int start_depth, int end_depth, bool write_depth, bool blend_red, bool blend_green, bool blend_blue, float intensity) = 0; // level-2 1.001: virt1 m85 decoration, slot 15 (was Slot15)
    virtual bool Draw_RGB_Multiplying_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, RGBClass const & color, float intensity, int start_depth, int end_depth) = 0; // level-2 1.001: virt1 m85 decoration, slot 16 (was Slot16)
    virtual bool Plot_Line(RectangleStruct const & cliprect, Point2D & start, Point2D & end, void (* plot)(Point2D const & point)) = 0; // level-2 1.001: virt1 m85 decoration, slot 17; claimed m85 0x35f840
    virtual int Draw_Dashed_Line(Point2D const & start, Point2D const & end, unsigned color, bool pattern[], int offset) = 0; // level-2 1.001: virt1 m85 decoration, slot 18; claimed m85 0x35f570
    virtual int Draw_Masked_Dashed_Line(Point2D const & start, Point2D const & end, unsigned color, bool pattern[], int offset, bool draw_on_zero_alpha) = 0; // level-2 1.001: virt1 m85 decoration, slot 19 (was Slot19)
    virtual bool Draw_Masked_Line(Point2D const & start, Point2D const & end, unsigned color, bool draw_on_zero_alpha) = 0; // level-2 1.001: virt1 m85 decoration, slot 20 (was Slot20)
    virtual bool Draw_Rect(RectangleStruct const & rect, int color) = 0;
    virtual bool Draw_Rect(RectangleStruct const & cliprect, RectangleStruct const & rect, int color) = 0;
    virtual void * Lock(Point2D point = Point2D(0, 0)) const = 0; // level-2 1.001: virt1 const as m85 surface.h (vtable owner, W50)
    virtual bool Unlock(void) const = 0; // level-2 1.001: virt1 const as m85 surface.h
    virtual bool Can_Lock(int x = 0, int y = 0) const { return true; } // level-2 1.001: virt1 const as m85 surface.h
    virtual bool entry_64(Point2D point = Point2D(0, 0)) const { return true; } // level-2 1.001: virt1 m85 surface.h slot 26 name / decoration (was Can_Blit(int, int), same body mov al,1; ret 8)
    virtual bool Is_Locked(void) const = 0;
    virtual int Bytes_Per_Pixel(void) const = 0; // level-2 1.001: virt1 m85 slot 28 name (was Get_Bytes_Per_Pixel)
    virtual int Stride(void) const = 0; // level-2 1.001: virt1 m85 slot 29 name (was Get_Pitch)
    virtual RectangleStruct Get_Rect(void) const {
        RectangleStruct rect;
        rect.X = 0;
        rect.Y = 0;
        rect.Width = Width;
        rect.Height = Height;
        return rect;
    }
    virtual int Get_Width(void) const { return Width; }
    virtual int Get_Height(void) const { return Height; }
    virtual bool Is_Direct_Draw(void) const { return false; }

    int Width;     // +0x04
    int Height;    // +0x08
};

class XSurface : public Surface {
public: static bool Prep_For_Blit(Surface & dest, RectangleStruct const & dcliprect, RectangleStruct & drect, Surface const & source, RectangleStruct const & scliprect, RectangleStruct & srect, bool & overlapped, void * & dbuffer, void * & sbuffer); // level-2 1.001: 0x360cf0, defined and claimed in src/m85/src/xsurface.cpp (cleanup1; replaces the ra2 Lock_Surfaces twin)
    XSurface(int width, int height, int bpp = 0) : Surface(width, height), LockLevel(0) { BytesPerPixel = bpp; }
    virtual ~XSurface() {}

    // overloaded virtuals: VC6 places them in reverse declaration order
    virtual bool Blit_From(RectangleStruct const & toclip, RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromclip, RectangleStruct const & fromarea, bool trans, bool unknown); // level-2 1.001: names5 2026-12-01: m85 surface.h decoration (Blit_From / const references / int colour)
    virtual bool Blit_From(RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromarea, bool trans, bool unknown);
    virtual bool Blit_From(Surface const & from, bool trans, bool unknown);
    virtual bool Fill_Rect(RectangleStruct const & area, int color);
    virtual bool Fill_Rect(RectangleStruct const & cliprect, RectangleStruct const & area, int color);
    virtual bool Fill(int color);
    virtual bool Fill_Rect_Trans(RectangleStruct const & area, RGBClass const & color, unsigned opacity); // level-2 1.001: virt1 m85 decoration, slot 7 (was (RectangleStruct &, unsigned, unsigned))
    virtual bool Draw_Ellipse(Point2D point, int radius_x, int radius_y, RectangleStruct clip, int color); // level-2 1.001: virt1 m85 decoration, slot 8 (was void (int, int, int, int, RectangleStruct, unsigned)); claimed m85 0x360000
    virtual bool Put_Pixel(Point2D const & point, int color);
    virtual int Get_Pixel(Point2D const & point) const;
    virtual bool Draw_Line(Point2D const & start, Point2D const & end, int color);
    virtual bool Draw_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int color);
    virtual bool Draw_Depth_Shaded_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, unsigned color, int start_depth, int end_depth, bool write_depth); // level-2 1.001: virt1 m85 decoration, slot 13 (was Slot13)
    virtual bool Draw_Depth_Glow_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int glow_strength, int start_depth, int end_depth, bool write_depth); // level-2 1.001: virt1 m85 decoration, slot 14 (was Slot14)
    virtual bool Draw_Depth_Antialiased_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, RGBClass & color, int start_depth, int end_depth, bool write_depth, bool blend_red, bool blend_green, bool blend_blue, float intensity); // level-2 1.001: virt1 m85 decoration, slot 15 (was Slot15)
    virtual bool Draw_RGB_Multiplying_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, RGBClass const & color, float intensity, int start_depth, int end_depth); // level-2 1.001: virt1 m85 decoration, slot 16 (was Slot16)
    virtual bool Plot_Line(RectangleStruct const & cliprect, Point2D & start, Point2D & end, void (* plot)(Point2D const & point)); // level-2 1.001: virt1 m85 decoration, slot 17; claimed m85 0x35f840
    virtual int Draw_Dashed_Line(Point2D const & start, Point2D const & end, unsigned color, bool pattern[], int offset); // level-2 1.001: virt1 m85 decoration, slot 18; claimed m85 0x35f570
    virtual int Draw_Masked_Dashed_Line(Point2D const & start, Point2D const & end, unsigned color, bool pattern[], int offset, bool draw_on_zero_alpha); // level-2 1.001: virt1 m85 decoration, slot 19 (was Slot19)
    virtual bool Draw_Masked_Line(Point2D const & start, Point2D const & end, unsigned color, bool draw_on_zero_alpha); // level-2 1.001: virt1 m85 decoration, slot 20 (was Slot20)
    virtual bool Draw_Rect(RectangleStruct const & rect, int color);
    virtual bool Draw_Rect(RectangleStruct const & cliprect, RectangleStruct const & rect, int color);
    virtual void * Lock(Point2D point = Point2D(0, 0)) const { LockLevel++; return NULL; } // level-2 1.001: virt1 const as m85 xsurface.h
    virtual bool Unlock(void) const { LockLevel--; return true; } // level-2 1.001: virt1 const as m85 xsurface.h
    virtual bool Is_Locked(void) const { return LockLevel != 0; }
    virtual bool Is_Direct_Draw(void) const { return false; }
    // slots 34/35 (XSurface only)
    virtual bool Put_Pixel_Clip(Point2D const & point, int color, RectangleStruct const & cliprect); // level-2 1.001: virt1 m85 decoration (was (Point2D &, unsigned, RectangleStruct &))
    virtual int Get_Pixel_Clip(Point2D const & point, RectangleStruct const & cliprect) const; // level-2 1.001: virt1 m85 decoration (was unsigned (Point2D &, RectangleStruct &), not const)

    void Fill_Circle(int x, int y, int radius, RectangleStruct clip, unsigned color);

    mutable int LockLevel;       // +0x0c // level-2 1.001: virt1 mutable as m85 xsurface.h LockCount (const Lock / Unlock)
    int BytesPerPixel;   // +0x10
};

class BSurface : public XSurface {
public:
    BSurface(int width, int height, int bpp, void * buffer = NULL) :
        XSurface(width, height, bpp),
        Buffer(buffer, width * height * bpp)
    {
    }


    virtual void * Lock(Point2D point = Point2D(0, 0)) const { // level-2 1.001: virt1 const as m85 bsurface.h
        XSurface::Lock();
        return (char *)Buffer.Get_Buffer() + point.Y * Stride() + point.X * Bytes_Per_Pixel();
    }
    virtual int Bytes_Per_Pixel(void) const { return BytesPerPixel; } // level-2 1.001: virt1 m85 bsurface.h name (was Get_Bytes_Per_Pixel)
    virtual int Stride(void) const { return Get_Width() * BytesPerPixel; } // level-2 1.001: virt1 m85 bsurface.h name (was Get_Pitch)

    Buffer Buffer;  // +0x14
};
