// RA2 1.001 module for World Domination Tour territories.
// The module spans two files because the halves use different declarations of the same classes.
// wdtterr.cpp (game headers) has 10 claims (RVAs 0x325550..0x325d70).
// wdtterr_extended.cpp (reconstructed declarations) has 14 claims (RVAs 0x325570..0x325e50).

// C:\RA2\WDTTerr.cpp (level-2 reconstruction of GAME.EXE 1.001)
// WorldDominationTour::Territory: one selectable territory of the World Domination Tour map, with its
// INI-defined target/origin points, its overlay shape and its two map animations.
// Class names come from RTTI (.?AVTerritory@WorldDominationTour@@, rc_ptr, VectorCursor, MSOverlayAnim,
// MSEngine, CCFileClass); all other names are provisional.
#include "gameconst.h"

// ---- local declarations (to be moved to headers by the integrator) ----
#include <stddef.h>
#include "vector.h"

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String) // 0x2eeb60 (also in ABSTYPE.H)

// Simple owned narrow string, one pointer (library code near 0x359250; name provisional).
class Wstring {
public:
    Wstring();                                          // 0x359250
    Wstring(char const * string);                       // 0x359260
    Wstring(Wstring const & string);            // 0x3592c0
    ~Wstring();                                         // 0x359320
    Wstring & operator = (Wstring const & string);   // 0x359570
    Wstring operator + (char const * string) const;    // 0x3599d0
    char * get() const;                           // 0x35a030 (Buffer or NullString)
    char * Buffer;
};
Wstring operator + (char const * string1, Wstring const & string2);            // 0x35aff0
Wstring operator + (Wstring const & string1, Wstring const & string2); // 0x35b110
Wstring Wstring_FromInt(int value);                                                      // 0x35aec0 ("%d")
Wstring Wstring_FromInt(int value, int width);                                           // 0x35af50 ("%0<width>d")

// Simple owned wide string, one pointer (library code near 0x35b2f0; name provisional).
class WideWstring {
public:
    WideWstring();                                          // 0x35b2f0
    ~WideWstring();                                         // 0x35b390
    WideWstring & operator = (wchar_t const * string);      // 0x35b4b0
    wchar_t * Buffer;
};

// Screen width in pixels (0x83a710; name provisional).
extern int VideoModeWidth;

// class Point2D comes from POINT.H (through COORD.H; link5).






// RTTI .?AV?$TRect@H@@ appears in VectorCursor<TRect<int>,...>; member names provisional.
template<class T>
class TRect {
public:
    TRect() {}
    bool Is_Valid() const { return Width > 0 && Height > 0; }
    T X;
    T Y;
    T Width;
    T Height;
};

template<class T>
TRect<T> const Union(TRect<T> const & rect1, TRect<T> const & rect2)
{
    TRect<T> result = rect1;
    if (result.Is_Valid()) {
        if (rect2.Is_Valid()) {
            if (result.X > rect2.X) {
                result.Width += result.X - rect2.X;
                result.X = rect2.X;
            }
            if (result.Y > rect2.Y) {
                result.Height += result.Y - rect2.Y;
                result.Y = rect2.Y;
            }
            if (result.X + result.Width < rect2.X + rect2.Width) {
                result.Width = ((rect2.X + rect2.Width) - result.X) + 1;
            }
            if (result.Y + result.Height < rect2.Y + rect2.Height) {
                result.Height = ((rect2.Y + rect2.Height) - result.Y) + 1;
            }
        }
    } else {
        result = rect2;
    }
    return result;
}

// INI database; 0x50ec50 reads "x,y" with a default (class and name provisional).
class INIClass {
public:
    TPoint2D<int> const Get_Point(Wstring const & section, Wstring const & entry, TPoint2D<int> const & defvalue) const;   // 0x50ec50 (m85 ini.h)
};

// level-2 1.001: file classes from the shared stub CCFILE.H (vtfile1: full overrides, so the emitted
// ??_7CDFileClass / ??_7CCFileClass copies equal the retail tables).
#include "ccfile.h"

// RTTI .?AVMSAnim@@, vtable 0x791d10 (9 slots).
class MSAnim {
public:
    virtual ~MSAnim();
    virtual void Set_Visible(bool visible);          // slot 1: 0x5ac7e0 writes +0x0c
    virtual void Virtual_02();
    virtual void Virtual_03();
    virtual void Virtual_04() = 0;
    virtual void Virtual_05() = 0;
    virtual TRect<int> Get_Rect() const = 0;         // slot 6
    virtual void Virtual_07();
    virtual void Virtual_08();
};

// RTTI .?AVMSOverlayAnim@@ : MSFadeAnim : MSShapeAnim : MSAnim, vtable 0x791d88, size 0x4c.
class MSOverlayAnim : public MSAnim {
public:
    MSOverlayAnim(Wstring const & filename, int x, int y, void * palette, int unknown5,
        DynamicVectorClass<MSAnim *> * list, bool unknown7, int unknown8, bool unknown9);   // 0x5a9f50
    void Restart();                    // 0x5aa3f0 clears +0x40
    void Set_Frame(int frame);       // 0x5aa400
    virtual void Virtual_04();       // 0x5aa030
    virtual void Virtual_05();       // 0x5aa290
    virtual TRect<int> Get_Rect() const;   // 0x5a98e0 (MSShapeAnim)
    virtual void Virtual_07();       // 0x5aa4a0
    virtual void Virtual_08();       // 0x5aa420
private:
    char OverlayData[0x48];          // +0x04, layout not reconstructed
};

// RTTI .?AVMSEngine@@, vtable 0x791ffc (3 slots).
class MSEngine {
public:
    virtual ~MSEngine();
    virtual void Virtual_01();
    virtual void Virtual_02();
    int Add_Animation(MSAnim * anim);                // 0x5af940 (m85 msengine.h)
    void Wait_For_Anim(MSAnim * anim, unsigned delay);  // 0x5afb10 (m85 msengine.h)
    void Restore_And_Advance();                                   // 0x5afb70
    void Wait_Delay(int delay);                      // 0x5b0130 (m85 msengine.h)
    void Restore_Anims(TRect<int> const & rect);        // 0x5b03e0
    int Unknown04[5];
    DynamicVectorClass<MSAnim *> Anims;              // +0x18
};

// RTTI .?AVReferenceCounted@@, vtable 0x793cd4.
class ReferenceCounted {
public:
    ReferenceCounted() : ReferenceCount(0) {}
    virtual ~ReferenceCounted();                 // 0x230cb0 (deleting 0x230cf0)
    virtual bool Is_Kind(int kind) const;        // 0x230ce0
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
    bool operator == (rc_ptr<T> const & other) const { return Pointer == other.Pointer; }
    bool operator != (rc_ptr<T> const & other) const { return Pointer != other.Pointer; }
};

// RTTI .?AV?$VectorCursor@...@@ (4 slots: destructor, Is_Valid, operator++, operator--).
template<class T, class V>
class VectorCursor {
public:
    VectorCursor(V & vector) : Vector(&vector), Index(0) {}
    virtual ~VectorCursor() {}
    virtual bool Is_Valid() const { return Index < Vector->ActiveCount; }
    virtual VectorCursor<T, V> & operator ++ () { ++Index; return *this; }
    virtual VectorCursor<T, V> & operator -- () { --Index; return *this; }
    T & operator * () const { return (*Vector)[Index]; }
    V * Vector;
    int Index;
};

namespace WorldDominationTour {

// RTTI .?AVTerritory@WorldDominationTour@@, vtable 0x79a27c, size 0x30.
class Territory : public ReferenceCounted {
public:
    Territory(int id, INIClass & ini, Wstring const & section,
        Wstring const & shape_prefix, Wstring const & name_prefix);
    virtual ~Territory();

    static rc_ptr<Territory> Create(int id, INIClass & ini, Wstring const & section,
        Wstring const & shape_prefix, Wstring const & name_prefix);
    // level-2 1.001: Find is the free function Find_Territory 0x325d70 (claimed in m85 wdtterr.cpp; port3, was static Territory::Find)

    void Create_Overlay(MSEngine & engine, void * palette, Point2D const & offset);
    void Create_Highlight(MSEngine & engine, void * palette, Point2D const & offset);
    void Set_State(int state, MSEngine & engine, int unused);
    void Show_Highlight(bool show, MSEngine & engine);
    void Set_Pending(int value);
    int Take_Pending();

    int ID;                          // +08
    WideWstring Name;            // +0C
    TPoint2D<int> Target;            // +10
    TPoint2D<int> Origin;            // +18
    Wstring ShapeName;       // +20
    MSOverlayAnim * OverlayAnim;     // +24
    MSOverlayAnim * HighlightAnim;   // +28
    int Pending;                     // +2C
};

}
// ---- end of local declarations ----

using namespace WorldDominationTour;

// 0x325740
// level-2 1.001: REMOVED Territory::Create - unclaimed same-body copy; claim 0x725740 is Territory::Create in m85 wdtterr.cpp; no caller (merge2)
// 0x3257a0; the original __LINE__ of the Fetch_String call is 39.
#line 28 "C:\\RA2\\WDTTerr.cpp"
// level-2 1.001: REMOVED Territory::Territory - dead2: unreached twin of claim 0x7257a0 Territory::Territory in src/game/wdtterr.cpp (merge leftover; W26)

























// 0x3259c0
// level-2 1.001: REMOVED Territory::Create_Overlay - unclaimed same-body copy; claim 0x7259c0 is Territory::Create_Owner_Anim in m85 wdtterr.cpp; no caller (merge2)
// 0x325a80
// level-2 1.001: REMOVED Territory::Create_Highlight - unclaimed same-body copy; claim 0x725a80 is Territory::Create_Highlight_Anim in m85 wdtterr.cpp; no caller (merge2)
// 0x325b40 (scalar deleting destructor 0x325e50)
Territory::~Territory()
{
}

// 0x325b70
// level-2 1.001: REMOVED Territory::Set_State (twin of claim Set_Owner_State 0x325b70) - lnk2: its only callers were the removed unreached ra2 WDTSel Show_State twin; retail runs the claims Territory::Set_Owner_State 0x325b70 / Set_Target_Anim 0x325d50 (m85 wdtterr.cpp)




























// level-2 1.001: REMOVED Territory::Show_Highlight - dead2: unreached twin of claim 0x725ce0 Territory::Set_Highlight in src/game/wdtterr.cpp (merge leftover; W26)











// 0x325d50
// level-2 1.001: REMOVED Territory::Set_Pending (twin of claim Set_Target_Anim 0x325d50) - lnk2: its only callers were the removed unreached ra2 WDTSel Show_State twin; retail runs the claims Territory::Set_Owner_State 0x325b70 / Set_Target_Anim 0x325d50 (m85 wdtterr.cpp)




// level-2 1.001: REMOVED Territory::Take_Pending - dead2: unreached twin of claim 0x725d60 Territory::Remove_Target_Anim in src/game/wdtterr.cpp (merge leftover; W26)







// Finds the entry with the given ID from the current cursor position on.
template<class T, class V>
inline rc_ptr<T> Find_ID(VectorCursor<rc_ptr<T>, V> & cursor, int id)
{
    for (; cursor.Is_Valid(); ++cursor) {
        if ((*cursor)->ID == id) {
            break;
        }
    }
    return cursor.Is_Valid() ? *cursor : rc_ptr<T>();
}

// 0x325d70
// level-2 1.001: twin of the claimed m85 WorldDominationTour::Find_Territory 0x325d70 removed (port3, W51)




