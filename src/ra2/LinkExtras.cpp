// SPDX-License-Identifier: GPL-3.0-or-later
// level-2 1.001 end phase (Claude agent link7, 2026-11-30): names without a retail address (1.006 / provisional, used only by unclaimed code)
// Placement is free (user 2026-11-30); every definition decorates exactly as its references (generated from the
// decorated name by claude_agents/link7/scripts/gendefs.py); .data/.rdata values are the GAME.EXE bytes at the retail address.

struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
namespace ATL { template <class T> class CComObject; }
class CCINIClass;
class CChatEventSink;
class CDownloadEventSink;
class CNetUtilEventSink;
class ConvertClass;
class HouseClass;
class MixFileClass;
class SchemeLibrary;
class ShapeSet;
enum AnimType {};
enum SuperWeaponType {};
struct AudioStreamer;
struct ChannelUserInfo;
struct DebugPage;
struct HINSTANCE__;
struct HWND__;
struct PixelFXTypeStruct;
struct SerialSettingsType;
struct TheaterDataType;
struct TheaterSuffixStruct;
struct VQHandle;
struct ZGradStruct;
template <class T> class TRect { public: T X; T Y; T Width; T Height; }; // storage-only stub of the game TRect<int>
class Cell { public: unsigned char Storage[4]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
class Object_A28E20 { public: unsigned char Storage[8]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
class RGBClass { public: unsigned char Storage[4]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct AudioController { public: unsigned char Storage[20]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct Channel { public: unsigned char Storage[268]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct GroundType { public: unsigned char Storage[40]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct Server { public: unsigned char Storage[248]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct User { public: unsigned char Storage[112]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct WSDialogStruct { public: unsigned char Storage[8]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
struct tagTEXTMETRICA { public: unsigned char Storage[76]; }; // storage-only stub: the object is zero-initialised .bss in 1.001; size from the retail spacing
class AudioIDXData { public: static AudioIDXData * Instance; }; // class statics only (the full class is in the game headers)
class BitFont { public: static BitFont * Instance; }; // class statics only (the full class is in the game headers)
class BitText { public: static BitText * Instance; }; // class statics only (the full class is in the game headers)
class SidebarClass { public: static TRect<int> DirtyRect; }; // class statics only (the full class is in the game headers)
class UDPInterfaceClass { public: static int UDPListenPort; }; // class statics only (the full class is in the game headers)

bool CoopScoreFlag; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
char OptionsString[512]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int ObserverMode; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
bool LobbyDialogFlag; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_WDTServerPort; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_DisplayLatin; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_DisplayAsian; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
bool g_PlayerChecked[8]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_PlayerCheckBoxIDs[8]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
bool g_PlayerReady[8]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_ConnectionStatusRank[4]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_ConnectionStatus[8]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int g_MaxPlayers; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int ProbeDelay; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int RouterType; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int ManglerCount; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int ManglerPorts[64]; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
int ManglerIndex; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
bool GameControlsShown; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code
HouseClass * ObserverHouse; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code

// level-2 1.001 (link9): the GenericNode / GenericList destructors (game list templates, m85 listnode.h bodies). The src/ra2 stubs of
// MPCoop, coopcamp, WDTSel, Multiplayer, Options, Restate, SendFile and WOLPersonaInformation declare them out of line; their unclaimed
// ??_G copies call them. GAME.EXE has them only inlined into ??_G, so these are link-closure bodies with no retail address.
class GenericNode {
public:
    virtual ~GenericNode();
    void Unlink() { if (Is_Valid()) { PrevNode->NextNode = NextNode; NextNode->PrevNode = PrevNode; PrevNode = 0; NextNode = 0; } }
    GenericNode * Next() const { return NextNode; }
    bool Is_Valid() const { return this != 0 && NextNode != 0 && PrevNode != 0; }
protected:
    GenericNode * NextNode;
    GenericNode * PrevNode;
};
GenericNode::~GenericNode() { Unlink(); }
class GenericList {
public:
    virtual ~GenericList();
protected:
    GenericNode FirstNode;
    GenericNode LastNode;
};
GenericList::~GenericList() { while (FirstNode.Next()->Is_Valid()) { FirstNode.Next()->Unlink(); } }
