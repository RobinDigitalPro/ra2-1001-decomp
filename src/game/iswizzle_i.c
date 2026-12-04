/* SPDX-License-Identifier: GPL-3.0-or-later */
/* New file of the level-2 reconstruction of GAME.EXE 1.001 (link6, 2026-11-30): the IIDs / CLSIDs of the MIDL file
   iswizzle_i.c, in the 1.001 .rdata order 0x78d060..0x78d060.  Every value is the GAME.EXE .rdata bytes at that address; the names are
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

const IID IID_ISwizzle = {0x5FF0CA70,0x8B12,0x11D1,{0xB7,0x08,0x00,0xA0,0x24,0xDD,0xAF,0xD1}};   /* 0x78d060 */
