// Surface hierarchy (RTTI .?AVSurface@@ 34 slots, .?AVXSurface@@ / .?AVBSurface@@ 36 slots).
// Inline methods are emitted in the first translation unit that uses them; method names provisional.
#pragma once
#include <stddef.h>
#include "RECT.H"
#include "BUFFER.H"
#include "POINT.H"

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
    virtual bool Fill_Rect_Trans(RectangleStruct & area, unsigned color, unsigned opacity) = 0;
    virtual void Draw_Ellipse(int x, int y, int rx, int ry, RectangleStruct clip, unsigned color) = 0;
    virtual bool Put_Pixel(Point2D const & point, int color) = 0;
    virtual int Get_Pixel(Point2D const & point) const = 0;
    virtual bool Draw_Line(Point2D const & start, Point2D const & end, int color) = 0;
    virtual bool Draw_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int color) = 0;
    virtual bool Slot13(int, int, int, int, int, int, int) = 0;
    virtual bool Slot14(int, int, int, int, int, int, int) = 0;
    virtual bool Slot15(int, int, int, int, int, int, int, int, int, int, int) = 0;
    virtual bool Slot16(int, int, int, int, int, int, int) = 0;
    virtual bool Plot_Line(RectangleStruct & cliprect, Point2D & start, Point2D & end, void (* plot)(Point2D & point)) = 0;
    virtual int Draw_Dashed_Line(Point2D & start, Point2D & end, unsigned color, bool * pattern, int offset) = 0;
    virtual int Slot19(int, int, int, int, int, int) = 0;
    virtual bool Slot20(int, int, int, int) = 0;
    virtual bool Draw_Rect(RectangleStruct const & rect, int color) = 0;
    virtual bool Draw_Rect(RectangleStruct const & cliprect, RectangleStruct const & rect, int color) = 0;
    virtual void * Lock(Point2D point = Point2D(0, 0)) = 0;
    virtual bool Unlock(void) = 0;
    virtual bool Can_Lock(int x = 0, int y = 0) { return true; }
    virtual bool Can_Blit(int x = 0, int y = 0) { return true; }
    virtual bool Is_Locked(void) const = 0;
    virtual int Get_Bytes_Per_Pixel(void) const = 0;
    virtual int Get_Pitch(void) const = 0;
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
    virtual bool Fill_Rect_Trans(RectangleStruct & area, unsigned color, unsigned opacity);
    virtual void Draw_Ellipse(int x, int y, int rx, int ry, RectangleStruct clip, unsigned color);
    virtual bool Put_Pixel(Point2D const & point, int color);
    virtual int Get_Pixel(Point2D const & point) const;
    virtual bool Draw_Line(Point2D const & start, Point2D const & end, int color);
    virtual bool Draw_Line(RectangleStruct const & cliprect, Point2D const & start, Point2D const & end, int color);
    virtual bool Slot13(int, int, int, int, int, int, int);
    virtual bool Slot14(int, int, int, int, int, int, int);
    virtual bool Slot15(int, int, int, int, int, int, int, int, int, int, int);
    virtual bool Slot16(int, int, int, int, int, int, int);
    virtual bool Plot_Line(RectangleStruct & cliprect, Point2D & start, Point2D & end, void (* plot)(Point2D & point));
    virtual int Draw_Dashed_Line(Point2D & start, Point2D & end, unsigned color, bool * pattern, int offset);
    virtual int Slot19(int, int, int, int, int, int);
    virtual bool Slot20(int, int, int, int);
    virtual bool Draw_Rect(RectangleStruct const & rect, int color);
    virtual bool Draw_Rect(RectangleStruct const & cliprect, RectangleStruct const & rect, int color);
    virtual void * Lock(Point2D point = Point2D(0, 0)) { LockLevel++; return NULL; }
    virtual bool Unlock(void) { LockLevel--; return true; }
    virtual bool Is_Locked(void) const { return LockLevel != 0; }
    virtual bool Is_Direct_Draw(void) const { return false; }
    // slots 34/35 (XSurface only)
    virtual bool Put_Pixel_Clip(Point2D & point, unsigned color, RectangleStruct & cliprect);
    virtual unsigned Get_Pixel_Clip(Point2D & point, RectangleStruct & cliprect);

    void Fill_Circle(int x, int y, int radius, RectangleStruct clip, unsigned color);

    int LockLevel;       // +0x0c
    int BytesPerPixel;   // +0x10
};

class BSurface : public XSurface {
public:
    BSurface(int width, int height, int bpp, void * buffer = NULL) :
        XSurface(width, height, bpp),
        Buffer(buffer, width * height * bpp)
    {
    }


    virtual void * Lock(Point2D point = Point2D(0, 0)) {
        XSurface::Lock();
        return (char *)Buffer.Get_Buffer() + point.Y * Get_Pitch() + point.X * Get_Bytes_Per_Pixel();
    }
    virtual int Get_Bytes_Per_Pixel(void) const { return BytesPerPixel; }
    virtual int Get_Pitch(void) const { return Get_Width() * BytesPerPixel; }

    Buffer Buffer;  // +0x14
};
