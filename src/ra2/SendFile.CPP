// C:\RA2\SendFile.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Multiplayer scenario file transfer: a client that lacks the host's custom map requests it
// (Get_Scenario), receives it in 192-byte chunks (Receive_Remote_File); the host sends the file
// info and the chunks to every client (Send_Remote_File). Find_Local_Scenario looks the map up in
// the local scenario list first. IPX/internet games use the global channel of Ipx, serial games
// (modem / null modem) the NullModem connection.
// All function, field and variable names are provisional (Westwood style).
//
// TU span 0x261c80..0x263466: the 12 GAMECONST.H initializers 0x261c80..0x261e41, then the four
// functions 0x261e50..0x263466 in source order. The 16-byte zeroing initializer 0x263470
// (.bss 0xa9ec58) precedes SerialEd.cpp's GAMECONST block (0x263490) and is not claimed here.
//
// Status: Find_Local_Scenario matches byte for byte. Get_Scenario, Receive_Remote_File and
// Send_Remote_File have the original size, control flow and calls, but differ in register and
// stack-slot allocation (see W/analysis/level2/agents/SendFile.claims.json).
#include "GAMECONST.H"
#include <string.h>
#include "VECTOR.H"

// ---- local declarations (to be moved to headers by the integrator) ----

void DebugString(char const * format, ...);    // 0x4068f0, empty in this build (plain ret)
#include "STRTABLE.H"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
void Windows_Message_Handler();                               // 0x5b29f0 (provisional)
void Call_Back();                             // 0x4821e0 (provisional; see CampScor.cpp)
class Surface; void Darken_Surface(Surface * surface, bool flag);                // 0x514f50 (m85 init.cpp)

class SystemTimerClass {
public:
    int operator()() const;                    // 0x68fad0
};

template<class T>
class CDTimerClass {
public:
    CDTimerClass(long set = 0) : Started(Timer()), DelayTime(set) {}
    operator long() const
    {
        long remain = DelayTime;
        if (Started != -1) {
            long elapsed = Timer() - Started;
            if (elapsed < remain) {
                remain -= elapsed;
            } else {
                remain = 0;
            }
        }
        return remain;
    }

    long Started;
    T Timer;
    long DelayTime;
};

// File class hierarchy (see Options.CPP / Restate.cpp; RTTI FileClass, RawFileClass,
// BufferIOFileClass, CDFileClass, CCFileClass).
class FileClass {
public:
    virtual ~FileClass();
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
    virtual unsigned int Get_Date_Time() = 0;
    virtual bool Set_Date_Time(unsigned int datetime) = 0;
    virtual void Error(int error, int canretry = false, char const * filename = NULL) = 0;
};

enum { READ = 1, WRITE = 2 };

class RawFileClass : public FileClass {
public:
    RawFileClass(char const * filename);    // 0x6300e0
    virtual ~RawFileClass();                // 0x630060
    virtual char const * File_Name() const;
    virtual char const * Set_Name(char const * filename);
    virtual int Create();
    virtual int Delete();                   // 0x6307e0
    virtual bool Is_Available(int forced = false);  // 0x630240
    virtual bool Is_Open() const;
    virtual int Open(char const * filename, int rights = 1);
    virtual int Open(int rights = 1);       // 0x6301a0
    virtual int Read(void * buffer, int size);
    virtual int Seek(int pos, int dir = 1);
    virtual int Size();
    virtual int Write(void const * buffer, int size);     // 0x630420
    virtual void Close();                   // 0x6302f0
    virtual unsigned int Get_Date_Time();
    virtual bool Set_Date_Time(unsigned int datetime);
    virtual void Error(int error, int canretry = false, char const * filename = NULL);
private:
    char RawFileData[0x1C];             // +0x04, layout not reconstructed
};

class BufferIOFileClass : public RawFileClass {
public:
    virtual ~BufferIOFileClass();       // 0x42f250
private:
    char BufferIOData[0x34];            // +0x20, layout not reconstructed
};

class CDFileClass : public BufferIOFileClass {
public:
    virtual ~CDFileClass() {}
    virtual char const * Set_Name(char const * filename);   // 0x46fd50
};

class Buffer {
public:
    Buffer(void * buffer = NULL, int size = 0);
    ~Buffer();                          // 0x438290
private:
    void * BufferPtr;
    long Size;
    bool IsAllocated;
};

class CCFileClass : public CDFileClass {
public:
    CCFileClass(char const * filename); // 0x468b70
    virtual ~CCFileClass() { Position = 0; }
    virtual bool Is_Available(int forced = false);          // 0x468dc0
    virtual int Open(int rights = 1);                       // 0x468e40
    virtual int Read(void * buffer, int size);            // 0x468c80
    virtual int Size();                                    // 0x468d70
    virtual void Close();               // 0x468e10
private:
    Buffer Data;                        // +0x54
    long Position;                      // +0x60
};

// Doubly linked list (RTTI: GenericNode, GenericList, List<T>), see Restate.cpp.
class GenericNode {
public:
    virtual ~GenericNode();
private:
    GenericNode * NextNode;
    GenericNode * PrevNode;
};

class GenericList {
public:
    GenericList();                      // 0x490c60
    virtual ~GenericList();
private:
    GenericNode FirstNode;
    GenericNode LastNode;
};

template<class T>
class List : public GenericList {
};

template<class T, class U>
class IndexClass {
public:
    IndexClass() : IndexTable(0), IndexCount(0), IndexSize(0), IsSorted(false), Archive(0) {}
    ~IndexClass();
private:
    struct NodeElement {
        T ID;
        U Data;
    };
    NodeElement * IndexTable;
    int IndexCount;
    int IndexSize;
    bool IsSorted;
    NodeElement const * Archive;
};

// INI database (see Restate.cpp / Options.CPP). Load and Get_String are used here on a plain
// INIClass object; elsewhere Get_String (0x50ddf0) is bound as CCINIClass::Get_String.
class INIClass {
public:
    struct INISection;

    INIClass() : Unknown34(0) {}
    virtual ~INIClass();                // 0x50ad20
    int Load(FileClass & file, bool withdigest = false);    // 0x50b030 (name provisional)
    int Get_String(char const * section, char const * entry, char const * defvalue, char * buffer, int size) const;   // 0x50ddf0
private:
    List<INISection *> SectionList;                 // +0x04
    IndexClass<int, INISection *> SectionIndex;     // +0x20
    int Unknown34;                                  // +0x34
};

enum DiskID {};   // m85 cd.h, decoration only. CD check object (RTTI .?AVCD@@, vtable 0x788868, three slots).
class CD {
public: static DiskID Get_Current_Disk(int timeout); static bool Set_Required_Disk(DiskID disk);   // 0x46e0c0 / 0x46e0d0 (m85 cd.h)
    CD() {}
    virtual bool Force_Available(DiskID cd);    // 0x46e0f0
    virtual bool Request_Disk(DiskID cd);       // 0x46e120
    virtual bool Swap(DiskID cd);               // 0x46e350
    int Unknown04;
};
extern int RequiredCD;                          // 0x7bd078 (.data, initial -1)
// 0x46e0d0: CD::Set_Required_Disk (above), stores -2 when byte 0x838b70 is 1
// 0x46e0c0 is CD::Get_Current_Disk (declared with CD above; m85 cd.h)

#pragma pack(push, 1)
class IPXAddressClass {
public:
    IPXAddressClass();                          // 0x522950
    bool operator == (IPXAddressClass & address);          // 0x522ae0
private:
    unsigned char Address[10];
};

struct NodeNameType {
    wchar_t Name[20];                           // +0x00
    IPXAddressClass Address;                    // +0x28
};

// Global (session) packet, 0x1c7 bytes; only the scenario file info fields.
struct GlobalPacketType {
    int Command;                                // +0x00
    char Unknown04[0xAF - 0x04];
    unsigned FileLength;                        // +0xaf
    char ShortFileName[0x1C7 - 0xB3];           // +0xb3
};

// Serial packet, 0xfa bytes; only the scenario file info fields.
struct SerialPacketType {
    int Command;                                // +0x00
    char Unknown04[0x9E - 0x04];
    unsigned FileLength;                        // +0x9e
    char Unknown_A2;
    char ShortFileName[0xFA - 0xA3];            // +0xa3
};
#pragma pack(pop)

// One chunk of the file, sent on either channel (0xc8 bytes).
enum { FILE_CHUNK_SIZE = 0xC0 };
struct FileChunkType {
    int Command;                                // +0x00
    unsigned short BlockNumber;                 // +0x04
    unsigned short BlockLength;                 // +0x06
    unsigned char Data[FILE_CHUNK_SIZE];        // +0x08
};
enum { RECEIVE_BUFFER_SIZE = 0x1E7 };

enum NetCommandType {
    NET_REQ_SCENARIO = 0x10,
    NET_FILE_INFO = 0x11,
    NET_FILE_CHUNK = 0x12,
    NET_FILE_INFO_ACK = 0x15,
};
enum SerialCommandType {
    SERIAL_REQ_SCENARIO = 0x6E,
    SERIAL_FILE_INFO = 0x6F,
    SERIAL_FILE_CHUNK = 0x70,
    SERIAL_FILE_INFO_ACK = 0x71,
};
enum { GAME_MODEM = 1, GAME_NULL_MODEM = 2 };

// RTTI .?AVIPXManagerClass@@; only the non-virtual methods used here.
class IPXManagerClass {
public:
    int Send_Global_Message(void * buf, int buflen, int ack_req, IPXAddressClass * address);   // 0x524560
    int Get_Global_Message(void * buf, int * buflen, IPXAddressClass * address, unsigned short * product_id);  // 0x5245e0
    virtual int Global_Num_Send();                      // 0x524ce0 (virtual: m85 ipxmgr.cpp)
};
extern IPXManagerClass Ipx;                     // 0xa285c8

class NullModemClass {
public:
    int Send_Message(void * buf, int buflen, int ack_req);  // 0x5c8c80
    int Get_Message(void * buf, int * buflen);  // 0x5c8cc0
    int Num_Send();                             // 0x5c8f30 (name provisional)
};
extern NullModemClass NullModem;                // 0xa28668

// Multiplayer scenario list entry; only the members used here.
class MultiMission {
public:
    bool Is_On_CD(DiskID cd) const;             // 0x6681b0 (m85 session.h)
    DiskID On_Which_CD() const;                 // 0x668240, returns *(this + 0x18c) (m85 session.h)
    char Unknown00[0x58];
    char Filename[1];                           // +0x58 (size unknown)
};

class SessionClass { public: char Unknown_0000[0x640]; DynamicVectorClass<MultiMission *> Scenarios; char Unknown_0658[0x2188]; DynamicVectorClass<NodeNameType *> Players; char Unknown_27F8[0x28]; int Counter2820; char Unknown_2824[0xe9]; IPXAddressClass HostAddress; }; extern SessionClass Session; // level-2 1.001 (link7): the Session object, members not separate globals; // 0xa25c08 (Session + 0x640)
extern signed char SessionRecipients[];         // 0xa25e50 (Session + 0x888), player indices (provisional)
extern int SessionRecipientCount;               // 0xa25e58 (Session + 0x890) (provisional)
// SessionHostAddress is Session.HostAddress (member, see SessionClass above) 0xa25e5c (Session + 0x894) (provisional)
// SessionPlayers is Session.Players (member, see SessionClass above) 0xa27da8 (Session + 0x27e0)
// SessionCounter2820 is Session.Counter2820 (member, see SessionClass above) 0xa27de8 (Session + 0x2820), counted around the CD check

// Two ints passed by value (meaning provisional).
// Point2D (two ints passed by value) comes from POINT.H (link5).





// Progress screen object 0xa5e540 (m85 progress.h); progress bar methods used here.
class ProgressScreenClass {
public:
    void Func_616960(double max, int a, int b);                                 // 0x616960
    void Func_616AE0(char const * shape, int a, int b);                         // 0x616ae0
    void Set_Layout(Point2D point, wchar_t const * text, bool a, bool b);       // 0x616b40 (m85 progress.cpp name)
    void Display_Progress(Point2D point = Point2D(-1, -1));         // 0x617be0
    void Set_Progress_Percent(int index, double value, Point2D point = Point2D(-1, -1));  // 0x617d70
};
extern ProgressScreenClass Progress;            // 0xa5e540

// ---- end of local declarations ----

bool Receive_Remote_File(char * name, unsigned file_length, int commtype, bool show);
bool Send_Remote_File(char * name, int commtype, bool toall, bool show);


/***********************************************************************************************
 * Get_Scenario -- requests the scenario file from the host and receives it.                   *
 *=============================================================================================*/
// level-2 1.001: REMOVED Get_Scenario - no 1.001 counterpart (every 1.001 function of this range is claimed); no caller


































































































/***********************************************************************************************
 * Receive_Remote_File -- receives the chunks of a file and writes it to disk.                 *
 *=============================================================================================*/
// level-2 1.001: defined in src/m85/src/sendfile.cpp (one definition per function)
bool Receive_Remote_File(char * name, unsigned file_length, int commtype, bool show);


/***********************************************************************************************
 * Send_Remote_File -- sends a file to the clients.                                            *
 *=============================================================================================*/
// level-2 1.001: REMOVED Send_Remote_File - uncalled extra, src/ra2 definition, no 1.001 counterpart (extra1 class 2r); extra2 qualified-name review + whole-object gate






























































































































































































/***********************************************************************************************
 * Find_Local_Scenario -- looks for the scenario file in the local scenario list.              *
 *=============================================================================================*/
bool Find_Local_Scenario(char * filename, unsigned length, char * digest, bool official, bool checkcd)   // level-2 1.001: the claimed callers push the official byte (Session +0x880) 4th and the check-CD flag 5th; 1.001 does not read `official` (twins7; was (..., char * description, bool official))
{
    if (stricmp(filename, "RandMap.Sed") == 0) {
        return false;
    }
    for (int i = 0; i < Session.Scenarios.ActiveCount; i++) {
        if (strcmp(Session.Scenarios[i]->Filename, filename) == 0) {
            CCFileClass file(Session.Scenarios[i]->Filename);
            if (!file.Is_Available() && checkcd == true) {
                MultiMission * scenario = Session.Scenarios[i];
                if (!scenario->Is_On_CD(CD::Get_Current_Disk(60))) {
                    CD::Set_Required_Disk(scenario->On_Which_CD());
                }
                Session.Counter2820++;
                if (!CD().Force_Available(DiskID(RequiredCD))) {
                    Session.Counter2820--;
                    return false;
                }
                Session.Counter2820--;
            }
            if (file.Is_Available() && file.Size() == length) {
                INIClass ini;
                char buffer[32];
                ini.Load(file);
                ini.Get_String("Digest", "1", "No digest here mate. Nope.", buffer, sizeof(buffer));
                if (digest == NULL || *digest == '\0' || strcmp(digest, buffer) == 0) {
                    strcpy(filename, Session.Scenarios[i]->Filename);
                    return true;
                }
            }
        }
    }
    return false;
}
