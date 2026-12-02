// Probably C:\RA2\XSurface.cpp (level-2 reconstruction of GAME.EXE 1.001)
// XSurface (RTTI .?AVXSurface@@, vtable 0x785f8c): Westwood's software surface. All drawing goes
// through the virtual Lock/Unlock/Stride/Bytes_Per_Pixel of the derived class (BSurface,
// DSurface), so the pixel code here works on any 8 or 16 bit surface.
//
// TU boundary: the file starts at 0x35f270 with its only dynamic initializer (16-byte zero
// rectangle at 0xb10408, already matched) and ends before 0x3612c0, where the BlitPlain/BlitTrans
// template instances it instantiates begin (claimed by templates/BLIT_INSTANCES.cpp). The next
// initializer is 0x3614a0. Function, parameter and global names are provisional except XSurface.
// Surface/XSurface, Point2D/TPoint2D and RectangleStruct come from SURFACE.H, POINT.H and RECT.H
// (corrected from this file's former local copies; see W/analysis/level2/agents/XSURFACE.claims.json).
//
// Open (byte mismatches; logic believed complete): Draw_Line(cliprect,...) 0x35f2c0,
// Draw_Dashed_Line 0x35f570, Plot_Line 0x35f840 (register allocation), Fill_Rect(cliprect, area)
// 0x35fd00 (stack slots/register choice in case 2), Draw_Ellipse 0x360000, Fill_Circle 0x3605d0
// (induction variables), Lock_Surfaces 0x360cf0 (overlap test registers), Clip_Line 0x360f60 (x87).
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "../SURFACE.H"
#include "../BLIT.H"

// ---- local declarations (to be moved to headers by the integrator) ----

// Blits sourcerect of source to destrect of dest through blitter (0x4349a0, m85 blit.h Bit_Blit).
enum ZGradientType {};   // m85 zbuffer (value passed as a number)
bool Bit_Blit(Surface & dest, RectangleStruct const & destrect, Surface const & source, RectangleStruct const & sourcerect,
                  Blitter const & blitter, int zmin = 0, ZGradientType level = ZGradientType(3), int alpha = 1000, int warp = 0);

bool Blit_Clip(RectangleStruct & torect, RectangleStruct const & tobounds, RectangleStruct & fromrect, RectangleStruct const & frombounds);
bool Lock_Surfaces(Surface & dest, RectangleStruct const & destbounds, RectangleStruct & destrect,
                   Surface & source, RectangleStruct const & sourcebounds, RectangleStruct & sourcerect,
                   bool & overlap, void * & destptr, void * & sourceptr);
bool Lock_Surfaces(Surface & dest, RectangleStruct & destrect, Surface & source, RectangleStruct & sourcerect,
                   bool & overlap, void * & destptr, void * & sourceptr);
bool Blit_Plain(Surface & dest, RectangleStruct const & destrect, Surface & source, RectangleStruct const & sourcerect);
bool Blit_Trans(Surface & dest, RectangleStruct const & destrect, Surface & source, RectangleStruct const & sourcerect);
bool Clip_Line(Point2D & start, Point2D & end, RectangleStruct const & rect);
int Line_Clip_Code(RectangleStruct const & rect, double x, double y);
// Stores count copies of value at dest and returns the end pointer in eax (inline assembly; the
// x86 code of the dword fills in Fill_Rect, which also forces its EBP frame).
#pragma warning(disable : 4035)
inline void * Fill_Dwords(void * dest, unsigned long value, int count)
{
    __asm {
        push edi
        mov ecx, count
        mov edi, dest
        cmp ecx, 0
        jle done
        mov eax, value
        rep stosd
done:
        mov eax, edi
        pop edi
    }
}
#pragma warning(default : 4035)
// ---- end of local declarations ----

static RectangleStruct ZeroRect(0, 0, 0, 0);   // 0xb10408 (initializer 0x35f270, already matched)

bool XSurface::Draw_Line(Point2D const & start, Point2D const & end, int color)
{
    return XSurface::Draw_Line(Get_Rect(), start, end, color);
}

// level-2 1.001: vtpick2: removed XSurface::Draw_Line(cliprect, start, end, color) - unclaimed twin of claim 0x35f2c0 (m85 xsurface.cpp)

































































































// level-2 1.001: REMOVED XSurface::Draw_Dashed_Line - virt1: unreached twin of the claimed m85 xsurface.cpp body (the ra2 SURFACE.H view now has the m85 decoration, so the ra2 vtable copies name the claim)




















































































































int XSurface::Draw_Masked_Dashed_Line(Point2D const &, Point2D const &, unsigned, bool [], int, bool) // level-2 1.001: virt1 m85 name (was Slot19); the m85 xsurface.cpp twin leaves
{
    return 0;
}

bool XSurface::Draw_Masked_Line(Point2D const &, Point2D const &, unsigned, bool) // level-2 1.001: virt1 m85 name (was Slot20); the m85 xsurface.cpp twin leaves
{
    return false;
}

bool XSurface::Draw_Depth_Shaded_Line(RectangleStruct const &, Point2D const &, Point2D const &, unsigned, int, int, bool) // level-2 1.001: virt1 m85 name (was Slot13); the m85 twin leaves
{
    return false;
}

bool XSurface::Draw_Depth_Glow_Line(RectangleStruct const &, Point2D const &, Point2D const &, int, int, int, bool) // level-2 1.001: virt1 m85 name (was Slot14); the m85 twin leaves
{
    return false;
}

bool XSurface::Draw_Depth_Antialiased_Line(RectangleStruct const &, Point2D const &, Point2D const &, RGBClass &, int, int, bool, bool, bool, bool, float) // level-2 1.001: virt1 m85 name (was Slot15); the m85 twin leaves
{
    return false;
}

bool XSurface::Draw_RGB_Multiplying_Line(RectangleStruct const &, Point2D const &, Point2D const &, RGBClass const &, float, int, int) // level-2 1.001: virt1 m85 name (was Slot16); the m85 twin leaves
{
    return false;
}

// level-2 1.001: INFERRED TU-local adaptation of the reference Bias_To helper.
static inline Point2D const Plot_Bias_To(Point2D const & point, RectangleStruct const & rect)
{
    return Point2D(point.X + rect.X, point.Y + rect.Y);
}

// level-2 1.001: REMOVED XSurface::Plot_Line - virt1: unreached twin of the claimed m85 xsurface.cpp body (the ra2 SURFACE.H view now has the m85 decoration, so the ra2 vtable copies name the claim)










































































bool XSurface::Draw_Rect(RectangleStruct const & rect, int color)
{
    return XSurface::Draw_Rect(Get_Rect(), rect, color);
}

bool XSurface::Draw_Rect(RectangleStruct const & cliprect, RectangleStruct const & rect, int color)
{
    Point2D topleft(rect.X, rect.Y);
    Point2D topright(rect.X + rect.Width - 1, rect.Y);
    Point2D bottomleft(rect.X, rect.Y + rect.Height - 1);
    Point2D bottomright(rect.X + rect.Width - 1, rect.Y + rect.Height - 1);

    Draw_Line(cliprect, topleft, topright, color);
    Draw_Line(cliprect, topleft, bottomleft, color);
    Draw_Line(cliprect, topright, bottomright, color);
    Draw_Line(cliprect, bottomleft, bottomright, color);
    return true;
}

int XSurface::Get_Pixel(Point2D const & point) const   // level-2 1.001: names5 2026-12-01: const as in m85 xsurface.cpp (Westwood's ((Surface *)this) lock)
{
    unsigned color = 0;
    void * ptr = ((Surface *)this)->Lock(point);
    if (ptr != NULL) {
        if (Bytes_Per_Pixel() == 2) {
            color = *(unsigned short *)ptr;
        } else {
            color = *(unsigned char *)ptr;
        }
        ((Surface *)this)->Unlock();
    }
    return color;
}

bool XSurface::Put_Pixel(Point2D const & point, int color)
{
    void * ptr = Lock(point);
    if (ptr != NULL) {
        if (Bytes_Per_Pixel() == 2) {
            *(unsigned short *)ptr = color;
        } else {
            *(unsigned char *)ptr = color;
        }
        Unlock();
        return true;
    }
    return false;
}

int XSurface::Get_Pixel_Clip(Point2D const & point, RectangleStruct const & cliprect) const // level-2 1.001: virt1 m85 decoration; the m85 xsurface.cpp twin leaves
{
    int color = 0;
    if (point.X >= cliprect.X && point.X < cliprect.X + cliprect.Width &&
        point.Y >= cliprect.Y && point.Y < cliprect.Y + cliprect.Height) {
        void * ptr = Lock(point);
        if (ptr != NULL) {
            if (Bytes_Per_Pixel() == 2) {
                color = *(unsigned short *)ptr;
            } else {
                color = *(unsigned char *)ptr;
            }
            Unlock();
        }
    }
    return color;
}

bool XSurface::Put_Pixel_Clip(Point2D const & point, int color, RectangleStruct const & cliprect) // level-2 1.001: virt1 m85 decoration; the m85 xsurface.cpp twin leaves
{
    if (point.X >= cliprect.X && point.X < cliprect.X + cliprect.Width &&
        point.Y >= cliprect.Y && point.Y < cliprect.Y + cliprect.Height) {
        void * ptr = Lock(point);
        if (ptr != NULL) {
            if (Bytes_Per_Pixel() == 2) {
                *(unsigned short *)ptr = color;
            } else {
                *(unsigned char *)ptr = color;
            }
            Unlock();
            return true;
        }
    }
    return false;
}

bool XSurface::Fill_Rect(RectangleStruct const & area, int color)
{
    return XSurface::Fill_Rect(area, Get_Rect(), color);
}

// level-2 1.001: vtpick2: removed XSurface::Fill_Rect(cliprect, area, color) - unclaimed twin of claim 0x35fd00 (m85 xsurface.cpp)
















































































bool XSurface::Fill_Rect_Trans(RectangleStruct const &, RGBClass const &, unsigned) // level-2 1.001: virt1 m85 decoration; the m85 xsurface.cpp twin leaves
{
    return false;
}

// level-2 1.001: REMOVED XSurface::Draw_Ellipse - virt1: unreached twin of the claimed m85 xsurface.cpp body (the ra2 SURFACE.H view now has the m85 decoration, so the ra2 vtable copies name the claim)

































































































// level-2 1.001: REMOVED XSurface::Fill_Circle - dead1: unreached in the level-2 link, no 1.001 address (W26 closure)



















bool XSurface::Fill(int color)
{
    return Fill_Rect(Get_Rect(), Get_Rect(), color);
}

bool XSurface::Blit_From(Surface const & from, bool trans, bool unknown)
{
    RectangleStruct torect = Get_Rect();
    torect.X = 0;
    torect.Y = 0;
    RectangleStruct fromrect = from.Get_Rect();
    fromrect.X = 0;
    fromrect.Y = 0;
    return Blit_From(torect, from, fromrect, trans, unknown);
}

bool XSurface::Blit_From(RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromarea, bool trans, bool unknown)
{
    return XSurface::Blit_From(Get_Rect(), toarea, from, from.Get_Rect(), fromarea, trans, unknown);
}

bool XSurface::Blit_From(RectangleStruct const & toclip, RectangleStruct const & toarea, Surface const & from, RectangleStruct const & fromclip, RectangleStruct const & fromarea, bool trans, bool)
{
    RectangleStruct torect = toarea;
    RectangleStruct fromrect = fromarea;
    if (Blit_Clip(torect, toclip, fromrect, fromclip)) {
        if (trans) {
            return Blit_Trans(*this, torect, (Surface &)from, fromrect);   // level-2 1.001: names5 2026-12-01: Blit_Trans / Blit_Plain keep their claimed (Surface &) source
        }
        return Blit_Plain(*this, torect, (Surface &)from, fromrect);
    }
    return false;
}

bool Blit_Clip(RectangleStruct & torect, RectangleStruct const & tobounds, RectangleStruct & fromrect, RectangleStruct const & frombounds)
{
    if (torect.Width == fromrect.Width && torect.Height == fromrect.Height) {
        if (torect.X < 0) {
            fromrect.X -= torect.X;
            fromrect.Width += torect.X;
            torect.Width += torect.X;
            torect.X = 0;
        }
        if (torect.Y < 0) {
            fromrect.Y -= torect.Y;
            fromrect.Height += torect.Y;
            torect.Height += torect.Y;
            torect.Y = 0;
        }
        int over = torect.X - tobounds.Width + torect.Width;
        if (over > 0) {
            fromrect.Width -= over;
            torect.Width -= over;
        }
        over = torect.Height - tobounds.Height + torect.Y;
        if (over > 0) {
            fromrect.Height -= over;
            torect.Height -= over;
        }
        if (fromrect.X < 0) {
            torect.X -= fromrect.X;
            fromrect.Width += fromrect.X;
            torect.Width += fromrect.X;
            fromrect.X = 0;
        }
        if (fromrect.Y < 0) {
            torect.Y -= fromrect.Y;
            fromrect.Height += fromrect.Y;
            torect.Height += fromrect.Y;
            fromrect.Y = 0;
        }
        over = fromrect.Width - frombounds.Width + fromrect.X;
        if (over > 0) {
            fromrect.Width -= over;
            torect.Width -= over;
        }
        over = fromrect.Y - frombounds.Height + fromrect.Height;
        if (over > 0) {
            fromrect.Height -= over;
            torect.Height -= over;
        }
    } else {
        torect = Intersect(torect, tobounds);
        fromrect = Intersect(fromrect, frombounds);
    }
    return torect.Width > 0 && torect.Height > 0 && fromrect.Width > 0 && fromrect.Height > 0;
}

bool Lock_Surfaces(Surface & dest, RectangleStruct & destrect, Surface & source, RectangleStruct & sourcerect,
                   bool & overlap, void * & destptr, void * & sourceptr)
{
    return XSurface::Prep_For_Blit(dest, dest.Get_Rect(), destrect, source, source.Get_Rect(), sourcerect, overlap, destptr, sourceptr); // level-2 1.001: the claimed m85 body 0x360cf0 (cleanup1)
}

// level-2 1.001: REMOVED Lock_Surfaces (9 arguments) - unclaimed twin of XSurface::Prep_For_Blit 0x360cf0 (claimed in src/m85/src/xsurface.cpp); the 7-argument Lock_Surfaces calls that body (cleanup1)










































bool Blit_Plain(Surface & dest, RectangleStruct const & destrect, Surface & source, RectangleStruct const & sourcerect)
{
    if (dest.Bytes_Per_Pixel() == 1) {
        return Bit_Blit(dest, destrect, source, sourcerect, BlitPlain<unsigned char>());
    }
    return Bit_Blit(dest, destrect, source, sourcerect, BlitPlain<unsigned short>());
}

bool Blit_Trans(Surface & dest, RectangleStruct const & destrect, Surface & source, RectangleStruct const & sourcerect)
{
    if (dest.Bytes_Per_Pixel() == 1) {
        return Bit_Blit(dest, destrect, source, sourcerect, BlitTrans<unsigned char>());
    }
    return Bit_Blit(dest, destrect, source, sourcerect, BlitTrans<unsigned short>());
}

// level-2 1.001: REMOVED Clip_Line - virt1: unreached twin of the claimed m85 Clip_Line_To_Rect 0x360f60; its only caller was the removed Plot_Line twin


















































int Line_Clip_Code(RectangleStruct const & rect, double x, double y)
{
    int code = 0;
    if (x >= rect.X + rect.Width) {
        code = 2;
    } else if (x < rect.X) {
        code = 1;
    }
    if (y >= rect.Y + rect.Height) {
        code |= 4;
    } else if (y < rect.Y) {
        code |= 8;
    }
    return code;
}
// level-2 1.001: lnk3 2026-12-02: BlitTrans<unsigned char>::BlitForward (claim 0x3612c0, retail right after this module's code).
// The BLIT.H class specialization declares it; the body is Westwood's own TibSun inline-assembly text (m85 blitblit.h:2321,
// OpenTS code/blitblit.h), defined here so the owner of the class's vtable emits it. Before, an explicit `template class
// BlitTrans<unsigned char>;` in m85 xsurface.cpp supplied it together with a ctor / dtor that 1.001 does not have.
#pragma optimize("", off) // level-2 1.001: ORIGINAL COMPILE PROPERTY: Westwood's TibSun asm blitters compile with optimisation off (OpenTS code/blitblit.h:2319; prag1: GAME.EXE 0x3612c0 has the unoptimised frame)
void BlitTrans<unsigned char>::BlitForward(void * dest, void const * source, int len, int z_min, void *z_buff, void *a_buff, int alpha_level, int warp_offset) const
{
	__asm {
		mov	esi,[source]
		mov	edi,[dest]
		mov	ecx,[len]
		dec	edi
		inc	ecx
	}
again:
	__asm {
		dec	ecx
		jz		fini
		mov	al,[esi]
		inc	edi
		inc	esi
		test	al,al
		jz		again
		mov	[edi],al
		jmp	again
	}
fini:;
}
#pragma optimize("", on) // level-2 1.001: ORIGINAL COMPILE PROPERTY, as above
