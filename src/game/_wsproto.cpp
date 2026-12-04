// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _wsproto.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: PacketTransport .bss 0x821f90, the module between _winfix (WinVersion 0x821f00) and _xmouse (link6, 2026-11-30)

#include "_wsproto.h"

WinsockInterfaceClass * PacketTransport;
