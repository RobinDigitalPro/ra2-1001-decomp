// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// C:\RA2\NullDlg.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Serial (null modem) and modem game support: the serial selection dialog, port checks,
// modem dial/answer, connection test and teardown. Class names come from RTTI where a vtable exists (NullModemClass, WinModemClass, HouseClass); all other class, method and variable names are provisional (Westwood style).
#include "rect.h" // level-2 1.001: for this module's RECT_NONE copy below (merge3)
static RectangleStruct const RECT_NONE(0, 0, 0, 0); // level-2 1.001: MERGED module start: this module's RECT_NONE copy, its first initializer (claim 0x1c63a0; merge3)
#include "gameconst.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <wchar.h>
#include "surface.h"
#include "vector.h"

// ---- local declarations (to be moved to headers by the integrator) ----

#include "strtable.h"   // StringTable::LoadString 0x6eeb60 (was Fetch_String)
void DebugString(char const * format, ...);    // 0x4068f0, empty in this build (plain ret)
namespace OwnerDraw { void WideToCharString(char * dest, wchar_t const * src, int length); }  // 0x6eed90 (name provisional)

// Dialog support (see also Restate.cpp / GameDlg.CPP).
namespace OwnerDraw { HWND Begin_Dialog(int resource_id, DLGPROC proc, LPARAM param); }            // 0x5f72d0
namespace OwnerDraw { void Display_Dialog(HWND dialog); }          // 0x5f7480
namespace OwnerDraw { void End_Dialog(HWND dialog); }           // 0x5f73a0
namespace OwnerDraw { bool Dialog_Message_Handler(); }              // 0x5f7d70, pumps messages, true when the dialog must close
namespace OwnerDraw { BOOL Default_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam); }  // 0x5f77c0
void Move_Window(HWND dialog, int x, int y);    // 0x5f7dc0, defined in ownrdraw.cpp (x = -1: centre)
namespace OwnerDraw { HWND Custom_Message_Box(wchar_t const * text, wchar_t const * button, bool * cancelled); }  // 0x5f7e80
void Title_Screen_Restore(bool flag);       // 0x5168e0, called while the dialog runs (name: m85 init.cpp)

// Main window and surface used to position the dialog.
extern HWND MainWindow;                         // 0xb0de50 (name provisional)
extern Surface * HiddenSurface;                // 0x821c94

// Message box with an inline constructor that stores the caption (L" " at 0x7c1624).
class WWMessageBox {
public:
    WWMessageBox(wchar_t const * caption = L" ") : Caption(caption) {}
    int Process(wchar_t const * msg, wchar_t const * b1, wchar_t const * b2 = NULL,
        wchar_t const * b3 = NULL, bool flag = false);     // 0x5b1290
    wchar_t const * Caption;
};

class SystemTimerClass {
public:
    int operator()() const;                    // 0x68fad0
};

template<class T>
class TTimerClass {
public:
    long Value() const
    {
        long value = Accumulated;
        if (Started != -1) {
            value += Timer() - Started;
        }
        return value;
    }
    operator long() const { return Value(); }

    long Started;
    T Timer;
    long Accumulated;
};
extern TTimerClass<SystemTimerClass> TickCount;     // 0x821cc0 (name provisional)

// Count-down timer (only used as a local here).
template<class T>
class CDTimerClass {
public:
    CDTimerClass(long set = 0) : Started(Timer()), DelayTime(set) {}
    long Value() const
    {
        long remain = DelayTime;
        if (Started != -1) {
            long value = Timer() - Started;
            if (value < remain) {
                return remain - value;
            }
            return 0;
        }
        return remain;
    }
    operator long() const { return Value(); }

    long Started;
    T Timer;
    long DelayTime;
};

// Serial port settings (Session + 0x282c and the phone book entries); only the fields used here.
enum DialMethodType { DIAL_TOUCH_TONE, DIAL_PULSE };
struct SerialSettingsType {
    int Port;                                   // +0x00
    int IRQ;                                    // +0x04
    int Baud;                                   // +0x08
    DialMethodType DialMethod;                  // +0x0c
    int InitStringIndex;                        // +0x10
    int CallWaitStringIndex;                    // +0x14, 3 = custom string
    char Unknown18[0x20 - 0x18];
    char CallWaitString[0x10];                  // +0x20
    char ModemName[1];                          // +0x30
};

class PhoneEntryClass {
public:
    SerialSettingsType Settings;                // +0x00
    char Unknown31[0x9A - sizeof(SerialSettingsType)];
    char Number[1];                             // +0x9a
};

enum { CALL_WAIT_CUSTOM = 3 };

// Serial game packet, 0xfa bytes; only the fields used here.
#pragma pack(push, 1)
struct SerialPacketType {
    int Command;                                // +0x00, 100 = connect request
    char Unknown04[0x18 - 0x04];
    unsigned char ID;                           // +0x18
    char Unknown19[0x92 - 0x19];
    int Time;                                   // +0x92
    char Unknown96[0xFA - 0x96];
};

// Event record, 0x6f bytes; only the type byte is used here.
class EventClass {
public:
    EventClass() : Type(0) {}
    unsigned char Type;
    unsigned char Data[0x6F - 1];
};
#pragma pack(pop)

enum { SERIAL_CONNECT = 100 };
enum { EVENT_EXIT = 0x13 };
enum { CTS_SET = 0x10, DSR_SET = 0x20, RI_SET = 0x40, CD_SET = 0x80 };
enum DialStatusType { DIAL_CONNECTED, DIAL_NO_CARRIER, DIAL_BUSY, DIAL_ERROR, DIAL_NO_DIAL_TONE, DIAL_TIMEOUT, DIAL_CANCELLED };

// RTTI .?AVNullModemClass@@ (vtable 0x7923d4, 16 slots). The global object is always called
// directly, so only the members used here are declared, without the virtual slots.
class NullModemClass {
public:
    virtual ~NullModemClass();
    int Init(int port, int irq, char * dev_name, int baud, char parity, int wordlength, int stopbits);  // 0x5c8770
    int Delete_Connection();                    // 0x5c89f0
    int Detect_Port(SerialSettingsType * settings);    // 0x5c8a70, 0 = valid
    void Shutdown();                            // 0x5c8c00
    int Send_Message(void * buf, int buflen, int ack_req);  // 0x5c8c80
    int Get_Message(void * buf, int * buflen);  // 0x5c8cc0
    virtual int Service();                              // 0x5c8cf0 (virtual: claim in NullMgr.CPP)
    int Num_Send();                             // 0x5c8f30 (name provisional)
    bool Detect_Modem(SerialSettingsType * settings, bool reconnect);   // 0x5c9030
    int Dial_Modem(char * string, DialMethodType method, bool reconnect);   // 0x5c99e0
    int Answer_Modem(bool reconnect);           // 0x5c9d70
    bool Hangup_Modem();                        // 0x5ca200
    void Setup_Modem_Echo(void (*func)(char c));    // 0x5ca3b0
    void Remove_Modem_Echo();                   // 0x5ca3d0
    void Print_EchoBuf();                       // 0x5ca3e0
    void Reset_EchoBuf();                       // 0x5ca430
    int Change_IRQ_Priority(int irq);           // 0x5ca4d0
    int Get_Modem_Status();                     // 0x5ca4e0

    char Unknown04[0x0C - 0x04];
    char * EchoBuf;                             // +0x0c
    int EchoSize;                               // +0x10
    int EchoCount;                              // +0x14
};
extern NullModemClass NullModem;                // 0xa28668

// RTTI .?AVWinModemClass@@ (vtable 0x79a370, 10 slots), object size 0x2088.
class WinModemClass {
public:
    WinModemClass();                            // 0x728ce0
    virtual ~WinModemClass();                   // deleting destructor is slot 0
    void Write_To_Serial_Port(unsigned char * buffer, int length);   // 0x729830 (m85 wincomm.h)
    HANDLE Get_Port_Handle();                   // 0x72a080
private:
    char Data[0x2088 - 4];
};
extern WinModemClass * SerialPort;              // 0xb0d628

// Dialog objects of other files, used as locals without constructors (names provisional).
class ModemHostDialogClass {                    // ModemHst.cpp
public:
    bool Process();                             // 0x595c10
    char Data[0x60];
};
class ModemGuestDialogClass {                   // ModemGst.cpp
public:
    bool Process();                             // 0x592e10
    char Data[0x5C];
};
class PhoneBookDialogClass {                    // PhoneEd.cpp
public:
    bool Process();                             // 0x605550
    char Data[0x8C];
};
class SerialSettingsDialogClass {               // SerialEd.cpp
public:
    bool Process(SerialSettingsType * settings);    // 0x663660
    char Data[0x374];
};

// RTTI .?AVHouseClass@@; only the fields and the method used here.
class HouseTypeClass {
public:
    char Unknown00[0xC0];
    int ColorScheme;                            // +0xc0 (meaning provisional)
};
class HouseClass {
public:
    void AI_Takeover();                         // 0x4f3570 (meaning unknown, called on a departing house)

    char Unknown00[0x34];
    HouseTypeClass * Class;                     // +0x34
    char Unknown38[0x134 - 0x38];
    bool IsHuman;                               // +0x134
    char Unknown135[0x15F16 - 0x135];
    wchar_t UIName[1];                          // +0x15f16
};
extern DynamicVectorClass<HouseClass *> Houses; // 0xa1a5c8

struct NodeNameType {
    wchar_t Name[20];                           // +0x00 (assumed)
};
class TextLabelClass; enum TextPrintType {};    // m85 txtlabel.h, dialog.hh (flag values passed as numbers)
class MessageListClass {
public:
    TextLabelClass * Add_Message(wchar_t const * name, int id, wchar_t const * text, int color,
        TextPrintType style, int timeout, bool flag);     // 0x5b1980
};

class RulesClass {
public:
    char Unknown00[0x1128];
    double MessageDelay;                        // +0x1128, minutes
};
extern RulesClass * Rule;                       // 0x821b88
enum GScreenRedrawFlags { GS_REDRAW_DIRTY, GS_REDRAW_TACTICAL, GS_REDRAW_ALL };    // m85 gscreen.h
class GScreenClass {
public:
    virtual void Flag_To_Redraw(GScreenRedrawFlags flags);  // 0x4e0030
    virtual void Render();                  // 0x4e01c0 (slot 15; called directly here)
};
class MouseClass : public GScreenClass {
};
extern MouseClass Map;                          // 0x81a820

// Session object at 0xa255c8; members used here are separate globals (offsets in comments).
enum GameType { GAME_NORMAL, GAME_MODEM, GAME_NULL_MODEM };
enum ModemGameType { MODEM_NULL_HOST, MODEM_NULL_JOIN, MODEM_DIALER, MODEM_ANSWERER };
extern int SessionUniqueID;                     // 0xa256e4  (Session + 0x11c, meaning provisional)
// SessionNumPlayers is Session.NumPlayers (member, see SessionClass above) 0xa2588c  (Session + 0x2c4)
// SessionMessages is Session.Messages (member, see SessionClass above) 0xa25fa0  (Session + 0x9d8)
// SessionRecordFlags is Session.RecordFlags (member, see SessionClass above) 0xa27928  (Session + 0x2360, bit 1 = playback, provisional)
// SessionPlayers is Session.Players (member, see SessionClass above) 0xa27da8 (Session + 0x27e0)
struct SessionModemFlagsType {
    unsigned ModemService : 1;
};
// SessionModemFlags is Session.ModemFlags (member, see SessionClass above) 0xa27dec  (Session + 0x2824)
// SessionCurPhoneIdx is Session.CurPhoneIdx (member, see SessionClass above) 0xa27df0  (Session + 0x2828)
// SessionSerialSettings is Session.SerialSettings (member, see SessionClass above) 0xa27df4 (Session + 0x282c)
// SessionModemGameToPlay is Session.ModemGameToPlay (member, see SessionClass above) 0xa27e64  (Session + 0x289c)
// SessionPhoneBook is Session.PhoneBook (member, see SessionClass above) 0xa27e68 (Session + 0x28a0)
class SessionClass {
public:
    void Write_MultiPlayer_Settings();          // 0x666d70 (name provisional)

    GameType Type;                              // +0x0000
    char Unknown_0004[0x118];
    int PrefColor;                              // +0x011c (m85 session.h; also bound as SessionUniqueID)
char Unknown_0120[0x1a4]; int NumPlayers; char Unknown_02C8[0x710]; MessageListClass Messages; char Unknown_09D8[0x1988 - sizeof(MessageListClass)]; unsigned char RecordFlags; char Unknown_2361[0x47f]; DynamicVectorClass<NodeNameType *> Players; char Unknown_27F8[0x2c]; SessionModemFlagsType ModemFlags; int CurPhoneIdx; SerialSettingsType SerialSettings; char Unknown_282C[0x70 - sizeof(SerialSettingsType)]; ModemGameType ModemGameToPlay; DynamicVectorClass<PhoneEntryClass *> PhoneBook; char Unknown_28B8[0x18]; DynamicVectorClass<wchar_t *> CallWaitStrings; }; // level-2 1.001 (link7): members, not separate globals
extern SessionClass Session;                    // 0xa255c8
// SessionCallWaitStrings is Session.CallWaitStrings (member, see SessionClass above) 0xa27e98 (Session + 0x28d0)

enum { RECORD_PLAYBACK = 2 };

// Globals of this file (probably defined here; kept extern until the data layout is bound).
char DialString[36]; // 0xa5a8e0; level-2 1.001 (dat1): defined in its module (retail 0xa5a8e0; was src/game/linkglobals.cpp; owner evidence A (netshare < NullDlg < NullMgr); M)
SerialSettingsType * DialSettings; // 0xa5a92c; level-2 1.001 (dat1): defined in its module (retail 0xa5a92c; was src/game/linkglobals.cpp; owner evidence A (netshare < NullDlg < NullMgr); M)
extern bool ModemDialogIsOpen;                   // 0xa5aa2c (set by the cancel dialog)

BOOL CALLBACK Serial_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam);
void Update_Serial_Buttons(HWND dialog);
bool Init_Null_Modem(SerialSettingsType * settings);
bool Reconnect_Null_Modem();
#define PACKET_RETRANS_TIME 30   // m85 nulldlg.h / stimer.h (timing constants of Reconnect_Null_Modem)
#define PACKET_CANCEL_TIMEOUT 900
#define TIMER_SECOND 60
void Modem_Echo(char c);
bool Dial_Modem(SerialSettingsType * settings, bool reconnect);
bool Answer_Modem(SerialSettingsType * settings, bool reconnect);

// ---- end of local declarations ----

#define IDD_SELECT_SERIAL   0xEC
#define IDC_SERIAL_651      0x651
#define IDC_SERIAL_652      0x652
#define IDC_SERIAL_653      0x653
#define IDC_SERIAL_654      0x654
#define IDC_SERIAL_655      0x655
#define WM_SERIAL_INIT      (WM_USER + 0x97)

// level-2 1.001: INFERRED local name; the reference names this handshake Test_Null_Modem.
static int Test_Serial_Cable()
{
    int result = 0;
    bool process = true;
    unsigned long starttime;
    int packetlen;
    char buffer[80 * 3];
    SerialPacketType sendpacket;
    SerialPacketType receivepacket;

    SetCommBreak(SerialPort->Get_Port_Handle());
    SerialPort->Write_To_Serial_Port((unsigned char *)"ATH\r", strlen("ATH\r"));
    CDTimerClass<SystemTimerClass> timer;
    timer = 120;
    while (timer.Value()) {
    }
    ClearCommBreak(SerialPort->Get_Port_Handle());
    EscapeCommFunction(SerialPort->Get_Port_Handle(), CLRDTR);

    starttime = TickCount.Value();
    while ((unsigned long)TickCount.Value() - starttime < 80) {
        NullModem.Service();
        if (NullModem.Get_Message(&receivepacket, &packetlen) > 0 && receivepacket.Command == SERIAL_CONNECT) {
            starttime = TickCount.Value();
            while ((unsigned long)TickCount.Value() - starttime < 30) {
                NullModem.Service();
            }
            process = false;
            result = 2;
            break;
        }
    }

    memset(&sendpacket, 0, sizeof(SerialPacketType));
    if (process == true) {
        sendpacket.Command = SERIAL_CONNECT;
        sendpacket.Time = TickCount;
        sendpacket.ID = (unsigned char)(int)buffer;
        NullModem.Send_Message(&sendpacket, sizeof(SerialPacketType), 1);

        starttime = TickCount;
        while ((unsigned long)TickCount - starttime < 80) {
            NullModem.Service();
            if (NullModem.Get_Message(&receivepacket, &packetlen) > 0 && receivepacket.Command == SERIAL_CONNECT) {
                starttime = TickCount;
                while ((unsigned long)TickCount - starttime < 30) {
                    NullModem.Service();
                }
                if (receivepacket.Time > sendpacket.Time) {
                    process = false;
                    result = 2;
                } else if (receivepacket.Time == sendpacket.Time) {
                    if (receivepacket.ID > sendpacket.ID) {
                        process = false;
                        result = 2;
                    } else if (receivepacket.ID == sendpacket.ID) {
                        process = false;
                        result = 3;
                    }
                }
                break;
            }
        }

        if (process) {
            ModemDialogIsOpen = false;
#line 6293 "C:\\RA2\\NullDlg.CPP"
            HWND waitdialog = OwnerDraw::Custom_Message_Box(StringTable::LoadString("TXT_WAITING_CONNECT", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_CANCEL", NULL, __FILE__, __LINE__), &ModemDialogIsOpen);
            if (waitdialog) {
                OwnerDraw::Display_Dialog(waitdialog);
                starttime = TickCount;
                while (true) {
                    if (OwnerDraw::Dialog_Message_Handler() == true || ModemDialogIsOpen) {
                        result = 0;
                        break;
                    }
                    Title_Screen_Restore(false);
                    NullModem.Service();
                    if (NullModem.Num_Send() == 0) {
                        if (NullModem.Get_Message(&receivepacket, &packetlen) > 0) {
                            if (receivepacket.Command == SERIAL_CONNECT) {
                                starttime = TickCount;
                                while ((unsigned long)TickCount - starttime < 30) {
                                    NullModem.Service();
                                }
                                if (receivepacket.Time > sendpacket.Time) {
                                    process = false;
                                    result = 2;
                                } else if (receivepacket.Time == sendpacket.Time) {
                                    if (receivepacket.ID > sendpacket.ID) {
                                        process = false;
                                        result = 2;
                                    } else if (receivepacket.ID == sendpacket.ID) {
                                        process = false;
                                        result = 3;
                                    }
                                }
                            } else {
                                result = 0;
                                process = false;
                            }
                        } else {
                            result = 1;
                            process = false;
                        }
                    }
                    if ((unsigned long)TickCount - starttime > 3600) {
                        result = 0;
                        break;
                    }
                    if (process != true) {
                        break;
                    }
                }
                OwnerDraw::End_Dialog(waitdialog);
            }
        }
    }
    return result;
}

int Select_Serial_Dialog()
{
    int selection = -1;
    int retval = -1;

    HWND dialog = OwnerDraw::Begin_Dialog(IDD_SELECT_SERIAL, Serial_Dialog_Proc, 0);
    if (dialog) {
        SetWindowLongA(dialog, DWL_USER, (LONG)&selection);
        Move_Window(dialog, -1, (HiddenSurface->Get_Height() - 400) / 2 + 0x93);
        OwnerDraw::Display_Dialog(dialog);

        if (Session.SerialSettings.Port == 0 || Session.SerialSettings.IRQ == -1 || Session.SerialSettings.Baud == -1
            || NullModem.Detect_Port(&Session.SerialSettings)) {
            selection = IDC_SERIAL_652;
        }

        while (retval == -1) {
            while (selection < 0) {
                if (OwnerDraw::Dialog_Message_Handler() == true) {
                    break;
                }
                Title_Screen_Restore(false);
            }

            switch (selection) {
                case IDC_SERIAL_653:
                    ShowWindow(dialog, SW_HIDE);
                    UpdateWindow(MainWindow);
                    if (PhoneBookDialogClass().Process() == true) {
                        SerialSettingsType * settings = &Session.PhoneBook[Session.CurPhoneIdx]->Settings;
                        if (settings->Port == 0) {
                            settings = &Session.SerialSettings;
                        }

                        if (SerialPort) {
                            delete SerialPort;
                        }
                        SerialPort = new WinModemClass;

                        if (Init_Null_Modem(settings)) {
                            if (settings->CallWaitStringIndex == CALL_WAIT_CUSTOM) {
                                strcpy(DialString, settings->CallWaitString);
                            } else {
                                OwnerDraw::WideToCharString(DialString, Session.CallWaitStrings[settings->CallWaitStringIndex], -1);
                            }
                            strcat(DialString, Session.PhoneBook[Session.CurPhoneIdx]->Number);

                            if (Dial_Modem(settings, false)) {
                                Session.ModemGameToPlay = MODEM_DIALER;
                                Session.Type = GAME_MODEM;
                                if (ModemHostDialogClass().Process()) {
                                    retval = 1;
                                    break;
                                }
                                Session.Type = GAME_NORMAL;
                                retval = 0;
                            }
                            NullModem.Change_IRQ_Priority(0);
                        } else {
#line 5798 "C:\\RA2\\NullDlg.CPP"
                            WWMessageBox().Process(StringTable::LoadString("TXT_SELECT_SETTINGS", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                        }
                    }
                    ShowWindow(dialog, SW_SHOW);
                    break;

                case IDC_SERIAL_654:
                    ShowWindow(dialog, SW_HIDE);
                    UpdateWindow(MainWindow);

                    if (SerialPort) {
                        delete SerialPort;
                    }
                    SerialPort = new WinModemClass;

                    if (Init_Null_Modem(&Session.SerialSettings)) {
                        if (Answer_Modem(&Session.SerialSettings, false)) {
                            Session.ModemGameToPlay = MODEM_ANSWERER;
                            Session.Type = GAME_MODEM;
                            if (ModemGuestDialogClass().Process()) {
                                retval = 1;
                                break;
                            }
                            Session.Type = GAME_NORMAL;
                            retval = 0;
                        }
                        NullModem.Change_IRQ_Priority(0);
                    } else {
#line 5833
                        WWMessageBox().Process(StringTable::LoadString("TXT_SELECT_SETTINGS", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    }
                    ShowWindow(dialog, SW_SHOW);
                    break;

                case IDC_SERIAL_655:
                    ShowWindow(dialog, SW_HIDE);
                    UpdateWindow(MainWindow);

                    if (NullModem.Init(Session.SerialSettings.Port, Session.SerialSettings.IRQ, Session.SerialSettings.ModemName, Session.SerialSettings.Baud, 0, 8, 1)) {
                        switch (Test_Serial_Cable()) {
                            case 1:
                                Session.ModemGameToPlay = MODEM_NULL_HOST;
                                Session.Type = GAME_NULL_MODEM;
                                if (ModemHostDialogClass().Process() == true) {
                                    retval = 2;
                                    break;
                                }
                                Session.Type = GAME_NORMAL;
                                break;

                            case 2:
                                Session.ModemGameToPlay = MODEM_NULL_JOIN;
                                Session.Type = GAME_NULL_MODEM;
                                if (ModemGuestDialogClass().Process() == true) {
                                    retval = 2;
                                    break;
                                }
                                Session.Type = GAME_NORMAL;
                                break;

                            case 3:
#line 5868
                                WWMessageBox().Process(StringTable::LoadString("TXT_MODEM_OR_LOOPBACK", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                                break;
                        }

                        if (retval == -1) {
                            NullModem.Change_IRQ_Priority(0);
                            ShowWindow(dialog, SW_SHOW);
                        }
                        break;
                    }
#line 5877
                    WWMessageBox().Process(StringTable::LoadString("TXT_SELECT_SETTINGS", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    ShowWindow(dialog, SW_SHOW);
                    break;

                case IDC_SERIAL_652:
                    ShowWindow(dialog, SW_HIDE);
                    UpdateWindow(MainWindow);
                    if (SerialSettingsDialogClass().Process(&Session.SerialSettings)) {
                        Session.Write_MultiPlayer_Settings();
                    }
                    Update_Serial_Buttons(dialog);
                    ShowWindow(dialog, SW_SHOW);
                    break;

                default:
                    retval = 0;
                    break;
            }

            selection = -1;
        }

        OwnerDraw::End_Dialog(dialog);
        return retval;
    }
    return 0;
}

BOOL CALLBACK Serial_Dialog_Proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    BOOL result = OwnerDraw::Default_Dialog_Proc(dialog, message, wparam, lparam);
    if (result) {
        return result;
    }

    switch (message) {
        case WM_SERIAL_INIT:
            Update_Serial_Buttons(dialog);
            return FALSE;

        case WM_COMMAND:
        {
            int * selection = (int *)GetWindowLongA(dialog, DWL_USER);
            if (wparam == IDCANCEL || (wparam > IDC_SERIAL_651 && wparam <= IDC_SERIAL_655)) {
                *selection = wparam;
            }
            break;
        }
    }
    return FALSE;
}

void Update_Serial_Buttons(HWND dialog)
{
    bool valid = true;
    if (Session.SerialSettings.Port == 0) {
        valid = false;
    } else if (Session.SerialSettings.IRQ == -1) {
        valid = false;
    } else if (Session.SerialSettings.Baud == -1) {
        valid = false;
    } else if (NullModem.Detect_Port(&Session.SerialSettings)) {
        valid = false;
    }

    HWND item = GetDlgItem(dialog, IDC_SERIAL_653);
    if (item) {
        EnableWindow(item, valid);
    }
    item = GetDlgItem(dialog, IDC_SERIAL_654);
    if (item) {
        EnableWindow(item, valid);
    }
    item = GetDlgItem(dialog, IDC_SERIAL_655);
    if (item) {
        EnableWindow(item, valid);
    }
}

bool Init_Null_Modem(SerialSettingsType * settings)
{
    if (NullModem.Init(settings->Port, settings->IRQ, settings->ModemName, settings->Baud, 0, 8, 1)) {
        return true;
    }
    return false;
}

void Shutdown_Modem()
{
    if (!(Session.RecordFlags & RECORD_PLAYBACK)) {
        if (Session.Type == GAME_MODEM) {
            NullModem.Hangup_Modem();
        }
    }
    NullModem.Shutdown();
}

void Modem_Signoff()
{
    unsigned long starttime;
    EventClass event;

    if (!(Session.RecordFlags & RECORD_PLAYBACK)) {
        memset(&event, 0, sizeof(EventClass));
        event.Type = EVENT_EXIT;
        NullModem.Send_Message(&event, sizeof(EventClass), 0);
        NullModem.Send_Message(&event, sizeof(EventClass), 0);

        starttime = TickCount.Value();
        while ((unsigned long)TickCount.Value() - starttime < 30) {
            NullModem.Service();
        }
    }
}

bool Reconnect_Modem()
{
    bool retval = false;

    switch (Session.ModemGameToPlay) {
        case MODEM_NULL_HOST:
        case MODEM_NULL_JOIN:
            retval = Reconnect_Null_Modem();
            break;

        case MODEM_DIALER:
            if (NullModem.Get_Modem_Status() & CD_SET) {
                retval = Reconnect_Null_Modem();
            } else {
                retval = Dial_Modem(DialSettings, true);
            }
            break;

        case MODEM_ANSWERER:
            if (NullModem.Get_Modem_Status() & CD_SET) {
                retval = Reconnect_Null_Modem();
            } else {
                retval = Answer_Modem(DialSettings, true);
            }
            break;
    }
    return retval;
}

void Destroy_Null_Connection(int id, int error)
{
    HouseClass * housep;
    wchar_t txt[80];

    if (Session.NumPlayers == 1) {
        return;
    }

    housep = Houses[id];
    if (!housep || !housep->IsHuman) {
        return;
    }

    txt[0] = 0;
    switch (error) {
        case 1:
#line 6412
            swprintf(txt, StringTable::LoadString("TXT_CONNECTION_LOST", NULL, __FILE__, __LINE__), housep->UIName);
            break;

        case 0:
#line 6416
            swprintf(txt, StringTable::LoadString("TXT_LEFT_GAME", NULL, __FILE__, __LINE__), housep->UIName);
            break;

        case -1:
            NullModem.Delete_Connection();
            break;
    }

    if (wcslen(txt)) {
        Session.Messages.Add_Message(NULL, 0, txt, housep->Class->ColorScheme, TextPrintType(0x4046),
            (int)(Rule->MessageDelay * 900), false);
        Map.Flag_To_Redraw(GS_REDRAW_DIRTY);
    }

    for (int i = 0; i < Session.Players.ActiveCount; i++) {
        if (!_wcsicmp(Session.Players[i]->Name, housep->UIName)) {
            delete Session.Players[i];
            Session.Players.Delete(Session.Players[i]);
            break;
        }
    }

    housep->AI_Takeover();

    Session.NumPlayers--;
    if (Session.NumPlayers == 1) {
#line 6453
        swprintf(txt, L"%s", StringTable::LoadString("TXT_JUST_YOU_AND_ME", NULL, __FILE__, __LINE__));
        Session.Messages.Add_Message(NULL, 0, txt, housep->Class->ColorScheme, TextPrintType(0x4046),
            (int)(Rule->MessageDelay * 900), false);
        Map.Flag_To_Redraw(GS_REDRAW_DIRTY);
    }
}

// level-2 1.001: MERGED (merge4): body moved verbatim from src/m85/src/nulldlg.cpp (gibbo101/ra2-decomp port, claim 0x1c7460);
// the name follows EA TS nulldlg.cpp (Reconnect_Modem calls Reconnect_Null_Modem); this file called it Test_Null_Modem.
bool Reconnect_Null_Modem(void)
{
	bool retval = false;
	bool process = true;
	ModemDialogIsOpen = false;

	unsigned int starttime;
	unsigned int lastmsgtime;
	int packetlen;
	SerialPacketType SendPacket;
	SerialPacketType ReceivePacket;

	HWND dialog = OwnerDraw::Custom_Message_Box(StringTable::LoadString("TXT_NULL_CONNERR_CHECK_CABLES", NULL, "C:\\RA2\\NullDlg.CPP", 0x1959), StringTable::LoadString("TXT_CANCEL", NULL, "C:\\RA2\\NullDlg.CPP", 0x1959), &ModemDialogIsOpen);

	if (dialog != NULL) {
		OwnerDraw::Display_Dialog(dialog);

		starttime = lastmsgtime = TickCount;
		while (process == true) {
			if (OwnerDraw::Dialog_Message_Handler() == true || ModemDialogIsOpen != false) {
				retval = false;
				break;
			}

			NullModem.Service();

			if (TickCount - starttime > PACKET_RETRANS_TIME) {
				starttime = TickCount;
				memset(&SendPacket, 0, sizeof(SerialPacketType));
				SendPacket.Command = SERIAL_CONNECT;
				SendPacket.ID = Session.PrefColor;
				NullModem.Send_Message(&SendPacket, sizeof(SendPacket), 0);
			}

			if (NullModem.Get_Message(&ReceivePacket, &packetlen) > 0) {
				lastmsgtime = TickCount;

				if (ReceivePacket.Command == SERIAL_CONNECT) {
					if (ReceivePacket.ID == Session.PrefColor) {
						WWMessageBox().Process(StringTable::LoadString("TXT_SYSTEM_NOT_RESPONDING", NULL, "C:\\RA2\\NullDlg.CPP", 0x1982), StringTable::LoadString("TXT_OK", NULL, "C:\\RA2\\NullDlg.CPP", 0x1982), NULL, NULL);
						retval = false;
						process = false;
						break;
					}

					memset(&SendPacket, 0, sizeof(SerialPacketType));
					SendPacket.Command = SERIAL_CONNECT;
					SendPacket.ID = Session.PrefColor;
					NullModem.Send_Message(&SendPacket, sizeof(SendPacket), 1);
					starttime = TickCount;
					while (TickCount - starttime < TIMER_SECOND) {
						NullModem.Service();
					}
					retval = true;
					process = false;
				}
			}

			if (TickCount - lastmsgtime > PACKET_CANCEL_TIMEOUT) {
				retval = false;
				process = false;
			}
		}

		OwnerDraw::End_Dialog(dialog);
	}

	return(retval);
}

bool Dial_Modem(SerialSettingsType * settings, bool reconnect)
{
    bool connected = false;
    int status;
    int modemstatus;

    DebugString("Dial Modem\n");

    Session.ModemFlags.ModemService = false;
    DialSettings = settings;

    modemstatus = NullModem.Get_Modem_Status();
    DebugString("Get_Modem_Status indicates the following...\n");
    DebugString("CTS: %s\n", (modemstatus & CTS_SET) ? "SET" : "CLEAR");
    DebugString("DSR: %s\n", (modemstatus & DSR_SET) ? "SET" : "CLEAR");
    DebugString(" RI: %s\n", (modemstatus & RI_SET) ? "SET" : "CLEAR");
    DebugString(" CD: %s\n", (modemstatus & CD_SET) ? "SET" : "CLEAR");

    if (reconnect) {
        if (modemstatus & CD_SET) {
            Session.ModemFlags.ModemService = true;
            return true;
        }
    } else if (modemstatus & CD_SET) {
        DebugString("Modem already on-line - hanging up\n");
        NullModem.Hangup_Modem();
        Session.ModemFlags.ModemService = false;
    }

    NullModem.Setup_Modem_Echo(Modem_Echo);

    status = NullModem.Detect_Modem(settings, reconnect);
    if (!status) {
        DebugString("Detect_Modem failed\n");
        NullModem.Remove_Modem_Echo();
        NullModem.Print_EchoBuf();
        NullModem.Reset_EchoBuf();

        switch (settings->Baud) {
            case 14400:
                DebugString("Upshifting to 19200\n");
                settings->Baud = 19200;
                Shutdown_Modem();
                Init_Null_Modem(settings);
                NullModem.Setup_Modem_Echo(Modem_Echo);
                if (!NullModem.Detect_Modem(settings, reconnect)) {
                    DebugString("Detect_Modem failed at 19200\n");
                    NullModem.Remove_Modem_Echo();
                    NullModem.Print_EchoBuf();
                    NullModem.Reset_EchoBuf();
#line 6664
                    WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    Session.ModemFlags.ModemService = true;
                    return false;
                }
                break;

            case 28800:
                DebugString("Upshifting to 38400\n");
                settings->Baud = 38400;
                Shutdown_Modem();
                Init_Null_Modem(settings);
                NullModem.Setup_Modem_Echo(Modem_Echo);
                if (!NullModem.Detect_Modem(settings, reconnect)) {
                    DebugString("Detect_Modem failed at 38400\n");
                    NullModem.Remove_Modem_Echo();
                    NullModem.Print_EchoBuf();
                    NullModem.Reset_EchoBuf();
#line 6685
                    WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    Session.ModemFlags.ModemService = true;
                    return false;
                }
                break;

            default:
#line 6692
                WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                Session.ModemFlags.ModemService = true;
                return false;
        }
    } else if (status == -1) {
        NullModem.Remove_Modem_Echo();
        NullModem.Print_EchoBuf();
        NullModem.Reset_EchoBuf();
#line 6705
        WWMessageBox().Process(StringTable::LoadString("TXT_ERROR_IN_INITSTRING", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
        Session.ModemFlags.ModemService = true;
        return false;
    }

    DebugString("Ready to dial\n");
    status = NullModem.Dial_Modem(DialString, settings->DialMethod, reconnect);

    if (reconnect) {
        Map.Flag_To_Redraw(GS_REDRAW_ALL);
        Map.Render();
    }

    switch (status) {
        case DIAL_CONNECTED:
            DebugString("Dial_Modem returned 'DIAL_CONNECTED'\n");
            connected = true;
            break;

        case DIAL_NO_CARRIER:
            DebugString("Dial_Modem returned 'DIAL_NO_CARRIER'\n");
#line 6758
            WWMessageBox().Process(StringTable::LoadString("TXT_NO_CARRIER", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_BUSY:
            DebugString("Dial_Modem returned 'DIAL_BUSY'\n");
#line 6764
            WWMessageBox().Process(StringTable::LoadString("TXT_LINE_BUSY", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_ERROR:
            DebugString("Dial_Modem returned 'DIAL_ERROR'\n");
#line 6770
            WWMessageBox().Process(StringTable::LoadString("TXT_NUMBER_INVALID", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_TIMEOUT:
            DebugString("Dial_Modem returned 'DIAL_TIMEOUT'\n");
#line 6776
            WWMessageBox().Process(StringTable::LoadString("TXT_ERROR_TIMEOUT", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_NO_DIAL_TONE:
            DebugString("Dial_Modem returned 'DIAL_NO_DIAL_TONE'\n");
#line 6782
            WWMessageBox().Process(StringTable::LoadString("TXT_NO_DIAL_TONE", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_CANCELLED:
            DebugString("Dial_Modem returned 'DIAL_CANCELLED'\n");
            NullModem.Hangup_Modem();
            Session.ModemFlags.ModemService = false;
#line 6790
            WWMessageBox().Process(StringTable::LoadString("TXT_DIALING_CANCELED", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;
    }

    NullModem.Remove_Modem_Echo();
    NullModem.Print_EchoBuf();
    NullModem.Reset_EchoBuf();

    Session.ModemFlags.ModemService = true;
    return connected;
}

bool Answer_Modem(SerialSettingsType * settings, bool reconnect)
{
    bool connected = false;
    int status;
    int modemstatus;

    DebugString("Answer Modem\n");

    Session.ModemFlags.ModemService = false;
    DialSettings = settings;

    modemstatus = NullModem.Get_Modem_Status();
    DebugString("Get_Modem_Status indicates the following...\n");
    DebugString("CTS: %s\n", (modemstatus & CTS_SET) ? "SET" : "CLEAR");
    DebugString("DSR: %s\n", (modemstatus & DSR_SET) ? "SET" : "CLEAR");
    DebugString(" RI: %s\n", (modemstatus & RI_SET) ? "SET" : "CLEAR");
    DebugString(" CD: %s\n", (modemstatus & CD_SET) ? "SET" : "CLEAR");

    if (reconnect) {
        if (modemstatus & CD_SET) {
            Session.ModemFlags.ModemService = true;
            return true;
        }
    } else if (modemstatus & CD_SET) {
        DebugString("Modem already on-line - hanging up\n");
        NullModem.Hangup_Modem();
        Session.ModemFlags.ModemService = false;
    }

    NullModem.Setup_Modem_Echo(Modem_Echo);

    status = NullModem.Detect_Modem(settings, reconnect);
    if (!status) {
        DebugString("Detect_Modem failed\n");
        NullModem.Remove_Modem_Echo();
        NullModem.Print_EchoBuf();
        NullModem.Reset_EchoBuf();

        switch (settings->Baud) {
            case 14400:
                DebugString("Upshifting to 19200\n");
                settings->Baud = 19200;
                Shutdown_Modem();
                Init_Null_Modem(settings);
                NullModem.Setup_Modem_Echo(Modem_Echo);
                if (!NullModem.Detect_Modem(settings, reconnect)) {
                    DebugString("Detect_Modem failed at 19200\n");
                    NullModem.Remove_Modem_Echo();
                    NullModem.Print_EchoBuf();
                    NullModem.Reset_EchoBuf();
#line 6887
                    WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    Session.ModemFlags.ModemService = true;
                    return false;
                }
                break;

            case 28800:
                DebugString("Upshifting to 38400\n");
                settings->Baud = 38400;
                Shutdown_Modem();
                Init_Null_Modem(settings);
                NullModem.Setup_Modem_Echo(Modem_Echo);
                if (!NullModem.Detect_Modem(settings, reconnect)) {
                    DebugString("Detect_Modem failed at 38400\n");
                    NullModem.Remove_Modem_Echo();
                    NullModem.Print_EchoBuf();
                    NullModem.Reset_EchoBuf();
#line 6908
                    WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                    Session.ModemFlags.ModemService = true;
                    return false;
                }
                break;

            default:
#line 6915
                WWMessageBox().Process(StringTable::LoadString("TXT_UNABLE_FIND_MODEM", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
                Session.ModemFlags.ModemService = true;
                return false;
        }
    } else if (status == -1) {
        NullModem.Remove_Modem_Echo();
        NullModem.Print_EchoBuf();
        NullModem.Reset_EchoBuf();
#line 6925
        WWMessageBox().Process(StringTable::LoadString("TXT_ERROR_IN_INITSTRING", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
        Session.ModemFlags.ModemService = true;
        return false;
    }

    DebugString("Ready to answer\n");
    status = NullModem.Answer_Modem(reconnect);

    switch (status) {
        case DIAL_CONNECTED:
            DebugString("Answer_Modem returned 'DIAL_CONNECTED'\n");
            connected = true;
            break;

        case DIAL_NO_CARRIER:
            DebugString("Answer_Modem returned 'DIAL_NO_CARRIER'\n");
#line 6941
            WWMessageBox().Process(StringTable::LoadString("TXT_NO_CARRIER", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_ERROR:
            DebugString("Answer_Modem returned 'DIAL_ERROR'\n");
#line 6947
            WWMessageBox().Process(StringTable::LoadString("TXT_NUMBER_INVALID", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_TIMEOUT:
            DebugString("Answer_Modem returned 'DIAL_TIMEOUT'\n");
#line 6953
            WWMessageBox().Process(StringTable::LoadString("TXT_ERROR_TIMEOUT", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;

        case DIAL_CANCELLED:
            DebugString("Answer_Modem returned 'DIAL_CANCELLED'\n");
#line 6959
            WWMessageBox().Process(StringTable::LoadString("TXT_ANSWERING_CANCELED", NULL, __FILE__, __LINE__), StringTable::LoadString("TXT_OK", NULL, __FILE__, __LINE__));
            connected = false;
            break;
    }

    NullModem.Remove_Modem_Echo();
    NullModem.Print_EchoBuf();
    NullModem.Reset_EchoBuf();

    Session.ModemFlags.ModemService = true;
    return connected;
}

void Modem_Echo(char c)
{
    if (NullModem.EchoCount < NullModem.EchoSize - 1) {
        *(NullModem.EchoBuf + NullModem.EchoCount) = c;
        *(NullModem.EchoBuf + NullModem.EchoCount + 1) = 0;
        NullModem.EchoCount++;
    }
}
