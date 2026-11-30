#pragma once
// Rectangle (four ints): the Westwood template TRect<T> (TS rect.h, m85 include/rect.h; RTTI .?AV?$TRect@H@@).
#include <stddef.h>
#include "POINT.H"

template<class T>
class TRect {
public:
    TRect() {}
    TRect(T x, T y, T w, T h) : X(x), Y(y), Width(w), Height(h) {}
    TRect(TPoint2D<T> const & point, T w, T h);  // 0x453ab0 (int)
    TPoint2D<T> Top_Left(void) const;           // 0x435420 (int)
    T X;
    T Y;
    T Width;
    T Height;
};
typedef TRect<int> RectangleStruct;

// Intersection of two rectangles (fastcall, result through ecx). x/y are adjusted by the amount
// the second rectangle was moved. The two-argument form is an inline wrapper: GAME.EXE evaluates
// the rectangle arguments (Get_Rect calls) before it pushes the two NULL pointers, which default
// arguments do not reproduce.
TRect<int> const Intersect(TRect<int> const & rect1, TRect<int> const & rect2, int * x, int * y); // 0x41fdf0
inline RectangleStruct Intersect(RectangleStruct const & rect1, RectangleStruct const & rect2)
{
    return Intersect(rect1, rect2, NULL, NULL);
}
