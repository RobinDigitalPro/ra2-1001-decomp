// SPDX-License-Identifier: GPL-3.0-or-later
// level-2 1.001 end phase (agent link7, 2026-11-30): names without a retail address (1.006 / provisional, used only by unclaimed code)
// Placement is free (user 2026-11-30); every definition decorates exactly as its references (generated from the
// decorated name by agents/link7/scripts/gendefs.py); .data/.rdata values are the GAME.EXE bytes at the retail address.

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

// level-2 1.001: REMOVED (dat1) CoopScoreFlag: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) OptionsString: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) ObserverMode: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) LobbyDialogFlag: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED `int g_WDTServerPort;` - no user left (Send_Statistics_Packet reads wonline.cpp's entity at the same retail address)
// level-2 1.001: REMOVED (endA) g_DisplayLatin: its only readers, the 1.006 wonline Is_User_Message_Shown / Is_Text_Shown, are removed
// level-2 1.001: REMOVED (endA) g_DisplayAsian: its only readers, the 1.006 wonline Is_User_Message_Shown / Is_Text_Shown, are removed
// level-2 1.001: REMOVED (endA) g_PlayerChecked: its only users, the 1.006 wonline readiness dialog / Connect_Player_Pairs, are removed
// level-2 1.001: REMOVED (endA) g_PlayerCheckBoxIDs: its only users, the 1.006 wonline readiness dialog / Connect_Player_Pairs, are removed
// level-2 1.001: REMOVED (endA) g_PlayerReady: its only user, the 1.006 wonline Player_Readiness_Dialog_Proc, is removed
// level-2 1.001: REMOVED (endA) g_ConnectionStatusRank: its only user, the 1.006 wonline Set_Connection_Status, is removed
// level-2 1.001: REMOVED (endA) g_ConnectionStatus: its only users, the 1.006 wonline Set_Connection_Status / Report_Connection_Errors, are removed
// level-2 1.001: REMOVED (dat1) g_MaxPlayers: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) ProbeDelay: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) RouterType: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) ManglerCount: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) ManglerPorts: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
// level-2 1.001: REMOVED (dat1) ManglerIndex: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)
bool GameControlsShown; // level-2 1.001: no retail address; referenced only by unclaimed (non-1.001) code (dat1: m85 gamedlg.cpp / stats.cpp still reference it)
// level-2 1.001: REMOVED (dat1) ObserverHouse: no object of the link references it any more (canonical link 2026-12-02T20:36Z, every object scanned)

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
// level-2 1.001: REMOVED `char GameHostName[64];` - no user left (Send_Statistics_Packet reads wonline.cpp's entity at the same retail address)
// level-2 1.001: REMOVED `char g_WDTServerHost[128];` - no user left (Send_Statistics_Packet reads wonline.cpp's entity at the same retail address)
// level-2 1.001: REMOVED (ldprg1) the MPPlayers storage stub: its only user, the unclaimed LoadProgressMgr::Draw_It (LdPrgMgr.cpp), was the twin of the claimed m85 LoadProgressMgr::Draw, which reads Session.Players (Session + 0x27e0 = 0xa27da8) directly



// level-2 1.001: REMOVED (endA) the link-closure bodies of the 1.006-only NAT block (IPXAddressClass Set_Address / Get_Node / Is_Same_Node /
// Set_Port in their mischa85 1.006 IPX forms, and Start_Talking_To): their only callers, wonline Connect_Player_Pairs and session
// SessionPortAllocator::Allocate_Player_Ports, are removed from the tree (endA, end phase).





















