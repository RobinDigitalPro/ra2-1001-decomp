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

// level-2 1.001 (link10): link-step definitions for names that only NOT-yet-matched code still uses (end phase, AGENTS rule 22). Each
// one is a separate object in the image and a known behaviour difference (DEFERRED_TO_END.md); it leaves this file when its user is
// matched or converted to the retail owner.
// level-2 1.001 (tools2, 2026-12-01): Online_Session_State is no longer defined here. finallink.py --labels (link_labels.json) defines ?Online_Session_State@@3HA as a link-step public label at Session + 0x0C (= Session.TournamentState, retail 0xa255d4), so the claimed wonline / wolstart / ownrdraw users, the near-equal stats.cpp and the mapgen / netshare readers all reach the one retail field (AGENTS rule 22 link step; no code bytes change).
char GameHostName[64]; // no proven 1.001 owner (1.006 0xb2a808); read only by the near-equal Send_Statistics_Packet, written by nothing in the tree (always empty). Size provisional.
char g_WDTServerHost[128]; // no proven 1.001 owner (1.006 0xb2ab00); read only by the near-equal Send_Statistics_Packet, written by nothing in the tree (always empty). Size provisional.
struct NodeNameType;
template <class T> class DynamicVectorClass { public: unsigned char Storage[0x18]; }; // storage-only stub (zero-initialised .bss): sizeof DynamicVectorClass
DynamicVectorClass<NodeNameType *> MPPlayers; // retail owner: Session.Players (Session + 0x27e0 = 0xa27da8). Used only by the unclaimed LoadProgressMgr::Draw_It (LdPrgMgr.cpp, no caller in the tree); separate (empty, no vtable) until Draw_It is matched (W39: one unit).

// level-2 1.001 (link10): link-closure bodies of the 1.006-only NAT block (wonline Connect_Player_Pairs -> session
// SessionPortAllocator::Allocate_Player_Ports). Nothing in the tree calls Connect_Player_Pairs (closure: no referencer), so none of
// these runs. Removing the block is count-type on the wonline claims 0x34cb20 / 0x34e810 (link9), so it stays until the end-phase
// count anchors. The IPXAddressClass bodies are the IPX forms of mischa85/RedAlert2 src/ipxaddr.cpp (1.006, GPL-3.0-or-later), without the 1.006-only AddressProtocol switch; GAME.EXE 1.001 has
// no such methods (its IPXAddressClass is 0xA bytes: NetworkNumber[4], NodeAddress[6]).
class IPXAddressClass {
public:
    typedef unsigned char NetNumType[4];
    typedef unsigned char NetNodeType[6];
    void Set_Address(NetNumType net, NetNodeType node, unsigned short port);
    void Get_Node(NetNodeType node);
    bool Is_Same_Node(IPXAddressClass & addr);
    void Set_Port(unsigned short port);
    unsigned char NetworkNumber[4];
    unsigned char NodeAddress[6];
};
extern "C" void * __cdecl memcpy(void *, void const *, unsigned int);
extern "C" int __cdecl memcmp(void const *, void const *, unsigned int);
void IPXAddressClass::Set_Address(NetNumType net, NetNodeType node, unsigned short) { memcpy(NodeAddress, node, 6); memcpy(NetworkNumber, net, 4); } // 1.006 IPX form (AddressProtocol 1); the UDP form stores the port in NetworkNumber
void IPXAddressClass::Get_Node(NetNodeType node) { memcpy(node, NodeAddress, 6); }
bool IPXAddressClass::Is_Same_Node(IPXAddressClass & addr) { return memcmp(NodeAddress, addr.NodeAddress, 6) == 0; } // 1.006 IPX form (UDP compares 4 bytes)
void IPXAddressClass::Set_Port(unsigned short) {} // 1.006: only UDP addresses (AddressProtocol 2) have a port; an IPX address ignores it
bool __fastcall Start_Talking_To(int player, int pair_slot, int retries) { return false; } // 1.006 0x74e5e0 (port probes to one peer); not reconstructed: its only caller Connect_Player_Pairs has no caller

