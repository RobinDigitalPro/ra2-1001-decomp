#pragma once
// INI database (GAME.EXE methods 0x50be00, 0x50ddf0, 0x50da40, 0x50adf0). Layout not reconstructed; names provisional.
class INIClass {
public:
    struct INISection;
    INISection * Find_Section(char const * section) const;
    int Get_String(char const * section, char const * entry, char const * defvalue, char * buffer, int size) const;
    bool Put_String(char const * section, char const * entry, char const * string);
    bool Clear(char const * section, char const * entry);
};
class CCINIClass : public INIClass {
public:
};
