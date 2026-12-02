# dat1 proposals (2026-12-02)

1. **ownrdraw.cpp data (28 globals)**: when the external Init_Control_Animation job releases ownrdraw.cpp, run
   `python -I dat1/tools/mover.py <tree> <LinkGlobals defs dump> <plan> --only=<names>` with an ownermap entry for them (evidence N /
   A in ENTITIES.md: all between ovrlight and parasite, inside ownrdraw's bound statics), then gate ownrdraw + link.
2. **DebugTime -> queue.cpp** after agent pcr1 (A + meastes queue.cpp). One extern-line rewrite or one appended line.
3. **Math tables (sin / asin / tan / atan / sqrt)**: GAME.EXE places them in an asm data module between detproc.asm and
   smartdeform_.asm. Decide whether to add a `fastmathtab`-style data module (gibbo101 has one) or keep the exact C literals; the values
   are already verified (datacheck exact).
4. **Layout-held moves (g_UserInfo, Ground, CrateData, CrateWater)**: ready and claim-exact; apply them in the end-phase layout pass
   together with a neighbour-order fix (they cost imgcheck exact 4, all proven equivalent).
5. **Weak owners (22)**: Keys / SourceName / Theaters (.rdata start, meastes `_pk.cpp` for Keys), LoadScreen* / SidebarWidth /
   TabBarHeight (.rdata trigtype..unit), UDP ports (startup..subtitle2), GameStatisticsPacketSent (meastes internet.h; no internet.cpp
   TU here), NullString / NullWString, MessageLoopCount, UnlockInputFrame, Flag_A5A8BE, TheSchemeLibrary, Global_AA5038,
   _kickmessage, HicolorFlag, FlagImageNames: needs code-range evidence (which claimed functions of the gap module read them) or a
   new module TU; a one-global TU only for placement is not worth it.
6. **no_retail_address**: remove LinkExtras ~GenericNode / ~GenericList by making the m85 listnode.h destructors inline (pick-any
   COMDAT, like retail which only inlines them) - gate all 22 referencing m85 TUs and the 7 ra2 stubs; WDTSel `??_G rc_ptr<Territory>`
   by the W26 closure. Get_Control_Tip_Text with ownrdraw.
7. **Tooling**: fold dat1/tools/owners.py (owner by bound neighbours) and verify.py (owner object defines the expected decoration) into
   W/tools as a `level2_dataowner.py`; regenerate checks for "same name, different decoration" data twins (lesson 4) in the datatwin audit.
