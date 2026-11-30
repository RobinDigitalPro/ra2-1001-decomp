// String table lookup of RA2 1.001 (claimed in src/m85/src/strtable.cpp; class as src/m85/include/stringtable.h).
// Included where a module used to declare Fetch_String, on that one line (keeps __LINE__).  Claude agent link2, 2026-11-30.
#ifndef RA2_STRTABLE_H
#define RA2_STRTABLE_H
#ifdef LoadString
#undef LoadString
#endif
class StringTable {
public:
    static wchar_t const * LoadString(char const * label, char ** extra, char const * file, int line);   // 0x6eeb60 (label, extra, file, line)
};
#endif
