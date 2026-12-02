# dat1 ENTITIES: every moved LinkGlobals / LinkExtras entity (2026-12-02)

Owner evidence keys: N = bound retail neighbours of the owner on BOTH sides; A = the address lies in the module-order gap where the owner is
the only tree module (neighbours named); M = meastes redalert2-decomp defines it in that module; R = only that module's claims reference it.
Source form: "rewrote extern line N" = the owner's own column-0 `extern` declaration became the definition (line count kept);
"appended" = the owner declares it only through a header (or not at all): one labelled line at the end of the TU.

## Manual moves

| entity | retail | owner | evidence | how |
|---|---|---|---|---|
| ExceptionReturnStack / ExceptionReturnAddress / ExceptionReturnFrame | 0x84df44 / 48 / 4c | src/m85/src/except.cpp | A (enviro < except, right below except ImageHelp); M (meastes except.cpp) | already defined there (`unsigned int ... = 0`, except.h); the LinkGlobals `void *` copies were a DATA TWIN written by the ra2 Conquer.CPP WinMain asm; Conquer.CPP's three extern lines now declare `unsigned int` (byte-neutral: asm stores, %08X prints); keys renamed 3PAXA -> 3IA |
| BitText::Instance | 0x836d18 | src/m85/src/bittext.cpp | A (right below BitFont::Instance 0x836d30 of the same split module bittext) | appended `BitText * BitText::Instance;` (bittext.h declares the static member; the ra2 half BitText.cpp has no such member) |
| FPSCounter::ReducedEffects, Detail::MinFrameRate, Detail::BufferZoneWidth | 0xa56758, 0x7ca76c, 0x7ca770 | src/m85/src/logic.cpp | A (.data lightcon < logic < map; .bss right above logic SecondsPassed); M (meastes logic.cpp) | appended in the meastes qualified form `unsigned Detail::MinFrameRate = 15;` etc. (logic.cpp declares both namespaces) |

## Moved by tools/mover.py (218)

| owner TU | entity | retail | evidence | form | value |
|---|---|---|---|---|---|
| src/m85/src/_mixfile.cpp | CacheMix | 0x81f828 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | CameoMix | 0x81f824 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | ConquerMix | 0x81f820 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | GameMix | 0x81f7f8 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | GenericMix | 0x81f808 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | IsoGenericMix | 0x81f810 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | IsometricTheaterData | 0x81f80c | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | LocalMix | 0x81f82c | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | MainMix | 0x81f81c | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | MapsMix | 0x81f834 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | Mix_81F7FC | 0x81f7fc | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | Mix_81F818 | 0x81f818 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | Mix_81F83C | 0x81f83c | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | MoviesMix | 0x81f814 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | NeutralMix | 0x81f830 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | SideCDMix | 0x81f838 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | SideCMix | 0x81f840 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | SideNCMix | 0x81f844 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | TheaterDat | 0x81f804 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_mixfile.cpp | TheaterData | 0x81f800 | A (_mixfile MoviesMixLocal < _palette); M | appended | zero (.bss), no initialiser |
| src/m85/src/_rules.cpp | RuleINI | 0x821a10 | A (right below _rules INI_821A20); M | appended | zero (.bss), no initialiser |
| src/m85/src/_zbuffer.cpp | ZGradients | 0x7b90f8 | A (.data _rtti < _zbuffer < aircraft); R (blit.cpp) | appended | initialised: {{1, 1, 1, 1, -1, true}, {2, 3, 2, 3, -1, true}, {1, 3, 1, 3 |
| src/m85/src/aircraft.cpp | AircraftRearmWhenEmpty | 0x824814 | A (atracker < airctype); M | rewrote extern line 150 | zero (.bss), no initialiser |
| src/m85/src/aircraft.cpp | AircraftRearmWhenHalf | 0x824815 | A (atracker < airctype); M | rewrote extern line 151 | zero (.bss), no initialiser |
| src/m85/src/audevent.cpp | AudioIDXData::Instance | 0x8192ec | A (right above audevent AudioEventsPeak, below audio); M | appended | zero (.bss), no initialiser |
| src/m85/src/building.cpp | BuildingRunAwayOnDamage | 0x7ba600 | N; M | rewrote extern line 2568 | initialised: true; |
| src/m85/src/const.cpp | ArmorName | 0x788e28 | A (.rdata ccini < const < drive); M | appended | initialised: {"none", "flak", "plate", "light", "medium", "heavy", "wood" |
| src/m85/src/const.cpp | CrateAnims | 0x7bea5c | A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims) | appended | initialised: {(AnimType)-1, (AnimType)-1, (AnimType)-1, (AnimType)-1, (An |
| src/m85/src/const.cpp | CrateNames | 0x788e54 | A (.rdata ccini < const < drive); M | appended | initialised: {"Money", "Unit", "HealBase", "Cloak", "Explosion", "Napalm" |
| src/m85/src/const.cpp | CrateShares | 0x7bea10 | A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims) | appended | initialised: {50, 20, 1, 3, 5, 5, 20, 1, 1, 10, 10, 10, 1, 3, 1, 1, 1, 1, |
| src/m85/src/const.cpp | LandNames | 0x7be9ac | A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims) | appended | initialised: {"Clear", "Road", "Water", "Rock", "Wall", "Tiberium", "Beac |
| src/m85/src/const.cpp | LayerNames | 0x7be9fc | A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims) | appended | initialised: {"Underground", "Surface", "Ground", "Air", "Top"}; |
| src/m85/src/const.cpp | SpeedNames | 0x7be9dc | A (.data cdfile < const < crc; contiguous with CrateShares); M (CrateShares, CrateAnims) | appended | initialised: {"Foot", "Track", "Wheel", "Hover", "Winged", "Float", "Amph |
| src/m85/src/init.cpp | CampaignListShown | 0xa292cd | N; M | rewrote extern line 1212 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | EndGameGraphicsConvert | 0xa292b8 | N; M | rewrote extern line 244 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | EndGameGraphicsPalette | 0xa292b0 | N; M | rewrote extern line 243 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | EndGameGraphicsShape | 0xa292b4 | N; M | rewrote extern line 245 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | HoveredSideButton | 0xa292c8 | N; M | rewrote extern line 1211 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | IPPoolCount | 0xa292d4 | N; M | rewrote extern line 936 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | LoadingScreenHoldUntil | 0xa292a8 | N; M | appended | zero (.bss), no initialiser |
| src/m85/src/init.cpp | NoExceptionHandler | 0xa292cc | N; M | appended | zero (.bss), no initialiser |
| src/m85/src/init.cpp | PressedSideButton | 0xa292d0 | N; M | rewrote extern line 1213 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | RecordPlayRequest | 0xa292a4 | N; M | rewrote extern line 190 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | SideSound | 0xa28e28 | A (hsv < init: right below init ProfileCPUText); M | rewrote extern line 1209 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | SideSoundTime | 0xa292c0 | N; M | rewrote extern line 1210 | zero (.bss), no initialiser |
| src/m85/src/init.cpp | TrailerMovieIndex | 0xa292d8 | N; M | rewrote extern line 1254 | zero (.bss), no initialiser |
| src/m85/src/mainloop.cpp | ChatTarget | 0xa56804 | A (right above mainloop TeamNumber, below mainopt); M | rewrote extern line 92 | zero (.bss), no initialiser |
| src/m85/src/mainloop.cpp | LastNetFrameTimer | 0xa567f4 | A (right above mainloop TeamNumber, below mainopt); M | rewrote extern line 101 | zero (.bss), no initialiser |
| src/m85/src/mainloop.cpp | ScenarioSaveNameSet | 0xa567f8 | A (right above mainloop TeamNumber, below mainopt); M | rewrote extern line 104 | zero (.bss), no initialiser |
| src/m85/src/mission.cpp | Missions | 0x7b8704 | M; R (13 claims) | appended | initialised: {"Sleep", "Attack", "Move", "QMove", "Retreat", "Guard", "St |
| src/m85/src/mono.cpp | DebugAudioController | 0xa58b0c | N | rewrote extern line 50 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugAudioControllerObject | 0xa58a88 | N | rewrote extern line 51 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugEnabled | 0xa58b20 | N | rewrote extern line 37 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugEventChannel | 0xa58b14 | N | rewrote extern line 53 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugEventCursor | 0xa58b08 | N | rewrote extern line 52 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugInstance | 0xa58b18 | N | rewrote extern line 35 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugPages | 0xa58a58 | N | rewrote extern line 34 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugParentWindow | 0xa58b1c | N | rewrote extern line 36 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugShowPending | 0xa58b21 | N | rewrote extern line 38 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugStreamCount | 0xa58b10 | N | rewrote extern line 54 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugStreams | 0xa58a04 | N | rewrote extern line 55 | zero (.bss), no initialiser |
| src/m85/src/mono.cpp | DebugToggle | 0xa58b04 | N | rewrote extern line 56 | zero (.bss), no initialiser |
| src/m85/src/movie.cpp | MovieAudioSuspended | 0xa58c34 | A (mouse < movie < movies); M | rewrote extern line 36 | zero (.bss), no initialiser |
| src/m85/src/movies.cpp | CurrentVQ | 0xa58cc4 | N; M | appended | zero (.bss), no initialiser |
| src/m85/src/palette.cpp | PaletteExtension | 0x7d55ec | A (.data ovrlight < ownrdraw < palette < particle); M | rewrote extern line 288 | initialised: "PAL"; |
| src/m85/src/radar.cpp | BriefingButtonShape | 0xa9de98 | N | rewrote extern line 167 | zero (.bss), no initialiser |
| src/m85/src/radar.cpp | BriefingButtonShapeName | 0x7d7de8 | A (.data particle < queue < radar < random); M | rewrote extern line 171 | initialised: "DIPLOBTN.SHP"; |
| src/m85/src/radar.cpp | IsBriefingButtonShapeLoaded | 0xa9deb1 | N | rewrote extern line 169 | zero (.bss), no initialiser |
| src/m85/src/radar.cpp | IsOptionsButtonShapeLoaded | 0xa9deb0 | N | rewrote extern line 170 | zero (.bss), no initialiser |
| src/m85/src/radar.cpp | OptionsButtonShape | 0xa9de60 | A (queue < radar, right below radar OptionsButtonRect); R | rewrote extern line 168 | zero (.bss), no initialiser |
| src/m85/src/radar.cpp | OptionsButtonShapeName | 0x7d7dec | A (.data particle < queue < radar < random); M | rewrote extern line 172 | initialised: "OPTBTN.SHP"; |
| src/m85/src/rawfile.cpp | IsReadingAudioFile | 0xa9e184 | A (radsite < rawfile < revent); M | rewrote extern line 62 | zero (.bss), no initialiser |
| src/m85/src/scenario.cpp | InputLockedBeforeHold | 0xa9e9fc | N/A (right above scenario ScenUnusedTimer, below scheme) | rewrote extern line 182 | zero (.bss), no initialiser |
| src/m85/src/scenario.cpp | SavedSpeechVolume | 0x7dba04 | A (.data saveload < scenario < scheme); M | rewrote extern line 194 | initialised: 16384; |
| src/m85/src/session.cpp | SavedGameSpeed | 0x7dcd14 | A (.data session < smudge); M | rewrote extern line 123 | initialised: -1; |
| src/m85/src/sidebar.cpp | PowerBarHeight | 0xaa4878 | N; M | appended | zero (.bss), no initialiser |
| src/m85/src/startup.cpp | AudioAllowed | 0x7de560 | N | appended | initialised: 1; |
| src/m85/src/startup.cpp | MouseShapes | 0xaa4f90 | A (startup dwRegisterTiberianSun < stats); M (MouseShapesAllocated) | rewrote extern line 245 | zero (.bss), no initialiser |
| src/m85/src/startup.cpp | MouseShapesAllocated | 0xaa4f94 | A (startup dwRegisterTiberianSun < stats); M (MouseShapesAllocated) | rewrote extern line 246 | zero (.bss), no initialiser |
| src/m85/src/techno.cpp | ActionLineDash | 0x7e09c0 | A (.data right above techno ActionLines); R | rewrote extern line 7074 | initialised: {true, true, true, true, true, false, false, false, true, tr |
| src/m85/src/techno.cpp | TargetScanDelay | 0xaa7cd4 | A (right above techno TalkBubbleType, below temporal) | rewrote extern line 8769 | zero (.bss), no initialiser |
| src/m85/src/windlg.cpp | g_DialogCount | 0xb0d858 | A (wincomm < windlg < winfix); M | appended | zero (.bss), no initialiser |
| src/m85/src/windlg.cpp | g_Dialogs | 0xb0d630 | A (wincomm < windlg < winfix); M | appended | zero (.bss), no initialiser |
| src/m85/src/windlg.cpp | g_LastResponse | 0xb0d854 | A (wincomm < windlg < winfix); M | appended | zero (.bss), no initialiser |
| src/m85/src/windlg.cpp | g_TopWindow | 0xb0d84c | A (wincomm < windlg < winfix); M | appended | zero (.bss), no initialiser |
| src/m85/src/windlg.cpp | g_TopWindowID | 0xb0d850 | A (wincomm < windlg < winfix); M | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | CLSID_Chat | 0x79a4d0 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1979 | initialised: {0x4dd3baf5, 0x7579, 0x11d1, {0xb1, 0xc6, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | CLSID_Download | 0x79a4e0 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1981 | initialised: {0xbf6ea206, 0x9e55, 0x11d1, {0x9d, 0xc6, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | CLSID_NetUtil | 0x79a4f0 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1980 | initialised: {0xb832b0ab, 0xa7d3, 0x11d1, {0x97, 0xc3, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | GameID | 0xb0fcd0 | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | GameProduct | 0xb1004c | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | GameStartTime | 0xb0fb10 | N | rewrote extern line 12023 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | IID_IChat | 0x79a430 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1982 | initialised: {0x4dd3baf4, 0x7579, 0x11d1, {0xb1, 0xc6, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | IID_IChatEvent | 0x79a440 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1983 | initialised: {0x4dd3baf6, 0x7579, 0x11d1, {0xb1, 0xc6, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | IID_IDownload | 0x79a450 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1986 | initialised: {0x0bf5fceb, 0x9f03, 0x11d1, {0x9d, 0xc7, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | IID_IDownloadEvent | 0x79a460 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1987 | initialised: {0x6869e99d, 0x9fb4, 0x11d1, {0x9d, 0xc8, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | IID_INetUtil | 0x79a470 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1984 | initialised: {0xb832b0aa, 0xa7d3, 0x11d1, {0x97, 0xc3, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | IID_INetUtilEvent | 0x79a480 | A (.rdata: wolstart ONE_RAD < GUIDs < wonline _entries: the MIDL wolapi_i.c GUIDs of the wonline module); M (wolapi_i.c) | rewrote extern line 1985 | initialised: {0xb832b0ac, 0xa7d3, 0x11d1, {0x97, 0xc3, 0x00, 0x60, 0x97,  |
| src/m85/src/wonline.cpp | PlayerNickname | 0xb0fbb0 | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | PlayerPings | 0xb0fc0c | N | rewrote extern line 3425 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | Squad1Names | 0xb0fcf4 | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | Squad2Names | 0xb0e8c8 | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | WDTUnknownB100A4 | 0xb100a4 | N | rewrote extern line 6025 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | WDT_TERRITORY_LOBBY_INDEXES | 0xb0dfb8 | A (wolstart < wonline: below wonline g_WDT_GDIWinEmphasisSounds); M | rewrote extern line 135 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | WestwoodOnline_Tournament | 0xb0fcc0 | N | rewrote extern line 4012 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | WestwoodOnline_UserName | 0xb0fcdc | N | rewrote extern line 12022 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | _Module | 0xb0e7e8 | N | rewrote extern line 49 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_AgeCheckResult | 0xb100d4 | N | rewrote extern line 4016 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_AllowFind | 0xb0fcec | N | rewrote extern line 88 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_AllowPage | 0xb0e7c0 | N | rewrote extern line 87 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BirthCheck | 0xb0e7b8 | N | rewrote extern line 6042 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BirthDay | 0xb0e3a0 | N | rewrote extern line 6039 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BirthMonth | 0xb0e304 | N | rewrote extern line 6037 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BirthYear | 0xb0fbac | N | rewrote extern line 6041 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BuddyColumn_7E6B78 | 0x7e6b78 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 8501 | initialised: 227; |
| src/m85/src/wonline.cpp | g_BuddyColumn_7E6B7C | 0x7e6b7c | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 8502 | initialised: 240; |
| src/m85/src/wonline.cpp | g_BuddyFindTime | 0xb0fccc | N | rewrote extern line 5262 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_BuddyRefreshTime | 0xb0fbc8 | N | rewrote extern line 5357 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Accept | 0xb0ec98 | N | rewrote extern line 199 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_ChanName | 0xb0efac | N | rewrote extern line 149 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Chanop | 0xb0dfec | N | rewrote extern line 196 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Disconnects | 0xb0ee7c | N | rewrote extern line 9139 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GameIcon | 0xb0fbd0 | N | rewrote extern line 151 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GameName | 0xb0fd7c | N | rewrote extern line 150 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GameObserver | 0xb0ee80 | N | rewrote extern line 153 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GamePing | 0xb0e3bc | N | rewrote extern line 200 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GamePingTime | 0xb0e7c8 | N | rewrote extern line 154 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_GamePrivate | 0xb0fbcc | N | rewrote extern line 152 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Gameinfo | 0xb10048 | N | rewrote extern line 197 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_House | 0xb0e7e0 | N | rewrote extern line 198 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Losses | 0xb0e39c | N | rewrote extern line 9138 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Name | 0xb0e5c0 | N | rewrote extern line 9135 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Points | 0xb0eca0 | N | rewrote extern line 9136 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Rank | 0xb0e7c4 | N | rewrote extern line 195 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Rung | 0xb0fcd8 | N | rewrote extern line 9134 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Username | 0xb0fcf0 | N | rewrote extern line 194 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_Col_Wins | 0xb0ffc4 | N | rewrote extern line 9137 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_CurrentChannel | 0xb0eea0 | N | rewrote extern line 86 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_CurrentServerIndex | 0xb0e7d8 | N | rewrote extern line 124 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameIconsLoaded | 0xb1015c | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 4693 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameSKU | 0x7e6ba0 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 120 | initialised: 8448; |
| src/m85/src/wonline.cpp | g_GameServer | 0xb0e608 | N | rewrote extern line 122 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameServerHost | 0xb0fc2c | N | rewrote extern line 10937 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameServerHost2 | 0xb0ffc8 | N | rewrote extern line 10939 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameServerPort | 0xb0e71c | N | rewrote extern line 10938 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_GameServerPort2 | 0xb0e704 | N | rewrote extern line 10940 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_InstalledLadderSKU | 0xb0fcc4 | N | rewrote extern line 118 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LadderAddress | 0xb0e738 | N | rewrote extern line 2445 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LadderPort | 0xb0fd80 | N | rewrote extern line 2446 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LadderPos | 0xb0f1c0 | N | rewrote extern line 144 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LangFilter | 0xb0fcbc | N | rewrote extern line 89 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LastChannelLocaleRequestTime | 0xb0e714 | N | rewrote extern line 99 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LastErrorMessage | 0xb0fdb0 | N | rewrote extern line 78 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LastGameRow_7E6BAC | 0x7e6bac | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 10328 | initialised: -1; |
| src/m85/src/wonline.cpp | g_LastIgnoredNetStatus | 0xb100c8 | N | rewrote extern line 4567 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LastJoinRow_7E6BA8 | 0x7e6ba8 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 10327 | initialised: -1; |
| src/m85/src/wonline.cpp | g_LastWDTUserTeamRequestTime | 0xb0e718 | N | rewrote extern line 98 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_ListIconHeight | 0x7e6b6c | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 4694 | initialised: 14; |
| src/m85/src/wonline.cpp | g_Lobbies | 0xb0e5d4 | N | rewrote extern line 134 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LobbyMusic | 0xb0eca8 | N | rewrote extern line 90 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LobbyNumber | 0xb100b4 | N | rewrote extern line 2882 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_LoginControlsUpdating | 0xb1013c | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 6931 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_MatchStartOptions | 0xb0dffc | N | rewrote extern line 5945 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_MatchStartTime | 0xb0fd78 | N | rewrote extern line 84 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_MatchState | 0xb0e308 | N | rewrote extern line 81 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_MatchTimeout | 0xb10050 | N | rewrote extern line 82 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewAllowFind | 0xb0e9d8 | N | rewrote extern line 6055 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewAllowPage | 0xb0e7e4 | N | rewrote extern line 6054 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewLobbyMusic | 0xb0ecac | N | rewrote extern line 6057 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewNickCheck | 0xb0efb0 | N | rewrote extern line 6049 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewNickTabCount | 0xb1012c | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 6050 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NewShowAllChannels | 0xb0fb1c | N | rewrote extern line 6058 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_NextWDTStatePollTime | 0xb0e7dc | N | rewrote extern line 100 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_OnConnectionResult | 0xb100d8 | N | rewrote extern line 2634 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_OnNewNickResult | 0xb100d0 | N | rewrote extern line 4607 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_OptionsData | 0xb10134 | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 6053 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_OwnSquadName | 0xb0fd84 | N | rewrote extern line 142 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_OwnerUser | 0xb0fb30 | N | rewrote extern line 3461 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_PendingChannel | 0xb0e4a0 | N | rewrote extern line 121 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_PingsReceived | 0xb0ffc0 | N | rewrote extern line 4020 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_PingsSent | 0xb0fb08 | N | rewrote extern line 4019 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_PlaintextPassword | 0x7e6ba4 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 2447 | initialised: true; |
| src/m85/src/wonline.cpp | g_ReceivingHostPreview | 0xb100fc | N | rewrote extern line 3883 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_RememberLogin | 0xb1011c | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 2712 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_SelectedLadderSKU | 0xb0dfd4 | A (wolstart < wonline: below wonline g_WDT_GDIWinEmphasisSounds); M | rewrote extern line 119 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_ServerPingsReceived | 0xb0dfd8 | A (wolstart < wonline: below wonline g_WDT_GDIWinEmphasisSounds); M | rewrote extern line 4021 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_ServerType | 0x7e6b68 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 131 | initialised: -1; |
| src/m85/src/wonline.cpp | g_ShowAllChannels | 0xb0fb0c | N | rewrote extern line 91 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_ShowMOTD | 0x7e6b64 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 127 | initialised: true; |
| src/m85/src/wonline.cpp | g_SliderMax_7E6B74 | 0x7e6b74 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 248 | initialised: 210; |
| src/m85/src/wonline.cpp | g_SliderMax_7E6B84 | 0x7e6b84 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 250 | initialised: 416; |
| src/m85/src/wonline.cpp | g_SliderMin_7E6B70 | 0x7e6b70 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 247 | initialised: 4; |
| src/m85/src/wonline.cpp | g_SliderMin_7E6B80 | 0x7e6b80 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 249 | initialised: 257; |
| src/m85/src/wonline.cpp | g_SuspendChatPump | 0xb100ac | N | appended | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_TargetServerIndex | 0xb0fcc8 | N | rewrote extern line 125 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_TerritoryName | 0xb0e600 | N | rewrote extern line 2883 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WDTGameSKU | 0xb0e0fc | N | rewrote extern line 12024 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WDTHost | 0xb0e40c | N | rewrote extern line 2366 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WDTPort | 0xb0ee9c | N | rewrote extern line 2367 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WDTServer | 0xb0ed60 | N | rewrote extern line 123 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WDTSoundsInited | 0xb100f0 | N | rewrote extern line 7801 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WOLInitialized | 0xb10128 | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 2280 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_WaitDialogDelay | 0x7e6bb4 | A (.data: wdtmap < wonline < its ATL GUID_ATLVer30 static); M | rewrote extern line 3360 | initialised: 3000; |
| src/m85/src/wonline.cpp | g_WaitEventHandles | 0xb0df70 | A (wolstart < wonline: below wonline g_WDT_GDIWinEmphasisSounds); M | rewrote extern line 76 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_pChatSink | 0xb0fbf4 | N | rewrote extern line 1970 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_pDownloadSink | 0xb0e710 | N | rewrote extern line 1972 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | g_pNetUtilSink | 0xb0dfd0 | A (wolstart < wonline: below wonline g_WDT_GDIWinEmphasisSounds); M | rewrote extern line 1971 | zero (.bss), no initialiser |
| src/m85/src/wonline.cpp | prev_stat | 0xb10160 | N+A (wonline bss below, its ATL _pModule static above); M | rewrote extern line 10881 | zero (.bss), no initialiser |
| src/m85/src/wspipx.cpp | IsMalformedIPXPacketReported | 0xb102bc | A (WorldDom < wsp* < wwmouse); M | appended | zero (.bss), no initialiser |
| src/m85/src/wsproto.cpp | IsPacketLossReported | 0xb10334 | A (WorldDom < wsp* < wwmouse); M | appended | zero (.bss), no initialiser |
| src/m85/src/wsproto.cpp | PacketLossPercent | 0xb10338 | A (WorldDom < wsp* < wwmouse); M | appended | zero (.bss), no initialiser |
| src/m85/src/wspudp.cpp | IsMalformedPacketReported | 0xb103b4 | A (WorldDom < wsp* < wwmouse); M | appended | zero (.bss), no initialiser |
| src/ra2/Conquer.CPP | LastPumpTime | 0x839140 | A (cdfile < conquer < const); R | rewrote extern line 247 | zero (.bss), no initialiser |
| src/ra2/NullDlg.CPP | DialSettings | 0xa5a92c | A (netshare < NullDlg < NullMgr); M | rewrote extern line 284 | zero (.bss), no initialiser |
| src/ra2/NullDlg.CPP | DialString | 0xa5a8e0 | A (netshare < NullDlg < NullMgr); M | rewrote extern line 283 | zero (.bss), no initialiser |
| src/ra2/PIXELFX.CPP | PixelFXTypes | 0x7d5958 | M; R | rewrote extern line 24 | initialised: {{158, 158, 224, 40, 40, 80, 5, 4095, 12, 3}, {255, 255, 240 |
| src/ra2/unnamed/TU_68FB10.cpp | ScoreAudio | 0xaa51a8 | A (stats < stlscore (TU_68FB10 code 0x28faf0 directly after stats) < swizzle); R; M (stlscore.cpp ScoreAudio) | rewrote extern line 140 | zero (.bss), no initialiser |
| src/ra2/unnamed/TU_68FB10.cpp | ScoreAudioInitialized | 0xaa51dc | A (stats < stlscore (TU_68FB10 code 0x28faf0 directly after stats) < swizzle); R; M (stlscore.cpp ScoreAudio) | rewrote extern line 141 | zero (.bss), no initialiser |

## Remaining in src/ra2/LinkGlobals.cpp (with the reason)

| entity | retail | reason |
|---|---|---|
| Keys | 0x785a70 | owner module has no TU in the tree (meastes internet.cpp / _pk.cpp / stlscore-like); a new TU only for one global was not created |
| SourceName | 0x785b50 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Theaters | 0x785b68 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| LoadScreenWidths | 0x798bfc | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Base_Screen_Width | 0x798c00 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| WideScreenThreshold | 0x798c04 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| LoadScreenHeights | 0x798c08 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Base_Screen_Height | 0x798c0c | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| SidebarWidth | 0x798c14 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| TabBarHeight | 0x798c18 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| HicolorFlag | 0x7b8f98 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Dialog_Back_Name | 0x7d2e84 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Listed_Kind_Art_Name | 0x7d2ea4 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| DebugTime | 0x7d64a0 | owner = m85 queue.cpp (A: .data particle < queue < radar; M queue.cpp); queue.cpp is agent pcr1's file now (Print_CRCs): move after pcr1 |
| UDPListenPort | 0x7df968 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| AlternateSendPort | 0x7df96c | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| AlternateListenPort | 0x7df970 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| LoopbackPort | 0x7df974 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| FlagImageNames | 0x7e1f28 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| sin_tab | 0x7ea104 | math tables: retail places them between detproc.asm and smartdeform_.asm (an asm data module, gibbo fastmathtab.asm form); no such TU in the tree yet; the C literal floats are the exact retail values (datacheck), no proven source form beyond that |
| asin_tab | 0x7f4114 | math tables: retail places them between detproc.asm and smartdeform_.asm (an asm data module, gibbo fastmathtab.asm form); no such TU in the tree yet; the C literal floats are the exact retail values (datacheck), no proven source form beyond that |
| tan_tab | 0x7f8124 | math tables: retail places them between detproc.asm and smartdeform_.asm (an asm data module, gibbo fastmathtab.asm form); no such TU in the tree yet; the C literal floats are the exact retail values (datacheck), no proven source form beyond that |
| atan_tab | 0x7fc134 | math tables: retail places them between detproc.asm and smartdeform_.asm (an asm data module, gibbo fastmathtab.asm form); no such TU in the tree yet; the C literal floats are the exact retail values (datacheck), no proven source form beyond that |
| sqrt_tab | 0x80013c | math tables: retail places them between detproc.asm and smartdeform_.asm (an asm data module, gibbo fastmathtab.asm form); no such TU in the tree yet; the C literal floats are the exact retail values (datacheck), no proven source form beyond that |
| NullWString | 0x82208c | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| NullString | 0x8248a4 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Ground | 0x8391d0 | owner proven (wonline.cpp N / const.cpp A+M) and the move compiles with every claim exact, but it costs imgcheck exactness (g_UserInfo: the bound of the wonline loops g_UserInfo+0x960 then reaches other neighbours: Handle_User_Leave / OnChannelJoin / OnUserList exact -> proven equivalent; Ground / CrateData / CrateWater: const.cpp _$E32 exact -> equivalent_header_constant); held for the end-phase layout pass (measured: exact 17,734 with, 17,738 without) |
| CrateData | 0x8393b0 | owner proven (wonline.cpp N / const.cpp A+M) and the move compiles with every claim exact, but it costs imgcheck exactness (g_UserInfo: the bound of the wonline loops g_UserInfo+0x960 then reaches other neighbours: Handle_User_Leave / OnChannelJoin / OnUserList exact -> proven equivalent; Ground / CrateData / CrateWater: const.cpp _$E32 exact -> equivalent_header_constant); held for the end-phase layout pass (measured: exact 17,734 with, 17,738 without) |
| CrateWater | 0x839448 | owner proven (wonline.cpp N / const.cpp A+M) and the move compiles with every claim exact, but it costs imgcheck exactness (g_UserInfo: the bound of the wonline loops g_UserInfo+0x960 then reaches other neighbours: Handle_User_Leave / OnChannelJoin / OnUserList exact -> proven equivalent; Ground / CrateData / CrateWater: const.cpp _$E32 exact -> equivalent_header_constant); held for the end-phase layout pass (measured: exact 17,734 with, 17,738 without) |
| GameStatisticsPacketSent | 0xa29408 | owner module has no TU in the tree (meastes internet.cpp / _pk.cpp / stlscore-like); a new TU only for one global was not created |
| MessageLoopCount | 0xa39ed8 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Flag_A5A8BE | 0xa5a8be | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| White_Color | 0xa5aeec | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Glow_Color | 0xa5af30 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Text_Color | 0xa5af44 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Brown_Color | 0xa5b230 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Frame_Color | 0xa5b340 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Visible_Free_Buttons | 0xa5b344 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Disabled_Text_Color | 0xa5b348 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Edit_Buffer | 0xa5b470 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Border_Width | 0xa5dc80 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Fill_Color | 0xa5dc98 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Olive_Color | 0xa5dc9c | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Tab_Text_Color | 0xa5dca8 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Default_Frame_Color | 0xa5dcac | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Grey_Color | 0xa5dcb0 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Visible_Default_Buttons | 0xa5df08 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Dim_Alpha | 0xa5df0c | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Current_Dialog | 0xa5df20 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Dark_Brown_Color | 0xa5df28 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Surface_Count | 0xa5df2c | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| OwnerDraw | 0xa5df40 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Classes_Registered | 0xa5df44 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| OwnerDraw | 0xa5df4c | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| OwnerDraw | 0xa5df50 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| Mouse_Release_Depth | 0xa5df64 | owner = m85 ownrdraw.cpp (A: between ovrlight and parasite, inside ownrdraw's bound statics); ownrdraw.cpp is held by an external job (brief): move when it is released |
| TheSchemeLibrary | 0xa5df68 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| UnlockInputFrame | 0xaa0c7c | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| Global_AA5038 | 0xaa5038 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| _kickmessage | 0xb10840 | owner not proven: the bound neighbours lie in different modules and no community tree / claim names one |
| IID_IDirectDraw4 | 0x79c568 | DirectX 6 SDK GUID (not in the VC6 DXGUID.LIB): library data, link-only by nature |
| g_UserInfo | 0xb0f1c8 | owner proven (wonline.cpp N / const.cpp A+M) and the move compiles with every claim exact, but it costs imgcheck exactness (g_UserInfo: the bound of the wonline loops g_UserInfo+0x960 then reaches other neighbours: Handle_User_Leave / OnChannelJoin / OnUserList exact -> proven equivalent; Ground / CrateData / CrateWater: const.cpp _$E32 exact -> equivalent_header_constant); held for the end-phase layout pass (measured: exact 17,734 with, 17,738 without) |

## src/ra2/LinkExtras.cpp

- REMOVED (no object of the canonical link references them any more; scanned all 545 objects): CoopScoreFlag, OptionsString, ObserverMode,
  LobbyDialogFlag, g_MaxPlayers, ProbeDelay, RouterType, ManglerCount, ManglerPorts, ManglerIndex, ObserverHouse.
- KEPT, provably link-only: GameControlsShown (read only by unclaimed m85 gamedlg.cpp code), g_WDTServerPort / GameHostName / g_WDTServerHost
  (read only by the near-equal stats.cpp Send_Statistics_Packet, which the brief keeps untouched), GenericNode / GenericList destructors
  (link closure of unclaimed ra2 stub ??_G copies and of the m85 ??_G references; GAME.EXE has them only inlined).
