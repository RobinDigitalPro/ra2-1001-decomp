// AbstractClass: root of the game object hierarchy (RTTI .?AVAbstractClass@@).
// The vtable order (24 primary slots) is taken from GAME.EXE 0x785dd8; names are provisional.
#pragma once
#include "COM.H"
#include "NOINIT.H"
#include "GAMECONST.H"

class CRCEngine;
class HouseClass;
class TechnoClass; enum HousesType; enum RTTIType; // level-2 1.001: virt1 (VC6 incomplete-enum extension) the m85 return types of Owner / Fetch_RTTI, for the m85 decorations

class AbstractClass : public IPersistStream, public IRTTITypeInfo, public INoticeSink, public INoticeSource {
public:
    // IUnknown
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void ** ppv);
    virtual ULONG __stdcall AddRef();
    virtual ULONG __stdcall Release();

    // IPersist / IPersistStream
    virtual HRESULT __stdcall GetClassID(CLSID * pClassID) = 0;
    virtual HRESULT __stdcall IsDirty();
    virtual HRESULT __stdcall Load(IStream * pStm) = 0;
    virtual HRESULT __stdcall Save(IStream * pStm, BOOL fClearDirty) = 0;
    virtual HRESULT __stdcall GetSizeMax(ULARGE_INTEGER * pcbSize);

    // IRTTITypeInfo
    virtual int __stdcall What_Am_I() const;
    virtual int __stdcall Fetch_ID() const;
    virtual void __stdcall Create_ID();

    // INoticeSink / INoticeSource
    virtual bool Unknown_Virtual_0(int, int); // level-2 1.001: virt1 m85 abstract.h INoticeSink slot name / thiscall (was __stdcall INoticeSink_Unknown(DWORD), same bytes xor al,al; ret 8)
    virtual void Set_Notice(int); // level-2 1.001: virt1 m85 INoticeSource slot (was __stdcall INoticeSource_Unknown(), same bytes ret 4; thiscall per claim 0x217f90)

    AbstractClass();
    AbstractClass(NoInitClass const & x);
    virtual ~AbstractClass();

    virtual void Init();
    virtual void Detach(AbstractClass const * object, bool removed); // level-2 1.001: virt1 m85 slot 10 name (was Pointer_Expired)
    virtual RTTIType Fetch_RTTI() const = 0; // level-2 1.001: virt1 m85 slot 11 name / return type (was int Kind_Of)
    virtual int Fetch_Object_Size() const = 0; // level-2 1.001: virt1 m85 slot 12 name (was Size_Of)
    virtual void Compute_CRC(CRCEngine & crc) const;
    virtual HousesType Owner() const; // level-2 1.001: virt1 m85 slot 14 (was int Owner_House_Index)
    virtual HouseClass * Owner_HouseClass() const; // level-2 1.001: virt1 m85 slot 15 (was Owner_House)
    virtual int Fetch_Heap_ID() const; // level-2 1.001: virt1 m85 slot 16 (was Array_Index)
    virtual bool Is_Inactive() const; // level-2 1.001: virt1 m85 slot 17 (was Is_Dead)
    virtual CoordStruct Center_Coord() const;
    virtual CoordStruct Destination_Coord(TechnoClass * docker) const;
    virtual bool On_Ground() const; // level-2 1.001: virt1 m85 slot 20 (was Is_On_Floor)
    virtual bool In_Air() const; // level-2 1.001: virt1 m85 slot 21 (was Is_In_Air)
    virtual CoordStruct As_Coord() const; // level-2 1.001: virt1 m85 slot 22 (was Target_Coord; m85 ObjectClass has its own Target_Coord virtual)
    virtual void AI();

    int UniqueID;                 // +0x10
    unsigned char Flag1:1;        // +0x14
    unsigned char Flag2:1;
    unsigned char Flag3:1;
    int Unknown18;                // +0x18
    int RefCount;                 // +0x1c
    bool Dirty;                   // +0x20
};
