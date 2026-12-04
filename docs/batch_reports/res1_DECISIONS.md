# DECISIONS - own resources for the RA2 1.001 level-2 build (agent res1, 2026-12-02)

Brief: res1/BRIEF.md (user 2026-12-02: "make alternative size and function equal resources of our own"). AGENTS rule 22
allows non-game parts (here .rsrc) to be rebuilt by documented tools; game code is untouched.

## D1 Form of the source

- `res/ra2_1001.rc` is plain text for the VC6 RC.EXE. It holds every dialog, the menu, the version block and the
  icon / cursor statements, with all functional fields written as numbers.
- Every caption, control, menu and version text is a macro (`T<dialog>_<n>`, `M160_<n>`, `V_<key>`). The macros are defined in
  `res/ra2_1001_text.h`, which holds our own neutral texts. Empty texts stay `""` inline.
- Texts are kept apart from the layout so that the label-key question (D3) is a one-file switch: `/d RA2_TEXT_LOCAL` takes
  `ra2_1001_text_local.h` instead. Both headers give the same sizes.
- The .rc was generated once by `tools/res_derive_rc.py` from the structure of the retail resources and is then kept as
  source. The tool documents how it was derived and can derive it again.
- Statement order follows the retail .res data order. As a result, after LINK the whole `.rsrc` section (directory, name
  strings, data entries, alignment) is identical to retail when rebased, except inside the text and pixel payloads.
- Comments name dialogs from mischa85's GPL headers (`resource.h`, `language/language.h`, 1.006) where an `IDD_` value
  matches. These are comments only, because some values are defined twice (247 is both `IDD_EXCEPTION` and
  `IDD_EXCEPTION_SIMPLE`).

## D2 Fields kept as functional facts, and why

| field | kept because (evidence in P/src) |
|---|---|
| type, id, language 0x409 of every leaf | `FindResource` / `DialogBoxParam` / `LoadIcon(93)` / `LoadCursor(104)` look them up by id (winstub.cpp:348-349, except.cpp:209-215, windlg.cpp:62, OwnerDraw::Begin_Dialog ownrdraw.cpp:11443); language is part of the lookup |
| DIALOG vs DIALOGEX form, dialog style / exstyle, help id | window behaviour: child vs popup dialogs, `DS_SETFONT`, caption / system menu, `WS_EX_TRANSPARENT` |
| dialog and control geometry (x, y, cx, cy) | **borderline B1**. OwnerDraw positions and draws by these rectangles (`GetWindowRect` / `GetClientRect` at ownrdraw.cpp:2935, 4045-4298, 5201, 5376), and the shell art from the user's own MIX files is drawn over them. `IDD_TEMPLATE` 198 is a dialog of known size used for unit conversion |
| control ids | `GetDlgItem` (e.g. ownrdraw.cpp:3122 id 0x71a, 5010 id 0x695), `WM_COMMAND` / `EndDialog` ids (except.cpp IDC_EXCEPT_*) |
| control class (ordinal or name) | `Subclass_Control` dispatches on the class name (ownrdraw.cpp:5390-5417: ScrollBar, ListBox, ComboBox, msctls_trackbar32, msctls_progress32, Edit, Static, Button, ...) |
| control style / extended style | `Subclass_Control` dispatches on button style bits (0xB owner-draw, 3 check box, 9 radio; ownrdraw.cpp ~5390); the bits also set visibility, tab stops and borders |
| control count and order | `EnumChildWindows` (ownrdraw.cpp:5332) subclasses the controls in template order; template order is also the Z and tab order |
| font slot (8 pt "MS Sans Serif"; DIALOGEX weight 0, italic 0, charset 1) | sets the dialog base units and so every pixel rectangle; the name is a Windows system font, not content |
| empty versus non-empty text | `Subclass_Control` calls `StringTable::LoadString(text)` only when `text[0]` (ownrdraw.cpp:5466-5471) |
| text length | a size-equal requirement of the brief; the length is a structural number, not content |
| menu 160: ids 40304-40309, flags (POPUP, CHECKED, END, separator) | `IDM_MODE_*` command ids (mischa85 resource.h) |
| VS_FIXEDFILEINFO (1.0.0.1, mask 0x3F, OS 4, type APP) and VarFileInfo Translation 0x409 / 1200 | loader-visible numbers. `Version_Name` (version.cpp:197-209) reads `\VarFileInfo\Translation` to build its `\StringFileInfo\040904b0\ProductVersion` query, so the translation and key layout are functional |
| version key names and order, empty Comments / PrivateBuild / SpecialBuild | standard VERSIONINFO keys (format, not content); they set the block size |
| icon / cursor format: image count per group, size, bit depth, colour count, planes, `biSizeImage` / `biClrUsed`, cursor hotspot (1, 0) | sets the leaf size (brief) and the click point of the class cursor (`LoadCursor(104)`); format numbers only |

## D3 Control texts are CSF label keys: borderline B2 (user decision)

- 906 of the 1,000 non-empty dialog texts (323 distinct) are string-table label keys of the form `<category>:<name>`.
- `OwnerDraw::Subclass_Control` reads each control text with `WM_GETTEXT` and passes it to `StringTable::LoadString`, which
  looks it up in the user's own ra2.csf (strtable.cpp:705). An unknown key gives `MISSING:'<text>'` plus a debug line, with
  no crash.
- With our neutral placeholders the build is complete, size-equal and structure-equal, and every dialog runs. The visible
  labels then read `MISSING:'Button 3.'` and similar instead of the localised CSF text. That is a visible functional
  difference in the UI.
- Only 18 of the 323 keys already appear as string literals in P/src.
- Options:
  - (a) Commit the keys as a text header in P. They are identifiers into the user's own data, like control ids, and not
    creative text.
  - (b) Keep the neutral header committed (the current default). A local build that wants working labels uses
    `res_derive_rc.py --labels-header <build folder>` from the user's own GAME.EXE plus `res_build.py --local-text`. Both
    tools refuse a P path.
  - (c) Neutral texts only.
- **Recommendation: (a)**. The keys are short functional identifiers needed for an identical UI, comparable to the ids the
  .rc already holds. Until the user decides, (b) is what is delivered: the repo gets no retail text, and the local route
  restores full function.
- Proof that the switch is complete: with the local header, all 103 non-image leaves were byte-identical to GAME.EXE (see
  VERIFY.md). That header and its .res were deleted from res1/work afterwards.

## D4 Version strings: borderline B3 (minor)

- Every string value is our own text of the retail length. Examples: CompanyName "level-2 recovery", FileDescription "RA2
  1.001 level-2 reconstructed", LegalCopyright "GPL-3.0-or-later; see LICENSE.md.", LegalTrademarks "Trademarks belong to
  their owners; none are claimed.", OriginalFilename "ra2.exe", ProductVersion / FileVersion "1.00".
- The retail ProductVersion string reaches only crash and debug logs and the version text: `Version_Name` callers in
  except.cpp:490, init.cpp:3158 and queue.cpp:3821 / 4963. Nothing compares it.
- Recommendation: keep our own values. If the user wants the logs to show the retail version number, only the two 4-character
  values need to change. Docs/BINARY_ANALYSIS.md already states that number.

## D5 Artwork

- `tools/res_make_art.py` draws every image by formula, with our own palettes:
  - program icon: blue disc, light ring and three orange bars, at 16 and 32 pixels, 8 bpp;
  - three 16-pixel 4 bpp check-box states: checked with a green tick, empty, and grey;
  - a monochrome arrow pointer with its tip at the retail hotspot (1, 0).
- The meaning of each id is kept, using the GPL header names `IDI_CHECKED`, `IDI_UNCHECKED` and `IDI_GREYED` (160-162),
  `IDI_SUN` / `CC_ICON` (93) and `CC_CURSOR` (104).
- No retail pixel was viewed or copied. Only the header numbers listed in D2 match retail.
- An earlier draft looked like a prohibition sign, and the next one too much like the civil-defence emblem. Both were
  replaced.

## D6 Plain-English dialogs

- The exception dialog `IDD_EXCEPTION_SIMPLE` 247 and its twin 3012 show their static texts directly, without the CSF.
  They got our own readable English of the same slot length, padded with spaces. For example, the caption is
  "Fatal error" and the text reads "The program stopped after an internal error.".
- The other non-label texts (IDD_TEMPLATE 198, captions of 248 / 222 / 210 / 209, the default "SliderN"-style names, 222's
  texts) are placeholders.

## D7 Safety

- Nothing was written to P, W/tools, the repo or AIStation.
- result/ holds no retail bytes, text or pixels. `manifest.json` holds only type, id, language, size and a sha256 of the
  functional skeleton per leaf. Hashes of retail texts were deliberately left out: short strings are recoverable from a
  hash.
- The local label header (retail text) existed only in res1/work during the proof and is deleted.
- GAME.EXE was only read, after its sha256 was checked against docs/BINARY_ANALYSIS.md. No image was run: the link check
  builds a resource-only DLL with /NOENTRY and only parses it.

## Open for the user

- **B1: dialog geometry.** Recommend keeping it. It is required for the owner-draw layout over the user's own art.
- **B2: CSF label keys.** Recommend (a), committing them. Delivered as (b), the build-time local header, until the user
  decides.
- **B3: version strings.** Recommend our own values.
