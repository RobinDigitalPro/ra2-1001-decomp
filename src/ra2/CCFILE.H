// File class hierarchy shared by the src/ra2 translation units (RTTI: CCFileClass : CDFileClass : BufferIOFileClass :
// RawFileClass : FileClass, 17 virtual slots each). The full Westwood headers are m85 wwfile.h / rawfile.h / bfiofile.h /
// cdfile.h / ccfile.h; this stub keeps their virtual overrides and decorations, so that every vtable copy a src/ra2 TU emits
// (??_7CDFileClass@@6B@ and ??_7CCFileClass@@6B@ from the inline destructors) equals the retail table:
//   CDFileClass 0x785658, CCFileClass 0x7856a0, BufferIOFileClass 0x78773c, RawFileClass 0x793c84.
// Data members are size stand-ins (layout not reconstructed here). level-2 1.001 (vtfile1 2026-12-01); before this, ten TUs
// carried local copies without the BufferIOFileClass / CDFileClass / CCFileClass overrides and emitted tables whose slots pointed
// at RawFileClass bodies (data5 comdat_variant rows).
#pragma once
#include <stddef.h>
#include "BUFFER.H"

class Wstring;

class FileClass {
public:
    virtual ~FileClass() {}
    virtual char const * File_Name() const = 0;
    virtual char const * Set_Name(char const * filename) = 0;
    virtual int Create() = 0;
    virtual int Delete() = 0;
    virtual bool Is_Available(int forced = false) = 0;
    virtual bool Is_Open() const = 0;
    virtual int Open(char const * filename, int rights = 1) = 0;
    virtual int Open(int rights = 1) = 0;
    virtual int Read(void * buffer, int size) = 0;
    virtual int Seek(int pos, int dir = 1) = 0;
    virtual int Size() = 0;
    virtual int Write(void const * buffer, int size) = 0;
    virtual void Close() = 0;
    virtual unsigned int Get_Date_Time() { return 0; }             // 0x62fc50
    virtual bool Set_Date_Time(unsigned int) { return false; }     // 0x62fc60
    virtual void Error(int error, int canretry = false, char const * filename = NULL) = 0;
};

class RawFileClass : public FileClass {
public:
    RawFileClass(char const * filename);                            // 0x6300e0
    RawFileClass();
    virtual ~RawFileClass();                                        // 0x630060
    virtual char const * File_Name() const;                         // 0x401940
    virtual char const * Set_Name(char const * filename);           // 0x630110
    virtual int Create();                                           // 0x6307a0
    virtual int Delete();                                           // 0x6307e0
    virtual bool Is_Available(int forced = false);                  // 0x630240
    virtual bool Is_Open() const;                                   // 0x630a70
    virtual int Open(char const * filename, int rights = 1);        // 0x630180
    virtual int Open(int rights = 1);                               // 0x6301a0
    virtual int Read(void * buffer, int size);                      // 0x630330
    virtual int Seek(int pos, int dir = 1);                         // 0x630550
    virtual int Size();                                             // 0x630720
    virtual int Write(void const * buffer, int size);               // 0x630420
    virtual void Close();                                           // 0x6302f0
    virtual unsigned int Get_Date_Time();                           // 0x630840
    virtual bool Set_Date_Time(unsigned int datetime);              // 0x630890
    virtual void Error(int error, int canretry = false, char const * filename = NULL);   // 0x6300d0
private:
    char RawFileData[0x1C];             // +0x04, layout not reconstructed
};

class BufferIOFileClass : public RawFileClass {
public:
    virtual ~BufferIOFileClass();                                   // 0x42f250
    virtual char const * Set_Name(char const * filename);           // 0x42f550
    virtual bool Is_Available(int forced = false);                  // 0x42f5e0
    virtual bool Is_Open() const;                                   // 0x42f600
    virtual int Open(char const * filename, int rights = 1);        // 0x42f620
    virtual int Open(int rights = 1);                               // 0x42f640
    virtual int Read(void * buffer, int size);                      // 0x42f980
    virtual int Seek(int pos, int dir = 1);                         // 0x42fb90
    virtual int Size();                                             // 0x42fc80
    virtual int Write(void const * buffer, int size);               // 0x42f730
    virtual void Close();                                           // 0x42fca0
private:
    char BufferIOData[0x34];            // +0x20, layout not reconstructed
};

class CDFileClass : public BufferIOFileClass {
public:
    CDFileClass(char const * filename);                             // 0x46f930
    CDFileClass(Wstring const & filename);
    CDFileClass();
    virtual ~CDFileClass() {}
    virtual char const * Set_Name(char const * filename);           // 0x46fd50
    virtual int Open(char const * filename, int rights = 1);        // 0x46fe50
    virtual int Open(int rights = 1);                               // 0x46fa10
};

class CCFileClass : public CDFileClass {
public:
    CCFileClass(char const * filename);                             // 0x468b70
    CCFileClass(Wstring const & filename);                          // 0x468bb0
    CCFileClass();                                                  // 0x468bf0
    virtual ~CCFileClass() { Position = 0; }
    virtual bool Is_Available(int forced = false);                  // 0x468dc0
    virtual bool Is_Open() const;                                   // 0x468e00
    virtual int Open(char const * filename, int rights = 1);        // 0x401980 (inline in m85 ccfile.h, claimed in animtype.cpp)
    virtual int Open(int rights = 1);                               // 0x468e40
    virtual int Read(void * buffer, int size);                      // 0x468c80
    virtual int Seek(int pos, int dir = 1);                         // 0x468d10
    virtual int Size();                                             // 0x468d70
    virtual int Write(void const * buffer, int size);               // 0x468c50
    virtual void Close();                                           // 0x468e10
    virtual unsigned int Get_Date_Time();                           // 0x468f70
    virtual bool Set_Date_Time(unsigned int datetime);              // 0x469020
    virtual void Error(int error, int canretry = false, char const * filename = NULL);   // 0x468c20
private:
    Buffer Data;                        // +0x54
    long Position;                      // +0x60
};
