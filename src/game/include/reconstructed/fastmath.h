#pragma once
// Table-based math (GAME.EXE 0x4ba080 sqrt via table 0x80013c, 0x4ba0f0 sin, 0x4ba140 cos, 0x4ba190 tan, 0x4ba220 atan).
// level-2 1.001: the names of the claimed bodies in src/m85/src/fastmath.cpp (mischa85 1.006 fastmath.h; 0x4ba190 returns
// tanf, 0x4ba220 returns atan2(f, 1)), so that callers and definitions use one name in the final link.
namespace fastmath {
double __cdecl sqrt(double value);
double __cdecl sin(double angle);
double __cdecl cos(double angle);
double __cdecl tan(double value);
double __cdecl atan(double value);
}
