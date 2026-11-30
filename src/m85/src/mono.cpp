/**
 *  RA2: the monochrome debug window (MonoClass): an 80 x 25 character page drawn with GDI.
 *  In the executable these functions lie directly before motlib.cpp's (0x0059E160-0x0059EB60).
 */

#include "always.h" // RA2: as above
#include "geozero.h" // level-2 1.001: MERGED module start: the zero rectangle comes first
#include "geometry.h" // level-2 1.001: MERGED module start: this module's own geometry constants (were TU_59A3A0.cpp)
#include "mono.h" // RA2: as above

#include "point.h" // RA2: as above

#include <cstdio> // RA2: as above
#include <cstring> // RA2: as above
#include <cstdarg> // RA2: as above
#include <cwchar> // RA2: as above
#include "audioctl.h" // level-2 1.001: the audio test keys of the debug window (MERGED from motlib.cpp)
#include "audevent.h"
#include "audplay.h"
#include "auddsnd.h"
#include "voc.h"


// level-2 1.001: MERGED split module mono (0x19a570..0x19b94f): the debug text window below was moved verbatim
// from src/m85/src/motlib.cpp (OpenTS, GPL-3.0-or-later, same header terms as this file).
// level-2 1.001: the debug text window kept by this object file (0x59A570..0x59AF50 in 1.001). Adopted from gibbo101 motlib.cpp and
// debugpage.h; the names are provisional, the layout (0x2738 bytes) was checked against 1.001's constructor.
#include <string.h>

struct DebugPage { // level-2 1.001: one 80 x 25 page of text and attributes, drawn into the debug window
	char Text[80][25];
	int Attr[80][25];
	int Pad[2];
	int Index;
	int Field271C;
	int Field2720;
	int Field2724;
	int Field2728;
	int Columns;
	int Rows;
	bool Dirty;

	DebugPage(int index) :
		Index(index), Field271C(0), Field2720(0), Field2724(0), Field2728(0), Columns(80), Rows(25)
	{
		Clear(); // level-2 1.001: expanded inline, the executable's Reset is a separate call
	}
	void Reset(void); // 0x19B080: the same steps as Clear, but the executable calls it out of line (the A, I and M keys of the window)
	void Clear(void)
	{
		Blank();
		Dirty = true;
		Refresh(0, 0, 80, 25);
	}
	void Blank(void)
	{
		for (int row = 0; row < 25; row++) {
			for (int col = 0; col < 80; col++) {
				Text[col][row] = ' ';
				Attr[col][row] = 0;
			}
		}
	}
	void Refresh(int x, int y, int w, int h); // 0x19B880
};

extern DebugPage * DebugPages[8]; // 0xA58A58
extern HINSTANCE DebugInstance; // 0xA58B18
extern HWND DebugParentWindow; // 0xA58B1C
extern bool DebugEnabled; // 0xA58B20
extern bool DebugShowPending; // 0xA58B21
extern bool DebugVisible; // 0xA58B22
extern DebugPage * CurrentDebugPage; // 0xA58B24
extern HWND DebugWindow; // 0xA58B28
extern HGDIOBJ DebugFont; // 0xA58B2C
extern TEXTMETRIC DebugTextMetric; // 0xA58AB8
extern int DebugBackColor; // 0xA58A18
extern int DebugTextColor; // 0xA58A00
extern void Create_Debug_Window(void); // 0x19A920
extern void __fastcall Set_Debug_Window_Style(HWND window); // 0x122060
extern void __fastcall Release_Debug_Window_Style(HWND window); // 0x1220C0
extern BOOL CALLBACK Debug_Window_Proc(HWND, UINT, WPARAM, LPARAM); // 0x19AAD0
extern AudioController * DebugAudioController; // 0xA58B0C
extern AudioController DebugAudioControllerObject; // 0xA58A88
extern int DebugEventCursor; // 0xA58B08
extern int DebugEventChannel; // 0xA58B14
extern int DebugStreamCount; // 0xA58B10
extern AudioStreamer * DebugStreams[5]; // 0xA58A04
extern int DebugToggle; // 0xA58B04
extern int AudioEventTypeCount; // 0xAB83C0
int __fastcall Voc_Find_Index(char const * name); // 0x309500
void __fastcall Audio_Play_Test_Event(int index, int a, int b); // 0x30A480
void __fastcall Audio_Stop_All(void); // 0x006E20

void __fastcall Debug_Window_Init(HINSTANCE instance, HWND window, bool enabled) // level-2 1.001: 0x19A570, adopted from gibbo101 (FUN_005BC180)
{
	DebugInstance = instance;
	DebugParentWindow = window;
	DebugEnabled = enabled;
	for (int i = 0; i < 8; i++) {
		DebugPages[i] = new DebugPage(i);
	}
	CurrentDebugPage = DebugPages[0];
	for (int j = 0; j < 8; j++) {
		DebugPages[j]->Clear(); // level-2 1.001: inline
	}
	if (DebugShowPending && DebugEnabled) {
		if (DebugWindow == NULL) {
			Create_Debug_Window();
		}
		DebugVisible = true;
		ShowWindow(DebugWindow, SW_SHOWNORMAL);
		SetFocus(DebugParentWindow);
	}
}

void __fastcall Debug_Window_Shutdown(void) // level-2 1.001: 0x19A6F0, adopted from gibbo101 (FUN_005BC300)
{
	for (int i = 0; i < 8; i++) {
		if (DebugPages[i] != NULL) {
			delete DebugPages[i];
			DebugPages[i] = NULL;
		}
	}
	if (DebugWindow != NULL) {
		DeleteObject(DebugFont);
		Release_Debug_Window_Style(DebugWindow);
		DestroyWindow(DebugWindow);
		DebugFont = NULL;
		DebugWindow = NULL;
	}
}

void __fastcall Debug_Window_Show_Or_Defer(void) // level-2 1.001: 0x19A760, adopted from gibbo101 (FUN_005BC370)
{
	if (DebugParentWindow == NULL) {
		DebugShowPending = true;
		return;
	}
	if (DebugEnabled) {
		if (DebugWindow == NULL) {
			Create_Debug_Window();
		}
		DebugVisible = true;
		ShowWindow(DebugWindow, SW_SHOWNORMAL);
		SetFocus(DebugParentWindow);
	}
}

void __fastcall Debug_Window_Show(void) // level-2 1.001: 0x19A7B0, adopted from gibbo101 (FUN_005BC3C0)
{
	if (DebugEnabled) {
		if (DebugWindow == NULL) {
			Create_Debug_Window();
		}
		DebugVisible = true;
		ShowWindow(DebugWindow, SW_SHOWNORMAL);
		SetFocus(DebugParentWindow);
	}
}

void __fastcall Debug_Window_Hide(void) // level-2 1.001: 0x19A7F0, adopted from gibbo101 (FUN_005BC400)
{
	DebugShowPending = false;
	if (DebugWindow != NULL) {
		DebugVisible = false;
		ShowWindow(DebugWindow, SW_HIDE);
	}
}

int __fastcall Debug_Window_Is_Shown(void) // level-2 1.001: 0x19A810, adopted from gibbo101 (FUN_005BC420)
{
	if (DebugVisible || DebugShowPending) {
		return 1;
	}
	return 0;
}

DebugPage * __fastcall Debug_Window_Current_Page(void) // level-2 1.001: 0x19A830, written from the disassembly; name INFERRED
{
	return CurrentDebugPage;
}

DebugPage * __fastcall Debug_Window_Get_Page(int index) // level-2 1.001: 0x19A840, written from the disassembly; name INFERRED
{
	return DebugPages[index];
}

void __fastcall Debug_Window_Select_Page(int index) // level-2 1.001: 0x19A850, adopted from gibbo101 (FUN_005BC460)
{
	DebugPage * page = DebugPages[index];
	CurrentDebugPage = page;
	page->Clear(); // level-2 1.001: inline
	CurrentDebugPage->Refresh(0, 0, 80, 25);
}

void __fastcall Debug_Window_Reset_Pages(void) // level-2 1.001: 0x19A8C0, adopted from gibbo101 (FUN_005BC4D0)
{
	for (int i = 0; i < 8; i++) {
		DebugPages[i]->Clear(); // level-2 1.001: inline
	}
}

void Create_Debug_Window(void) // level-2 1.001: 0x19A920, adopted from gibbo101 (FUN_005BC530)
{
	DebugWindow = CreateDialogParamA(DebugInstance, MAKEINTRESOURCE(248), DebugParentWindow, (DLGPROC)Debug_Window_Proc, 0);
	Set_Debug_Window_Style(DebugWindow);
	HDC dc = GetDC(DebugWindow);

	LOGFONT lf;
	lf.lfHeight = -MulDiv(8, GetDeviceCaps(dc, LOGPIXELSY), 72);
	lf.lfWidth = 0;
	lf.lfEscapement = 0;
	lf.lfOrientation = 0;
	lf.lfWeight = 0;
	lf.lfItalic = 0;
	lf.lfUnderline = 0;
	lf.lfStrikeOut = 0;
	lf.lfCharSet = 0;
	lf.lfOutPrecision = 0;
	lf.lfClipPrecision = 0;
	lf.lfQuality = 0;
	lf.lfPitchAndFamily = 0;
	strcpy(lf.lfFaceName, "Courier");
	DebugFont = CreateFontIndirect(&lf);
	HGDIOBJ old = SelectObject(dc, DebugFont);
	GetTextMetrics(dc, &DebugTextMetric);
	SelectObject(dc, old);
	DebugBackColor = GetSysColor(COLOR_BTNFACE);
	DebugTextColor = GetSysColor(COLOR_WINDOWTEXT);

	RECT rect;
	rect.left = 0;
	rect.top = 0;
	rect.right = DebugTextMetric.tmMaxCharWidth * 79 + 20;
	rect.bottom = (DebugTextMetric.tmExternalLeading + DebugTextMetric.tmHeight) * 25 + 20; // level-2 1.001: operand order fixes the field load order (tmHeight first, as 0x59aa23)
	AdjustWindowRect(&rect, WS_CAPTION, FALSE);
	RECT parent;
	GetWindowRect(DebugParentWindow, &parent);
	MoveWindow(DebugWindow, parent.right + 5, 0, rect.right - rect.left, rect.bottom - rect.top, TRUE);
	ShowWindow(DebugWindow, SW_HIDE);
	SetFocus(DebugParentWindow);
	ReleaseDC(DebugWindow, dc);
}


BOOL CALLBACK Debug_Window_Proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) // level-2 1.001: 0x19AAD0, adopted from gibbo101 (FUN_005BC6E0)
{
	if (msg == WM_PAINT) {
		InvalidateRect(hwnd, NULL, TRUE);
		PAINTSTRUCT ps;
		BeginPaint(hwnd, &ps);
		DebugPage * page = CurrentDebugPage;
		if (page != NULL && DebugVisible) {
			if (CurrentDebugPage != page) {
				CurrentDebugPage = page;
				void (DebugPage::* reset)(void) = &DebugPage::Reset; (page->*reset)(); // level-2 1.001: STEERING member-pointer local: Reset out of line (replaces a pragma auto_inline pair)
			}
			page->Refresh(0, 0, 80, 25);
		}
		EndPaint(hwnd, &ps);
		return TRUE;
	}
	if (msg == WM_CHAR) {
		if (DebugAudioController == NULL) {
			AudioController * controller = &DebugAudioControllerObject;
			DebugAudioController = controller;
			controller->Init();
		}
		switch (wparam) {
		case '1':
		case '2':
		case '3':
		case '4':
			DebugEventChannel = wparam - '1';
			return FALSE;
		case 'Q':
		case 'q':
			if (DebugEventCursor > 16 || DebugEventCursor >= AudioEventTypeCount) {
				DebugEventCursor = 0;
			}
			Audio_Play_Test_Event(DebugEventCursor, 1, DebugEventChannel);
			DebugEventCursor++;
			return FALSE;
		case 'W':
		case 'w':
			if (DebugEventCursor > 16 || DebugEventCursor >= AudioEventTypeCount) {
				DebugEventCursor = 0;
			}
			Audio_Play_Test_Event(DebugEventCursor, 0, DebugEventChannel);
			DebugEventCursor++;
			return FALSE;
		case 'E':
		case 'e':
			if (DebugEventCursor > 16 || DebugEventCursor >= AudioEventTypeCount) {
				DebugEventCursor = 0;
			}
			Audio_Play_Test_Event(DebugEventCursor, 2, DebugEventChannel);
			DebugEventCursor++;
			return FALSE;
		case 'O':
		case 'o':
			if (DebugEventCursor > 16 || DebugEventCursor >= AudioEventTypeCount) {
				DebugEventCursor = 0;
			}
			Audio_Play_Test_Event(DebugEventCursor, -1, -1);
			DebugEventCursor++;
			return FALSE;
		case 'L':
		case 'l':
			if (AudioControllerGetEvent(DebugAudioController) != NULL) {
				DebugAudioController->End();
				return FALSE;
			}
			VocClass::PlayGlobal(Voc_Find_Index("TestEnvelopeFShift"), 1.0f, 0x2000, DebugAudioController);
			return FALSE;
		case 'T':
		case 't':
			VocClass::PlayGlobal(Voc_Find_Index("TestEffect"), 1.0f, 0x2000, NULL);
			return FALSE;
		case '[':
			if (DebugStreamCount < 5) {
				AudioStreamer * stream = AudioStreamerCreate(AudioGetDevice(), 5000);
				DebugStreams[DebugStreamCount] = stream;
				if (stream != NULL) {
					if (AudioStreamerPlayWAV(stream, "intro.wav", 1) != 0) {
						DebugStreamCount++;
						return FALSE;
					}
					AudioStreamerDestroy(DebugStreams[DebugStreamCount]);
				}
			}
			return FALSE;
		case ']':
			if (DebugStreamCount > 0) {
				AudioStreamer * last = DebugStreams[DebugStreamCount - 1];
				DebugStreamCount--;
				AudioStreamerStop(last);
				AudioStreamerDestroy(DebugStreams[DebugStreamCount]);
			}
			return FALSE;
		case 'N':
		case 'n':
			DebugToggle = (DebugToggle == 0);
			return FALSE;
		case 'S':
		case 's':
			Audio_Stop_All();
			return FALSE;
		case 'A':
		case 'a':
			CurrentDebugPage = DebugPages[5];
			{ void (DebugPage::* reset)(void) = &DebugPage::Reset; (CurrentDebugPage->*reset)(); } // level-2 1.001: STEERING member-pointer local: Reset out of line (replaces a pragma auto_inline pair)
			CurrentDebugPage->Refresh(0, 0, 80, 25);
			return FALSE;
		case 'I':
		case 'i':
			CurrentDebugPage = DebugPages[7];
			{ void (DebugPage::* reset)(void) = &DebugPage::Reset; (CurrentDebugPage->*reset)(); } // level-2 1.001: STEERING member-pointer local: Reset out of line (replaces a pragma auto_inline pair)
			CurrentDebugPage->Refresh(0, 0, 80, 25);
			return FALSE;
		case 'M':
		case 'm':
			CurrentDebugPage = DebugPages[6];
			{ void (DebugPage::* reset)(void) = &DebugPage::Reset; (CurrentDebugPage->*reset)(); } // level-2 1.001: STEERING member-pointer local: Reset out of line (replaces a pragma auto_inline pair)
			CurrentDebugPage->Refresh(0, 0, 80, 25);
			return FALSE;
		case ',':
		case '<': {
			int next = CurrentDebugPage->Index + 1;
			if (next == 8) {
				next = 0;
			}
			CurrentDebugPage = DebugPages[next];
			CurrentDebugPage->Clear();
			CurrentDebugPage->Refresh(0, 0, 80, 25);
			return FALSE;
		}
		case '.':
		case '>': {
			int prev = CurrentDebugPage->Index - 1;
			if (prev < 0) {
				prev = 7;
			}
			CurrentDebugPage = DebugPages[prev];
			CurrentDebugPage->Clear();
			CurrentDebugPage->Refresh(0, 0, 80, 25);
			return FALSE;
		}
		default:
			return FALSE;
		}
	}
	if (msg == WM_COMMAND) {
		DebugShowPending = false;
		if (DebugWindow != NULL) {
			DebugVisible = false;
			ShowWindow(DebugWindow, SW_HIDE);
		}
		return TRUE;
	}
	return FALSE;
}


/// <summary>
/// Whether the mono window is on and the page it shows.
/// </summary>
bool MonoClass::Enabled = false; // RA2: 0x00A70F0A
MonoClass * MonoClass::Current; // RA2: 0x00A70F0C

static HWND MonoWindow; // RA2: 0x00A70F10, the dialog the pages are drawn on
static HFONT MonoFont; // RA2: 0x00A70F14, the Courier font of the dialog
static TEXTMETRICA MonoMetrics; // RA2: 0x00A70EA0, the font's metrics (height, external leading and maximum width are read)
static COLORREF MonoTextColor; // RA2: 0x00A70DE8
static COLORREF MonoBackColor; // RA2: 0x00A70E00


/// <summary>
/// The pixel position of a character cell.
/// </summary>
struct MonoPoint : public Point2D // RA2: as above
{
	MonoPoint(int column, int row); // RA2: as above
};


MonoPoint::MonoPoint(int column, int row) // RA2: 0x0059E160, the cell size from the font metrics with a margin of ten pixels
{
	Point2D p(MonoMetrics.tmMaxCharWidth * column + 10, (MonoMetrics.tmHeight + MonoMetrics.tmExternalLeading) * row + 10); // RA2: as above
	X = p.X; // RA2: as above
	Y = p.Y; // RA2: as above
}


MonoClass::MonoClass(int handle) // RA2: 0x0059E190, starts a blank 80 x 25 window at the top left
{
	Handle = handle; // RA2: as above
	X = 0; // RA2: as above
	Y = 0; // RA2: as above
	WindowX = 0; // RA2: as above
	WindowY = 0; // RA2: as above
	WindowWidth = 80; // RA2: as above
	WindowHeight = 25; // RA2: as above
	Clear(); // RA2: as above
}


MonoClass::~MonoClass(void) // RA2: 0x0059E220, an empty destructor
{
}


int MonoClass::Get_Handle(void) const // RA2: 0x0059E230
{
	return(Handle); // RA2: as above
}


void MonoClass::Set_Cursor(int x, int y) // RA2: 0x0059E240
{
	X = x; // RA2: as above
	Y = y; // RA2: as above
}


void MonoClass::Sub_Window(int x, int y, int w, int h) // RA2: 0x0059E260, stores the window without clipping it
{
	WindowX = x; // RA2: as above
	WindowY = y; // RA2: as above
	WindowWidth = w; // RA2: as above
	WindowHeight = h; // RA2: as above
}


void MonoClass::Clear(void) // RA2: 0x0059E290, blanks the whole 80 x 25 grid and redraws it
{
	for (int y = 0; y < LINES; y++) { // RA2: as above
		for (int x = 0; x < COLUMNS; x++) { // RA2: as above
			Characters[x][y] = ' '; // RA2: as above
			Attributes[x][y] = 0; // RA2: as above
		}
	}
	Changed = true; // RA2: as above
	Refresh(0, 0, COLUMNS, LINES); // RA2: as above
}


bool MonoClass::Is_Changed(void) const // RA2: 0x0059E2E0
{
	return(Changed); // RA2: as above
}


void MonoClass::View(void) // RA2: 0x0059E2F0, a page that was not on display is cleared first
{
	if (Enabled) { // RA2: as above
		if (Current != this) { // RA2: as above
			Current = this; // RA2: as above
			Clear(); // RA2: as above
		}
		Refresh(0, 0, COLUMNS, LINES); // RA2: as above
	}
}


void MonoClass::Set_Default_Attribute(MonoAttribute attrib) // RA2: 0x0059E370
{
	if (Enabled) { // RA2: as above
		Attribute = attrib; // RA2: as above
	}
}


void MonoClass::Fill_Attrib(int x, int y, int w, int h, MonoAttribute attrib) // RA2: 0x0059E390, window relative block
{
	if (Enabled) { // RA2: as above
		int left = WindowX + x; // RA2: as above
		int top = WindowY + y; // RA2: as above
		int right = left + w; // RA2: as above
		int bottom = top + h; // RA2: as above
		for (int row = top; row < bottom; row++) { // RA2: as above
			for (int column = left; column < right; column++) { // RA2: as above
				Attributes[column][row] = attrib; // RA2: as above
			}
		}
		Refresh(left, top, w, h); // RA2: as above
	}
}


void MonoClass::Scroll(int lines) // RA2: 0x0059E410, positive moves the window's text up, negative down
{
	if (Enabled) { // RA2: as above
		int x = WindowX; // RA2: as above
		int y = WindowY; // RA2: as above
		int width = WindowWidth; // RA2: as above
		int height = WindowHeight; // RA2: as above
		if (lines > 0) { // RA2: as above
			for (int column = x; column < x + width; column++) { // RA2: as above
				for (int row = y; row < y + height - 1; row++) { // RA2: as above
					Characters[column][row] = Characters[column][row + 1]; // RA2: as above
					Attributes[column][row] = Attributes[column][row + 1]; // RA2: as above
				}
				Characters[column][y + height - 1] = ' '; // RA2: as above
				Attributes[column][y + height - 1] = 0; // RA2: as above
			}
		} else if (lines < 0) { // RA2: as above
			for (int column = x; column < x + width; column++) { // RA2: as above
				for (int row = y + height - 1; row > y; row--) { // RA2: as above
					Characters[column][row] = Characters[column][row - 1]; // RA2: as above
					Attributes[column][row] = Attributes[column][row - 1]; // RA2: as above
				}
				Characters[column][y] = ' '; // RA2: as above
				Attributes[column][y] = 0; // RA2: as above
			}
		}
		Refresh(0, 0, COLUMNS, LINES); // RA2: as above
	}
}


void MonoClass::Pan(int cols) // RA2: 0x0059E590, positive moves the window's text left, negative right
{
	if (Enabled) { // RA2: as above
		int x = WindowX; // RA2: as above
		int width = WindowWidth; // RA2: as above
		int y = WindowY; // RA2: as above
		int height = WindowHeight; // RA2: as above
		if (cols > 0) { // RA2: as above
			for (int row = y; row < y + height; row++) { // RA2: as above
				for (int column = x; column < x + width - 1; column++) { // RA2: as above
					Characters[column][row] = Characters[column + 1][row]; // RA2: as above
					Attributes[column][row] = Attributes[column + 1][row]; // RA2: as above
				}
				Characters[x + width - 1][row] = ' '; // RA2: as above
				Attributes[x + width - 1][row] = 0; // RA2: as above
			}
		} else if (cols < 0) { // RA2: as above
			for (int row = y; row < y + height; row++) { // RA2: as above
				for (int column = x + width - 1; column > x; column--) { // RA2: as above
					Characters[column][row] = Characters[column - 1][row]; // RA2: as above
					Attributes[column][row] = Attributes[column - 1][row]; // RA2: as above
				}
				Characters[x][row] = ' '; // RA2: as above
				Attributes[x][row] = 0; // RA2: as above
			}
		}
		Refresh(0, 0, COLUMNS, LINES); // RA2: as above
	}
}


void MonoClass::Print(char const * text) // RA2: 0x0059E6D0, writes at the cursor clipped to the window width, a newline returns the cursor to column 0 one line down
{
	if (Enabled) { // RA2: as above
		int cx = X; // RA2: as above
		int start = WindowX + cx; // RA2: as above
		int row = WindowY + Y; // RA2: as above
		int limit = WindowWidth + WindowX; // RA2: as above
		Changed = false; // RA2: as above
		int end = (int)strlen(text) + start; // RA2: as above
		if (end > limit) { // RA2: as above
			end = limit; // RA2: as above
		}
		for (int col = start, i = 0; col < end; col++, i++) { // RA2: as above
			char c = text[i]; // RA2: as above
			Characters[col][row] = Map_Character(c); // RA2: as above
			Attributes[col][row] = Attribute; // RA2: as above
			if (c == '\n') { // RA2: as above
				X = 0; // RA2: as above
				Y++; // RA2: as above
			} else {
				X++; // RA2: as above
			}
		}
		Refresh(start, row, end - start, 1); // RA2: as above
	}
}


void __cdecl MonoClass::Printf(char const * text, ...) // RA2: 0x0059E7F0
{
	if (Enabled) { // RA2: as above
		char buffer[256]; // RA2: as above
		va_list args; // RA2: as above
		va_start(args, text); // RA2: as above
		vsprintf(buffer, text, args); // RA2: as above
		buffer[255] = '\0'; // RA2: as above
		Print(buffer); // RA2: as above
	}
}


void __cdecl MonoClass::Printf(wchar_t const * text, ...) // RA2: 0x0059E840, formats wide, then prints narrow through %S
{
	if (Enabled) { // RA2: as above
		wchar_t wide[256]; // RA2: as above
		char buffer[256]; // RA2: as above
		va_list args; // RA2: as above
		va_start(args, text); // RA2: as above
		vswprintf(wide, text, args); // RA2: as above
		sprintf(buffer, "%S", wide); // RA2: as above
		Print(buffer); // RA2: as above
	}
}


void MonoClass::Text_Print(char const * text, int x, int y, MonoAttribute attrib) // RA2: 0x0059E8A0
{
	if (Enabled) { // RA2: as above
		Set_Cursor(x, y); // RA2: as above
		Set_Default_Attribute(attrib); // RA2: as above
		Print(text); // RA2: as above
	}
}


void MonoClass::Text_Print(wchar_t const * text, int x, int y, MonoAttribute attrib) // RA2: 0x0059E8E0, prints a wide string through %S
{
	if (Enabled) { // RA2: as above
		char buffer[1024]; // RA2: as above
		Set_Cursor(x, y); // RA2: as above
		Set_Default_Attribute(attrib); // RA2: as above
		sprintf(buffer, "%S", text); // RA2: as above
		Print(buffer); // RA2: as above
	}
}


char MonoClass::Map_Character(char character) // RA2: 0x0059E960, line drawing characters of the IBM set become + | - =
{
	if (character == '\n') { // RA2: as above
		return(' '); // RA2: as above
	}
	if (character == -0x4d) { // RA2: as above
		return('|'); // RA2: as above
	}
	if (character == -0x3c) { // RA2: as above
		return('-'); // RA2: as above
	}
	if (character == -0x33) { // RA2: as above
		return('='); // RA2: as above
	}
	if (character == -0x26 || character == -0x3e || character == -0x41 || character == -0x3a || character == -0x3d || character == -0x2f || character == -0x3b || character == -0x28 || character == -0x4b || character == -0x40 || character == -0x3f || character == -0x27 || character == -0x2b || character == -0x4c) { // RA2: as above
		character = '+'; // RA2: as above
	}
	return(character); // RA2: as above
}


void MonoClass::Draw_Character(HDC dc, int x, int y) // RA2: 0x0059E9D0, attribute 1 is inverse video
{
	int attribute = Attributes[x][y]; // RA2: as above
	if (attribute != DrawnAttribute) { // RA2: as above
		if (attribute == 1) { // RA2: as above
			SetBkColor(dc, MonoTextColor); // RA2: as above
			SetTextColor(dc, MonoBackColor); // RA2: as above
		} else {
			SetBkColor(dc, MonoBackColor); // RA2: as above
			SetTextColor(dc, MonoTextColor); // RA2: as above
		}
		DrawnAttribute = attribute; // RA2: as above
	}
	char character = Characters[x][y]; // RA2: as above
	MonoPoint point(x, y); // RA2: as above
	TextOutA(dc, point.X, point.Y, &character, 1); // RA2: as above
}


void MonoClass::Refresh(int x, int y, int w, int h) // RA2: 0x0059EA90, redraws a block of cells when this is the page on display
{
	if (Enabled && this == Current) { // RA2: as above
		HDC dc = GetDC(MonoWindow); // RA2: as above
		SetBkMode(dc, OPAQUE); // RA2: as above
		SetBkColor(dc, MonoBackColor); // RA2: as above
		SetTextColor(dc, MonoTextColor); // RA2: as above
		if (dc != NULL) { // RA2: as above
			HGDIOBJ old_font = SelectObject(dc, MonoFont); // RA2: as above
			for (int row = y; row < y + h; row++) { // RA2: as above
				for (int column = x; column < x + w; column++) { // RA2: as above
					Draw_Character(dc, column, row); // RA2: as above
				}
			}
			SelectObject(dc, old_font); // RA2: as above
			ReleaseDC(MonoWindow, dc); // RA2: as above
		}
	}
}


// level-2 1.001: MERGED from motlib.cpp with the debug text window (DebugPage is declared above)
// level-2 1.001: `pragma auto_inline(off)` removed 2026-11-30 (AGENTS rule 20); the out-of-line call is kept by a STEERING pointer local at its call site; was: level-2 1.001: the executable calls Reset out of line from the window procedure
void DebugPage::Reset(void) // level-2 1.001: 0x19B080, adopted from gibbo101 (DebugPage::Reset)
{
	Blank();
	Dirty = true;
	Refresh(0, 0, 80, 25);
}
// level-2 1.001: `pragma auto_inline(on)` removed 2026-11-30 (AGENTS rule 20); the out-of-line call is kept by a STEERING pointer local at its call site
