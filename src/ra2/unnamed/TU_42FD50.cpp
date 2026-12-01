// unidentified translation unit 0x42fd50.. (level-2 reconstruction of GAME.EXE 1.001)
// Contents: the Bink movie player (debug strings "Bink Error: %s", "Pause bink movie",
// "Resume bink movie"). No RTTI exists for this class; the class name BinkHandle and the method names
// are the community names (mischa85 / meastes / gibbo101, m85 movies.h; was BinkMovieClass, names3); member and variable names are provisional. The file name is unknown.
//
// TU span: 0x2fd50 (16-byte zeroing header initializer, .bss 0x836cf8) .. at least 0x30a6a. The
// bit-stream helpers 0x30a70..0x30ed8 that follow have no initializer and use no Bink call; they
// may belong to a further TU and are not reconstructed here. The next initializer 0x30ee0 starts
// the BitFont TU.
//
// Reconstructed so far: the small members. Open (0x2fe30), Set_Position (0x30180), Play (0x30330),
// Draw_Frame (0x30500), the subtitle and blit helpers 0x306e0..0x309b0 are open (see the claims).
#include <windows.h>
#include "../RECT.H"
#include "../SURFACE.H"

// ---- local declarations (to be moved to headers by the integrator) ----

// Bink SDK (binkw32.dll, stdcall imports). Only the header fields used here.
struct BINK {
    unsigned Width;             // +0x00
    unsigned Height;            // +0x04
    unsigned Frames;            // +0x08
    unsigned FrameNum;          // +0x0c
    unsigned LastFrameNum;      // +0x10
    unsigned FrameRate;         // +0x14
    unsigned FrameRateDiv;      // +0x18
};
typedef BINK * HBINK;
extern "C" __declspec(dllimport) void __stdcall BinkClose(HBINK bink);
extern "C" __declspec(dllimport) void __stdcall BinkGoto(HBINK bink, unsigned frame, int flags);
extern "C" __declspec(dllimport) int __stdcall BinkPause(HBINK bink, int pause);
extern "C" __declspec(dllimport) int __stdcall BinkCopyToBuffer(HBINK bink, void * dest, int destpitch, unsigned destheight, unsigned destx, unsigned desty, unsigned flags);

// Movie subtitles (0x690830 creates them from the movie name; names provisional).
class MovieSubtitles {
public:
    ~MovieSubtitles();                         // 0x690940
    void Set_Time(int time);                        // 0x690b90
};

// ---- end of local declarations ----

static RectangleStruct const ZeroRect(0, 0, 0, 0);

class BinkHandle {
public:
    BinkHandle(char const * filename);
    BinkHandle(char const * filename, Surface * surface);
    ~BinkHandle();

    bool Open(char const * filename);                           // 0x42fe30 (not reconstructed)
    void Close();
    void Set_Position(int x, int y);                            // 0x430180 (not reconstructed)
    void Goto(int frame);
    unsigned Frame_Time() const;
    void Set_Subtitle_Time(int time);
    void Pause(bool pause);
    bool Is_Finished() const;
    void Play();                                                // 0x430330 (not reconstructed)
    bool Draw_Frame(Surface * surface, int x, int y);           // 0x430500 (not reconstructed)
    bool Draw_Frame();
    void Redraw_Frame(::Surface * surface, int x, int y);       // 0x430800 (m85 movies.h name)
    void Draw_To(::Surface * surface, int x, int y, bool all);
    void Draw_Subtitle(::Surface * surface);                   // 0x4308f0 (not reconstructed)
    void Erase_Subtitle(::Surface * surface);                  // 0x4309b0 (not reconstructed)
    int Elapsed() const;

    bool CanInterrupt;                      // +0x00 (meaning provisional)
    HBINK Bink;                             // +0x04
    unsigned SurfaceType;                   // +0x08, BinkDDSurfaceType of the hidden surface
    Surface * Surface;                      // +0x0c
    RectangleStruct Rect;                   // +0x10
    MovieSubtitles * Subtitles;        // +0x20
    int FrameDelay;                         // +0x24, game frames per movie frame
    HANDLE File;                            // +0x28
    bool Flag2C;                            // +0x2c (meaning unknown)
};

// 0x42fd70
BinkHandle::BinkHandle(char const * filename) :
    CanInterrupt(false),
    Bink(NULL),
    Surface(NULL),
    Subtitles(NULL),
    File(INVALID_HANDLE_VALUE),
    Flag2C(true)
{
    Open(filename);
}

// 0x42fda0
BinkHandle::BinkHandle(char const * filename, ::Surface * surface) :
    CanInterrupt(false),
    Bink(NULL),
    Surface(surface),
    Subtitles(NULL),
    File(INVALID_HANDLE_VALUE),
    Flag2C(true)
{
    Open(filename);
}

// 0x42fde0
BinkHandle::~BinkHandle()
{
    Close();
}

// 0x430130
void BinkHandle::Close()
{
    if (Subtitles) {
        delete Subtitles;
        Subtitles = NULL;
    }
    if (Bink) {
        BinkClose(Bink);
        Bink = NULL;
    }
    if (File != INVALID_HANDLE_VALUE) {
        CloseHandle(File);
        File = INVALID_HANDLE_VALUE;
    }
}

// 0x4302a0
// level-2 1.001: REMOVED BinkMovieClass::Goto - unclaimed same-body copy; claim 0x4302a0 is BinkHandle::Goto_Frame in m85 bfiofile2.cpp; no caller (merge2)
// 0x4302c0: milliseconds per movie frame.
// level-2 1.001: REMOVED BinkMovieClass::Frame_Time - unclaimed same-body copy; claim 0x4302c0 is BinkHandle::Frame_Time in m85 bfiofile2.cpp; no caller (merge2)
// 0x4302e0
// level-2 1.001: REMOVED BinkMovieClass::Set_Subtitle_Time - unclaimed same-body copy; claim 0x4302e0 is BinkHandle::Set_Subtitle_Callback in m85 bfiofile2.cpp; no caller (merge2)
// 0x430300
// level-2 1.001: REMOVED BinkMovieClass::Pause - unclaimed same-body copy; claim 0x430300 is BinkHandle::Pause in m85 bfiofile2.cpp; no caller (merge2)
// 0x430320
// level-2 1.001: REMOVED BinkMovieClass::Is_Finished - unclaimed same-body copy; claim 0x430320 is BinkHandle::Is_Finished in m85 bfiofile2.cpp; no caller (merge2)
// 0x4306c0
// level-2 1.001: REMOVED BinkMovieClass::Draw_Frame - unclaimed same-body copy; claim 0x4306c0 is BinkHandle::Render_Frame in m85 bfiofile2.cpp; no caller (merge2)
// 0x430800: copies the current frame into a surface at x, y (whole frame).
void BinkHandle::Redraw_Frame(::Surface * surface, int x, int y)
{
    Erase_Subtitle(surface);
    void * buffer = surface->Lock();
    if (buffer) {
        int pitch = surface->Get_Pitch();
        int height = surface->Get_Height();
        BinkCopyToBuffer(Bink, buffer, pitch, height, x, y, SurfaceType | 0x80000000);
        surface->Unlock();
    }
    Draw_Subtitle(surface);
}

// 0x430870
// level-2 1.001: REMOVED BinkMovieClass::Draw_To - unclaimed same-body copy; claim 0x430870 is BinkHandle::Copy_Frame in m85 bfiofile2.cpp; no caller (merge2)
// 0x430a60
// level-2 1.001: REMOVED BinkMovieClass::Elapsed - unclaimed same-body copy; claim 0x430a60 is BinkHandle::Current_Time in m85 bfiofile2.cpp; no caller (merge2)
