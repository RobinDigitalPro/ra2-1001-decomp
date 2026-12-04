// AbstractTypeClass: base of all type classes (RTTI .?AVAbstractTypeClass@@).
#pragma once
#include "abstract.h"
#include "vector.h"
#include "fixstr.h"

class CCINIClass;
class CRCEngine; enum TheaterType; // level-2 1.001: virt1 (VC6 incomplete-enum extension) the m85 parameter type of Init_Theater

class AbstractTypeClass : public AbstractClass {
public:
    AbstractTypeClass(char const * ini_name);
    AbstractTypeClass(NoInitClass const & x);
    virtual ~AbstractTypeClass();

    bool operator == (char const * name) const;

    virtual void Compute_CRC(CRCEngine & crc) const;
    virtual void Init_Theater(TheaterType theater); // level-2 1.001: virt1 m85 abstype.h slot 24 name (was Load_Theater_Art(int))
    virtual bool Read_INI(CCINIClass const & ini);
    virtual bool Write_INI(CCINIClass & ini) const;

    FixedString<0x18> ID;            // +0x24
    FixedString<0x1f> UINameLabel;   // +0x3d
    wchar_t const * UIName;          // +0x60
    FixedString<0x30> Name;          // +0x64
};

extern DynamicVectorClass<AbstractTypeClass *> AbstractTypes;

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
extern wchar_t NullWString[]; // level-2 1.001 (link7, W18): 0x0082208C, the shared empty wide string (was EmptyUIName)
