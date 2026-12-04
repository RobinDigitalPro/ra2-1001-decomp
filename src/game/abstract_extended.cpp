// RA2 1.001 module for the base class for game objects.
// The module spans two files because the halves use different declarations of the same classes.
// abstract.cpp (game headers) has 13 claims (RVAs 0xacb0..0xae80).
// abstract_extended.cpp (reconstructed declarations) has 45 claims (RVAs 0xfd20..0x103a0).

// C:\RA2\Abstract.cpp (level-2 reconstruction of GAME.EXE 1.001)
#include "osver.h"
#include "rect.h"

// level-2 1.001: WinVersion (0x821f00) is defined in unnamed/TU_40FCD0.cpp (the _winfix module, link6)
// level-2 1.001: the zero rectangle 0x821f98 is the _xmouse module's RECT_NONE (unnamed/TU_40FD00.cpp)

#include "abstract.h"

static RectangleStruct const RECT_NONE(0, 0, 0, 0);
#include "crc.h"
#include "scenario.h"
#include "swizzle.h"

AbstractClass::AbstractClass() :
    UniqueID(-1),
    Unknown18(0),
    RefCount(0),
    Dirty(false)
{
    Flag1 = false;
    Flag2 = false;
    Flag3 = false;
}

AbstractClass::AbstractClass(NoInitClass const &)
{
}

AbstractClass::~AbstractClass()
{
}

int __stdcall AbstractClass::What_Am_I() const
{
    return Fetch_RTTI();
}

int __stdcall AbstractClass::Fetch_ID() const
{
    return UniqueID;
}

void __stdcall AbstractClass::Create_ID()
{
    UniqueID = (Scen == NULL) ? 0 : Scen->Get_Unique_ID();
}

extern "C" const IID IID_IRTTITypeInfo; // level-2 1.001: the irtti_i.c interface identifier (as houstype.cpp QueryInterface reads it); __uuidof made a second linked copy (datatwin CONST_COPY, endF)
HRESULT __stdcall AbstractClass::QueryInterface(REFIID riid, void ** ppv)
{
    if (ppv == NULL) {
        return E_POINTER;
    }
    *ppv = NULL;
    if (riid == IID_IUnknown) {
        *ppv = static_cast<IPersistStream *>(this);
    }
    if (riid == IID_IPersistStream) {
        *ppv = static_cast<IPersistStream *>(this);
    }
    if (riid == IID_IPersist) {
        *ppv = static_cast<IPersistStream *>(this);
    }
    if (riid == IID_IRTTITypeInfo) {
        *ppv = static_cast<IRTTITypeInfo *>(this);
    }
    if (*ppv == NULL) {
        return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
}

ULONG __stdcall AbstractClass::AddRef()
{
    return 1;
}

ULONG __stdcall AbstractClass::Release()
{
    return 1;
}

HRESULT __stdcall AbstractClass::Save(IStream * pStm, BOOL fClearDirty)
{
    if (!pStm) return E_POINTER;
    AbstractClass * ptr = this;
    HRESULT hr = pStm->Write(&ptr, sizeof(ptr), NULL);
    if (FAILED(hr)) return hr;
    hr = pStm->Write(this, Fetch_Object_Size(), NULL);
    if (SUCCEEDED(hr) && fClearDirty) Dirty = false;
    return hr;
}

HRESULT __stdcall AbstractClass::Load(IStream * pStm)
{
    if (pStm == NULL) {
        return E_POINTER;
    }
    LONG id;
    HRESULT hr = pStm->Read(&id, sizeof(id), NULL);
    if (SUCCEEDED(hr)) {
        Swizzler.Here_I_Am(id, this);
        int refcount = RefCount;
        hr = pStm->Read(this, Fetch_Object_Size(), NULL);
        RefCount = refcount;
    }
    return hr;
}

HRESULT __stdcall AbstractClass::GetSizeMax(ULARGE_INTEGER * pcbSize)
{
    if (pcbSize == NULL) {
        return E_POINTER;
    }
    pcbSize->QuadPart = (DWORD)(Fetch_Object_Size() + 4);
    return S_OK;
}

void AbstractClass::Compute_CRC(CRCEngine & crc) const
{
    crc(UniqueID);
    crc((bool)Dirty);
}

bool AbstractClass::Is_Inactive() const // level-2 1.001: virt1 m85 Is_Inactive (was Is_Dead)
{
    return true;
}

HRESULT __stdcall AbstractClass::IsDirty()
{
    return Dirty ? S_OK : S_FALSE;
}

void AbstractClass::Init()
{
}

void AbstractClass::Detach(AbstractClass const * object, bool removed) // level-2 1.001: virt1 one name per slot: m85 Detach (was Pointer_Expired)
{
}

HousesType AbstractClass::Owner() const // level-2 1.001: virt1 m85 Owner (was int Owner_House_Index)
{
    return (HousesType)-1; // level-2 1.001: virt1 HOUSE_NONE
}

HouseClass * AbstractClass::Owner_HouseClass() const // level-2 1.001: virt1 m85 Owner_HouseClass (was Owner_House)
{
    return NULL;
}

int AbstractClass::Fetch_Heap_ID() const // level-2 1.001: virt1 m85 Fetch_Heap_ID (was Array_Index)
{
    return 0;
}

CoordStruct AbstractClass::Center_Coord() const
{
    return COORD_NONE;
}

CoordStruct AbstractClass::Destination_Coord(TechnoClass * docker) const
{
    return Center_Coord();
}

bool AbstractClass::On_Ground() const // level-2 1.001: virt1 m85 On_Ground (was Is_On_Floor)
{
    return false;
}

bool AbstractClass::In_Air() const // level-2 1.001: virt1 m85 In_Air (was Is_In_Air)
{
    return false;
}

CoordStruct AbstractClass::As_Coord() const // level-2 1.001: virt1 m85 As_Coord (was Target_Coord)
{
    return Center_Coord();
}

void AbstractClass::AI()
{
}

bool AbstractClass::Unknown_Virtual_0(int, int) // level-2 1.001: virt1 m85 INoticeSink slot (was __stdcall INoticeSink_Unknown(DWORD))
{
    return false;
}

void AbstractClass::Set_Notice(int) // level-2 1.001: virt1 m85 INoticeSource slot (was __stdcall INoticeSource_Unknown())
{
}
