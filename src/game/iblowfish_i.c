/* SPDX-License-Identifier: GPL-3.0-or-later */
/* New file of the level-2 reconstruction of GAME.EXE 1.001 (link6, 2026-11-30): the IIDs / CLSIDs of the MIDL file
   iblowfish_i.c, in the 1.001 .rdata order 0x78ca60..0x78ca70.  Every value is the GAME.EXE .rdata bytes at that address; the names are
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

const IID LIBID_BlowfishLibrary = {0xE7F91750,0x8861,0x11D1,{0xB7,0x07,0x00,0xA0,0x24,0xDD,0xAF,0xD1}};   /* 0x78ca60 */
const CLSID CLSID_BlowfishObject = {0x1440AD10,0x6AA8,0x11D1,{0xB6,0xF9,0x00,0xA0,0x24,0xDD,0xAF,0xD1}};   /* 0x78ca70 */
