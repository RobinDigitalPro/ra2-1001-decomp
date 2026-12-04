#pragma once
// Two-dimensional points: the Westwood template TPoint2D<T> and class Point2D (TS point.h, m85 include/point.h).
// Decorations from GAME.EXE claims: ??H?$TPoint2D@H@@QBE?BV0@ABV0@@Z (0x435400), class Point2D (VPoint2D@@).

// Point returned by the out-of-line TRect<int>::Top_Left (0x435420) and its operator+ (0x435400).
// GAME.EXE builds a Point2D by-value argument (e.g. of Surface::Lock) from it in place
// ("sub esp,8; mov ecx,esp; copy"), which needs the inline converting constructor of Point2D,
// while Point2D references are pushed as two dwords.
template<class T>
class TPoint2D {
public:
    TPoint2D() {}
    TPoint2D(T x, T y) : X(x), Y(y) {}
    TPoint2D<T> const operator + (TPoint2D<T> const & that) const;  // 0x435400 (int)
    T X;
    T Y;
};

// User constructors are required (non-POD): GAME.EXE passes it by value in two registers pushed
// as `xor edx,edx; xor eax,eax; push edx; push eax` (e.g. Surface::Lock) and returns it through
// a hidden pointer (e.g. Fancy_Text_Print).
// TS / m85 derive Point2D from TPoint2D<int>; that form shifts a count-type operand order in the unclaimed
// LoadProgressMgr::Draw_It (LdPrgMgr.cpp; GAME.EXE has the order of this standalone form), so Point2D keeps its
// own members here (same layout and decoration; link5 2026-11-30).
class Point2D {
public:
    Point2D() {}
    Point2D(int x, int y) : X(x), Y(y) {}
    Point2D(TPoint2D<int> const & point) : X(point.X), Y(point.Y) {}
    int X;
    int Y;
};
