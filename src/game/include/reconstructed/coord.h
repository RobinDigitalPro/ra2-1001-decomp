#pragma once
#include "point.h"
// Cell and lepton coordinates (two shorts / three ints, constructors evidenced by GAME.EXE initializers).
// class Cell: the Westwood cell coordinate (TS coord.h, m85 include/coord.h; RTTI .?AV?$VectorClass@VCell@@@@),
// derived from TPoint2D<short> with Cell() and Cell(int, int) as there: GAME.EXE's Foundations initializer (0x6da020)
// calls the out-of-line Cell(int, int) after VC6 stops inlining, which this two-level form reproduces and a flat
// Cell(short, short) does not.  The inline operators are the ones of the TU-local copies it replaces (MPCoop.cpp, ...).
class Cell : public TPoint2D<short> {
public:
    Cell() : TPoint2D<short>() {}
    Cell(int x, int y) : TPoint2D<short>(x, y) {}
    bool operator == (Cell const & cell) const { return X == cell.X && Y == cell.Y; }
    bool operator != (Cell const & cell) const { return X != cell.X || Y != cell.Y; }
    Cell operator - (Cell const & cell) const { return Cell((short)(X - cell.X), (short)(Y - cell.Y)); }
};
#ifndef RA2_CELLSTRUCT_STRUCT   // level-2 1.001: Power.CPP declares the struct CellStruct of m85 comtypes.h instead
typedef Cell CellStruct;
#endif

// class Coord: the Westwood lepton coordinate (TS coord.h, m85 include/coord.h derive it from TPoint3D<int>; the
// fields and the inline constructor here are those evidenced by GAME.EXE initializers).
class Coord {
public:
    int X;
    int Y;
    int Z;
    Coord(int x, int y, int z) : X(x), Y(y), Z(z) {}
    // level-2 1.001: endE: the member comparison of TS / m85 TPoint3D<int> (point.h): the inlined member form (this + rvalue) gives
    // BeaconClass::Set_Coord_And_House 0x42dd60 its Y/Z registers (endD; a free operator == (left, right) swaps them).
    bool operator == (Coord const & rvalue) const { return X == rvalue.X && Y == rvalue.Y && Z == rvalue.Z; }
    bool operator != (Coord const & rvalue) const { return X != rvalue.X || Y != rvalue.Y || Z != rvalue.Z; }
};
typedef Coord CoordStruct;
