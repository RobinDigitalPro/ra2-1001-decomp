/* SPDX-License-Identifier: GPL-3.0-or-later */
/* New file of the level-2 reconstruction of GAME.EXE 1.001 (link6, 2026-11-30): the IIDs / CLSIDs of the MIDL file
   iflyctrl_i.c, in the 1.001 .rdata order 0x78d080..0x78d080.  Every value is the GAME.EXE .rdata bytes at that address; the names are
   level2_symbols names or the community MIDL names (meastes redalert2-decomp include/*_i.c, OpenTS contributors,
   GPL-3.0-or-later; see docs/level2/SOURCES_CREDITS.md).  MIDL output form: C, const data in .rdata. */

#ifndef __IID_DEFINED__
#define __IID_DEFINED__
typedef struct _IID
{
    unsigned long x;
    unsigned short s1;
    unsigned short s2;
    unsigned char c[8];
} IID;
#endif /* __IID_DEFINED__ */

#ifndef CLSID_DEFINED
#define CLSID_DEFINED
typedef IID CLSID;
#endif /* CLSID_DEFINED */

const IID IID_IFlyControl = {0x820F501C,0x4F39,0x11D2,{0x9B,0x70,0x00,0x10,0x4B,0x97,0x2F,0xE8}};   /* 0x78d080 */
