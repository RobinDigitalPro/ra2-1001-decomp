// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 OpenTS contributors (MapSizeGameOption::Describe body, from src/m85/src/wdtgameoptions.cpp)
// See LICENSE.md for applicable additional terms and warranty disclaimers.
// C:\RA2\WDTGameOptions.cpp (level-2 reconstruction of GAME.EXE 1.001)
// WorldDominationTour game options: the conditions a World Domination Tour territory places on a
// battle (map size, player count, flags) and their textual description. Class names GameOption,
// FlagGameOption and MapSizeGameOption come from RTTI; all other names are provisional. ThresholdGameOption and PlayerCountGameOption have no vtable in the binary (never constructed); their out-of-line methods 0x31d250..0x31d370 and 0x31d530/0x31d540 are unreferenced.
#include "RECT.H" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x31d040; merge3)
#include "GAMECONST.H"

// ---- local declarations (to be moved to headers by the integrator) ----
#include <stddef.h>

#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String) // 0x2eeb60 (also in ABSTYPE.H)

// Simple owned narrow string, one pointer (library code near 0x359260; name provisional).
class Wstring {
public:
    Wstring(char const * string);           // 0x359260
    Wstring(Wstring const & string); // 0x3592c0
    ~Wstring();                              // 0x359320
    char * get() const;                              // 0x35a030 (identical code to the const version)
    char * text() const;                  // 0x35a070
    unsigned length() const;                     // 0x35a0e0
    char * Buffer;
};
Wstring operator + (Wstring const & left, Wstring const & right);   // 0x35b110
Wstring Wstring_FromInt(int value);            // 0x35aec0 (sprintf "%d")

// Simple owned wide string, one pointer (library code near 0x35b300; name provisional).
class WideWstring {
public:
    WideWstring(wchar_t const * string);           // 0x35b300
    WideWstring(WideWstring const & string);   // 0x35b350
    ~WideWstring();                                 // 0x35b390
    unsigned length() const;                        // 0x35bde0
    WideWstring operator + (wchar_t const * string) const;   // 0x35b810
    wchar_t * Buffer;
};
WideWstring operator + (WideWstring const & left, WideWstring const & right);   // 0x35cda0

// RTTI .?AVReferenceCounted@@, vtable 0x793cd4.
class ReferenceCounted {
public:
    ReferenceCounted() : ReferenceCount(0) {}
    virtual ~ReferenceCounted();                 // 0x230cb0 (deleting 0x230cf0)
    virtual bool Is_Kind(int kind) const;        // 0x230ce0 (returns false; name provisional)
    virtual void Release();                      // 0x230cc0
    void Add_Ref() { ++ReferenceCount; }
    int ReferenceCount;
};

// RTTI .?AVrc_ptr_base@@, vtable 0x793ccc.
class rc_ptr_base {
public:
    rc_ptr_base();                               // 0x230a80
    rc_ptr_base(ReferenceCounted * pointer);     // 0x230a90
    rc_ptr_base(rc_ptr_base const & other);      // 0x230b00
    virtual ~rc_ptr_base();                      // 0x230ab0 (deleting 0x230b20)
    void Assign(void * pointer);              // 0x230ad0
protected:
    ReferenceCounted * Pointer;
};

template<class T>
class rc_ptr : public rc_ptr_base {
public:
    rc_ptr() {}
    rc_ptr(T * pointer) { Assign(pointer); }
    rc_ptr(rc_ptr<T> const & other) { Assign(other.Pointer); }
    virtual ~rc_ptr() {}
    T * Get() const { return (T *)Pointer; }
    T * operator -> () const { return (T *)Pointer; }
};

// RTTI .?AVWDTTerritory@@, vtable 0x79a168. Only the fields read by the game options are named.
class WDTTerritory : public ReferenceCounted {
public:
    char Unknown08[6];               // +08
    unsigned char Value0E;           // +0E (read by the ValueGameOption getter 0x31c730)
    unsigned char Value0F;           // +0F (read by the ValueGameOption getter 0x31c740)
    char Unknown10[2];               // +10
    unsigned char MapSize;           // +12 (0..3, index into the map size labels)
    unsigned char AlternateMapSize;  // +13 (0..3)
    unsigned char PlayerCount;       // +14 (4 or other)
    char Unknown15[0x38 - 0x15];     // +15
    int Flags;                       // +38 (tested against FlagGameOption::Mask)
};

namespace WorldDominationTour {

// RTTI .?AVGameOption@WorldDominationTour@@, vtable 0x799fa8 (slots 3 and 4 pure), size 0xc.
class GameOption : public ReferenceCounted {
public:
    GameOption(int mask) : Mask(mask) {}
    virtual ~GameOption();                                                    // 0x31d230 (deleting 0x31c9b0)
    virtual int Get_Status(rc_ptr<WDTTerritory> const & territory) const = 0;
    virtual WideWstring Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const = 0;

    bool Is_User_Modifiable(rc_ptr<WDTTerritory> const & territory) const;    // 0x31d240 (m85 wdtnet.h name, claimed caller wdtconflict.cpp; vtpick2)

    int Mask;      // +08
};

// No vtable in the binary (never constructed); name and layout from 0x31d250/0x31d330/0x31d370 only.
class ThresholdGameOption : public GameOption {
public:
    virtual int Get_Status(rc_ptr<WDTTerritory> const & territory) const;    // 0x31d370
    virtual WideWstring Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const;  // 0x31d250
    virtual int Classify(rc_ptr<WDTTerritory> const & territory) const = 0;  // slot 5

    int Classify_Value(unsigned value) const;                                 // 0x31d330

    int Unknown0C;           // +0C
    Wstring Prefix;  // +10
    unsigned Limit1;         // +14
    unsigned Limit2;         // +18
    unsigned Limit3;         // +1C
    unsigned Limit4;         // +20
};

// RTTI .?AVFlagGameOption@WorldDominationTour@@, vtable 0x799fe4, size 0x1c.
class FlagGameOption : public GameOption {
public:
    FlagGameOption(int mask, Wstring clear_label, int clear_status, Wstring set_label, int set_status) :
        GameOption(mask),
        ClearStatus(clear_status),
        SetStatus(set_status),
        SetLabel(set_label),
        ClearLabel(clear_label)
    {
    }                                                                         // 0x31d750
    // implicit virtual destructor; deleting destructor 0x31d7b0
    virtual int Get_Status(rc_ptr<WDTTerritory> const & territory) const;    // 0x31d410
    virtual WideWstring Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const;  // 0x31d430

    static rc_ptr<FlagGameOption> Create(unsigned int mask, Wstring clear_label, int clear_status, Wstring set_label, int set_status);  // 0x31d390 (unsigned: m85 wdtnet.h, caller wdtconflict.cpp; vtpick2)

    int ClearStatus;             // +0C
    int SetStatus;               // +10
    Wstring SetLabel;    // +14
    Wstring ClearLabel;  // +18
};

// No vtable in the binary (never constructed); methods 0x31d530/0x31d540 only.
class PlayerCountGameOption : public GameOption {
public:
    virtual int Get_Status(rc_ptr<WDTTerritory> const & territory) const;    // 0x31d530
    virtual WideWstring Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const;  // 0x31d540
};

// RTTI .?AVMapSizeGameOption@WorldDominationTour@@, vtable 0x799ffc, size 0xc.
class MapSizeGameOption : public GameOption {
public:
    MapSizeGameOption(int mask) : GameOption(mask) {}
    virtual ~MapSizeGameOption() {}                                           // deleting 0x31d7f0
    virtual int Get_Status(rc_ptr<WDTTerritory> const & territory) const;    // 0x31d730
    virtual WideWstring Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const;  // 0x31d670

    static rc_ptr<MapSizeGameOption> Create(unsigned int mask);               // 0x31d620 (unsigned: m85 wdtnet.h, caller wdtconflict.cpp; merge4)
};

}
// ---- end of local declarations ----

using namespace WorldDominationTour;

// 0x799fd0 (.rdata)
// level-2 1.001: MapSizeLabels moved into MapSizeGameOption::Describe as its function-local _labels
// (merge4: the claimed body from src/m85/src/wdtgameoptions.cpp, OpenTS-derived; GPL-3.0-or-later,
// see LICENSE.md for applicable additional terms). Identifiers follow this file: Get_String -> Describe,
// Width -> MapSize, Height -> AlternateMapSize.



// 0x7e53e0 (.data): status of the map size option, indexed by [MapSize][AlternateMapSize].
static int MapSizeStatus[4][4] = {
    {0, 0, 0, 0},
    {0, 1, 2, 0},
    {0, 2, 1, 0},
    {0, 0, 0, 0}
};

// 0x31d230
GameOption::~GameOption()
{
}

// 0x31d240
bool GameOption::Is_User_Modifiable(rc_ptr<WDTTerritory> const &) const
{
    return false;
}

// 0x31d250; the original __LINE__ values of the two Fetch_String calls are 22 and 25.
#line 16 "C:\\RA2\\WDTGameOptions.cpp"
WideWstring ThresholdGameOption::Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const
{
    int value = Classify(territory);
    Wstring label = Prefix + Wstring_FromInt(value);
    if (text.length() != 0) {
        WideWstring separator(L", ");
        return text + separator + StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__);
    }

    return WideWstring(StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__));
}

// 0x31d330
int ThresholdGameOption::Classify_Value(unsigned value) const
{
    if (value <= Limit1) return 0;
    if (value <= Limit2) return 1;
    if (value >= Limit4) return 3;
    if (value >= Limit3) return 2;
    return 4;
}

// 0x31d370
int ThresholdGameOption::Get_Status(rc_ptr<WDTTerritory> const & territory) const
{
    return (Classify(territory) == 4) ? 2 : 0;
}

// 0x31d390
rc_ptr<FlagGameOption> FlagGameOption::Create(unsigned int mask, Wstring clear_label, int clear_status, Wstring set_label, int set_status)
{
    return rc_ptr<FlagGameOption>(new FlagGameOption(mask, clear_label, clear_status, set_label, set_status));
}

// 0x31d410
int FlagGameOption::Get_Status(rc_ptr<WDTTerritory> const & territory) const
{
    if (territory->Flags & Mask) {
        return SetStatus;
    }
    return ClearStatus;
}

// 0x31d430; the original __LINE__ values of the two Fetch_String calls are 78 and 81.
#line 69
WideWstring FlagGameOption::Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const
{
    Wstring label((territory->Flags & Mask) ? SetLabel : ClearLabel);
    if (label.length() == 0) {
        return text;
    }

    if (text.length() > 0) {
        WideWstring separator(L", ");
        return text + separator + StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__);
    }

    return WideWstring(StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__));
}

// 0x31d530
int PlayerCountGameOption::Get_Status(rc_ptr<WDTTerritory> const &) const
{
    return 0;
}

// 0x31d540; the original __LINE__ values of the two Fetch_String calls are 104 and 107.
#line 99
WideWstring PlayerCountGameOption::Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & text) const
{
    Wstring label((territory->PlayerCount == 4) ? "WDT:FourPlayerOnly" : "WDT:TwoPlayerOnly");
    if (text.length() > 0) {
        WideWstring separator(L", ");
        return text + separator + StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__);
    }

    return WideWstring(StringTable::LoadString(label.get(), NULL, __FILE__, __LINE__));
}

// 0x31d620
rc_ptr<MapSizeGameOption> MapSizeGameOption::Create(unsigned int mask)
{
    return rc_ptr<MapSizeGameOption>(new MapSizeGameOption(mask));
}

// 0x31d670; the original __LINE__ values of the two Fetch_String calls are 129 and 131.
#line 125
WideWstring MapSizeGameOption::Describe(rc_ptr<WDTTerritory> const & territory, WideWstring const & prefix) const // RA2: returns the text so far with the label of the map size appended (0x00728AB0); one label per size step, read for the width after a comma and for the height otherwise
{
	static char const * const _labels[4] = { "WDT:SmallMap", "WDT:MediumMap", "WDT:LargeMap", "WDT:VeryLargeMap" }; // RA2: the labels of the string table (0x007AF140)
	if (prefix.length() > 0) { // RA2: as above
		return(operator+(prefix, L", ") + StringTable::LoadString(_labels[territory->MapSize], NULL, "C:\\RA2\\WDTGameOptions.cpp", 129)); // RA2: the separator is made from the text where the executable joins the two
	}
	return(WideWstring(StringTable::LoadString(_labels[territory->AlternateMapSize], NULL, "C:\\RA2\\WDTGameOptions.cpp", 131))); // RA2: as above
}

// 0x31d730
int MapSizeGameOption::Get_Status(rc_ptr<WDTTerritory> const & territory) const
{
    return MapSizeStatus[territory->MapSize][territory->AlternateMapSize];
}

// Dynamic initializer 0x31d820: 16 bytes at 0xb0d1e8, written nowhere else in this TU.
struct WDTGameOptionsUnknownStruct {
    WDTGameOptionsUnknownStruct() : A(0), B(0), C(0), D(0) {}
    int A;
    int B;
    int C;
    int D;
};
static WDTGameOptionsUnknownStruct WDTGameOptionsUnknown;
