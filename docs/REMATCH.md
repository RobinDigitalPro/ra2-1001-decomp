# REMATCH list (quality audit, 2026-11-23)

The user decided "do 1, 2, 3 in order" (stocktake STOCKTAKE_20261123.md): step 1 is this quality audit.

Claims stay while their functions are listed here; an entry is closed when a natural form is found (or the construct is shown to be original).

## How it was made

- `W/tools/level2_forcing_audit.py` scanned all 673 claimed C++ TUs.
  - Compiler warnings: CL -Zs -W4 with the real defines and include paths, for unused locals, unreferenced initialised locals and constant conditions.
  - Source patterns: if/while(0), member-pointer locals, Ghidra names, numbered temporaries, volatile locals, inline asm, bare blocks, empty blocks, the same statement before and after an else, single-use INFERRED helpers.
  - Output: audit_2026-11-23T2004Z.json; summary in FORCING_AUDIT_2026-11-23T2004Z.md.
- `W/tools/level2_forcing_review.py` then splits the findings:
  - *upstream*: the identical line is in the mischa85 1.006 source;
  - *ours*: our own edits;
  - *claimed*: inside a claimed function.
  - Output: rematch_2026-11-23T2004Z.json.
- `W/tools/level2_label_audit.py` lists addresses known under two names. Output: labels_2026-11-23T2003Z.json.

## Totals

| Origin | Claimed | Strong | Weak |
|---|---|---:|---:|
| ours | yes | 27 | 26 |
| ours | no | 30 | 1 |
| upstream | yes | 173 | 237 |
| upstream | no | 82 | 49 |

- The *upstream* findings are forms of the mischa85 1.006 decompilation that matched 1.001 unchanged; mostly C4127 constant conditions and C4189 initialised-but-unused locals. They are not ours to change now; they go to the rework phase.
- *ours, not claimed* is unfinished near-miss work.

## Ours, inside claimed functions: verdicts

1. **wonline.cpp: 11 dialog procs with `do SetWindowLong(window, 8, ...); while (0);`.**
   - CLOSED 2026-11-23: replaced by one INFERRED macro `Set_Dialog_Init_Param` (the do/while(0) shape is a macro expansion; DWL_USER instead of 8).
   - The preprocessor gives identical code: integrator w320, wonline 359/359.
2. **Same statement in both arms (6), to review:**
   - tactical.cpp Tactical::Pixel_To_Cell (2085, the bridge height adjust);
   - tactical.cpp Tactical::Flag_Cell (3690, Coord_To_Pixel);
   - techno.cpp TechnoClass::Get_Z_Adjust (7014, `ramp = true`);
   - ToolTip.cpp ToolTipManager::Update (681, Clear_Info);
   - TU_42EFA0.cpp Benchmark::End (99, `Average += value`);
   - TU_5A4120.cpp XMP_Signed_Mult_Int (748).

   Some may be original (a duplicated call in both arms is normal C). Each needs a look at the disassembly: if the original has two separate copies, the form is faithful.
3. **Inline asm in C++ (8 sites), to confirm as original:**
   - MPSiegeTeam.cpp Read_Time_Stamp / Get_RDTSC_CPU_Speed (RDTSC, which VC6 cannot emit from C);
   - BLIT_INSTANCES.cpp BlitForward (3 blocks);
   - Conquer.CPP Main_Game;
   - cell.cpp CellClass::Draw_Shroud_Or_Fog_Shape.

   An instruction VC6 cannot generate from C is evidence that the original had inline asm. Record that evidence per site; this is not the matched-asm fallback.
4. **Scope blocks (weak, 11):**
   - 7 are the remains of a removed 1.006 condition (`{ // level-2 1.001: no ... check`). They are faithful to 1.001 when the braces are needed for the frame; otherwise drop the braces.
   - unit.cpp:1119 Visceroid_AI says "own scope gives the 1.001 frame": a scope used for frame layout is legitimate C, but check whether a natural local placement gives the same frame.
   - MapSel.CPP:252 and Skirmish.cpp:462/466 (bare scopes) are to review.
5. **False positives:**
   - motlib.cpp Debug_Window_Current_Page / Debug_Window_Get_Page are real functions at their own addresses, not steering helpers;
   - the t0/t1/t2 names in MPSiegeTeam.cpp and the XMP code are normal timer and bignum names.

## Label audit

- **One rva claimed twice:** 0x169ed0, the ZeroRect initializer.
  - Claimed as TU_569D00 `_$E41` (the last of 14 initialisers there) and as TU_569EF0 `_$E2` (the first of 13).
  - Both bodies are identical, so both pass level2_check. Only one object can own the address; the link check (P9) decides by object order. Then remove the wrong one (rule 8).
- **Four symbols whose symbol-map address differs from their claimed address:**
  - `??RRandomClass@@QAEHHH@Z` (map 0x62fe40, claim 0x22fcc0);
  - `??1BufferClass@@QAE@XZ` (map 0x438290, claim 0x38360);
  - `??B` / `??R` of `CDTimerClass<FrameTimerClass>`: map and claims are swapped, 0x453b30 versus 0x4a4a30.

  Either two copies of the same inline exist (per-module COMDAT copies, legitimate), or one label is wrong. Tiny bodies such as `return x` match anywhere, so the link check decides.
- **850 claims whose address the symbol map also knows under another name:**
  - 541 differ in the function name only, 119 in the class only, 190 in both;
  - 129 involve provisional names (Func_XXXXXX, Object_XXXXXX).
  - Most are the two naming trees (src/ra2 provisional names against m85 names). No byte effect; naming unification is rework-phase work.
  - Concrete case: 0x524560 `IPXManagerClass::Send_Global_Message` (ipxmgr.cpp) is called in Init.CPP as `ConnectionManagerClass::Send_Private_Message`.

## Accepted kind-1 matches (STEERING label, AGENTS.md rule 9)

- scenario.cpp `ScenarioClass::ScenarioClass(NoInitClass const &)` 0x252810 (batch 38). The INFERRED one-line wrapper `Lookup_Scenario_String` is used at 1 of 10 identical LoadString sites. Integrated 2026-11-23 (scenario 68/68).
- techno.cpp `TechnoClass::Rock` 0x2cb4b0 (batch 37 form; batch 39 found no cleaner form, best 7 bytes): two copies each of the cosine and sine values. Integrated (techno 252/252).
- bomb.cpp `BombListClass::Update` 0x360b0 (batch 37 form; batch 39 got worse): a member-pointer local keeps Point3D::Length out of line. Integrated (bomb 26/26).
- map.cpp `MapClass::Register_Zone_Connection_Entries` 0x161950 (batch 36): the same assignment `tile = cell1ptr->ITType;` in both arms. Integrated (map 286/286).
- queue.cpp Print_CRCs 0x221b90, sidebar.cpp SelectClass::Action 0x2761a0, startup.cpp WinMain 0x283970 (batch 43v, victims of the building.h Do_MISSION_CAPTURE override line): snapshot locals, a declaration order comment with a direct Build_Rate call, and an INFERRED Intro_Section() helper. Integrated 2026-11-24.
- super.cpp SuperClass::Place 0x292ef0 (2026-11-26, job f7dcf95d): kind-1 STEERING one-line inline wrapper Adjacent_Coordinate for Cell addition (chrono cell), plus named const locals for the Create_Bullet arguments and a TVelocity2D reference instead of a cast. Rework: inline the wrapper if it still matches.
- particle.cpp ParticleClass::Spark_Behavior_AI 0x201120 (2026-11-26, deep s1 job 94e31c4d): kind-1 STEERING: file-local helper Spark_Ballistic_Step with a caller-owned 'blocked' result, the bridge-crossing test order swapped, the obstruction result kept through both building checks. Rework: simplify if it still matches.
- missile.cpp Projectile_Motion 0x190670 (2026-11-26, deep p1 job 679c51bc): kind-1 STEERING in an anonymous namespace: MotionVector (homing velocity snapshot from planar base + height), MotionMagnitude (own magnitude expansion for the speed return), named turn differences at the yaw and low-altitude pitch sites; all four hunks necessary (16 subsets tested).
- building.cpp BuildingClass::Exit_Object 0x402b0 (2026-11-28, agent exit1; 1291 -> 10 bytes, NEAR_EQUAL, not a claim yet): kind-1 STEERING labels: refinery `exitcell = Center_Coord().As_Cell() + AdjacentCell[FACING_SW]` (direct sum, store to slot 0x18), vehicle-arm `Coord const & exitcellcoord` (keeps $S/$E static names in Find_Unit_Repair_Facility and Draw_Radial_Indicator), clone `nav` local, shipyard facing. Two obsolete labels removed. Rework: re-test once the 10-byte `add ecx,edx`/`add edx,ecx` residue is closed.
- bullet.cpp BulletClass::AI 0x5f380 (2026-11-28, agent bullet1; 4760 -> 1939 bytes, NEAR_EQUAL, not a claim): kind-1 STEERING: Ballistic_Move's speed limit `if (max_velocity > 0.0 && velocity.Speed() > max_velocity) velocity *= max_velocity / velocity.Speed();`, unused by bullets (0.0) but real code (ruled kind 1, not kind 2), which sends operator+= and Coord(int,int,int) out of line as in 1.001; `double z = previous.Z;` standing in for a (planar, z) velocity constructor. Rework: replace the second with the constructor once headers are final.
- Multiplayer.cpp MultiplayerGameMode::Fill_Game_Mode_Combo 0x1b3bc0 and Fill_Game_Mode_List 0x1b3cf0 (2026-11-28, agent own1): kind-1 STEERING file-local one-line accessors Game_Mode_Name and Game_Mode_ID (gibbo YR twin form) that, with the restored placement-new VectorClass constructor, keep both Game_Modes() constructor calls out of line as in 1.001. Rework: inline the accessors once the shared VECTOR.H replaces the TU-local copy, if it still matches.
- dropship.cpp Dropship_Screen 0xa68a0 (2026-11-28, agent drop1; 4026 -> 5 bytes, NEAR_EQUAL, not a claim): kind-1 STEERING six named locals with real uses (house, cost, slot_count, candidate_count, candidate_index, cameo_index) before the first CrossDissolveEffect. FRAGILE / COUNT-SENSITIVE: they fix one instruction length at +0x16ec by local count; any change before that point can undo them (re-gauge with drop1/linegauge.py). Rework: re-test after the unsigned VectorClass index header check (C-item).
- ra2 UICmnds.cpp Type_Select_Command 0x2ec1b0 (2026-11-28, agent own3): kind-1 STEERING `TechnoFilterFunc test = Is_Own_Active;` local function pointer keeps the test a call inside the inlined collectors (replaces the former `#pragma auto_inline(off)`, byte-identical). Rework: once the ra2/m85 uicmnds ownership is merged, re-test the plain call.
- techno.cpp TechnoClass::Fire_At 0x2bfe50 (2026-11-28, agent fire1, MATCHED): kind-1 STEERING file-local `Fire_Flak_Length` with explicit parentheses `(Y*Y + Z*Z) + X*X` (1.001 sum order), and a dead first `velocity.Z = 0.0` store that sets VC6's first-field-reference order for the inlined Speed() sums. Three older Fire_At STEERING sites removed. Rework: re-test `vec.Length()` and plain zero stores if headers change.
- UPDATE 2026-11-28 (agent hdr1): Dropship_Screen's six fragile count locals are REMOVED; the TU now defines RA2_VECTOR_UNSIGNED_INDEX (kind-1 STEERING per-TU header form, gate in src/m85/include/vector.h, default unchanged), 5 -> 2 bytes. wdtmap.cpp defines it too (WDT_Write_Map_Ini bytes exact, bindings open).
- voxel.cpp Init_Voxel_Matrices 0x30cc20 (2026-11-28, agent gib4): kind-1 STEERING per-TU header switch RA2_IMPLICIT_MATRIX_ASSIGN (matrix3d.h, vector4.h: implicit copy assignment as in gibbo's matrix3d.h). Rework: decide one header form once all TUs are final.
- walk.cpp WalkLocomotionClass::Movement_AI 0x312de0 (2026-11-28, agent mst2, MATCHED, meastes 8ec3839 body): kind-1 STEERING file-local `static inline Tube_Exit/Tube_Count` for meastes' TubeClass::Get_Exit()/Get_Count() (tube.h unchanged); the old Movement_AI steering and Walk_Adjacent are removed. Rework: move the accessors into tube.h once headers are final.
- ddist.h DistributionObject::Get_Object/Get_Weight (2026-11-28, agent mst2): kind-1 STEERING accessors read by Sample (meastes "flagged variation form"); FootClass::Search_For_Tiberium_Weighted 0xcb740 MATCHED.
- sidebar.cpp SidebarClass::StripClass::Draw_It 0x274f90 (2026-11-28, agent gib5, MATCHED): kind-1 STEERING three named print styles and `bool onhold` (real named values; exactly +7 local-count units: FRAGILE / COUNT-SENSITIVE), plus the per-TU dsurface.h switch RA2_HICOLOR_RGB_VIA_INTS. Re-gauge after any change before the strip loop.
- queue.cpp Extract_Compressed_Events 0x21fa40 (2026-11-28, agent own7; 595 -> 6, NEAR_EQUAL): meastes 8ec3839 body; kind-1 STEERING `char *packet` view and `size_of(EventClass, Type)` keep Print_CRCs 0x221b90 exact at its one declaration count: COUNT-FRAGILE; SavedUnitCounts flattened to [8 * 8] (same layout). Rework: restore the 2-D array once Print_CRCs is matched by other means.
- GDlgSupp.cpp Fill_Color_List 0xd18c0 (2026-11-28, agent own11, MATCHED): kind-1 STEERING named `name` local for PlayerColors[color].Abbrev read once before the add (register weight of the walk pointer).
- ldprgmgr.cpp LoadProgressManager::Draw 0x133e50 (2026-11-28, agent ldp2; 1671 -> 1238, NEAR_EQUAL): kind-1 STEERING `BitFont * font = BitFont::Instance;` first in Draw_Area_Text (1.001 keeps the font pointer across the out-of-line RGB call).
- isotype.cpp IsometricTileTypeClass::Draw_Tile 0x12a490 (2026-11-28, agent tile2; 3483 -> 3422, NEAR_EQUAL): whole-loop recombination of P and meastes 1.006 text (audited same meaning); four older STEERING lines removed (table build, two extra-loop `pixel` locals, row-end order); P's lines 738/740 kept with their labels.
- queue.cpp SyncState::SyncState 0x21ad30 / ~SyncState 0x21ad80 (2026-11-28, agent gp2, MATCHED): kind-1 STEERING `()` instead of `(void)` on the four ctor/dtor spellings (count units for Print_CRCs 0x221b90); out-of-class definitions. COUNT-FRAGILE (Print_CRCs window d in {0,12,38} mod 64; gauge gp2/pcg.py).
- UPDATE 2026-11-28 (agent gp3): BulletClass::AI's `double z = previous.Z;` STEERING block is REPLACED by `TVelocity3D<double> position(previous, previous.Z);` with gibbo's (planar, z) constructor behind the per-TU switch RA2_VELOCITY_PLANAR (velocity.h; defined only in bullet.cpp; kind-1 per-TU header form, L62). Same bytes.
- queue.cpp Spread_Units_Around_Cell 0x220ac0 (2026-11-28, agent gp4, MATCHED): kind-1 STEERING `ObjectClass *closest = NULL;` declared and cleared at function scope before the first loop (dead store, no code; split history makes 0x220d4f reload start before closest as in 1.001).
- mapgen.cpp MapRegionClass::Split_Region 0x16bd10 (2026-11-28, agents own5/own9/own10/gp7, MATCHED): kind-1 STEERING a redundant `continue;` at the end of loop 3's merge branch and a dead `MapRegionClass * region = NULL;` initialisation (both real statements, no code); Get_Region and Grow_Water_Region forms from own5. Inline-budget count sensitive: re-gauge after changes in this function.
- bullet.cpp BulletClass::AI 0x5f380 (2026-11-28, agent sm1; 1939 -> 695 positional, NEAR_EQUAL): kind-1 STEERING `bool under_bridge = cellptr->IsUnderBridge;` (length compensation that realigns 0x1080 onward). Rework: remove once +0x1043 is fixed at its cause.
- mapgen.cpp MapGeneratorClass::Read_RMG_INI 0x176750 (2026-11-28, agent gp8, MATCHED): kind-1 per-TU header form RA2_DYNVEC_USER_ASSIGN in vector.h (user DynamicVectorClass::operator= with the implicit body, no BASECLASS typedef); vector.h now spells VectorClass<T>:: throughout DynamicVectorClass (neutral for all 416 m85 TUs).
- CORRECTION 2026-11-28: the bullet.cpp `under_bridge` entry above was NEVER applied (sm1's edits.json was not in the integrated folder) and must not be: sm4's planar form replaces it. bullet.cpp BulletClass::AI 0x5f380 (sm4; 1939 -> 16): kind-1 STEERING planar part converted into its own TPoint2D<int> and copied in after the height. house.cpp HouseClass::Random_Cell_In_Zone 0xebf50 (sm2 + sm4, applied now; 664 -> 141): Zone_Direction (Raw then Facing), Rotate_Back quadrant copy, full-dword masks, `none` flag, `cell = Cell(coord);` (meastes form).
- house.cpp HouseClass::Random_Cell_In_Zone 0xebf50 (2026-11-28, agents gib3/sm2/sm4/sm6/sm7/sm8, MATCHED under AGENTS rule 20): KIND-3 EXCEPTION (user 2026-11-28): each edge case constructs `DirType dir(Scen->RandomNumber());` (face.h DirType(int) writes only Facing) and the in-place Rotate_Back reads the whole Raw, as 1.001 does (ORIGINAL BUG: the upper half is never written; only the low word reaches the result; eqcheck 0 mismatches over 4,194,304 cases). Defined alternative (141 bytes) for non-VC6 builds: W/analysis/level2/agents/sm8/defined_version/house_defined_141.cpp.
- dropship.cpp Dropship_Screen 0xa68a0 (2026-11-28, agent mst5, MATCHED): kind-1 STEERING own counters in the six setup loops (i1, i2, i3, i5, i6, j1; meastes 91d10e4 form): COUNT-FRAGILE (each alone stays at 2; the full meastes set of 13 gives 5198). dsurface.cpp Draw_Depth_Antialiased_Line 0xac360 (mst5, MATCHED): meastes loop-A form, no steering.

## 2026-11-29 SidebarClass::StripClass::Recalc 0x275a60: STEERING inline twin (agent small1)
- `Column_Availability` in sidebar.h (gated by RA2_SIDEBAR_INLINE_COLUMN_AVAILABILITY, defined only by sidebar.cpp) is an inline twin with the same body as the member Update_Column_Availability (out-of-line copy 0x272210, uncalled in 1.001). 1.001 inlined the member into Recalc; our VC6 does not, so the twin is used. Rework: merge the twin back into the member (one body) once matching no longer matters.

## 2026-11-29 BulletClass::AI 0x5f380: STEERING TU-local Magnitude (agent bullet2)
- `static inline double Magnitude(TVelocity3D<double> const &)` in bullet.cpp stands in for gibbo's velocity.h Velocity.Magnitude() (parenthesised sum) at the cruise speed and half_speed sites. Rework: move it into velocity.h as the method. Residue 6 bytes (Z store order vs bridge_height register), see NOT_BYTE_EQUAL.md.

## 2026-11-29 OwnerDraw::Adjust_Control_Position 0x1e1760: STEERING deleted statement (agent own12, meastes ab17dba form)
- `if (kind == 0x102) { x += 0; }` emits no code; with it the closing height compare gets 1.001's operand order (cmp eax,ecx). Classified kind 1 like the dead init (L77) and redundant continue (L79); remove it in the rework.
- Update 2026-11-29: the user accepted the Adjust_Control_Position `x += 0` line as kind-1 steering ("We'll see what happens in the end"); it is on the end-phase review list in DEFERRED_TO_END.md.

## 2026-11-29 Read_Text_File 0x2ee430: STEERING `char first = *text;` (agent small2, meastes 885dbc0 Translate_Copy form)
- A separate copy of the first byte before the do-while jabber loop in Convert_String (kind 1, labelled). Rework: fold it into the loop.

## 2026-11-29 ProgressScreenClass::Draw_Player 0x2177c0: two STEERING forms (agent gp9, gibbo YR shape)
- File-local `Name_Width(pt, namept, width)` one-line helper and the `Point2D(namept.X, namept.Y)` temporary passed to Draw_Name: two inline expansions after the inlined Draw_Flag (L94). Rework: compute the width inline and pass namept directly. The member-pointer STEERING and three INFERRED helpers were removed.

## 2026-11-29 Tactical::Render 0x299be0: three STEERING forms (agent rend3, meastes 885dbc0 body)
- `Point2D offset` built Y first, `int index = shown` and `int line = index` (the blackout loop's second counter). Rework: plain forms.

## 2026-11-29 ownrdraw.cpp: Init_Control_Animation near miss (532) and Trackbar_Proc victim (agent own14)
- Init_Control_Animation 0x1e04d0: inline twin of Control_Animation_Art; the cast `((ControlAnimationState *)record->Animation)->` at 16 uses and `Animation(record)->` at the two TimerInterval uses before the timer test (kind-1 STEERING). Rework: one accessor.
- Trackbar_Proc 0x1f30a0: `thumb_pos` declared before `range` (kind-1 STEERING, natural order); state-dependent: recheck after any later ownrdraw.cpp change.

## 2026-11-29 CChatEventSink::OnUserList 0x34e040: three ORIGINAL BUG reproductions (agent wol1, meastes 885dbc0 body; AGENTS rule 20 clarification)
- 0x0074E3F9: the `new NodeNameType` result is not checked before the memset. Defined alternative: `if (player != NULL)` around the memset and its uses.
- The one-user test reads `user->name` after the search loop left `user` NULL (exhausted cursor). Defined alternative: test the list's first element (or skip the test when user is NULL).
- 0x0074E72F: the profile is used without a null check before Session.Set_Side. Defined alternative: `if (profile != NULL)`.
- The unbounded index needs no label: the user was just added to the list, so the lookup always finds it.

## 2026-11-29 ownrdraw.cpp (agent own15)
- Combo_Proc 0x1ecc60 MATCHED: meastes 885dbc0 body minus three 1.006 additions (record null check, the 0x4F1 alternate-colour message and its colour branches) and Draw_Arrow's fifth argument. No steering.
- Control_Proc 0x1e6550 (near miss): inline twin of Play_Dialog_Move_In whose getPointer goes through a member pointer (kind-1 STEERING, labelled). Rework: plain call.
- Owner_Button_Proc 0x1e8420 victim: `color` declared before `style` (kind-1 STEERING, natural order). Trackbar_Proc: own14's swap removed, original order back. Both are state-dependent: recheck after any ownrdraw.cpp change.

## 2026-11-29 Net2DecodeGameopt 0x1beaf0: ORIGINAL BUG char number[4] and one STEERING (agent net1)
- `char number[4]` (two sites): 4 bytes proven by the frame (3 and 5-8 move the slot off esp+0x1C; dialog_id at +0x24 caps it at 8); "%d," overflows it for a country value outside -9..99 taken from the host's string. Defined alternative: number[16] with lists of at least 97 bytes.
- `EnableWindow(control = GetDlgItem(...), FALSE)` (kind-1 STEERING): gives 1.001's ebx/edi assignment and keeps the push order. Rework: two statements.

## 2026-11-29 Init_Control_Animation: three explicit temporaries (agent own16, C2 rule R10)
- image, shape and typing-sound temporaries (kind-1 STEERING, +15 front-end units) so VC6's nested inline budget gives 1.001's pattern. Rework: inline the expressions. Owner_Button_Proc: original declaration order restored; Trackbar_Proc: thumb_pos before range (state-dependent).

## 2026-11-29 ownrdraw.cpp (agent own17)
- Default_Dialog_Proc 0x1f77c0: inline twin Show_Dialog_Inline (kind-1 STEERING, L84: the body is 180 units, over the 174 auto-inline limit); meastes' Show_Dialog is exact standalone. Rework: one Show_Dialog.
- Owner_Button_Proc: `color` declared before `style` (kind-1 STEERING); Trackbar_Proc back to the original order (own16's entry superseded). State-dependent: recheck after every ownrdraw.cpp change.

## 2026-11-29 IsometricTileTypeClass::Draw_Tile 0x12a490 (agent mst8, meastes 9976891 body): SUPERSEDES the 2026-11-28 tile2 entry
- The old body (with its STEERING lines `row != SpanHeight` and the `pixel` local, "P's lines 738/740") is replaced by meastes' body verbatim; those steering lines no longer exist. IsoBlitState lost `#pragma pack(1)` and IsoDrawData is `static` (1.001 evidence: 549 operands in 0xA3AB40..0xA3ABAB, all inside Draw_Tile). One labelled 1.001 order: the Z fog halfbright loop steps ++SrcPixel, ++DestPtr, ++DepthPtr as its non-Z twin. 3422 -> 2580 bytes, isd 237.

## 2026-11-29 Create_Game_Channel 0x339df0: STEERING `profile = g_PlayerProfile;` (agent tie1)
- Instead of `profile = g_PlayerProfile.Get();`: the same Assign call with one inline return local fewer, so Length()'s ID drops below a 32-ID chunk boundary (R13) and the add operand order matches 1.001. Rework: either spelling.

## 2026-11-29 Do_MISSION_MISSILE 0x480f0 and Net2DecodeGameopt 0x1beaf0 MATCHED (agent c2study5, C2 rules R15/R16)
- building.cpp: file-local `Yaw_Direction(Coord,Coord)` copy of ::Direction for Mission_Missile's yaw (kind-1 STEERING; one copy tuple fewer keeps the WarheadPtr load inside the 81-tuple scheduler region). Do NOT change the shared ::Direction: Exit_Object goes 10 -> 3160. Rework: use ::Direction.
- netshare.cpp: `NodeNameType * node = Session.Slots[i];` in Find_Slot_By_Name (kind-1 STEERING; shifts the scratch-register rotation). Rework: either spelling.

## 2026-11-29 Draw_Tile 0x12a490 (agent web2): two STEERING lines and one structural split
- Structural: `Point2D work(x, y)` is two ints work_x / work_y (1.001 slots esp-0x1c and esp-8 are not adjacent).
- STEERING: `image = (unsigned char *)IsoDrawData.SrcPixel` placed after the FillDepth choice with `ImageBase = image` (spill position); the builder column loop as `while` instead of `do-while` (one more temp entry, R13, restores two operand orders). Rework: natural order and loop form.

## 2026-11-29 OwnerDraw::Default_Dialog_Proc 0x1f77c0 MATCHED (agent own18; YR twin text form)
- NCHITTEST keeps bounds and point in one scope (frame 0x28); Slide_Pending_Dialog via Control_Record (definition moved above it); one return per case, `!= 0` / `!= NULL` tests and a named WinData (YR twin form); four labelled STEERING temporaries (kind, brush, wcscmp result, text pointer) for the inline budget window (+46..+68 front-end units); the Show_Dialog inline twin stays (180 > 174 units). Rework: plain forms, one Show_Dialog.
- Init_Control_Animation (99): Is_Animated_Control's 0x103 test and the art assignment in Control_Animation_Art and its twin rewritten (kind 1; the out-of-line copies stay exact).

## 2026-11-29 XSurface::Draw_Ellipse 0x360000: meastes 9976891 body (agents web3, eq1)
- New body with 1.001's frame 0x38 (two vertical-extreme tests in the opents TibSun form). Re-verified NEAR_EQUAL CODEGEN_ONLY (compare/draw_ellipse_verdict_20261129.json). ORIGINAL BUG (behaviour, no label needed in code): 1.001 loops forever for radx = rady = 0; the source reproduces it. Defined alternative: return early when both radii are 0.

## 2026-11-29 Run_Online_Menu 0x3474e0 MATCHED and Control_Proc frame (agent slot1)
- wonline.cpp: case 4 does `g_LobbyNumber = i; return 0;` instead of `break;` (structural: 1.001's extra exit path); the STEERING local `bool refreshed` removed (no longer needed).
- ownrdraw.cpp Control_Proc: Play_Dialog_Move_In split into `Play_Dialog_Move_In_Ready(window) && Play_Dialog_Move_In_Run(window)` top-level inlines (kind-1 STEERING; ends the record/key escape after the lookup). Rework: one helper.

## 2026-11-29 OwnerDraw::Control_Proc 0x1e6550 MATCHED (agent own19)
- `key` before `record` in Play_Dialog_Move_In_Ready (1.001 store order); one `HWND dialog` copy for both move-in halves, called as `Ready(dialog = window) && Run(dialog)` (STEERING); a named hwndarray `count` local (STEERING, C2 R13 hoist order); the new text read from `lparam` directly (STEERING, TU label count for the Owner_Button_Proc / Trackbar_Proc victims). Removed: the `WinData *data;` hoist and `RECT &tooltip_intersection`. Rework: plain forms. All state-dependent: recheck the victims after every ownrdraw.cpp change.
- Is_Listed_Dialog_Kind 0x1e08d0 returns bool (`int value = kind; return (...) ? 1 : 0;`): 1.001 tests al at its callers; claim renamed to ?Is_Listed_Dialog_Kind@OwnerDraw@@YI_NH@Z (same bytes).

## 2026-11-29 MapClass::Set_Map_Dimensions 0x145970 MATCHED (agent mst9, meastes 2d0d8f8 body)
- Four own loop counters (tube, object shift, occupy, mark down) instead of the shared function-wide `i` (kind-1 STEERING, labelled; each one alone costs 1498 bytes when put back) and the bridge loop walked on `cptr`; the old STEERING `iter` bridge loop is removed. Rework: either form.
- CORRECTION 2026-11-30 (agent loop1, critical audit): the four Set_Map_Dimensions loop counters are COUNT-SENSITIVE (R13 named-local count, not separate webs; a single split or merge costs 1498 bytes, count-neutral pairs keep 0). Treat Set_Map_Dimensions as a victim-watch function: recheck it after every map.cpp change.

## 2026-11-30 Steering audit, part 1 (agent steer1; full table docs/level2/compare/steering_audit_steer1_20261130.json)
# REMATCH.md update text (agent steer1, steering audit 2026-11-30)

Audit of 94 STEERING lines outside the excluded files; one sequential canonical level2_check per variant, every claim of the TU. Full table: W/analysis/level2/agents/steer1/result/audit.json.

## Removed or replaced (deliverables in steer1/result/<tu>/, every claim of the TU exact, symbol set unchanged)
- netshare.cpp Net2DecodeGameopt 0x1beaf0: the four-lookup dialog chain (three STEERING lines) is now `HWND dialog = Find_Lobby_Dialog();`, the existing helper (L97). The bytes are the same, 64/64. Count sensitivity was not gauged: the helper brings its own named local. Lines 4292 and 4508 were plain code with a STEERING label; they are relabelled.
- startup.cpp WinMain 0x283970: the Intro_Section() helper and its two STEERING uses are obsolete. The literal "Intro" gives the same bytes, 89/89.
- house.cpp: Rotate_Zone_Angle (STEERING) is a dead static helper with no callers. It is removed, 283/283.
- ra2/Super.CPP (8 lines): this SuperClass::Place has no claim; the claim 0x292ef0 is in src/m85/src/super.cpp. All 8 lines are obsolete. Four plain forms are applied and the labels are removed, 34/34. Two wrappers stay because removing them changes the COMDAT set of this unclaimed copy. Proposal: remove the duplicate under rule 10 (dedupe).

## Kept: structural (inline, call list, control flow, code shape), with measured cost
- missile 28/37/50/108: 189/257/209/113 bytes, and the operator COMDAT claims 0x190eb0/0x190ef0 disappear.
- particle 459/490/517/537/541: 617/617/257/0 (relocations)/672.
- mech 260/266/269: about 3,700.
- bomb 300: 568. cell 5291: 1709. drive 506: 469. ship 463: 470. walk 224: 4118. planmgr 2691: 3079; planmgr 2831: 446. progress 443/500: 129. strtable 443: 309; strtable 485: 240.
- mapgen 1306: 1389. map 4021/4022: 524. map 11061: 13. queue 3154: 6. Multiplayer 904: 410. UICmnds 1250: 389. voxel define: 25.
- netshare 2359: 2060. netshare 4302: 2967. netshare 4533/4535: 1854.

## Count-sensitive (mark "count-type, end phase"; real code, but it steers the R13 / TU-wide count)
- map 1299/1305/1321/1370: 1498, proven by loop1 (L130).
- queue 433/3030/3658/3841/3882: the 4-8 byte Print_CRCs window (L67).
- mapgen 1085: 4. techno 5057: 4; techno 9783: 5. super.cpp 464: 4. wdtmap: 1. dropship 10: 5; dropship 338.
- Likely count-sensitive, not gauged (named local or reference only): netshare 2359/3917/4299/4533, map 11471 (33), tactical 1338/1349 (384/1646), GDlgSupp 361 (128), radbeam 332 (20), mech 266.

## Natural code with a misleading STEERING label (relabel only, no code change)
- map 11595/11644/11726: `Cell cell(x, y)` is equally exact.
- queue 3837: a temporary costs 4.
- mech 273.
- mapgen 1286: the label describes the plain form; adding max_index costs 2710.
- particle 486: the code is identical to the shared step.
- reinf 874: empty label.

## 2026-11-30 Steering audit, part 2 (agent steer2; full table docs/level2/compare/steering_audit_steer2_20261130.json)
## 2026-11-30 critical STEERING audit, second file set (agent steer2)
Scope: WDTSel.cpp, sidebar.cpp, wonline.cpp, building.cpp, bullet.cpp, isotype.cpp (59 lines; srfcache/stats/xsurface have none). One compile per test; every claim of each TU stays exact with an unchanged symbol set; the NEAR_EQUAL values are unchanged. Per-line data: agents/steer2/result/audit.json.
- REMOVED as obsolete (14): WDTSel Show_State `previous` capture, the explicit cancellation null check (`delete *zoomcursor;`), and the `if (...) do {} while` entry/recheck pair (now a plain `while`); sidebar Recalc `column_id`, `entry`, `can_scroll`, `new_entry`, `row_shift`, `last_row` plus the clamp comment, `empty_tab`, and SelectClass::Action's Set_Rate label (a named rate local is also exact); wonline Run_Online_Menu `Wstring const &name = Wstring(...)` (now `Wstring name(...)`).
- NATURAL replacement / relabel (2): WDTSel Selection_Text is the gibbo101/meastes Load_Selection_Text helper shape (inline Fetch_String costs 656); isotype Draw_Tile's `while` is now a `for (; col < W; ++col, --startcol)` loop (same 1459; do-while 2090, count-sensitive R13).
- KEPT, with the measured cost of the plain form:
  - WDTSel Selection::Selection colour helpers 656 (casts and the wingdi macro form give the same 656; probably count-sensitive). Show_State (NEAR_EQUAL 12): TargetArtFile 501 plus a lost ??1CDFileClass COMDAT, TargetTerritoryRange 1047-1197, Target_Territory 1034, member-pointer accessors 1199-1241, reference cursors 401/497, Play_Sound expansion 54.
  - OPEN CONFLICT: TargetSoundRange and TargetTerritoryRange use `#pragma auto_inline(off)`, which the AGENTS rule 20 clarification lists as rejected. Also, the wrapper constructor's call binds to 0x724f30 (the VectorCursor ctor) only by address, so Show_State cannot become a claim in this form.
  - sidebar: the Column_Availability twin 1235 (L84); the Draw_It print styles and `onhold` cost 22 each, and also 22 with all four removed (COUNT-SENSITIVE); abandon object_type/object_id 1115; the declaration position of `choice` costs 4 (order-sensitive).
  - wonline: Pick_Lobby placement 4 (0x3384e0); profile assignment 3 vs 1 (COUNT-SENSITIVE); leave expansion 1369; `found` reference 273; independent event ifs (else-if chain moves 0x34e810 by 4, count-type); `goto guest_done` 34; Set_Buddy_Refresh_Enabled 1337.
  - building: Exit_Object facing 3126; nav, exitcellcoord and refinery each give exactly 3160 (threshold or COUNT-SENSITIVE flip; exitcellcoord also loses claim 0x518c0). Mission_Missile: heading_y (binding mismatch, 0 bytes), horizontal copy 1970, Yaw_Direction 10.
  - bullet: Magnitude 16, the speed limit 4228 plus three lost out-of-line COMDATs, the planar copy 1929/2468. RA2_VELOCITY_PLANAR is gibbo's constructor; it stays gated for queue.cpp Print_CRCs.
  - isotype: the image read-back costs 4087.

## 2026-11-30 src/ra2/WDTSel.cpp: #pragma auto_inline steering removed (user: "Why keep it? Remove it")
- The two `#pragma auto_inline(off/on)` pairs around the TargetSoundRange / TargetTerritoryRange constructors are removed (lines kept as comments so later __LINE__ values do not move). All 53 WDTSel.cpp claims exact; the near-equal Selection::Show_State loses about 1150 bytes and becomes a structural open item again.
- Inventory of the other inline/optimize pragmas in the source: W/analysis/level2/pragma_inventory_20261130.txt (48 lines in 20 files): audited separately (some may reproduce an original compile property, e.g. unoptimized code in 1.001).

## 2026-11-30 Pragma audit (agent prag1; table docs/level2/compare/pragma_audit_20261130.json)
- KEPT as ORIGINAL COMPILE PROPERTY: `#pragma optimize("", off/on)` in include/blitblit.h 2319/2486 and src/ra2/templates/BLIT_INSTANCES.cpp 8/56 (Westwood's own TibSun blitblit.h has the same pair; GAME.EXE 0x85fa0 / 0x3612c0 have unoptimised frames; removing loses 61 / 45 bytes).
- REMOVED: empty or no-effect pairs in super.cpp and wonline.cpp; 16 `#pragma auto_inline` pairs replaced by function- or member-pointer locals at the 27 call sites that 1.001 calls out of line (kind-1 STEERING per rule 9 / L56, labelled; TUs animtype, fly, getcpu, house, map, motlib, m85 netshare (2), planmgr (2), wdtmap, ModemGst 891/913, MPCoop, ra2 netshare, PhoneEd, TU_5301B0). Rework: plain calls.
- REMAINING kind-3 pragmas awaiting the user's decision: houstype.cpp 128/136 (`auto_inline(off)` around a constructor; without it Load 0xf9460 loses 361 bytes and 5 extra template constructor COMDATs appear; a constructor cannot be called through a pointer) and ModemGst.cpp 1345/1362 (`inline_depth(2)`; without it Dialog_Proc 0x192f70 loses 609 bytes; a pointer at the inner call breaks Chat_Input 246 and Send_Message 51). Not measured yet: ownrdraw.cpp 1086/1100 and 4270/4282 (the List_Proc agents work on a copy of that file).
- 2026-11-30 (user: "Remove them if you feel strongly about them"): the last two steering pragmas are removed too: houstype.cpp 128/136 (`auto_inline` around the NoInit constructor) and ModemGst.cpp 1345/1362 (`inline_depth(2)`), lines kept as comments. Their claims HouseTypeClass::Load 0xf9460 and ModemGuestDialogClass::Dialog_Proc 0x192f70 are withdrawn and listed as NEAR_EQUAL (structural, open); Dialog_Proc's address stays bound for its callers (aligned_start). No #pragma steering is left outside ownrdraw.cpp (two pairs there, still to be measured).

## 2026-11-30 Natural forms after the pragma removal (agent nat1): three MATCHED
- HouseTypeClass::Load 0xf9460: the NoInit constructor was exactly 174 front-end units (the last size VC6 auto-inlines); gibbo101 / meastes text `ParentCountry(x)` plus `CountryName(NoInitClass const &) {}` makes it larger, so it stays out of line as in 1.001 (header change gated by RA2_HOUSTYPE_NOINIT_NAME; level2_mc: 0 changed symbols in the 46 TUs that see houstype.h).
- ModemGuestDialogClass::Dialog_Proc 0x192f70: the inline budget leaves 110-111 units at its third level; community text (colour expression in place, `text != NULL`, COLORREF) instead of our invented Color_RGB helper makes Display_Message 112, refused only in Dialog_Proc (STEERING-COUNT); the two member-pointer STEERING locals are no longer needed.
- Show_State 0x323340 claimed in its m85 twin src/m85/src/wdtsel.cpp (meastes body verbatim; new symbol Set_Target_Anim 0x725d50); the ra2 WDTSel.cpp Show_State copy is now a duplicate for the dedupe list.

## 2026-11-30 Draw_Tile 0x12a490 and Draw_Ellipse 0x360000: meastes 4ced910 bodies (agent mst10)
- Draw_Tile: meastes O160 body + `signed int ClipTop`; STEERING: `next` and `right_clip` placements, the `Point2D work` copy, MAX at two clamps, the image read-back. Our older forms (work_x/work_y scalars, image placement) are superseded by this body.
- Draw_Ellipse: meastes O158 body; STEERING: the arm/else steep step. Behaviour re-verified 1024/1024 with eq1 emu.py.

## 2026-11-30 OwnerDraw::List_Proc 0x1ee640: our valid line put into P (user: "Put our best version in P")
- Base: the job's LIST_PROC_BEST with the kind-3 volatile forms replaced, the job's Control_Proc tooltip edit dropped, its arraylist.h / dict.h forms behind RA2_ARRAYLIST_LISTPROC_FORMS (defined only by ownrdraw.cpp); our corrections lp1..lp11 (table in batch_reports/listproc_LEARNED_20261130.md). STEERING / STEERING-COUNT lines are labelled in the source; the count-type ones wait for the final exe. Not claimed (near-equal).

## 2026-11-30 SidebarClass::Reposition_Sidebar 0x2770d0 MATCHED with a COUNT ANCHOR (end phase, agent anchor1)
- One labelled line of 30 dead initialised locals (`int count_anchor_0 = 0, ...;`) at the top of the function plus the natural `RadarButton.Y + RadarButton.Height` order. FRAGILE: exact only at 30-31 or 72-73 anchors at that position; recheck after every sidebar.cpp change. Binding `?Reposition_Sidebar@PowerClass@@UAEXXZ` = 0x614d10 recorded as an alias of the claimed src/ra2 PowerClass::Set_Tool_Tips (name decision in the name unification).
- src/m85/src/wonline.cpp `typedef NodeNameType MPPlayerNode;` (link3 batch 17, 2026-11-30): STEERING-COUNT. A plain `struct NodeNameType;` forward declaration swapped two loads in claimed OnGameStart 0x34e810; the typedef keeps the type count. Re-gauge in the final exe; drop the typedef if OnGameStart stays exact without it.
- src/m85/src/_script.cpp Surface pointer run `= NULL` (agent data2, 2026-11-30): layout choice, not a count steer. VC6 places explicitly zero-initialised .bss globals in source order after the uninitialised ones; the retail run 0x821c84..0x821cac follows declaration order, which only the `= NULL` form reproduces. Unk1Surface 0x821c8c / Unk2Surface 0x821ca0 are real unreferenced retail words (names from the OpenTS _surface.h).
- OwnerDraw::List_Proc 0x1ee640 (agent lp12, 2026-11-30; base job build12964 + agent lp11): STEERING-COUNT labels on (1) the List_Proc-only ArrayList<CellData>::replace plain element pointer form, (2) the row/height reuse in LB_GETITEMRECT (job), (3) the `text` local in LB_GETTEXT (job), (4) display.bottom order (lp11). Our narrow strlen (1.001 inlines repne scasb) replaces the job's counted loop, which only compensated the open `wide` drift. Re-gauge all four in the final exe.

# REMATCH additions from agent data4 (2026-11-30, end phase, rule 22)

Hash-slot names (user decision 2026-11-30: a `.bss` global without a known 1.001 name gets an invented name in the required
hash bucket, labelled `// level-2 1.001: COUNT ANCHOR hash-slot name <bucket> (end phase)`). VC6 orders a TU's uninitialised
`.bss` by `bucket = (h ^ h>>16) & 1023`, `h = (h<<2) + (h>>4) + c` (GUIDE W22). The interval is the open range between the
hash-consistent retail neighbours in GLOBALS (TU_4D2270); the order of the whole set was cross-checked in other modules
(m85 combat, ra2 Ion and CampScor all show the same relative order).

## Header statics (one copy per including module)

| old name | new name | bucket | required (GLOBALS) | retail GLOBALS copy | where |
|---|---|---|---|---|---|
| CellDiagonal / CELL_LEPTON_DIAG | SIZE_CELL_DIAGONAL | 296 | 289..298 | 0xa1e0d8 | ra2 GAMECONST.H; m85 geoconst1.h, geometry.h, globals.h (extern) |
| A2 / LEPTONS_PER_PIXEL | LeptonsPerPixels | 959 | 958..963 | 0xa28880 | same |
| A3 / PIXELS_PER_LEPTON | gPixelsPerLepton | 833 | 818..833 | 0xa28750 | same |
| Rad45 / RAD_45 | Radians45 | 795 | 781..814 | 0xa28718 | same |
| Rad60 / RAD_60 | RADIANS_60 | 394 | 386..406 | 0xa1e148 | same |
| Rad90 / RAD_90 | ANGLE_90 | 111 | 105..137 | 0x84e528 | same |
| A8 / CELL_SLOPE_ANGLE | CellSlopeAngle | 436 | 435..436 | 0xa1e170 | ra2 GAMECONST.H; m85 geoconst2.h, geometry.h |
| A9 / CELL_DIAG_SLOPE_ANGLE | CELL_DIAG_TILT | 674 | 674..675 | 0xa28568 | same |

Real (TS / OpenTS globals.cpp, _rect.cpp) names that fit the hash order, NOT hash-slot names:
I7 -> LEVEL_LEPTON_H (1009), I10 -> BRIDGE_LEPTON_HEIGHT (957), EmptyCell -> CELL_NONE (263), EmptyCoord -> COORD_NONE (600),
ZeroRectB -> RECT_NONE (213; 93 ra2 TUs). m85 already used these four names.

## GLOBALS module objects (TU_4D2270, referenced from m85)

| old name | new name | bucket | required | retail |
|---|---|---|---|---|
| ShowTimers | SuperShowTimers | 340 | 330..352 | 0xa1e0e8 |
| MoveFlashes | MarkerOrderFlashes | 439 | 438..447 | 0xa1e190 |
| MirrorList | MirrorEventQueue | 512 | 511..515 | 0xa1e260 |
| TibSunFactory | TiberianSunFactory | 652 | 647..652 | 0xa284dc |
| DropPodVoxel | DropPod | 983 | 975..992 | 0xa288c0 |

OpenTS names (TibSunFactory, DropPodVoxel, MoveFlashes, MirrorList) and YR's SuperClass::ShowTimers (class static, key 951)
were tested first and do not fit; no other TS/RA/YR candidate fits. Rework phase: any name may return once the exe no longer
has to be byte-identical (the hash only steers `.bss` order).

## Not done (end phase, count-type)
- wonline: 13 zero-initialised globals whose first declaration is late in wonline.cpp (g_LobbyNumber, g_LastIgnoredNetStatus,
  g_OnNewNickResult, g_AgeCheckResult, g_OnConnectionResult, g_WDTSoundsInited, g_ReceivingHostPreview, g_RememberLogin,
  g_WOLInitialized, g_NewNickTabCount, g_OptionsData, g_LoginControlsUpdating, g_GameIconsLoaded) and g_SuspendChatPump
  (wonline.h extern). Moving any first declaration earlier (needed for the retail Z order) costs Draw_Player_List 0x334590
  (g_WDTSoundsInited also OnGameStart 0x34e810; all together also OnChannelJoin 0x34cb20). In-place definitions are neutral
  but give the wrong Z order. Count-type: symbol-table insertion order, not line numbers (a blank line at the same place is neutral).
- XSurface::Draw_Ellipse 0x360000 and IsometricTileTypeClass::Draw_Tile 0x12a490 (agent ell2, 2026-11-30): bodies replaced by meastes 9e9e9f5 lanes O170 (TRect TopLeft clip reads) and O171/O183 (+ for-loop Next_Tile_From_Set walk); the earlier mst10 Draw_Tile next/image steering and the steep-arm STEERING of the old Draw_Ellipse body are gone with the old bodies; ell2 re-applied the STEERING labels that still apply in the new Draw_Tile body. Draw_Ellipse's last 2 bytes (plot-4 load order) are NOT a count tie (ell2 lesson 3): CSE coupling of plot 1 / plot 4 row sums.

## Agent ne1 (2026-11-30): COUNT ANCHORs in src/m85/src/wonline.cpp (end phase, kind 2, AGENTS rule 22)

All anchors are code-free (VC6 deletes them; the object is byte- and relocation-identical outside the two target functions).
They steer C2's symbol-entry IDs of compiler temporaries (cls 3) and globals (C2 R12/R13): count-sensitive, re-gauge after any later
edit of wonline.cpp (W17 STEERING-COUNT class). Gauge files: W/analysis/level2/agents/ne1/work/s*.json / *.out.

| Function | RVA | Anchor | Why | Window |
|---|---|---|---|---|
| Create_Game_Channel | 0x339df0 (new claim) | dead block at the end: `if (0) { int count_anchor = GetTickCount() + ... (14 calls); Close_Wait_Window(0); x3 }` | The 14 calls add compiler temporaries at IL read, so the inlined Player_Name_To_Index walk's induction temp (ID 956) moves above 1024; its hash (ID<<6) wraps and the getPointer `lea ebp,[edx+edi]` sorts g_UserList.Vector_ first as 1.001 (+0x68e). The three dead inline sites raise the nested-inline divisor (R10) so the larger body does not pull ??0WonlineStringDialogControl inline at +0x30 (any temp anchor without them does). | 12-16 calls with 3 sites (8 with 3, 16 with 2 also) |
| Create_Game_Channel | 0x339df0 | dead block before `Session.Players.Add(player)`: `if (0) { int count_anchor_global = g_GameSKU + WolOptionsLocked + g_LadderPort + g_SquadInfoRequests + g_IsChannelCreator + g_PlayingNetGame; }` | The end anchor's dead inline sites add inline return/formal locals that push Add's Length() local (ID 223 -> 544) above GrowthStep (global field ID 475); six newly named globals move GrowthStep into a later globals chunk so Length()+GrowthStep keeps 1.001's order (+0x4a2, the existing STEERING site). | 5-8 globals |
| CChatEventSink::OnChannelJoin | 0x34cb20 (claimed, victim) | 3 x `do { } while (0);` at the top | Keeps the constant-load order after the rep movsd (+0xd4d/+0xd5a) once the Create_Game_Channel anchors changed the temporary state that reaches later functions. | 2-4 (6 and 24 also) |
| CChatEventSink::OnUserList | 0x34e040 (new claim) | four empty counted loops `for (int count_anchor_N = 0; count_anchor_N < 10; count_anchor_N++) {}` before `if (strlen(ladder_request_keys))` | Each deleted loop adds one compiler temporary in the loop-optimisation phase between the two inlined ArrayList<User> walks (plus about five at IL read). The saw_owner walk's induction temp (979, same 32-ID chunk as the user-loop walk's 963) opens a new temps chunk above 1024, its hash wraps below g_UserList.Vector_ (ID 362): `lea esi,[eax+ebx]` at +0x5b8 as 1.001, while +0x338 keeps `lea ebx,[edi+eax]`. Dead locals / do-while(0) / ternary locals only add IL-read temps and move both walks together. | 3-5 loops (with 0-30 extra IL-read temps) |
| CChatEventSink::OnGameStart | 0x34e810 (claimed, victim) | 8 x `do { } while (0);` at the top | Keeps the rep movsd tail order (+0x81/+0x85) after the OnUserList loops changed the temporary state. | 4-10 (and 14-16) with the anchors above |

Data symbol needed for the OnUserList claim: `?IsColorChangePending@@3HA` = 0xa5a880 (netshare.cpp definition; retail operand of `IsColorChangePending = 1`).
- 2026-12-01 (agent names1) ownrdraw.cpp Control_Proc 0x1e6550: STEERING redundant `(ConvertClass *)` casts on Get_Button_Anim_Drawer() results (the callee now returns ConvertClass *; removing them changes Control_Proc). Kind 1, rework: drop the casts when the TU is final.
# mono1 REMATCH additions (2026-12-01)

| where | label | what | why / evidence |
|---|---|---|---|
| src/m85/src/mono.cpp `inline void DebugPage::Blank(void)` (declared in mono.h) | STEERING | Clear's grid loop written as gibbo101's helper `Blank()` | With the TibSun loop directly in Clear, the second inlined Clear in Debug_Window_Init 0x19a570 has `lea edx,[ecx+edi]` for `[edi+ecx]` (+0xf2). The body inside the class in mono.h is count-type in queue Print_CRCs, so the definition is `inline` in mono.cpp. |
| src/m85/src/queue.cpp line 510, `DebugPage * __fastcall Debug_Window_Get_Page(int index);` | STEERING-COUNT | redundant local redeclaration (mono.h declares it), replacing the old `Get_Mono` prototype one for one | Deleting it swaps two loads in Print_CRCs 0x221b90 (+0x9a9). Re-gauge in the end phase (W17 / L130). |
| src/m85/src/mono.cpp Debug_Window_Proc, 4 lines `void (DebugPage::* clear)(void) = &DebugPage::Clear; ...` | STEERING (existing, renamed) | the member-pointer locals now name Clear (the former twin Reset) | Natural `page->Clear()` or `CurrentDebugPage->View()` inline Clear (0x19aad0 not matched). |
| src/m85/include/mono.h `static bool Enabled; static DebugPage * Current;` | evidence (count-sensitive) | the 1.001 globals 0xa58b22 / 0xa58b24 as DebugPage statics (TibSun names) | Without two static data members queue.cpp's `_$E` / `_$S` shift by -2; real state, not a dummy. |
# datatwin1 REMATCH additions (2026-12-01)

No new STEERING, COUNT ANCHOR, kind-2 or kind-3 lines.

Notes for the rework list (not steering):
- src/ra2/netdlg2.cpp: `enum JoinStateType {}; extern JoinStateType JoinState;` on one line. The empty enum is a stub of m85
  netdlg.h's JoinStateType (the src/ra2 tree does not include m85 headers); it exists for the shared decoration
  `?JoinState@@3W4JoinStateType@@A`. Replace by the real enum when netdlg2 is merged.
- src/ra2/unnamed/BitText.cpp: `static BitFont * Instance;` added on the line of `virtual ~BitFont();` in the local BitFont stub
  (keeps `__LINE__`). It is the real retail object 0x836d30 (BitFont::Instance), not a padding declaration; as a static data member it
  shifts the TU's `_$E` / `_$S` numbering by one (W40), absorbed by the claim rename `_$E2 -> _$E3` (0x32130).
- src/m85/src/ownrdraw.cpp: `shape = (ShapeSet *)ArtMainButton;` - txtlabel2 defines the main button art as `void *`; the cast is
  byte-neutral (claims exact).
# REMATCH additions (port1, 2026-12-01)

## XSurface::Draw_Ellipse 0x360000: MATCHED with the meastes bab7c11 O206 body (supersedes the 2026-11-30 ell2 O170 entry)
- The O170 STEERING (TRect TopLeft in every clip test, Point2D operator+ at plots 1 and 4) is gone with the old body.
- New STEERING (kind 1, all real code, labelled in the body), chosen by meastes' searches:
  - both arcs are do/while loops entered at their step by goto;
  - the two cross-mirror plots are written field-wise (`Point2D(point.X + pt.X, point.Y - pt.Y)`);
  - part 2's statement order (product, pt, xterm, yterm, decision) is the result of an exhaustive pass (2 of 40 orders exact).
- Structural, from the TibSun archive (not steering): the top and bottom points go through temporaries, so pt is never passed to a call.

## IsometricTileTypeClass::Draw_Tile 0x12a490: MATCHED with the meastes bab7c11 F147 body (supersedes the mst8, web2, mst10 and ell2 entries)
- Old STEERING lines removed with the old body: `Point2D work = Point2D(x, y)`, the lut/shortp builder with MAX, `right_clip` after
  the init stores, the cell_variation read-back of the pixel start, and the SrcPixel/DestPtr/DepthPtr order note.
- New STEERING (kind 1, labelled):
  - lock_x/lock_y are copied from the constructed `Point2D work(x, y)` at the head (meastes [compiler-local], a user ruling in their DECISIONS);
  - the MAX macro (not the max template) is used in the builder's row-offset clamp (meastes [spelling]).
- The IsoBlitState field types follow meastes: SrcPixel, SrcDepth, ImageBase and DepthBase are `unsigned char const *`, and ClipLeft is signed.
# twins3 REMATCH additions (2026-12-01)

No STEERING line, no COUNT ANCHOR and no kind-2 / kind-3 construct was added. For the rework phase only, these notes:

- src/ra2/Multiplayer.cpp, Read_Game_Modes (0x1b4d20, moved from m85 multiplayer.cpp): the moved body uses literal
  `"C:\\RA2\\Multiplayer.cpp", 677 / 688` (the m85 text) instead of `__FILE__, __LINE__`, and a `#line 729 "C:\\RA2\\Multiplayer.cpp"`
  after the body keeps the line numbering of the rest of the file as it was (the body is 16 lines longer than the replaced ra2 near
  miss). Same bytes as `#line 677` / `#line 688` with `__LINE__`; the ra2 file already uses `#line` this way.
- src/m85/src/netshare.cpp, Accept_Map_Selection (0x1c1280, moved from src/ra2/netshare.cpp): literal `"C:\\RA2\\netshare.cpp", 2286..2288`
  as everywhere in that m85 file; the 1.001 body (no observer / tournament branch of its own: the limit comes from the expanded
  Get_Scenario_Slot_Limit). Scenario_Index is the ra2 file-local helper, copied with the body.
- src/ra2/Beacon.CPP, Load_Art: `((ShapeFileStruct const *)BeaconArt)->Width` etc.: the shape header is read through a cast because the
  one global has the m85 type `ShapeSet const *` (retail stores the loaded file pointer once and reads its header fields).
## 2026-12-01 BulletClass::AI 0x5f380: MATCHED (agent bullet1, meastes bab7c11 F78 Ballistic_Move)
- STEERING kept (kind 1, code-free statement rule, AGENTS rule 9): the dead speed-limit block in Ballistic_Move,
  `if (max_velocity > 0.0 && velocity.Speed() > max_velocity) { velocity *= max_velocity / velocity.Speed(); }`.
  - Every caller passes 0.0, so VC6 removes it.
  - Its inline sites decide 1.001's three out-of-line calls after it: TPoint3D(int,int,int), operator+= and
    Coord(int,int,int).
  - meastes' 1.006 spelling `velocity.Set_Speed(max_velocity);` falls one decision short on 1.001: new_coord's Coord expands.
  - Listed for the end-phase review of code-free steering in DEFERRED_TO_END.md.
  - Rework: drop the block, or give Ballistic_Move a real caller with a limit, and recheck.
- REMOVED: sm4's planar-copy STEERING at the call site (`TPoint2D<int> planar; ... static_cast<TPoint2D<int> &>(coord) = planar;`).
  The helper's Coord return replaces it (meastes form).
- REMOVED: bullet2's TU-local `Magnitude` STEERING (2026-11-29 entry). It is now the file-local `Flight_Speed` of
  meastes/ra2-decomp (community text, same body and bytes).
- Unchanged: the RA2_VELOCITY_PLANAR per-TU switch (gp3 entry) stays; `position(previous, previous.Z)` is still used.
- Community form, not steering: the second velocity site is written out (`new_velocity.X = velocity.X; new_velocity.Y = velocity.Y;`)
  as in meastes F78. With the wrapper at both sites, VC6 sums the slow-speed squares as X, Y, Z instead of 1.001's Y, X, Z.
# fieldtwin1 REMATCH additions (2026-12-01)

Leftover declarations after the field twin fixes: no definition and no user. The retail state is a Map member.

| file | declaration | label | evidence |
|---|---|---|---|
| src/m85/include/super.h | `extern SuperWeaponType CurrentSuperWeaponType;` | COUNT ANCHOR (end phase) | Gate s1: removing it makes house.cpp AI_Build_Defense 0xf0690 and sidebar.cpp Reposition_Sidebar 0x2770d0 not_matched (4 symbol conflicts on TacticalRect). Restored: s1c 2037/2037. The state is Map.IsTargettingMode (Map+0x11B4) |
| src/m85/src/sidebar.cpp | `extern bool IsCameoTextShown;` | COUNT ANCHOR (end phase) | Gate s4: Reposition_Sidebar not_matched. Restoring only this line: b1 107/107. The state is Map.IsCameoText (Map+0x4EE0) |
| src/m85/include/sidebar.h | `static Rect DirtyRect;` | kept (W40), not a measured anchor | Removal not measured. W40: static data member declarations in a shared header are count-bearing (117 claimed includers). The state is Map.LastDrawRect (Map+0x1208) |
| src/m85/include/sidebar.h | `static bool IsSidebarRedrawPending;` | kept (W40), not a measured anchor | As above. The state is Map.IsForceCompleteRedraw (Map+0x4EE3) |

These declarations have no runtime effect, and a non-VC6 build can drop all four. Re-judge them when the final exe is built: try
removing them, or replacing each one for one by a real declaration.

Not steering:
- ra2 Super.CPP `class MouseClass : public MapClass { }; extern MouseClass Map;` is a W37 stub decoration fix: Map's real
  decoration.
- The stub member `char Unknown0[0x11b4]; SuperWeaponType IsTargettingMode;` is a W35 member at its proven offset.
# twins4 REMATCH additions (2026-12-01)

No STEERING and no COUNT ANCHOR lines were added. No kind-3.

Source corrections (not steering; real retail form):
- src/m85/src/netdlg2.cpp MPlayer_Game_List_Dialog_Proc (0x1b9a30), message 0x497: `(LPARAM)L","` (wide, 0x7d06dc) replaces the
  narrow "," of the former ra2 body, which matched only by its first 2 bytes.
- src/ra2/netdlg2.cpp: `#line 676 "C:\\RA2\\netdlg2.cpp"` carries the retail file name that the removed `#line 488` set.

Rework notes:
- MultiplayerGameMode registry: Default_Game_Mode (0x1b39d0) and Fill_Game_Mode_List (0x1b3cf0) are free functions,
  Game_Mode_Count (0x1b3a90) a static member; the names are provisional (community: First_Game_Mode / GetModeCount), no binary
  evidence for either form (calling convention and member/free are byte-neutral here).
# wonline1 REMATCH additions (2026-12-01)

## src/m85/src/wonline.cpp CChatEventSink::OnChannelJoin 0x34cb20: COUNT ANCHOR re-tuned 3 -> 2 (end phase, kind 2)
- Updates the agent ne1 entry ("3 x `do { } while (0);` at the top", window 2-4).
- Cause: wonline1 removed the unused local `struct MPScoreRecord` / `struct MPScoreData` declarations and the
  `extern MPScoreData ScoreData;` of Run_Lobby_Session 0x337c50. Run_Lobby_Session now reads `Session.Winner` and
  `Session.Score[Session.Winner].Name`, which are the same retail addresses: 0xa278bc and 0xa27534.
- Measured (scripts/var.py with specs/s1.json and s2.json, all 366 wonline claims):
  - removing the extern alone is neutral;
  - removing the two struct declarations moves OnChannelJoin +0xd4d/+0xd5a (2 instructions), which is the same site ne1 anchored.
- Re-gauged window with the structs removed:
  - do-while(0) count 2, 10 or 11: all 366 claims exact;
  - 0, 1, 3 or 12: OnChannelJoin breaks;
  - 4 to 9: OnGameStart +0x81/+0x85 also breaks, or OnGameStart alone at 7 to 9.
- 2 was chosen as the smallest exact count. The window is narrow (one point at the low end), so it must be re-gauged after any
  later wonline.cpp edit (ne1 var.py <file> <spec> oul,cgc,ogs,ocj --claims).
- Alternative, not chosen: keep the two dead struct declarations as a COUNT ANCHOR and leave the anchor at 3 (variant `bl`,
  also exact). Dead type declarations would be a second kind of anchor in the same function chain.

The other anchors were re-gauged after the edits and are unchanged: Create_Game_Channel (two blocks), OnUserList (four loops)
and OnGameStart (8 x do-while(0)). No new STEERING line. No kind-3 construct.

## Notes for the rework phase (not steering)
- wonline.cpp Update_Channel_Player_Limit 0x33ce40 now reads `OpenNode` and declares `extern NodeNameType * OpenNode;`
  in place of `LobbyEntries[]` (twins3 proposal 2a). This is one identifier for one identifier, at the same retail address
  0xa5a89c. The m85 netshare.cpp `LobbyEntries[7]` stays for its 1.006-only users.
## link8 (2026-12-01): count anchors left by the field-twin member accesses

- **src/m85/src/house.cpp line 214 `extern int MuteSWLaunches;`**: COUNT ANCHOR (end phase).
  - No use is left in house.cpp (MuteSWLaunches = Session.MultiplayerObserver, Session+0x2B0; AllowDisableableSupers =
    Session.Options.SWAllowed).
  - Replacing the declaration by a comment changes AI_Build_Defense 0xf0690 (the W46 canary again).
  - Retire it with the end-phase count work.
- **src/m85/src/ownrdraw.cpp line 378 `extern bool Session_Busy;`**: COUNT ANCHOR (end phase).
  - No use is left (Session_Busy = Session.NetOpen, Session+0x2374).
  - Replacing it by a comment changes OwnerDraw::Control_Proc 0x1e6550.
- **Not adopted: `#include "session.h"` in super.cpp** (for Session.MultiplayerObserver).
  - It renumbers _$E/_$S and breaks 0x291c40.
  - super.cpp keeps `extern int MuteSWLaunches;`, which is still an LNK2001.
# twins6 REMATCH additions (2026-12-01)

No new STEERING line, no COUNT ANCHOR and no kind-3 construct. Every changed claimed function stays byte-identical
(relocation-masked, operand targets verified). Only relocation targets moved to the one retail owner.

## Removed STEERING (REMATCH entry to close)
- ra2 netshare.cpp Select_Random_Map: the STEERING function-pointer local `char * (* make_digest)() = Random_Map_Digest;`
  is gone. It forced the out-of-line call to the ra2 twin Random_Map_Digest. The call now goes directly to the extern m85
  claim CalcRandomMapDigest (0x1c22e0), and an extern cannot be inlined. Select_Random_Map is unclaimed; the whole-object
  gate of ra2 netshare.obj showed only the removed twin and its "%08X" string.
  Please close the matching REMATCH.md entry (Random_Map_Digest STEERING pointer local).

## Signature corrections from claimed-caller evidence (not steering)
- 0x1b9740 `Guest_Start_Game(int load_game)` (was `()`). The claimed m85 Net_Join_Dialog passes 0 / 1 in ecx; the body does
  not read the parameter. The claim body is unchanged.
- 0x1c5ba0 `bool Is_Slot_Tag(Wstring const &)` (was int). The claimed caller tests al. The body is one `return a || ... || f;`
  expression; this is the natural bool form, not a steering form, and it gives the same bytes as the old int body.

- 2026-12-01: the Random_Map_Digest STEERING pointer local entry above (ra2 netshare Select_Random_Map) is CLOSED by twins6.
# vslots1 additions for REMATCH.md (2026-12-01)

No STEERING lines, COUNT ANCHORs or kind-3 constructs were added.

Name decisions to revisit in the rework phase:
- **ReferenceCounted::Is_Kind(int) const** (0x230ce0, vtable +0x4). This is an INVENTED NAME: no retail override, always false, no
  community name. The ra2 stubs had already used it.
- **BuildingClass::GotHijacked / UnitClass::IsUnderEMP.**
  - These are the slot 173 / 201 overrides, named after the base slot (count-neutral form). The bodies were formerly named
    Scatter_Incoming_Infantry / Is_Immobilized.
  - TechnoClass's base bodies keep those names and are bound by link aliases.
  - The end-phase choice of one name per slot is in PROPOSALS 1.
- **TechnoClass::GetLastFlightMapCoords / SetLastFlightMapCoords / IsParalyzed / Crash.**
  - These are header inlines defined after class BuildingClass in building.h, because EmptyCell is declared there.
  - Moving them (and EmptyCell) into techno.h is count-type (gate t1b).
# wonline2 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added or changed. The wonline.cpp COUNT ANCHORs are unchanged:
OnChannelJoin 2, OnGameStart 8, the Create_Game_Channel blocks and OnUserList's four loops. They were re-gauged after every
step and on the rebased final tree (result/evidence/gauges.txt).

## Notes for existing entries

- **netshare.cpp `NodeNameType * node = Session.Slots[i];` in Find_Slot_By_Name (REMATCH line "kind-1 STEERING; shifts the
  scratch-register rotation").** The function is now `Find_Slot` and is the CLAIMED out-of-line body of 0x1c2a60 (m85
  netshare.cpp, wonline2 claim move). The former ra2 claim body (now inline-only in src/ra2/netshare.cpp) has the same named
  local in the natural community form. The local is therefore the natural 1.001 shape, not a steering construct.
  - Proposal for the rework audit: relabel the m85 comment from "STEERING-COUNT (kind 1)" to a plain note, and close this
    REMATCH entry.
  - This was not edited here, because the m85 netshare.cpp text is count-sensitive for its inline callers. A comment-only
    change is neutral, but it was kept out of the batch to keep the batch small.

## Evidence of the rejected anchor route (for DEFERRED_TO_END "end-phase review of count anchors")

- Renaming only the Wstring overload in netshare.h (`Wstring_Hash(Wstring &)` -> `Compute_CRC`) ADDS an identifier while
  `Wstring_Hash(WideWstring &)` stays. That form:
  - broke the Print_CRCs canary (queue.cpp 0x221b90);
  - moved the OnChannelJoin and OnGameStart anchors. The exact pairs were 7/5, 8/4, 9/3, 10/2, 11/1, 11/12, 12/11 and 12/12
    (gauge/work_s2sweep*.txt).
- Removing that one overload line alone also broke Print_CRCs (probe t_hdr_rm1).
- The accepted form renames BOTH overloads to Compute_CRC, one identifier for one identifier. It is neutral for Print_CRCs and
  for all 366 wonline claims, so no anchor was re-tuned. Its OnChannelJoin window is still 2, 10 and 11, and its OnGameStart
  window is 1 and 5-9 (gauge/work_s2bsweep.txt).
# vtpick1 REMATCH additions (2026-12-01)

No STEERING line, COUNT ANCHOR, kind-2 or kind-3 construct was added. These entries record the labelled source decisions for
the rework phase.

| file | change | evidence | rework note |
|---|---|---|---|
| src/m85/include/slider.h | SliderClass::Action / Draw_Thumb moved from protected to public (labelled `level-2 1.001`) | the claimed SLIDER.CPP bodies 0x27a240 / 0x27a350 are decorated public (`UAE`); one SliderClass vtable name per slot | the 1.001 access is unknown: RTTI does not record it. The WW original style is protected. Revisit together with the GadgetClass / GaugeClass access twins (PROPOSALS 5). |
| src/m85/include/connect.h | ConnectionClass constructor takes `unsigned long` retry_delta / max_retries / timeout (labelled) | the claimed constructor 0x810c0 is `...HHHGKKKH` | none |
| src/ra2/Connect.CPP | Send_Packet's last argument `int flags` (was unsigned char); slot 6 renamed Virtual_06 -> Discard_Undeliverable_Packets (claim renames, same bytes) | the claimed m85 overrides IPXGlobalConnClass::Send_Packet 0x123b60 (`...HHH`) and ::Discard_Undeliverable_Packets 0x1239f0 | none |
| src/ra2/NullMgr.CPP | the ConnectionClass stub's Send_Packet takes `int flags` | the same as Connect.CPP | none |

Link-only change: m85 slider.cpp and connect.cpp leave the link (link_exclude.json, with reasons). They are claimless 1.006
copies whose pick-any vtable / `??_G` were executed instead of the claims.
# mpcoop1 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, KIND-3 or ORIGINAL BUG line was added or removed. Nothing for REMATCH.md.

For the rework (information only):
- MultiplayerGameMode::SpawnBaseUnits(HouseClass *, unsigned) is the 1.001 form chosen by the byte gate (claimed caller
  GenerateUnits 0x1b45d0). The unclaimed ra2 Create_Starting_Forces, a twin of GenerateUnits, now passes the value instead of
  the address of `money`. The parameter is unused in the base, so behaviour is unchanged.
- FreeForAll has no IsSkirmishAllowed override in 1.001 (retail slot 12 = base 0x5b3ec0). A later 1.006 back-port would
  re-add it.
# twins7 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR or kind-3 construct was added or changed. No bridge macro is left.

Before the mpcoop1 rebase, m85 mpcoop.cpp still called `Send_Host_Option`, and a labelled temporary
`#define Send_Host_Option Send_Public_Game_Options` in netshare.h had been gated. After mpcoop1's integration (P 13:09Z)
mpcoop.cpp has no such call any more. The step was replayed without the macro, and the 17 netshare.h includers + the canaries
stayed exact and whole-object SAME.

## Notes (no action)
- m85 netshare.cpp: `inline bool __fastcall Is_Real_Player(...)` is the dedupe copy of the claim in ra2 netshare.cpp (0x1c2da0).
  Every m85 use is inlined (scripts/refs.py), so no out-of-line copy is emitted.
- ra2 SendFile.CPP Find_Local_Scenario: the 4th parameter `official` is unread in 1.001, while the 5th `checkcd` drives the
  CD request. The names follow the m85 / TibSun source. The callers push the official byte and the check-CD flag.
- ra2 WOLPersonaInformation.cpp: the former `namespace WOL {` / `}` lines are comment lines, so that `__LINE__` (line 665)
  stays unchanged.
# vtpick2 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, KIND-3 or ORIGINAL BUG line was added. Entries for the rework list:

- **ra2 SURFACE.H / TU_75F270.cpp (XSurface):** Draw_Line / Draw_Rect / Fill_Rect now use the m85 decorations (`const &`, `int color`)
  as the vtable owner does; 4 claim renames, same bytes. The 1.001 parameter types are not proven by the binary either way (int vs
  unsigned color and const vs non-const references emit the same code here). Rework: one Surface declaration for both trees.
- **ra2 NullMgr.CPP / ModemGst.cpp / ModemHst.cpp:** ConnManClass / NullModemClass Response_Time `unsigned int`, Reset_Response_Time(bool),
  Set_Timing(unsigned int x3, bool), Set_External_Timing (was Set_Default_Timing); from m85 connmgr.h, proven by the claimed
  IPXManagerClass overrides. Rework: drop the ra2 stub copies of ConnManClass in favour of connmgr.h.
- **ra2 WDTGameOptions.cpp:** FlagGameOption::Create takes `unsigned int mask` (like MapSizeGameOption::Create) and GameOption::Is_Fixed is
  now Is_User_Modifiable (m85 wdtnet.h name; the claimed caller wdtconflict.cpp decides). The ctor stays `int mask` (claim 0x31d750).
- **m85 gadget.h / control.h / gauge.h:** access labels moved so the claimed public virtuals are public; decoration only. A labelled
  `public:` comment line replaces a blank line, line counts kept.
- **Removed twin bodies (labelled `// level-2 1.001: vtpick2: removed ...`, line count kept):** m85 xsurface.cpp x4, ra2 TU_75F270.cpp x2,
  m85 gadget.cpp x3, m85 nullmgr.cpp x3. The TU_75F270.cpp header comment still lists Draw_Line(cliprect) / Fill_Rect(cliprect) as open
  ra2 attempts; those attempts are now removed in favour of the matching m85 claims.
- **Link exclusions:** m85 control.cpp, gauge.cpp, wdtgameoptions.cpp (claimless 1.006 copies, reasons in link_exclude.json).
# coop2 REMATCH additions (2026-12-01)

None. coop2 added no STEERING, COUNT ANCHOR, KIND-3 or ORIGINAL BUG line.

All edits are byte-neutral:
- one struct tag renamed to its RTTI name;
- a header that declares the claimed classes;
- call-name ports;
- twin and dead-code removals marked `// level-2 1.001: coop2: ...` (line count kept).

All 167 claims of the 5 gated TUs stay exact.
# exec2 REMATCH additions (2026-12-01)

No STEERING line, kind-2 COUNT ANCHOR or kind-3 construct was added. Labelled removals (line count kept):
- src/m85/src/conquer.cpp: `// level-2 1.001: exec2: 1.006 twin of the claimed ra2 Conquer.CPP Fetch_Techno_Type 0x4829a0 removed`.
- src/m85/src/gadget.cpp: `// level-2 1.001: exec2: 1.006 twin of the claimed ra2 GADGET.CPP GadgetClass::Is_Enabled 0x4ced40 removed`.
- (follow-up batch) src/m85/src/smudtype.cpp: `// level-2 1.001: exec2: 1.006 twin of the claimed ra2 TU_67D300.cpp SmudgeTypeClass::Init 0x67d6e0 removed`.
Declaration choices recorded for the rework (decoration unification, no runtime effect):
- ra2 Conquer.CPP Fetch_Techno_Type returns `TechnoTypeClass const *`; ra2 GADGET.CPP Is_Enabled returns bool (callers test al);
  ra2 TU_67D300 SmudgeTypeClass::Init(TheaterType).
- ra2 MPScore.cpp / CampScor.cpp struct MPScoreRecord -> MPlayerScoreType (RTTI name); MPCoop.cpp stubs CampaignScoreClass /
  CampaignEndScoreClass (RTTI names) and Get_Selected_Scenario_Row (m85 netshare.cpp claim 0x1c0830).
# link9 additions for REMATCH.md (2026-12-01)

## End-phase COUNT ANCHORs (kind 2, traced; AGENTS rule 22)
- **src/m85/src/wonline.cpp** `extern int Online_Session_Return;`
  - Its uses (wonline, wolstart) became `Session.unknown_10` (1.001 0x00A255D8 = Session + 0x10, m85 session.h; GUIDE W46).
  - The declaration is now unused. Removing it breaks claim 0x34cb20 (CChatEventSink::OnChannelJoin, offsets 0xd4d..0xd5b).
  - Kept, labelled `COUNT ANCHOR (end phase, link9)`.
- **src/m85/src/wonline.cpp** `extern int WDTScenarioID;`
  - Its use became `Session.TournamentTerritory` (1.001 0x00A255D0 = Session + 0x08).
  - Removing the declaration breaks claim 0x34e810 (CChatEventSink::OnGameStart, offsets 0x82..0x88).
  - Kept, labelled.
- Trace: removing either declaration was tested alone. Each breaks exactly the claim named above, and keeping both gives 366/366.
- Same family as link8's MuteSWLaunches / Session_Busy anchors.

## Link-closure bodies without a retail address (not 1.001 code)
- **src/ra2/LinkExtras.cpp**: `GenericNode::~GenericNode` and `GenericList::~GenericList`, with the m85 listnode.h bodies.
  - GAME.EXE has them only inlined into `??_G`.
  - The out-of-line copies exist only because eight src/ra2 stubs declare the destructors out of line, and their unclaimed `??_G`
    copies call them.
  - Rework: give the stubs the inline bodies (one shared header), then delete these two definitions.

## Typed storage choices in stubs
- **src/ra2/ModemHst.cpp** `MapSeedClass::MapDescription` is typed `char[0x100]`.
  - m85 has `wchar_t MapDescription[128]`. The char type matches this file's `MultiMission` description stubs.
  - The only user is the unclaimed near miss `Select_Random_Map`.
  - Rework: use the wide type together with the wide `MultiMission` / `Set_Description` signatures.
- **src/ra2/LinkGlobals.cpp** `ATL::CComModule` is a storage-only stub of 0x84 bytes (the VC6 ATL `sizeof`).
  - The retail spacing to the next keyed object is 0x88, so 4 bytes at 0xb0e86c stay unexplained (no key).
# port2 additions for docs/level2/REMATCH.md (rework phase)

None of these is a STEERING, COUNT ANCHOR or kind-3 construct. They are listed for the later physical merge of the split modules.

- **INLINE COPY bodies.** These are second source copies of a claimed out-of-line function, kept because a claimed caller in this TU
  inlines them in retail; they emit no symbol.
  - src/m85/src/modemgst.cpp: `inline ModemGuestDialogClass::DrawMessage` = Display_Message 0x195310 (claimed in src/ra2/ModemGst.cpp),
    inlined into Init_Dialog 0x193340.
  - src/m85/src/progress.cpp: `inline ProgressScreenClass::Text_Scheme() const` = Text_Scheme 0x216a40 (claimed in
    src/ra2/unnamed/TU_6166B0.cpp), inlined into Display_Progress 0x217be0.
  - The existing m85 modemhst.cpp / phoneed.cpp inline helpers (SetHouse, SetColor, Delete_Entry, ...) stay as before.

  In the rework, merge each module into one TU and drop the copies.
- **src/ra2/unnamed/BitFont.cpp.** `Header = (FontHeader *)Load_Data(filename);` (ctor 0x430f00, Load 0x4312b0). The loader's result
  type is BitFont::InternalData (m85 bitfont.h). FontHeader is the ra2 view of the same 0x24-byte struct and stays global because the
  claim Free_Font 0x431280 carries it in its decoration. The cast emits no code. In the rework, use one type
  (BitFont::InternalData) and rename the Free_Font claim with it.
- **src/ra2/unnamed/TU_6166B0.cpp.** `class ProgressScreenClass : public INoticeSource` with `double Progress` at +0x48, which was int
  X48 / X4C. This matches the m85 progress.h shape and is a layout fact, not steering.
- **Split classes.** ModemGuestDialogClass, ModemHostDialogClass, PhoneBookDialogClass / PhoneEntryDialogClass and ProgressScreenClass
  are each declared in an m85 header (m85 field names) and locally in the ra2 .cpp (ra2 field names), with identical layouts
  (offsetof probes, port2/work/probe). In the rework, keep one declaration.
# link10 additions for REMATCH.md / DEFERRED_TO_END.md (2026-12-01)

## REMATCH.md (labelled constructs, rework / end phase)

- **m85 connect.h:314 `extern ConnectionClass * PacketRouterConnection;`**: COUNT ANCHOR (end phase, link10).
  - It has no user left: the 3 claimed users now read `Ipx.LobbyChannel` (Ipx + 0x4C).
  - Replacing the line by a comment breaks Print_CRCs 0x221b90, AI_Build_Defense 0xf0690 and SidebarClass::Reposition_Sidebar
    0x2770d0 (canary gate s3c). With the line kept, all 6,320 claims of the 96 includers are exact.
- **m85 ipxmgr.h:316 `public: IPXGlobalConnClass *LobbyChannel; private:`**: an access change on one line, to give
  `Ipx.LobbyChannel` its readers.
  - The access change is byte-neutral in all 22 includers.
  - Rework: give the class a proper public accessor once inline bodies in shared headers are no longer count-sensitive.
- **m85 super.cpp:97 `#define MuteSWLaunches (*(int *)((char *)&Session + 0x2B0))`**: LINK ACCESSOR (link10).
  - It reads `Session.MultiplayerObserver` (Session + 0x2B0, the link8 offsetof probe of m85 session.h) without session.h, because
    including session.h there is count-type (link8: claim 0x291c40).
  - The old extern line is now a comment. Gate: 15/15 claims, whole object unchanged.
  - Rework / end phase: replace it by `Session.MultiplayerObserver` once super.cpp can include session.h. The macro depends on the
    1.001 layout: a non-VC6 build must use the member.
- **ra2 MPCoop.cpp:535 `namespace fastmath { double __cdecl sqrt(double value); }`**: a name unification (W18) for the old
  provisional `Square_Root`. 0x4ba080 is the claimed m85 fastmath.cpp `?sqrt@fastmath@@YANN@Z`.
  - The unclaimed twin `MPCooperative::Pick_Start_Cell` stays; see DEFERRED.

## DEFERRED_TO_END.md: known behaviour differences of the strict image (link10)

These are link-step definitions in src/ra2/LinkExtras.cpp. Each one is a separate object in the image until its user is matched.

| name | retail owner | users | difference in the image |
|---|---|---|---|
| Online_Session_State (int) | Session.TournamentState, Session + 0x0C = 0xa255d4 | claimed wonline / wolstart / ownrdraw (about 30 functions), near-equal stats Send_Statistics_Packet | **split state.** The claimed WOL code writes and reads this copy, while the claimed mapgen / netshare code reads Session.TournamentState. A tournament flag set by WOL code does not reach mapgen / netshare. Fix: convert the claimed users to Session.TournamentState (wonline is count-fragile) together with the Send_Statistics_Packet work. |
| GameHostName (char[64]) | not proven (1.006 0xb2a808) | near-equal Send_Statistics_Packet only | always empty; size provisional |
| g_WDTServerHost (char[128]) | not proven (1.006 0xb2ab00) | near-equal Send_Statistics_Packet only | always empty; size provisional |
| MPPlayers (DynamicVectorClass<NodeNameType *>, storage stub 0x18) | Session.Players, Session + 0x27e0 = 0xa27da8 | unclaimed LoadProgressMgr::Draw_It (no caller in the tree) | empty vector with no vtable; dead code in the image |
| Start_Talking_To, IPXAddressClass::Get_Node / Is_Same_Node / Set_Address(net,node,port) / Set_Port | none (1.006-only NAT code) | 1.006-only wonline Connect_Player_Pairs -> session Allocate_Player_Ports (no caller) | link-closure bodies (IPX forms; Start_Talking_To returns false); never reached. Removing the block is count-type on wonline claims 0x34cb20 / 0x34e810 (link9): end-phase count anchor |

### Executed twin kept: MPCooperative slot 41
In the strict link (finallink object order = first claimed RVA per TU), the linked `??_7MPCooperative` is **ra2 MPCoop.cpp's** copy
(o00104), not the claimed-constructor TU's (m85 mpcoop.cpp, o00272).
- Slot 41 runs the unclaimed ra2 twin `MPCooperative::Pick_Start_Cell` instead of the claimed m85
  `MPCooperative::AssignStartingPositionsToHouse` 0x1a0cc0.
- link10 tried the W26 removal of that twin. Then the slot ran the BASE `MultiplayerGameMode::Pick_Start_Cell`, which is worse, so
  the removal was rejected.
- Fix (end phase): one slot name for the whole hierarchy (ra2 Multiplayer.cpp `Pick_Start_Cell` vs m85 `AssignStartingPositionsToHouse`,
  W49), or make the claimed-constructor TU the first definer in the link order.
# port3 REMATCH additions (2026-12-01)

No STEERING line, no kind-2 COUNT ANCHOR and no kind-3 construct was added. No claim's bytes changed.

## INLINE COPY (rework phase: physical module merge)
- `src/m85/src/uicmnds.cpp` `inline void __fastcall Show_Player_Message(wchar_t const *, int)`: an INLINE COPY of the
  claimed ra2 `Show_Command_Message` 0x2ea8d0. The claimed m85 `Select_By_Cost` 0x2ecfe0 inlines it (its relocations name
  `Session.Messages.Add_Message`, not a call). No symbol is emitted. The only out-of-line m85 use (unclaimed
  `Select_All_Combatants`) now calls `Show_Command_Message`. Remove the copy when uicmnds is merged into one TU.

## Deferred low rows (bytes identical; no execution difference)
- ProgressScreen `Flag_Size` 0x216d70: m85 `(int *, int *)` vs the ra2 claim `(int &, int &)`. The claimed m85 Box_Size,
  Flag_Offset and Draw_Flag inline the m85 body, while Draw_Player calls it out of line. An INLINE COPY under the claim
  decoration would still emit a pick-any COMDAT next to the ra2 claim, so this one is left for the physical merge.
- ProgressScreen `Set_Graphic_Data(char const *, char const *, ConvertClass *)` 0x216ae0 vs the ra2 claim
  `Set_Shape(char const *, void *, int)`. The m85 types are the meaningful ones: the second argument is a title-page name,
  and the third is the bar drawer. Proposal: give the ra2 claim the m85 typed name (a claim rename in TU_6166B0) instead of
  copying the provisional `void *` / `int` into m85.

## Observation for the final-exe RTTI check (non-game data)
- `??_R3` (class hierarchy descriptor) attribute bit 0x4 is not a function of the source alone. It changes with the compile
  path and with unrelated header text:
  - `??_R3TechnoClass@@8`: 5 in P's full-check object, 1 when the same source is compiled at a scratch path;
  - `??_R3MechLocomotionClass@@8` and `??_R3RocketLocomotionClass@@8`: 1 in orig, 5 after port3's two-line tab.h rename,
    and 1 again with the old tab.h.

  Retail GAME.EXE has 1 for Mech, Rocket, Tunnel and Techno (read from the COLs). Such flags belong in a link-step check or
  patch of the RTTI data against GAME.EXE (rule 22: non-game part). They are not a reason to steer source text.
# split1 REMATCH / DEFERRED additions (2026-12-01)

## REMATCH.md rows
- **PowerClass pip shape (split1):** ra2 Power.CPP's static members are named `PowerPipShape` / `PowerPipShapeAllocated` (private),
  the m85 power.h decoration, so that the claimed m85 Draw_It and the claimed ra2 Init_For_House / DisposeOfArt use one object
  (0xa5e474 / 0xa5e478). The 1.001 name is unknown (TS: PowerShape; 1.006: PowerPipShape). m85 power.cpp no longer defines them.
  Rework: one PowerClass declaration when the power module is merged.
- **MPCoop.cpp Seed (split1):** vt_entry_88 reads the global `Seed` (0xa2897c) instead of the stub member Session.Field33B4, which
  lay past the end of SessionClass. Plain readable code; no steering.

## DEFERRED_TO_END.md rows
- **Online_Session_State (split1 trial):** Session.TournamentState conversion tested: wolstart 15/15, ownrdraw 243/243 with the
  extern kept as `COUNT ANCHOR (end phase)`, wonline 364/366 (WOL_Wait_Callback 0x332a40, Pick_Lobby 0x3384e0 break: codegen, the
  Session base is reused). Not delivered; proposed link-step label at Session + 0x0C (PROPOSALS 2). Until then the image has two
  copies: LinkExtras (wonline, wolstart, ownrdraw, stats) and Session.TournamentState (mapgen, netshare: read only, always 0).
# sizes1 REMATCH additions (2026-12-01)

- src/ra2/LinkGlobals.cpp sin_tab[10244] / asin_tab[4100] / tan_tab[4100] / atan_tab[4098]: the extent is the retail spacing to
  the next table. The init loops prove only N+1 entries (atan N+2); the 3 / 0 trailing entries are retail zeros. In the rework,
  the readable fastmath source may declare them as SIN_TABLE_EXTENT + 4 etc. in fastmath.cpp (1.001 had them in an asm data file;
  1.006 has the same spacing).
- src/m85/include/wolapi.h: IChatEvent / IDownloadEvent / INetUtilEvent are declared in `namespace WOL` (retail RTTI), each
  followed by `using WOL::<name>;` on the closing line. The using-declarations keep the TibSun-style unqualified uses in
  wonline.cpp. In the rework, qualify the uses and drop the using-declarations if wanted (not count-tested).
- Not changed, recorded: the 12 biased end-pointer extent rows and the TU_5A4120 negative-addend references are correct as written
  (evidence/biased_end_pointer_rows.json, mpmath_negative_bias.json).
# cleanup1 REMATCH / DEFERRED additions (2026-12-01)

## Steering removed
- **ra2 TU_5301B0.cpp Put_Char_Message.** The STEERING member-pointer local for the out-of-line Put_Key_Message call is
  replaced by a plain call. The body now lives only in m85 keyboard.cpp, so VC6 cannot inline it, and the claim is exact.
- **ra2 TU_5301B0.cpp Put_Mouse_Message.** The body was removed together with its STEERING member-pointer line, and the claim
  moved to the byte-equal m85 keyboard.cpp body, which needs no steering.

## End phase: count-type (candidates for COUNT ANCHOR, final-exe list)
- **m85 foot.h `virtual bool On_Ground(void) const override;` (1.006 override; absent in 1.001).**
  - Retail slot: ObjectClass::On_Ground 0x5cda70.
  - Removing the declaration moves Print_CRCs 0x221b90 and AI_Build_Defense 0xf0690. A same-place non-virtual declaration
    keeps both.
  - Ready batch: result/batch_anchor_footunit.
- **m85 unit.h `virtual int Get_Max_Speed(void) const override;` (1.006; absent in 1.001).**
  - Retail slot: TechnoClass::Get_Max_Speed 0x6ce400.
  - Same canaries and the same remedy as On_Ground, in the same batch.
- **m85 _house.h ScoutStruct copy constructor.**
  - Retail folds VectorClass<ScoutStruct>::GetItem with VectorClass<SubzoneConnectionStruct>::GetItem at 0x4f6220, so
    1.001 copies ScoutStruct member-wise (dword + byte).
  - Adding `ScoutStruct(ScoutStruct const & that) : House(that.House), IsScouted(that.IsScouted) {}` makes house.cpp's
    GetItem identical but moves Reposition_Sidebar 0x2770d0.

## ORDER_PLACED
- **0x282670 SurfaceCache_Unreferenced_682670 (m85 srfcache.cpp).**
  - The body is `xor al, al; ret 0Ch`, between DrawTrans and DrawMasked, with no reference in GAME.EXE.
  - The name and `__stdcall (void const *, void const *, unsigned)` signature are placeholders that give the same bytes as a
    3-argument thiscall.
  - It was claimed as XSurface::Fill_Rect_Trans before (retail slot body 0x75fff0). Promote or rename it when a clue
    appears.

## Open high rows (not fixed here)
- **0x533b70 / 0x534f10 / 0x5350b0 (ldprgmgr): waits for the LdPrgMgr.cpp unit.** The claimed m85 Draw inlines Draw_Area_Text
  at some sites and calls it at others.
- **0x5a0cc0 / 0x5b43c0 (slot 41):** see PROPOSALS 2.
- **0x614da0 (Help_Text):** see PROPOSALS 3.
- **0x486e60 (BlitForward):** see PROPOSALS 4.
# trace1 REMATCH / DEFERRED additions (2026-12-01)

## COUNT ANCHOR (end phase, traced), delivered in batch_all

- **m85 foot.h `bool On_Ground_Anchor(void) const;`**
  - It replaces the 1.006 override `virtual bool On_Ground(void) const override;`. 1.001's FootClass, Infantry, Unit and
    Aircraft slots, and AircraftClass::On_Ground's base call, are ObjectClass::On_Ground 0x5cda70.
  - The body is removed from foot.cpp.
  - Deciding stage: the C1 symbol sequence number (FE record +0x28).
    - Removing the declaration lowers it by 2 for every later symbol of the TU.
    - C2 numbers the named register webs from it. The R28 piece ids and the ascending-id latch reloads (R27) then swap
      two loads in Print_CRCs 0x221b90 (0x9a8, 0xb9e) and AI_Build_Defense 0xf0690 (0x332).
    - C2 symbol IDs, commutative sorts, the split free list and scheduler priorities are unchanged.
  - Natural forms tested and failed:
    - using-declarations;
    - Print_CRCs without its `ahead` snapshot;
    - without the Debug_Window_Get_Page redeclaration;
    - both;
    - house.cpp without the MuteSWLaunches anchor;
    - own loop counters.
  - Neutral forms (FE delta 0):
    - the non-virtual anchor;
    - the anchor with a long name;
    - a plain `virtual` redeclaration (rejected: it keeps the 1.006 slot).
  - Evidence: trace1/result/trace/TRACE.md.
- **m85 unit.h `int Get_Max_Speed_Anchor(void) const;`**
  - It replaces `virtual int Get_Max_Speed(void) const override;`. The retail UnitClass slot is TechnoClass::Get_Max_Speed
    0x6ce400.
  - The body is removed from unit.cpp.
  - Same deciding stage, victims and tests as On_Ground. R_both (both removed) gives -4, and both victims move.
- **Re-gauge rule:** any later declaration change before queue.cpp's Print_CRCs or house.cpp's AI_Build_Defense in these
  TUs' include order can need a new anchor size. Check with fetrace FE +0x28 deltas.

## Final-exe list (count-type, end phase, traced; not delivered)

- **m85 _house.h ScoutStruct copy constructor (GetItem fold 0x4f6220).**
  - `ScoutStruct(ScoutStruct const & that) : House(that.House), IsScouted(that.IsScouted) {}` makes
    VectorClass<ScoutStruct>::GetItem the retail member-wise copy.
  - It adds 2 C1 symbol numbers in every _house.h includer (deciding stage as above).
  - Reposition_Sidebar 0x2770d0 lea operand registers swap at 0xe2. This is compensated exactly by the existing COUNT
    ANCHOR 30 -> 29 dead locals.
  - The 153-TU includer gate also moves:
    - OwnerDraw::Control_Proc 0x1e6550;
    - WinMain 0x283970;
    - wonline 0x334590 and 0x34e810.
  - Kept for the end phase, to fix together with those TUs' count anchors.
  - Evidence: trace1/result/trace/TRACE.md section 2, gate_GA_with_scout.log.

## Stale symbol key

- `?On_Ground@FootClass@@UBE_NXZ -> 0x5cda70` (autobound) has no reference after the batch. It is proposed for removal
  with force_unused and the GF gate report.
# high2 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. The form notes below are for the rework phase.

- **Slot 41 explicit result form (MultiplayerGameMode hierarchy).**
  - `Cell * AssignStartingPositionsToHouse(Cell * result, int, DynamicVectorClass<Cell> *, unsigned char *)` is the m85 form. It is kept because the by-value form `Cell Pick_Start_Cell(int, DynamicVectorClass<Cell> &, bool *)` is count-type in m85 multiplayer.h / mpcoop.h (gates T1, X1: AI_Build_Defense 0xf0690, OnChannelJoin 0x34cb20).
  - Rework: a non-VC6 build can return Cell by value. The ABI is identical.
  - Readability note: in ra2 Multiplayer.cpp and MPCoop.cpp, the callers keep `Cell result; Cell cell = *AssignStartingPositionsToHouse(&result, ...)` on one line so that `__LINE__` stays unchanged.
  - In TU_5A7F90 (MultiplayerSiege), `Cell result;` is declared with the function's other locals. This declaration position matches retail's frame; the in-loop position does not.
- **CCToolTip::ToolTip_Text (m85 cctooltip.cpp).** It casts the now-wide `Map.Help_Text(id)` to `char const *`, because the ToolTip hierarchy still uses char. Rework: make ToolTip_Text `wchar_t const *` (high2 PROPOSALS 4).
- **BLIT_INSTANCES.cpp `inline` assembly specializations.** BlitTransXlat<unsigned short> and BlitTransLucent50<unsigned short> are `inline` as in Westwood's TibSun blitblit.h. This is original form, not steering: an inline definition is a pick-any COMDAT next to the m85 instances.
# ldprg1 REMATCH / DEFERRED updates

## Close in REMATCH.md
- Line ~690, link-step table row **MPPlayers** (storage stub, user: unclaimed LoadProgressMgr::Draw_It): CLOSED by ldprg1.
  Draw_It was the unclaimed twin of the claimed m85 Draw 0x133e50 and is removed; the LinkExtras.cpp stub and its three
  symbol keys are removed; the claimed Draw reads Session.Players directly.
- Line ~788, **0x533b70 / 0x534f10 / 0x5350b0 (ldprgmgr): waits for the LdPrgMgr.cpp unit**: CLOSED by ldprg1. Create is the ra2
  claimed body under the decoration scenario.cpp calls (class LoadProgressMgr, the RTTI name). The claims of Draw_Area_Text 0x134f10
  and the Deconstruct_Hicolor_Pixel COMDAT 0x1350b0 moved to the m85 bodies that the claimed Draw executes (and partly inlines).
  The same applies to the low rows 0x134d60 / 0x134de0 / 0x134e50; 0x133dc0 / 0x133df0 / 0x135000 are ra2 renames. Codetwin high 4 -> 1.
- "Deferred low rows", **ProgressScreen Flag_Size 0x216d70**: CLOSED by ldprg1 without a physical merge. The claim moved to the
  byte-identical m85 progress.cpp body (`(int *, int *)`), which the claimed callers inline or call; the ra2 TU_6166B0 copy had
  no caller and is removed.

## Close in DEFERRED_TO_END.md
- Line ~276, **LoadProgressMgr::Draw_It (unclaimed): Point2D base-class order**: Draw_It no longer exists (removed as a twin). POINT.H's
  standalone Point2D form stays as is; its comment names a removed reason (PROPOSALS 3).

## New entries
- None. No STEERING line, COUNT ANCHOR, kind-2 or kind-3 construct was added.
- Labels added in source (all `// level-2 1.001: ...`): INLINE COPY (ldprg1) on five m85 ldprgmgr.cpp bodies (Create,
  Get_Row_Width, Load_Mixes, Release, Unknown_Virtual_0: no emitted symbol; the ra2 definitions are the claims). Remove these copies
  when the module is merged into one TU (rework phase, next to the other INLINE COPY entries).
# REMATCH.md addition (repack2, 2026-12-01): repack patches as original source + table

Proposed section for P/docs/level2/REMATCH.md (append; rows only, no change to other rows).

## Repack patches (AGENTS rule 15): original 1.001 source, patched after linking

These functions and the one literal are written as the ORIGINAL 1.001 source, labelled `// level-2 1.001: REPACK PATCH <rva> <what>`.
Every in-place edit of the repack is an entry of `metadata/level2_repack_patches.json`. level2_check checks the claims against
GAME.EXE with the table reverted (unpatched-image mode). In the rework phase, decide per row whether the repack behaviour (no CD)
is wanted. It is not 1.001 behaviour, so a modern build should provide the same result through a clean option, not through these
patches.

| rva | function / data | TU | table entries | bytes | status |
|---|---|---|---|---:|---|
| 0x917f0 | CopyProtection::CheckProtectedData | copyprotection.cpp | 0x917f0 | 3 | table function; matches in unpatched mode (optional claim delivered) |
| 0xd2010 | GetCDClass::GetCDClass | getcd.cpp | 0xd2058 0xd2084 0xd208b | 11 | table function; matches in unpatched mode (optional claim delivered) |
| 0x981c0 | DiskSwap::Get_Disk_ID | diskswap.cpp | 0x981c0 | 14 | MATCHED_WITH_REPACK_PATCH (was asm of the shipped bytes) |
| 0x983a0 | DiskSwap::Force_Available | diskswap.cpp | 0x983d4 (+ operand fixups to RepackNoCD_LastDisk) | 31 of 32 | MATCHED_WITH_REPACK_PATCH (was asm) |
| 0x309c50 | VolumeCheck | volinfo.cpp | 0x309ca8 0x309ce1 0x309d06 0x309d40 0x309d88 | 17 | MATCHED_WITH_REPACK_PATCH (was asm) |
| 0x3bd334 | literal `"%c:\\"` (??_C@_04POLC@) used by Get_Disk_ID and 5 CDControlClass functions | cdcntrl.cpp | 0x3bd334 (data) | 4 | original literal; content checked in unpatched mode |

Non-game, not a row of this table:
- `_RepackNoCD_LastDisk` (VA 0xB11EE0, .data page slack) is defined in `src/m85/src/asm/repack_nocd.asm`, labelled LINK STEP. It is
  used only by the patched bytes of entry 0x983d4. Link it only in a placement-free build that applies the table.
- Westwood's post-link build stamp (BuildNumber 0x3c39a0, BuildDate 0x3c39e0): this is genuine 1.001, not a repack change. It goes into a separate stamp list
  (proposal `level2_link_stamp_PROPOSED.json`).

Removed by repack2: the wrong comment in cdcntrl.cpp that called `".\\"` the original format string, and the asm of the shipped bytes
of the three functions (repack_nocd.asm, 2026-11-21 .. 2026-12-01).
# data5 REMATCH additions (2026-12-01) - rework notes, no steering

- `src/m85/src/event.cpp` EventClass::EventLength: PACKET_TIMING is the literal `48` (1.001 value at 0x7c16f2; 1.006 uses 64).
  No union member of 48 bytes is declared; replace the literal by `size_of(EventClass, Data.PacketTiming)` once that event's
  payload struct is recovered.
- `src/m85/src/netshare.cpp` PlayerColorTable: 1.001 colours (differ from 1.006). A modernised build that back-ports 1.006
  must choose deliberately.
- `src/m85/src/drv_dsnd.cpp` _AUD_system_master: `mmioFOURCC('A','U','D','m')` (needs <mmsystem.h> through windows.h; a
  non-Windows build needs an equivalent byte-order macro).
# claim3 REMATCH additions

None. No STEERING, STEERING-COUNT or COUNT ANCHOR line was added. The only casts added are source forms with a reason:
- LINK.CPP `Add((LinkClass &)link)`: the m85 / Westwood body text of LinkClass::operator=(LinkClass const &);
- SLIDER.CPP `(ShapeSet const *)MixFileClass::Retrieve(...)`: replaces the previous `(void *)` cast for the typed parameter.
The removed twin bodies carry `// level-2 1.001: unclaimed 1.006 twin removed (claim3): <function> <VA> is the claim in <TU>`.
# init1 REMATCH.md additions (2026-12-01)

## COUNT ANCHOR (end phase, rule 22)

- `src/m85/include/firewall.h` FirewallHelperClass: `FirewallHelperClass(void);` is kept for every includer except firewall.cpp
  (`#ifndef RA2_FIREWALL_NO_CTOR`; firewall.cpp defines the macro and no longer defines a constructor). 1.001 has no constructor:
  its CRT table has no initializer for FirewallHelper (all 3,582 entries are claimed, none in this module). The declaration has no
  definition and no runtime effect; it is load-bearing: removing it moves wonline CChatEventSink::OnChannelJoin 0x34cb20 and
  OnGameStart 0x34e810 (init1 gate g1: 984/987, both not_matched; with the anchor g2: 957/957). Rework: drop the declaration and
  re-gauge wonline when the wonline count anchors are revisited (L144).

## Removed 1.006 constructs (no REMATCH action; listed for the rework)

- terrtype.cpp `_OccupyLists` (file static, never read), building.cpp `UnitRepairFacilities`, wolpersonainformation.cpp
  `DefaultProfileSection` (Wstring "_Default_"), WDTGameOptions.cpp `WDTGameOptionsUnknown` (16-byte static = wdthistory's
  ZeroRect at 0xb0d1e8): their initializers ran at startup and 1.001 has none.
- RA2_GEO_DROP bits added in 14 claimless and 26 claimed m85 TUs (labelled `init1 2026-12-01`): header-static copies without a
  1.001 initializer in that module.

## Open (not changed)

- wonline.cpp `static CDTimerClass<SystemTimerClass> KeepAliveTimer[MAX_PLAYERS]` (`_$E352` + atexit `_$E350`): 1.001 has no
  initializer for it; read only by the unclaimed Resend_Pending_Requests / Queue_Peer_Timeout. Decide its 1.001 home (a POD
  timer array, or a member of another object) when those two functions are matched.
# names4 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. New LINK labels (rework phase: remove the twin text entirely
when the m85 / ra2 module split is merged):
- src/m85/src/keyboard.cpp: Check, Peek_Element, Put_Element, Is_Buffer_Full, Is_Buffer_Empty made `inline` (LINK names4); claims
  are the TU_5301B0 bodies 0x130530 / 0x130b80 / 0x130ba0 / 0x130be0 / 0x130c00.
- src/m85/src/bitfont.cpp: Set_Clip, Set_Bounds `inline`; Clip_Rect `#if 0` (an inline copy would be expanded into the claimed
  Print_Char / Lock); claims 0x31310 / 0x31320 / 0x31ec0 in src/ra2/unnamed/BitFont.cpp.
- src/m85/src/super.cpp: Impatient_Click and Can_Place `#if 0`; claims 0x292d20 / 0x292ec0 in src/ra2/Super.CPP.
- src/m85/src/smudtype.cpp: SmudgeTypeClass::From_Name `#if 0`; claim 0x27d690 in src/ra2/unnamed/TU_67D300.cpp.
- src/m85/src/tooltip.cpp: Activate, IsToolTipShowing `inline`; claims 0x2e0740 / 0x2e11a0 in src/ra2/ToolTip.cpp.
- src/ra2/unnamed/BitFont.cpp: `struct LTRBStruct : public tagRECT {}` (the m85 type name of the RECT edges, for the decoration);
  Clip_Rect binds its pointer parameters to the former RECT references (`RECT & result = *out; ...`), same body otherwise.
# merge5 REMATCH.md additions (2026-12-01)

No new STEERING (kind 1), COUNT ANCHOR (kind 2) or kind-3 construct. All changes use real names and remove duplicates.

## Header mechanism (rework phase)
- `src/ra2/GAMECONST.H`: preprocessor guards for a TU whose module-start constants another TU of the same module emits:
  `RA2_GAMECONST_NONE` (Event.CPP, TU_436920.cpp, Ion.cpp), `RA2_GAMECONST_KEEP_CELL_NONE` (Ion.cpp keeps CELL_NONE),
  `RA2_GAMECONST_NO_CELL_NONE` (TU_67D300.cpp). Under RA2_GAMECONST_NONE the header declares LEVEL_LEPTON_H and
  BRIDGE_LEPTON_HEIGHT (declarations only, for Ion.cpp's never-emitted CellClass::Height). Same role as the m85 RA2_GEO_DROP
  bits; the rework replaces both with one module-local constants header per module.

## Removed 1.006 / inferred constructs (no REMATCH action; listed for the rework)
- queue.cpp `QueueCellNone` (INFERRED anonymous-namespace zero cell): it is the module's CELL_NONE.
- ionblast.cpp `IonBridgeLeptonHeight`: it is the module's BRIDGE_LEPTON_HEIGHT (same retail address 0xa39be0).
- anim.cpp `RA2_GEO_LATE (GEO_RECT_NONE)`: anim's RECT_NONE is its first initializer.

## Open (not changed; RESULT_SUMMARY "Still extra")
- wonline `_$E2`, mapgen `_$E7`: LEVEL_LEPTON_H copies without a 1.001 initializer; dropping them is count-type (shared 0.5
  literal). sidebar `_$E23`: second zero rectangle; dropping GeoZero is count-type. Final-exe list candidates after a stage trace.
- beacon / super / progress: one object read by claims of two TUs (needs a function move).
# kbfix1 REMATCH additions (2026-12-01)

## LINK labels changed (no steering, no count anchor)
- **m85 keyboard.cpp WWKeyboardClass::Peek_Element / Put_Element / Is_Buffer_Full / Is_Buffer_Empty** (0x130b80 / 0x130ba0 /
  0x130be0 / 0x130c00): now the claimed real out-of-line definitions (the `inline` keyword and the names4 LINK twin labels removed).
- **ra2 TU_5301B0.cpp, the same four**: `inline` INLINE-ONLY copies, labelled `// level-2 1.001: LINK kbfix1`. They exist only
  because the split-TU layout separates them from TU_5301B0's inlining callers (Check, Put_Char_Message, Fill_Buffer_From_System,
  Clear). Rework / module merge (PROPOSALS 1): removed when the keyboard module becomes one TU.
# names5 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. New LINK labels (rework phase: remove the twin text entirely when
the m85 / ra2 module split is merged):

- src/m85/src/uicmnds.cpp: `Set_Type_Select_Mode(unsigned)` is now `inline void Set_Last_Command(int)` (same body; the claim is
  0x2eb5e0 in src/ra2/UICmnds.cpp; Select_By_Cost expands it, no copy is emitted); `Is_Player_Alive_Unit_Of` body `#if 0`,
  declared as `bool Is_Type_Match(TechnoClass *, void const *)` (claim 0x2ebfe0; only its address is used here).
- src/m85/src/object.cpp, tactical.cpp: declaration `void Set_Last_Command(int)` (was Set_Type_Select_Mode(unsigned)).
  src/m85/src/conquer.cpp still declares the old name but never uses it (left untouched: an unused declaration).
- src/m85/src/terrtype.cpp: `TerrainTypeClass::From_Name` `#if 0` (claim 0x2da7d0 in src/ra2/unnamed/TU_6D9E50.cpp, renamed from
  Find_Index; `enum TerrainType { TERRAIN_NONE = -1 }` added on an existing line there).
- src/m85/src/conquer.cpp: `VQ_From_Name` `#if 0` (claim 0x82c00 in src/ra2/Conquer.CPP, renamed from Name_Index_482C00;
  `enum VQType { VQ_NONE = -1 }` added on an existing line there).
- src/m85/src/tooltip.cpp: `ToolTipManager::Reset` `#if 0` (claim 0x2e1050 in src/ra2/ToolTip.cpp, slot 2, renamed from
  Erase(ToolTipText &) to Reset(ToolTipText const *); the two internal calls pass `&Info`).
- src/m85/src/bitfont.cpp: `BitFont::Char_Data` made `inline` (the claims of this TU expand it; it is not emitted). The out-of-line
  body is the claim 0x31d40 in src/ra2/unnamed/BitFont.cpp, renamed from `Get_Char_Data() const` to `unsigned char * Char_Data()`;
  the ra2 inline-only helper formerly named Char_Data is now `Char_Bitmap` (no symbol; one-for-one identifier rename).
- src/m85/src/xsurface.cpp: XSurface::Get_Pixel, Put_Pixel, Fill and the three Blit_From bodies `#if 0` (claims 0x35fb10,
  0x35fb60, 0x360760, 0x3607a0, 0x360840, 0x3609a0 in src/ra2/unnamed/TU_75F270.cpp, renamed to the m85 decorations in
  src/ra2/SURFACE.H). Four explicit instantiations (`template class BlitPlain<unsigned char>;` ... `BlitTrans<unsigned short>`)
  keep the blitter templates that the compiled-out Blit_From body instantiated (the claim BlitTrans<unsigned char>::BlitForward
  0x3612c0 lives there); they add the eight unclaimed template ctor / dtor COMDATs (pick-any). Rework: when xsurface.cpp and
  TU_75F270.cpp are merged, the real Blit_From body instantiates them again and the explicit instantiations go.
- src/ra2/unnamed/TU_75F270.cpp: `XSurface::Get_Pixel` is const and locks through `((Surface *)this)->Lock / Unlock` (the m85
  xsurface.cpp / Westwood form); the 7-argument Blit_From passes `(Surface &)from` to the claimed Blit_Trans / Blit_Plain,
  whose decorations keep a non-const source.
- Caller stubs (no twin): src/ra2/Init.CPP (TypeList<T>, Get_First_Ownable, SidebarClass::StripClass::Has_Buildables,
  bool Write_PCX_File(FileClass &, ...)), Multiplayer.cpp (TypeList<T> : DynamicVectorClass<T>, Get_First_Ownable with a
  `(UnitTypeClass *)` cast of the const result), MapSel.CPP (MSPrintAnim::Word_Wrap, short MapChoice::Get_Stage_ID),
  WDTSel.cpp (MSAnim * Territory::Remove_Target_Anim), Beacon.CPP (MixFileClass::Retrieve), BitText.cpp (unused Char_Data
  declaration).
# names6 REMATCH additions (2026-12-01)

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. New LINK labels (rework phase: remove the twin text entirely when
the m85 / ra2 module split is merged):

- src/m85/src/uicmnds.cpp: the four remaining twins are now `inline` same-body copies under the claimed src/ra2/UICmnds.cpp
  decorations: `Collect_Visible(TechnoFilterFunc, void const *)` (claim 0x2eb850, was Collect_Visible_Technos(TechnoTest, int)),
  `Collect_Selected()` (0x2eb930, was Collect_Selected_Technos), `Find_Name(DynamicVectorClass<char const *> &, char const *)`
  (0x2ebaf0, was Find_Name_Index(... const &)), `bool Is_Own_Active_Unit(TechnoClass *, void const *)` (0x2ecc20, was
  int Is_Selectable_Player_Techno(TechnoClass *, int)). New typedef `TechnoFilterFunc` (bool (__fastcall *)(TechnoClass *, void const *)).
  The TU still emits all four as pick-any COMDATs (out-of-line calls / address taken); finallink `--pickfix` (names5 NODUP rule)
  retires them next to the NODUPLICATES claims. The emitted Is_Own_Active_Unit copy differs from the claim (int -> bool body) and
  is never linked.
- src/ra2/Event.CPP: three constructors carry the m85 / Westwood decorations (claims 0xb5f00 `SpeedType, MPHType`, 0xb5f90
  `RTTIType`, 0xb6270 `signed char`); `enum SpeedType { SPEED_NONE = -1 }; enum MPHType { MPH_IMMOBILE = 0 };` added (one line).
  src/m85/src/event.cpp: the three twin bodies `#if 0`.
- src/ra2/WDTSel.cpp: the rc_ptr<T> model has ONE accessor, `T * operator -> () const`, defined out of line in the statement form
  (claims 0x324e90 / 0x324ee0 / 0x324ef0, now QBE = the m85 rcptr.h decoration). The former plain const accessor is replaced by
  `.Get()` at the const-object sites that need the plain access (Selection ctor `campaign.Get()->` x6, Show_Description
  `Campaign.Get()->`). The two STEERING member-pointer locals in Show_State now have type `T * (rc_ptr<T>::*)() const` (same
  STEERING, same bytes). Rework: one accessor in a shared rcptr.h once the module split is merged.
- Map_Variant: src/ra2/WDTSel.cpp declares `bool Campaign::Is_Different(int faction) const` (the m85 claim 0x31af30; was
  `int Map_Variant(int)`), and Map::Load takes `bool differs` in src/ra2/WDTSel.cpp, src/m85/include/wdtnet.h and
  src/m85/src/wdtmap.cpp (claim 0x31e0d0 renamed `..._N@Z`). Evidence: 0x31af30 sets only `al` (mov al,1 / setne al); the only
  caller 0x322120 pushes eax without zero extension; Load never reads the parameter. Not an original-bug or steering construct.
## Agent ne2 (2026-12-01): BuildingClass::Exit_Object 0x402b0 matched; two STEERING labels removed

- No new STEERING, STEERING-COUNT or COUNT ANCHOR lines.
- Removed from src/m85/src/building.cpp (REMATCH.md entries to delete or mark superseded):
  - Refinery: `exitcell = Center_Coord().As_Cell() + AdjacentCell[FACING_SW]; // level-2 1.001: STEERING the shared exit cell ...`
    It is now `exitcell = Adjacent_Cell(Center_Coord().As_Cell(), FACING_SW);`, the meastes @5c9abd3 form.
  - Unit factory: `AbstractClass * nav = foot->NavCom; // level-2 1.001: STEERING keep the second navigation-target read ...`
    It is now a direct `if (foot->NavCom != NULL) { base->Assign_Archive_Target(foot->NavCom); }`, as in meastes.
- New natural form: the refinery arm is written first (`if (Class->IsRefinery || Class->IsWeeder)`), as in meastes. It decides
  the C2 R13 ID chunk of the refinery sum's locals (ID 1803 < 2048 instead of 2097), see ne2/result/trace/rt_*.txt.
- Still labelled in Exit_Object:
  - the vehicle-arm `Coord const & exitcellcoord` (exit1). meastes' `Coord exitcellcoord(exitcell)` is also exact for
    Exit_Object, but renames `_$E309` -> `_$E308` and changes Find_Unit_Repair_Facility / Draw_Radial_Indicator, so it stays;
  - the clone / shipyard notes.
- DEFERRED_TO_END.md:
  - Remove Exit_Object from the count-type / final-exe lists. It is closed by natural forms; no anchor is needed.
  - Send_Statistics_Packet is not count-type: there is no C1 or temp sensitivity, and 30 micro forms never give 1.001's code.

- 2026-12-01: the earlier Exit_Object STEERING entries are SUPERSEDED by the ne2 match (two STEERING lines removed from building.cpp).
# dead1 REMATCH / DEFERRED additions (2026-12-01)

- W26 removals (no rematch needed): 77 unreached, address-less function bodies in 26 TUs and 3 explicit instantiation lines
  (subtitle2 DynamicVectorClass<SubTitle*> / VectorClass<SubTitle*>, combuf2 IndexClass<int, CommandClass const*>) were removed
  with `// level-2 1.001: REMOVED <name> - dead1: ...` markers (line counts kept). Every claim of the 28 touched TUs stays exact
  and every retained symbol of those objects is byte/relocation identical (gate a3).
- DEFERRED_TO_END (count-type, end phase): wonline.cpp's 20 unreached no-address bodies (4,736 B). Removing the early 3 changes
  Draw_Player_List 0x334590 / Pick_Lobby 0x3384e0; removing the late 17 changes CChatEventSink::OnChannelJoin 0x34cb20 /
  OnGameStart 0x34e810. Remove with the final-exe gauge (or a count anchor) only.
- Kept, claimed callers inline them (no rematch): BitFont::Missing_Char (Print_Char 0x317a0), netshare Set_Slot_Country,
  uicmnds Select_All_Combatants / Group_Is_Selection / Is_Owned_Active (their removal loses the claimed AbstractClass::Is_Techno
  COMDAT 0x2ed710).
- Kept, explicit instantiations with claimed members (VC6 cannot trim them): savever `_com_ptr_t<IStream>` (2 extra OLE imports,
  see PROPOSALS 2), blight TPoint3D<int>, missile TVelocity3D<double>, movies VectorClass / DynamicVectorClass <char const*> and
  <MovieHandle*>, wdtconflict VectorCursor<rc_ptr<GameOption>>, WDTSel rc_ptr / VectorCursor / VectorClass<MSSfxEntry*>,
  xsurface BlitPlain / BlitTrans, BLIT_INSTANCES (all 81 class lines hold claims).
# kb2 REMATCH additions (2026-12-02)

## Keyboard module merged into one TU (no steering, no count anchor, no kind-2 / kind-3)
- **ra2 src/ra2/unnamed/TU_5301B0.cpp deleted.** All 24 claims (13 initializers 0x130190-0x130360, Stop_Execution 0x130380 and
  10 WWKeyboardClass members) now live in **m85 src/m85/src/keyboard.cpp**, in retail order (0x130190 .. 0x1310c0, one module).
- **Labels removed** (the twin construct is gone): the `// level-2 1.001: LINK ... dedupe twin1 / dup1 / names4` inline copies of
  Is_Mouse_Key, Check, Put_Char, Fetch_Element, Fill_Buffer_From_System and Stop_Execution, the `INLINE-ONLY (end phase)` labels of
  Is_Wheel_Key and Available_Buffer_Room, and kbfix1's four INLINE-ONLY copies in TU_5301B0.cpp (deleted with the file).
- **New labels** `// level-2 1.001: MERGED (kb2): the claim <rva> (was TU_5301B0.cpp ...)` on each moved definition, and
  `MERGED module start` on the RA2_GEO_DROP line and the two new includes (rect.h: RECT_NONE = first initializer 0x130190;
  geometry.h: the twelve geometry constants 0x1301b0-0x130360). RA2_GEO_DROP is now only GEO_NONE_REDECL (W31).
- **Name changes of claims** (decorations follow m85 keyboard.h; no other object referenced the old names):
  - 0x130520 `WWKeyboardClass::Is_Char_Key(unsigned char)` -> `WWKeyboardClass::Is_Wheel_Key(unsigned short)` (private static).
    The m85 body `key &= 0xFF; return key == 0xA;` compiles to the retail `xor eax,eax; cmp cl,0xa; sete al; ret`; its inlined
    expansions in Buff_Get / Put_Key_Message keep the 16-bit `cmp cx/ax,0xa`. Rework: the 0x0A key is the typed-character key
    (Put_Char / To_Char), so "Is_Char_Key" may be the better name; neither name is binary-proven.
  - 0x130900 `Put_Char_Message` -> `Put_Char` (private, m85 / meastes name).
  - 0x130190 zero rectangle `ZeroRectA` -> the module's `RECT_NONE` (W31).
  - Access / const only: Is_Mouse_Key (public -> private static), Fetch_Element, Fill_Buffer_From_System (public -> private),
    Available_Buffer_Room (public -> private const).
- **New bodies in keyboard.cpp** (were only in TU_5301B0): To_ASCII 0x130980 (the claimed ra2 body with m85 names), Down 0x130af0,
  Clear 0x130c50. ORDER_PLACED Stop_Execution 0x130380 keeps its evidence label (metadata/level2_order_placed.json tu updated).
- Header constants without retail claims of their own changed name with the module: TU_5301B0 `DEG_TO_RAD` / `FRAMES` are now
  geometry.h `ONE_RAD` / `ISO_TILE_SIZE` (same values; the whole-object gate maps them and finds no other difference).
# endB REMATCH additions (2026-12-02): end-phase count items

Trace method (GUIDE W54): `scripts/fetrace.py` (read-only hardware-breakpoint observer of C2, FEDUMP=1) on the victim function, BASE
vs the removal variant, then `scripts/numdelta.py` = histogram of the FE record dword +0x28 deltas (TU-wide C1 symbol sequence
number) per symbol class. Evidence: result/trace/ (fed_*.txt, fe_number_deltas.txt, variants.json, gate_G1_*.json).

## Resolved (natural form, no anchor)
- **super.cpp MuteSWLaunches** (link8/link10 item): `#include "session.h"` (alphabetical, after rules.h) and the five reads are
  `Session.MultiplayerObserver`; the link10 LINK ACCESSOR macro `(*(int *)((char *)&Session + 0x2B0))` and its comment are gone.
  The include is no longer count-type for code: all 15 super.cpp claims keep their bytes. It renumbers super.cpp's `_$E` / `_$S`
  by +14 (`_$E140/143/146 -> _$E154/157/160`, `_$S141/144/147 -> _$S155/158/161`): claim 0x291c40 is renamed `_$E146 -> _$E160`.
  Whole-object gate under that rename map: changed 0, onlyA 0, onlyB 1 = `??_EWstring@@QAEPAXI@Z` (a pick-any vector deleting
  destructor that sidebar / house / session objects already emit). Remove the REMATCH / link10 LINK ACCESSOR entry.
- **Beacon.CPP BitText::Print / Instance** (names5 / names6 item): the stub `TextPrinterClass::Print` / `extern TextPrinterClass *
  TextPrinter` is now `class BitText { bool Draw_Text(...); static BitText * Instance; }` (names5 spec beacon_print). Not count-type
  for code: the static member renumbers Beacon's `_$E` / `_$S` by +1 only. Claims 0x2d960 `_$E43 -> _$E44`, 0x2d990
  `_$E41 -> _$E42`. Whole-object gate under the rename map (incl. Print -> Draw_Text, TextPrinter -> BitText::Instance): changed 0,
  onlyA 0, onlyB 0. Symbol keys `?Print@TextPrinterClass@@...` (0x432350) and `?TextPrinter@@3PAVTextPrinterClass@@A` (0x836d18)
  are unreferenced (removal proposed); the two link_aliases.json entries for them are unreferenced (pruned copy in result/).
- **Command_Beacon / Command_Cheer** (twins3 item): already resolved by port3 (tab.h declares `Place_Beacon_Command` /
  `All_To_Cheer_Command`, the m85 twin bodies are gone); the `??_R3TechnoClass@@8` attribute bit is patched by the standard
  `--r3fix` link step (W53, non-game RTTI data, rule 22). No anchor needed; remove the item from the final-exe list.

## Existing COUNT ANCHORs: trace added (labels updated in the source)
| anchor | victim | FE +0x28 delta without the anchor | byte effect |
|---|---|---|---|
| house.cpp `extern int MuteSWLaunches;` | AI_Build_Defense 0xf0690 | -1 for every named local (cls4 -1 x145, cls5 -1 x3) | 4 bytes at +0x333 |
| ownrdraw.cpp `extern bool Session_Busy;` (outside List_Proc) | Control_Proc 0x1e6550 | -1 (cls4 -1 x187, cls5/cls8 -1) | 3,396 bytes (named webs renumbered) |
| firewall.h `FirewallHelperClass(void);` (init1) | wonline OnChannelJoin 0x34cb20 / OnGameStart 0x34e810 | -1 (cls4 -1 x108 in OnChannelJoin) | 4 bytes from +0xd4d / 4 bytes from +0x82 |
Deciding stage in all three: one C1 symbol sequence number (W54). Each declaration takes exactly one number; a same-place
declaration is the only form that restores a uniform -1 over all locals. They stay, labelled COUNT ANCHOR (end phase), now traced.

## Left (with the measurement)
- **GetItem fold 0x4f6220** (ScoutStruct copy constructor): trace1's trace stands (+2 C1 numbers, 5 victims in 4 TUs).
  Compensation trial G_swap (the copy constructor in place of `operator!=`, net 0 numbers) does not compile:
  `VectorClass<ScoutStruct>::operator==` uses `ScoutStruct::operator!=` (vector.h 281). End phase.
- **CCINIClass getters x5 (coopcamp)**: both placements of the five const declarations in the INIClass stub change the claimed
  CoopCampaignListClass ctor 0x902f0 (same size; 1,448 bytes differ = the register web, names6): C_n6 (after Put_String) and
  C_end (a second `public:` after INIClass's data members). Not traced with fetrace in this time box. End phase.
- **sidebar second zero rectangle** (`RA2_GEO_DROP (GEO_ZERO)` + rect.h first) and **mapgen `_$E7`** (`RA2_GEO_DROP
  (GEO_LEVEL_LEPTON_H)`): both compile, but level2_check crashes before a verdict (verify(): `read()` returns None for an `_$E`
  helper whose number moved; the claim renames must be applied first). Not evaluated. End phase.
- **Set_Notice**, **super 3 / beacon 1 / progress 1 extra initialisers**: not attempted (time box).
# endA REMATCH_ADD (2026-12-02): wonline.cpp 1.006 removal, end phase (AGENTS rules 9 / 22, GUIDE W54)

## REMATCH.md (new labelled COUNT ANCHORs, kind 2, end phase; trace: result/trace/TRACE.md)
- **src/m85/src/wonline.cpp line 14** `enum CountAnchorLevelLeptonH { 5 enumerators };` = 6 C1 symbol numbers, placed BEFORE the
  includes. wonline now defines `RA2_GEO_DROP (GEO_LEVEL_LEPTON_H)` (line 13): 1.001 wonline has no LEVEL_LEPTON_H initialiser
  (was `_$E2`, merge5 / init1). The dropped initialiser took 6 numbers in globals.h (fe w1g vs w1: -6 from globals.h on); without
  the anchor Draw_Player_List 0x334590 and OnChannelJoin 0x34cb20 move. After the includes (line 47 / 58) the anchor does not
  hold: the header globals between globals.h and it keep -6 and Draw_Player_List swaps two latch reloads (+0x10a1). All 93
  wonline `_$E` claims are renumbered -3 (claim_moves.json).
- **wonline.cpp line 275** `enum CountAnchorE3a { 15 enumerators };` = 16 numbers, the count of the removed 1.006
  Is_User_Message_Shown / Is_Text_Shown (fe v_E3: -16).
- **wonline.cpp line 1427** `enum CountAnchorE3b { 15 enumerators };` = 16 numbers, the count of the removed 1.006
  Get_Mission_Description (fe v_E3: a further -16). Without these two Draw_Player_List 0x334590 / Pick_Lobby 0x3384e0 move.
- **wonline.cpp line 5109** `enum CountAnchorOnlineSessionReturn { };` (1 number) replaces the link9 anchor
  `extern int Online_Session_Return;` (the 1.006 name is gone; uses are Session.unknown_10). fe v_XO: -1 for every later symbol;
  OnChannelJoin / OnGameStart move without it.
- **wonline.cpp line 8824** `enum CountAnchorWDTScenarioID { };` (1 number) replaces the link9 anchor `extern int WDTScenarioID;`
  (use is Session.TournamentTerritory). fe v_XW: -1; OnGameStart moves without it.
- Not anchored, measured count-neutral for all claims: the late 17 bodies + KeepAliveTimer + Start_Talking_To prototype +
  SessionPortAllocator + 5 externs (-331 numbers, inside the OnChannelJoin / OnGameStart window -331 / -332); session.cpp
  Allocate_Player_Ports (127/127 session claims, every other symbol identical). Window note: the late spot is exact for -331 and
  -332 only (-333, -330..-328, -326 move OnChannelJoin or OnGameStart); any later wonline edit before l.11071 must re-gauge
  (ne1 var.py, or endA tools/wv.py + objeq2.py).
- Removed from the REMATCH / DEFERRED lists: the 20 dead1 wonline bodies, the NAT block (Connect_Player_Pairs,
  Allocate_Player_Ports, Start_Talking_To, IPXAddressClass x4 closure bodies), KeepAliveTimer `_$E352` (+ atexit `_$E350`),
  wonline `_$E2`, the Online_Session_Return / WDTScenarioID extern anchors (now anonymous count anchors, above).

## DEFERRED_TO_END.md
- RESOLVED (endA): dead1 wonline 20 bodies; link9 / link10 NAT block (LinkExtras closure bodies removed); init1 KeepAliveTimer
  `_$E352`; merge5 wonline `_$E2`; link9 Online_Session_Return / WDTScenarioID externs (replaced by 1-number enum anchors).
- Startup table (merge5 crtcount over link.rsp): 3,602 -> 3,600 (retail 3,582; 18 extra left); reach crt_table roots 3,618 -> 3,616.
- Still open in wonline: the lines 92-93 `extern int g_DisplayAsian / g_DisplayLatin;` declarations stay (unused now; removing them
  is count-type at the top of the file; their LinkExtras definitions are removed). The `Wait for final exe` items of DEFERRED
  (data names, Z run, Birth/NewNick pairs) are unchanged.
- Integration order note: endB's firewall.h edit is comment-only (no count change, verified: wonline object identical on the
  re-based tree). A future firewall.h declaration change must be re-gauged against THIS wonline.cpp.


## endC (2026-12-02): count anchors and cross-tree move

## REMATCH.md (kind-2 COUNT ANCHORs, end phase, W54-traced; see result/trace/TRACE.md)
- **sidebar.cpp, after `#include "geoconst1.h"`**: `enum CountAnchorGeoZero` (6 C1 numbers). Natural change: `RA2_GEO_DROP (GEO_ZERO)` and
  `#include "rect.h"` first, so RECT_NONE (0xaa1188, read by the claimed StripClass ctor, Blit_Sidebar, Draw_It) is the module's one
  zero-rectangle initialiser (0x270c40); the GeoZero copy is gone. Trace fe S_drop: -6 for every global from geoconst1.h on; without the
  anchor SelectClass::Action 0x2761a0 and Reposition_Sidebar 0x2770d0 move. 20 sidebar `_$E` claims renamed (-3 from `_$E23`).
- **mapgen.cpp, before the includes**: `enum CountAnchorLevelLeptonH` (6). `RA2_GEO_DROP (GEO_LEVEL_LEPTON_H)` removes `_$E7` (no mapgen
  claim reads LEVEL_LEPTON_H). Trace fe M_drop: -6 from globals.h on (as endA wonline); without it Split_Region 0x16bd10 and
  Create_Urban_Area 0x183940 move. 10 mapgen `_$E` claims renamed (-3).
- **abstract.h, after class INoticeSource**: `enum CountAnchorSetNotice { };` (1). INoticeSource::Unknown_Virtual_0(int) -> Set_Notice
  (claim 0x217f90 -> ?Set_Notice@ProgressScreenClass@@UAEXH@Z). Trace fe N_ren: the rename takes one number LESS (the overload pair with
  INoticeSink's Unknown_Virtual_0(int, int) ends): -1 for every Print_CRCs record; without the anchor queue.cpp Print_CRCs 0x221b90 moves.
  Includes every abstract.h includer: full check 17,884 exact. Any later rename of INoticeSink's virtual must re-trace (it does not
  restore the number, the anchor does).

## Cross-tree move (no anchor)
- progress: claim 0x216690 (ra2 TU_6166B0 `_$E2` ZeroRectA) -> m85 progress.cpp `_$E4` (RECT_NONE 0xa5e500, read by 7 claimed m85
  functions); claim 0x216d00 (ra2 Shape_Size) -> m85 `?Bar_Size@ProgressScreenClass@@QAEXPAH0@Z` (now out of line, byte-identical, as
  ldprg1's Flag_Size); ra2 Shape_Size and ZeroRectA removed (labelled, line count kept); TU_6166B0 `_$E` -3 (12 renames).


## endD (2026-12-02): per-TU Coord member comparison, beacon and super single owners
- **src/ra2/COORD.H `RA2_COORD_MEMBER_COMPARE` (per-TU header form, kind 1; endD).** Class Coord gets the TS / m85 member
  `operator == (Coord const &) const` only in a TU that defines the macro (Beacon.CPP). The member form is what 1.001 compiles in
  BeaconClass::Set_Coord_And_House 0x42dd60 (Y/Z register assignment; a free operator gives 6 B); Init.CPP and Ion.cpp keep their own
  free operators, so the macro leaves their token stream unchanged. Rework: give COORD.H the member operator for every TU once the
  Init.CPP / Ion.cpp comparisons are re-gauged with it (remove their free operators then). Same precedent as
  RA2_SIDEBAR_INLINE_COLUMN_AVAILABILITY (per-TU header switch).
- **Beacon module, one owner of COORD_NONE (endD, W29 / W61).** Claim 0x2dd60 moved from m85 beacon.cpp to src/ra2/Beacon.CPP (the
  former ra2 `Set`, renamed to the m85 name Set_Coord_And_House, same decoration); m85 beacon.cpp drops its body and its COORD_NONE
  copy (RA2_GEO_DROP GEO_COORD_NONE). No anchor.
- **Super module, W29 init-block merge (endD).** m85 super.cpp holds the module's GAMECONST copies (geoconst1.h + geoconst2.h,
  RA2_GEO_DROP (GEO_ZERO | GEO_RECT_NONE)) and the two SuperClass constructors 0x291d00 / 0x291dd0 (meastes / mischa85 text, this
  super.h's names, NullWString); the 12 GAMECONST initialiser claims 0x291a70..0x291c20 and both ctor claims moved there, the
  CellAndNeighbors claim 0x291c40 renamed `_$E160` -> `_$E187`. src/ra2/Super.CPP keeps only RECT_NONE (`_$E2`, 0x291a50) and
  defines RA2_GAMECONST_NONE + RA2_GAMECONST_NO_CELL_NONE (merge5 precedent: Event.CPP, Ion.cpp). No anchor.


## endE (2026-12-02): Coord member comparison for all ra2 TUs, planmgr empty initialiser; ownrdraw part HELD
- **COORD.H member comparison (kind 1, endE, APPLIED)**: Coord::operator == and operator != are unconditional members (TS / m85 TPoint3D<int> form) in every ra2 TU; the endD opt-in RA2_COORD_MEMBER_COMPARE is retired (Beacon.CPP no longer defines it) and the free operators of Init.CPP (== and !=; generator template W/analysis/level2/commands/Init.tmpl.cpp updated) and Ion.cpp (==) are removed. 93 ra2 TUs gauged, no claim moved. Supersedes the endD entry "per-TU header form RA2_COORD_MEMBER_COMPARE".
- **planmgr PlanningMouseDown (endE, APPLIED)**: `Point2D PlanningMouseDown;` (was the constructor-less PlanningPoint); its empty initializer `_$E206` is retail 0x608340 (startup slot 0x7b613c). The 1.006 name Planning_Empty for 0x608340 is dropped (no caller; the address is an initializer). Natural TS / m85 type, not steering.
- **ownrdraw.cpp COUNT ANCHOR (end phase, endE, HELD)**: prepared in W/analysis/level2/agents/endE_own (batch_all: ownrdraw.cpp + 11 `_$E` renames, -36): no geoconst1.h / geoconst2.h, RA2_GEO_DROP (GEO_ZERO | GEO_LEVEL_LEPTON_H), `enum CountAnchorLevelLeptonH` (6, traced: Control_Proc 0x1e6550 2 B off without it). Removes the last 12 extra startup initialisers. HELD by us until job delivers List_Proc (rule 19 / 21): the change shifts ownrdraw's C1 numbering (-76 module globals, -46..-91 header globals); the current List_Proc text keeps its bytes (W/tools/level2_fncmp.py), but the job's newer text must be compiled in both TUs before either is integrated.

## endF (2026-12-02): header-constant copies (natural forms, no anchors)
- **mapgen `_random_range` (endF).** One file-scope `static const double _random_range = 5.0;` (before Spread_Land) replaces the
  function-local statics of Spread_Land and Get_Tile_Patch_Score: retail reads one object 0x790d20 from both (and from
  Place_Tile_Patch through the inlined Get_Tile_Patch_Score).  The Get_Spread_Score / Get_Tiberium_Score / Get_Forest_Score /
  Get_Urban_Score statics are separate retail objects and stay local.
- **GUID reads (endF).** ra2 GetClassID (Super, BulletType, TerrainType, SmudgeType, TriggerType, WarheadType) and
  AbstractClass::QueryInterface read the MIDL `_i.c` identifiers (`CLSID_X`, `IID_IRTTITypeInfo`) through a local `extern "C"`
  declaration; a later header cleanup can move these declarations into one isun.h / irtti.h include (check C1 counts then).


## dead2 (2026-12-02): linked bodies retail does not have

- W26 removals (no rematch needed): see RESULT_SUMMARY / batch_all/removed.json. Labels `// level-2 1.001: REMOVED <name> -
  dead2: ...`; line counts kept (`#line` directives and `__LINE__` users unchanged).
- DEFERRED_TO_END (count-type, inline budget): src/ra2/WDTSel.cpp merge-leftover twins Selection::Enter_Back (0x323ff0 =
  claim On_Cancel_Enter, m85 wdtsel.cpp), Leave_Back (0x324100 = On_Cancel_Leave), Show_Description (0x324af0 =
  Set_Long_Description), Select_At (0x323210 = Select_Territory_At), 608 B together. Removing Enter_Back / Leave_Back /
  Show_Description makes Choose_Territory inline Map::Find_Territory, and the claimed out-of-line COMDAT
  Map::Find_Territory 0x324e70 is no longer emitted (symbol_missing). Remove with the final-exe gauge, or give Find_Territory
  another natural out-of-line user first.
- Kept with WDTSel: src/ra2/WDTTerr.cpp Territory::Set_State (0x725b70 = claim Set_Owner_State) and Set_Pending (0x725d50 =
  claim Set_Target_Anim): the kept unclaimed WDTSel bodies call them (the first link gave LNK2001 x2 from WDTSel.obj). They go
  together with the WDTSel twins.
- Kept, a claim calls it: src/ra2/WDTSel.cpp Selection::Play_Sound (twin of claim Play_SFX 0x324a50; claimed Enter_Map /
  Leave_Map call it and their calls bind to 0x724a50). Removing it needs those two callers to call Play_SFX (a W29 rename
  in WDTSel, then a re-gauge), not a deletion.
- Kept from dead1 (unchanged): wonline.cpp unreached bodies (count-type), BitFont::Missing_Char, netshare Set_Slot_Country,
  uicmnds Select_All_Combatants / Group_Is_Selection / Is_Owned_Active, explicit instantiations with claimed members.
- Not attempted (inlined use by a claimed caller visible in source): m85 progress.cpp ProgressScreenClass::Get_Current_Progress(int)
  (16 B; used at line 458 / 519 of the same TU).
- Finding for a header batch (not a rematch): m85 AbstractClass virtual names differ from the claimed 1.001 names, so 71
  linked vtables run the m85 abstract.cpp twins (PROPOSALS 1).

- 2026-12-02 (agent virt1, integrated):
- **COUNT ANCHOR (kind 2, end phase, rule 22) - m85 include/building.h, class BuildingClass, line 417:**
  `enum CountAnchorVirt1 { VIRT1_ANCHOR_01, ..., VIRT1_ANCHOR_24 };` - 25 C1 symbol numbers (tag + 24 enumerators) in place of the
  six removed BuildingClass in-class overrides Is_In_Team, Is_In_Same_Zone_As, Get_Z_Gradient, Is_Allowed_To_Leave_Map,
  Advance_Waypoint_Path, Draw_Action_Line(bool, int). 1.001 has no such overrides: the retail TechnoClass and BuildingClass
  vtables share 0x4537A0 / 0x4537B0 / 0x4537C0 / 0x4537F0 / 0x453800 / 0x453830 (TechnoClass's own techno.h inlines, claimed now as
  ?Is_In_Team@TechnoClass@@UBE_NXZ ... in building.cpp). Trace (virt1/result/trace): fe q_base -> q_rm = -25 for all 244
  Print_CRCs locals and 125 globals after building.h; q_a25 (anchor) = 0 everywhere. Without it Print_CRCs 0x221b90,
  Spread_Units_Around_Cell 0x220ac0, SelectClass::Action 0x2761a0, Reposition_Sidebar 0x2770d0 and WinMain 0x283970 (+84 symbol
  conflicts) move (trace/chk4_without_anchor.json). Natural forms tried / rejected: keeping the overrides (the slot then runs
  the BuildingClass body in the Building vtable only and the TechnoClass vtable keeps an unclaimed techno.h copy); moving
  techno.h's out-of-class definitions into building.h (shifts techno.h-only includers, does not supply 25). Replace when the final
  exe build re-gauges building.h.
- **Incomplete-enum declarations (VC6 extension, not steering):** ra2 ABSTRACT.H `enum HousesType; enum RTTIType;`, ra2 ABSTYPE.H
  `enum TheaterType;` give the ra2 stub view the m85 decorations of Owner / Fetch_RTTI / Init_Theater. Count-neutral in this tree
  (full check); a non-VC6 build needs the full enum definitions (m85 defines.h) instead.
- **m85 multiplayer.h owner names (no anchor needed):** slots 14 / 17 / 27 / 40 renamed one-for-one to the ra2 owner names with the
  owner's parameter types (Fill_Combo(HWND, DVC<int> const &, int), Virtual_17, Assign_Start_Positions(bool), Create_Teams(DVC &));
  full check exact including wonline / netshare / scenario.
- **inline definitions for decoration twins (W59):** ra2 Super.CPP `inline SuperClass::Fetch_RTTI / Fetch_Object_Size`, ra2
  AbsType.cpp `inline AbstractTypeClass::Init_Theater` - the claimed bodies are pick-any COMDATs like the m85 header copies
  (codetwin EXEC_XTU low = same bytes). One definition per function is restored when the m85 header inlines become declarations
  (count-type in m85, W50) or the ra2 stubs are merged.
- 2026-12-02 (agent img1, integrated):

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. Three labelled LINK forms (one entity per retail object):

- src/ra2/coopcamp.cpp `#define SaveFileName "coopsave.ini"` (was `static char const SaveFileName[]`): 1.001's one
  "coopsave.ini" is the pooled .data literal 0x7c007c used by both halves of the split coopcamp module. Rework: a named
  `static char const *` would again be a second object; keep the literal (or one shared definition once the module is one TU).
- src/ra2/coopcamp.cpp `inline char Hex_Digit(int)` and src/m85/src/coopcamp.cpp `inline char __fastcall Hex_Digit(int)`
  (was `static inline` in m85): one pick-any COMDAT for the split module (claimed 0x8dc40). Rework: when the two coopcamp
  halves become one TU, Hex_Digit returns to a plain function (1.001 auto-inlines it) and Clear_Saved_Campaign 0x8e650 moves to
  that TU; evidence for the inline-budget window that blocked the move now: evidence/variant_trials.md.
- src/m85/src/goptions.cpp `!LatencyTimer.Value()` / `!SpeedTimer.Value()` (was the implicit operator int): same bytes, the
  one retail body CDTimerClass<SystemTimerClass>::Value 0xdd890.
- 2026-12-02 (agent stub1, integrated): no COUNT ANCHOR. m85 infantry.h adds `void Unknown_5089D0(int);` (0x1089d0, neutral address name, rule 22 option 3; YR FUN_00522A50 has no name either) and removes the 1.006-only `bool Is_Immobilized(void) const;`; m85 unit.h adds `void Deploy(void); void Undeploy(void);` (0x2f3270 / 0x2f3280) and removes the 1.006-only `double Weed_Load(void) const;` and `void EMPulse_Blast(void);` (bodies already removed, no callers). Each removal is a `// level-2 1.001: REMOVED declaration ...` comment; net C1 count 0 per header (fe trace: all 244 Print_CRCs locals and 171 globals at 0). All three claims are ORDER_PLACED (no retail reference; names by YR source order).
- 2026-12-02 (agent rva2, integrated): 14 claim moves to the twin names at the second retail RVA (retail call-site votes, unanimous): ini.cpp 3, teamtype.cpp 2, fly.cpp 2, queue.cpp 1, wonline.cpp 5, ownrdraw.cpp 1 (metadata only, List_Proc untouched); 149 stale symbol keys removed (85 old second names, 64 field keys inside bound objects), dropped names kept in metadata/level2_dropped_symbol_names.json.
- **dd1 review of the 13 kind-2 anchors** in abstract.h, building.h, connect.h, firewall.h, foot.h, super.h, unit.h, house.cpp,
  mapgen.cpp, sidebar.cpp (3) and wonline.cpp (LEVEL_LEPTON_H): all supply numbers, and no real missing 1.001 declaration of
  equal cost exists in the same header, so all are KEPT.
  - Only candidate: SuperClass::Deactivate_Firestorm (0x293fe0; costs 3 in house.cpp against the anchor's 1).
  - Trace dd1 S0/S1/S2/S4.
- 2026-12-02 (agent mp1, integrated):

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. Invented names (AGENTS rule 22, labelled in
src/m85/include/multiplayer.h as `// level-2 1.001: invented name <rva>`); replace them when evidence for a 1.001 name appears:

| rva | invented name | slot | previous names (claim_moves.json keeps the old decorations) | basis |
|---|---|---|---|---|
| 0x19f190 (base), 0x19ff40 (MPCooperative) | `MultiplayerGameMode::Request_Refresh()` | 9 | m85 vt_entry_24; ra2 Request_Refresh (provisional) | MPCooperative override sets PlayersChanged; netshare / netdlg2 / wonline call it after a lobby change |
| 0x19f200 (base), 0x1a09d0 (MPCooperative) | `Decode_Campaign_Option(unsigned, char *)` | 25 | m85 vt_entry_64; ra2 Slot25(int, char *) | Net2DecodeGameopt passes the digit after `C` and the option text; MPCooperative parses the campaign house / colour lists |
| 0x19f230 (base), 0x1a1fe0 (MPCooperative) | `Player_Limit()` | 32 | m85 vt_entry_80; ra2 Slot32 | base -1 (no limit), MPCooperative 2; Get_Scenario_Slot_Limit and the lobby's ScenarioMaxPlayers use it |

Neutral offset names kept (purpose unclear): slots 1 / 2 / 39 `vt_entry_04 / vt_entry_08 / vt_entry_9C` (MPCooperative claims
0x1a2e90 / 0x1a2ea0 / 0x1a2e40, formerly Slot01 / Slot02 / Slot39).
- 2026-12-02 (agent lp16, integrated): OwnerDraw::List_Proc 0x1ee640 replaced by the port of meastes' exact 1.006 List_Proc (@90107a38, mostly gibbo101's YR ListBoxHandler text) in its steering-free form (lp16 alt_nosteer.cpp): isd2 74 -> 13 (11 struct, 1 reg, 1 slot), code 0x3738 -> 0x3730 (= retail), tables 36/36, frame 0x2d2c, calls 272/272, calldiff 0, moves 0. ALL earlier List_Proc STEERING / STEERING-COUNT entries (case-order note, shared goto exits, paint row reference, expanded Get_Item_Text, LB_GETITEMRECT juggling, get-text `text` copy, bottom-after-top note, named `cells` reference, function-level parent reuses) are CLOSED: their lines are gone. 1.001 adaptations: no record null check, LB_SETSEL grows to index+1, no IsAlternateColors store, Restore_Child inlined, two row-list pointers (TibSun naming). `node->Reserved_04 = 0;` after Add_Node is real code (1.001 evidence 0x1f0e10). Option kept in batch_reports/lp16_*: final.cpp with the shared `height` + LB_GETITEMRECT `top` STEERING gives isd2 10 but code 0x3734.
- 2026-12-02 (agent tmpl1, integrated):

- REMOVED explicit instantiations (no rematch; every claim of the 11 touched TUs stays exact, every symbol both objects
  share is byte/relocation identical, objgate changed 0): movies.cpp 4 lines, vqa.cpp 1, savever.cpp `_com_ptr_t<IStream>`,
  ra2 WDTSel.cpp 6, blight.cpp TPoint3D<int>, missile.cpp TVelocity3D<double>, wdtconflict.cpp VectorCursor<rc_ptr<GameOption>>,
  xsurface.cpp BlitPlain<uchar/ushort> + BlitTrans<ushort>, templates/BLIT_INSTANCES.cpp 70 of 81 lines. Markers
  `// level-2 1.001: REMOVED `<line>` - tmpl1: ...`, line counts kept.
- KEPT explicit instantiations (each with its reason in the source): xsurface.cpp `template class BlitTrans<unsigned char>;`
  (claimed 0x3612c0 BlitForward; TU_75F270's BLIT.H specialization only declares it; ctor / dtor 32 B extra);
  BLIT_INSTANCES.cpp 11 lines (BLIT.H-signature RLE Blit claims, BlitTransLucent50<ushort>::BlitForward; 22 ctor / dtor rows,
  528 B extra). See PROPOSALS 1-2.
- RESTORED `VocClass::Has_Event` (voc.cpp, removed by dead1) as the claim 0x309620 (label `level-2 1.001: RESTORED by tmpl1`).
- `inline` added to the out-of-line definition of `ProgressScreenClass::Get_Current_Progress(int) const` (progress.cpp):
  1.001 has no out-of-line copy; claims unchanged. Rework note: a non-VC6 build may drop the keyword freely.
- Claim renames (identical bodies, the name the callers use): 0x232430 IPiggyback _AddRef (reinf), 0x252310 IStream
  operator-> (savever), 0x2a1ea0 Point2D::operator-= (tactical), 0x31fb10 VectorCursor<TRect<int>>::operator= (wdtmap),
  0x309620 VocClass::Has_Event (voc). Six twinfold rows become unnecessary (fold table 43 -> 37 at regeneration).
- DEFERRED_TO_END (count-type, end phase): house.cpp `VectorClass<ScoutStruct>::GetItem` stays an extra until ScoutStruct
  gets its memberwise copy ctor (W61 addition; needs the final-exe anchor); then claim 0xf6220 moves from blight
  GetItem<SubzoneConnectionStruct> to house GetItem<ScoutStruct>.
- 2026-12-02 (job lead, verified and integrated, lp17): List_Proc LB_SETSEL uses the function-level `index` (`index = (int)lparam;` instead of a case-local `int index`): exact bytes 10,621 -> 14,490 / 14,526, isd2 13 -> 14 (one more aligned line, but the internal shift is gone), code 0x3730, frame, 272 calls, tables 36/36, block moves 0. Natural form (TibSun's function-level index), not steering. The other three case-local `index` sites (L9816, L9925, L10113) were measured alone and in every combination: all worse (lp17 mk.py). Remaining 36 bytes: two L76 operand-order / scheduling ties (rect sum at +0x831, add at +0x251d), count-type, end phase.
- 2026-12-02 (agent lnk2, integrated):

- REMOVED second entities (source references now read the module's own CELL_NONE copy; no rematch, every claim exact):
  - building.cpp Do_MISSION_MISSILE `House->EMPDest != EmptyCell` -> `CELL_NONE`; building.h
    `TechnoClass::GetLastFlightMapCoords` returns `CELL_NONE` (retail 0x83705c, written by building.cpp `_$E298` 0x38520).
  - Init.CPP three `Map.Set_Cursor_Pos((Cell const &)Object_A28E20_Instance)` -> `Map.Set_Cursor_Pos(CELL_NONE)` (retail
    0xa28e20, written by Init.CPP `_$E32` 0x110a10); the forward class / extern lines are gone.
  - LinkGlobals.cpp: `Cell EmptyCell`, `Object_A28E20 Object_A28E20_Instance` and their storage-only stub classes removed.
  - level2_symbols: the five stale keys of batch_all/symbol_removals_proposed.json; keep their entries in
    level2_dropped_symbol_names.json (batch_all/dropped_symbol_names_append.json).
- KEPT with a label, end-phase reserve (W73): building.h `extern Cell EmptyCell;` - no 1.001 code reads it any more, but
  removing the declaration takes C1 numbers from every includer (AI_Build_Defense, Print_CRCs, Reposition_Sidebar, WinMain
  not matched in the first lnk2 check). Replace one-for-one when a missing 1.001 declaration of building.h turns up.
- SIGNATURE: mapgen.h / mapgen.cpp `MapGeneratorClass::Direction_Weighted_Cell_Distance` returns `float` (was double);
  `static const float zero` replaced by `return 0.0f;` (pooled `__real@4@0`, retail 0x785738). Claim 0x179f20 renamed to the
  `QAEM` decoration. Rework note: a non-VC6 build gets the same float rounding only if it, too, keeps the result unrounded;
  callers store it into float fields, so execution is unchanged.
- CLAIM RENAMES (identical `ret` bodies, W64): 0x284d0 astar `DebugString` -> `_$E153`, 0x13ea60 mainloop `DebugString` ->
  `_$E177`, 0x261230 scroll `~BuildType` -> `_$E162` (atexit destructor stubs of function-local statics).
- REMOVED explicit instantiations: BLIT_INSTANCES.cpp the ten `template class RLEBlitTrans*<...>;` lines (markers
  `// level-2 1.001: REMOVED ... - lnk2`, line count kept); their ten Blit claims moved to m85 convert.cpp under the m85
  decoration. KEPT: `template class BlitTransLucent50<unsigned short>;` (only emitter of the claimed optimize-off
  BlitForward 0x86e60; PROPOSALS 2).
- REMOVED unreached ra2 WDTSel.cpp / WDTTerr.cpp merge-leftover twins (dead2 DEFERRED item resolved without the final-exe
  gauge): Selection::Choose_Territory, Select_At, Show_State, Enter_Back, Leave_Back, Show_Description; Territory::Set_State,
  Set_Pending (definitions only; class declarations unchanged; line counts kept). Claims moved to the TU that emits the same
  bytes: Map::Find_Territory 0x324e70 and 8 template COMDATs -> m85 wdtsel.cpp (two renamed to the m85 decoration), Fetch
  0x1b0490 -> m85 msengine.cpp as GetItem<MSAnim*>.
- KEPT (re-gauge needed): ra2 WDTSel.cpp Selection::Play_Sound (folded twin of Play_SFX 0x324a50); renaming to Play_SFX
  and removing the definition changes Enter_Map / Leave_Map (PROPOSALS 5).
- 2026-12-02 (agent lnk3, integrated):

- **0x2ed710 Is_Techno (claim moved m85 uicmnds.cpp -> ra2 UICmnds.cpp).** The claim symbol is now the ra2 stand-in
  `?Is_Techno@@YI_NPBVObjectClass@@@Z` (inline free function emitted out of line by the claimed Combatant_Select_Command).
  Bytes are identical to the former `AbstractClass::Is_Techno() const` claim; rename to the member once ra2 ABSTRACT.H has
  the flag field (lnk3 PROPOSALS 5).
- **0x3612c0 BlitTrans<unsigned char>::BlitForward (claim moved m85 xsurface.cpp -> ra2 unnamed/TU_75F270.cpp).** Westwood's
  TibSun inline-asm text under the original `#pragma optimize("", off/on)` pair (ORIGINAL COMPILE PROPERTY), defined as an
  ordinary member of the BLIT.H class specialization. No steering.
- **0x86e60 BlitTransLucent50<unsigned short>::BlitForward (claim moved BLIT_INSTANCES.cpp -> m85 convert.cpp).** The inline
  asm specialization moved into m85 blitblit.h (after the TibSun asm block); BLIT_INSTANCES.cpp now emits no code (claimless).
- **Ten VectorCursor `++` / `--` claims rotated** (0xde8b0/c0, 0xdfd50/60, 0x31bab0/c0, 0x31cef0/f00, 0x320490/a0) to the
  instance whose retail vtable names each body; no source change.
- **Removed dead bodies:** m85 netshare `template<> Dictionary<WideWstring,bool>::keyHash` and m85 wonline
  `template<> ArrayList<Wstring>::remove(Wstring &, int)` (unreferenced, no retail body); m85 uicmnds Group_Is_Selection,
  Select_All_Combatants, Is_Owned_Active, Collect_Owned_Visible, Has_Unselected_Combatants (unreached 1.006 twins, W26).
  Labelled `// level-2 1.001: REMOVED ... lnk3`. No count anchors added or removed.
- ra2 WDTSel.cpp: file-local VectorClass slot 6 renamed `Fetch` -> `GetItem` (labelled), matching m85 vector.h.
- 2026-12-02 OwnerDraw::List_Proc 0x1ee640 BYTE-EXACT (14,526 / 14,526, isd2 0, verified on current P; claim added, removed from level2_near_equal.json; 17,888 claims). Two kind-1 STEERING lines (labelled in the source): `int bounded = pos;` before the empty-list check in ArrayList<CellData>::replace (closes the OD_SETCELL rank sort at +0x251d), and `Rect dim(0, 0, cell->surf->Get_Width(), cell->surf->Get_Height());` in WM_PAINT's surface cell (closes the +0x831 sort). Method: batch_reports/listproc_exact_METHODS.md.
- 2026-12-02 (agent cnt1, integrated):

## REMATCH.md
- 2026-12-02 (agent cnt1): **GetItem fold 0x4f6220 RESOLVED.** m85 _house.h gets 1.001's member-wise
  `ScoutStruct(ScoutStruct const &that) : House(that.House) { IsScouted = that.IsScouted; }` (gibbo101 ra2-decomp and
  meastes _house.h form, as AngerStruct). house.cpp's VectorClass<ScoutStruct>::GetItem is then byte-identical to 0x4f6220,
  which lies between house.cpp's ScoutStruct template members; claim 0xf6220 moves from blight
  GetItem<SubzoneConnectionStruct> (now the folded twin) to house GetItem<ScoutStruct>. The copy constructor adds 2 C1
  numbers in every house.h includer (W54; fe traces cnt1/result/TRACE/GetItem_fold_0x4f6220.md). The victims Control_Proc
  0x1e6550, Reposition_Sidebar 0x2770d0 and Draw_Player_List 0x334590 are kept by the three existing 6-number COUNT ANCHORs
  that stand before house.h: sidebar.cpp CountAnchorGeoZero, wonline.cpp and ownrdraw.cpp CountAnchorLevelLeptonH, now 4
  each (labels extended). Every symbol from _house.h on keeps its old number. A positive anchor in _house.h (k = 1..16)
  does not work. Full check 17,887 / 17,887, conflicts 0; link check exit 0.
  - Replace the end-phase entries "m85 _house.h ScoutStruct copy constructor" (Final-exe list) and the DEFERRED
    "GetItem fold" items: done.
- 2026-12-02 (agent cnt1): CachePCX 0x281d00 and Send_Statistics_Packet 0x28e3f0 traced and still near-equal (see DEFERRED).

## DEFERRED_TO_END.md
- 2026-12-02 (agent cnt1): **GetItem fold 0x4f6220 RESOLVED** (REMATCH cnt1). The CountAnchorGeoZero (sidebar) and the
  two CountAnchorLevelLeptonH (wonline, ownrdraw) are now 4 numbers: 6 for the dropped header static minus 2 for the
  ScoutStruct copy constructor.
- **SurfaceCacheClass::CachePCX 0x281d00 (9 B): SPLIT type, not count-type.** The two bytes are the R27 reload order at
  the end of the bpp == 2 arm (`RELOAD _bpp#41:eax`, `RELOAD _this#59:ebx`, ascending piece id). Both pieces come from split 0
  (|S| = 6) after pop 14: the LIFO free list held 4 ids (41, 47, 48, 49), three unnamed pieces took 49 / 48 / 47, bpp took
  41 and this a fresh 59. 1.001's order needs this's new piece below bpp's: two more ids freed before 41 or two fewer pieces
  created before bpp in that split. 14 more forms flat or worse (gibbo's remove(Wstring) specialization, gibbo's getPointer,
  local forms). Not a kind-2 candidate (C1 shifts move this and bpp together).
- **Send_Statistics_Packet 0x28e3f0 (2 B): operand-width narrowing in C2's IL simplifier, not count-type.** At colouring
  site 1 already reads a separate byte-view symbol #940 of Special (cls 7, created after the front end), and site 2 reads
  Special as a dword with a dword shr. Flat under 16-256 code-free temporaries, 8-64 dead locals, the field-split cap (20 of
  578) and address exposure of Special (diagnostic call). No kind-1 or kind-2 lever found; kind 3 (`volatile`) stays
  rejected. Next step: trace the creator of #940 in C2.DLL (study task).
- 2026-12-02 (agent cport1): **SurfaceCacheClass::CachePCX 0x281d00 byte-exact with a COUNT ANCHOR (kind 2, end phase).**
  m85 srfcache.cpp gets `enum CountAnchorSrfcachePcx { CountAnchorSrfcachePcx_1 .. _36 };` directly before
  `#include "pcx.h"`, labelled `// level-2 1.001: COUNT ANCHOR (end phase, cport1 2026-12-02) ...`. Body unchanged (gibbo101
  @94adbad form). Evidence: the residue is decided by the C1 numbering between dsurface.h and pcx.h (exact for 20..52
  enumerators there; also before ownrdraw.h; never after pcx.h; before dsurface.h only 44..52), which permutes C2's initial
  web ids of the parameters (bpp #7 / this #9 -> this #7 / bpp #8) so split 0 creates this's piece first and the two RELOADs at
  the bpp == 2 join come out in 1.001's order (level2_ilsplit, cport1/result/TRACE/CachePCX_0x281d00.md). 36 = centre of
  the window. Natural forms first: gibbo101 and meastes bodies verbatim, getValue forms, cnt1's 14 local forms: flat or
  worse. Replace with a real 1.001 declaration in that interval (ownrdraw.h / pcx.h region) when one is found; meastes saw the
  same function flip with thirteen extra ownrdraw.h member declarations in 1.006 (VC6_MATCHING_NOTES lane F94).
  Removed from level2_near_equal.json; new claim 0x281d00 (result/new_claims.json).
- 2026-12-02 (agent cport1): Send_Statistics_Packet 0x28e3f0 unchanged (2 B): no community form exists (YR and 1.006 do
  not send SHAD / FLAG); a positional count gauge (3 positions x 8 counts) is flat.
- 2026-12-02 (agent cport1): List_Proc: see TRIED.md target 3 (community forms for the two STEERING lines).
- 2026-12-02 (agent inl1, integrated):

## REMATCH.md

- SUPERSEDED: "building.cpp: file-local `Yaw_Direction(Coord,Coord)` copy of ::Direction ... Do NOT change the shared ::Direction:
  Exit_Object goes 10 -> 3160. Rework: use ::Direction." inl1 changed inline.h's ::Direction(Coord,Coord) to the explicit
  `return DirType(...)` (meastes inline.h form) and removed Yaw_Direction; Do_MISSION_MISSILE 0x480f0 and Exit_Object 0x402b0
  stay exact with the community caller texts. Removed STEERING in building.cpp: Yaw_Direction (2 comment lines + body),
  `Coord const & exitcellcoord` (now `Coord exitcellcoord(exitcell);`, claim 0x518c0 renamed `_$E309` -> `_$E308`), the shipyard
  `DirType().Direction(...)` (now a named `DirType dir;`).
- Ported community texts (no STEERING): laser.cpp LaserDrawClass::Draw_It 0x131750 (meastes verbatim); mech.cpp Movement_AI
  0x18e7a0 tube block and two `&Map[Adjacent_Cell(...)]` sites (3 STEERING lines removed); radbeam.cpp Compute_Pulse_Step 0x22d1d0
  (meastes verbatim; Pulse_Elevation + `Coord const &origin` STEERING removed); strtable.cpp Read_Text_File 0x2ee430 and
  Collapse_White_Space (meastes / Generals stripSpaces; `__forceinline` Collapse_Text_Line STEERING removed); particle.cpp
  Gas_Behavior_AI 0x200790 / Spark_Behavior_AI 0x201120 and bounce.cpp BounceClass::AI 0x36f60 through the new
  src/m85/include/ballistic.h (meastes verbatim; Ballistic_Step, Spark_Ballistic_Step and 5 STEERING lines removed).
- Callee forms replacing pointer locals (no STEERING): wdtmap.cpp Map::Get_Drawer `if (drawer != NULL)` (both member-pointer
  locals removed); getcpu.cpp Get_CPU_Type single exit with a result variable (function-pointer local removed). Both callees are
  now over the 174-unit auto-inline limit (fesize); their own claims stay exact.
- unit.cpp UnitClass::Should_Crush_It and ebolt.cpp Bolt_Length0 use the plain Distance_To (no Distance_YZX).
- egos.cpp Scroll_Credits_Line: the "two return paths" label was not steering; it is Westwood's EgoClass::Scroll text (EA Red
  Alert CODE/EGOS.CPP). Relabelled.
- Kept, with reasons (HELPERS.md): mono.cpp DebugPage::Clear pointer locals (budget pattern; every plain form expands all six,
  Debug_Window_Proc 1045 B); planmgr Planning_Hover (168 units, YR-twin shape also 168); Planning_Adjusted_Pixel (91),
  netshare Get_Slot_Control_Id (127), house Assign_Production_Pending (138): budget; fly Magnitude_At_Least (<= 40 always inlined
  by 8168); drive/ship Draw_Matrix angle test (the plain `if (!Is_Angled())` has 1.001's instruction count, residue = scheduling;
  the label's "so VC6 inlines" reason is stale); sidebar Update_Column_Availability twin (198 units); super.cpp Adjacent_Coordinate
  (count-type commutative order); building.cpp NorthLaunchVelocity (plain constructor = identical bytes, sin / cos call bindings
  swapped: count-type operand order).

## DEFERRED_TO_END.md (end phase, with the final header set)

- tube.h TubeClass::Get_Exit / Get_Count (meastes form: declared members + inline definitions after the class). With it walk.cpp
  drops Tube_Exit / Tube_Count (STEERING) and mech.cpp drops Tube_Height_Step (meastes height line): both TUs exact. Blocker:
  queue.cpp Print_CRCs 0x221b90, +13 C1 numbers (inl1 fe trace q_base / q_tube) -> 4 bytes; in-class bodies +9 / +7 and mixed
  `(void)` forms -> 8 bytes. File-scope enum probes after `#include "tube.h"` never move Print_CRCs; with the meastes tube.h,
  K dead locals at the top of Extract_Compressed_Events make Print_CRCs and every queue.cpp claim exact at K = 35, 37, 38, 51, 52,
  53 (inl1 work/qgauge_meastes_local.txt). Solve Print_CRCs once under the final header set, then apply.
- velocity.h: the planar TVelocity3D constructor for every TU (removes the bullet.cpp RA2_VELOCITY_PLANAR switch) and a
  Magnitude() member (meastes Projectile_Motion text) are blocked by the same Print_CRCs window (bare declaration: 4 bytes).
- building.cpp NorthLaunchVelocity: count-type sin / cos operand order inside the inlined TVelocity3D(yaw, pitch, magnitude)
  constructor; end-phase anchor candidate (the plain constructor gives identical bytes).
- 2026-12-02 OwnerDraw::Init_Control_Animation 0x1e04d0 BYTE-EXACT (1,021 / 1,021; claim added, removed from level2_near_equal.json; 17,890 claims). Kind-1 STEERING (labelled in the source): the image fetch after the mode chain (control-flow join `initialize:`, mode-3 path without the fetch), an ICA-only helper ICA_Set_Image_Mode, a `key` local for the Loops lookup and an `interval` local for SetTimer, Drawer stored before Shape, and two explicit zero-interval clauses in Control_Animation_Rate that return the same value as the default (they move the parent / window first-pass priorities from 110/147 to 110/107). The rebase onto the inl1 headers removed Control_Proc's named `count` STEERING (hwndarray.length() read at the guard and the final index). Methods: batch_reports/ica_exact_round5_METHODS.md, ica_exact_rebase_METHODS.md.
- 2026-12-02 (agent dat1, integrated):

No STEERING, COUNT ANCHOR, kind-2 or kind-3 construct was added. All 225 moves are plain definitions in the owning module
(extern line rewritten or one appended line), labelled `level-2 1.001 (dat1)`.

For the record (not steering):
- ra2 Conquer.CPP lines 515-517: `extern unsigned int ExceptionReturnStack / Address / Frame;` (was `void *`): decoration unified
  with the m85 except.cpp definition (data twin removed). Byte-neutral (asm stores, %08X DebugString arguments).
- Layout-held, end-phase layout pass: g_UserInfo (wonline), Ground / CrateData / CrateWater (const.cpp) stay in LinkGlobals.cpp
  only because their move turns 4 exact imgcheck rows into proven-equivalent ones (ENTITIES.md, RESULT_SUMMARY.md).
- 2026-12-02 Send_Statistics_Packet 0x28e3f0 BYTE-EXACT (5,051 B): two labelled kind-1 STEERING blocks assign the SHAD / FLAG protocol bytes as 1 / 0 in both branches instead of casting the one-bit flags (keeps 1.001's operand width). stats.cpp now reads wonline.cpp's entities by their proven names (WestwoodOnline_UserName 0xb0fcdc, g_GameServerHost2 0xb0ffc8, g_GameServerPort2 0xb0e704; were GameHostName / g_WDTServerHost / g_WDTServerPort, one entity with two names); the three LinkExtras definitions are REMOVED (no user left). EVERY FUNCTION IS NOW BYTE-EXACT: 17,891 claims, level2_near_equal.json empty.
- 2026-12-02 (agent pcr1, integrated):

## REMATCH.md

- **COUNT ANCHOR (end phase, traced, pcr1): queue.cpp `enum CountAnchorPrintCRCs` (46 C1 symbol numbers)**, after the
  Print_CRCs prototype, in place of the redundant Debug_Window_Get_Page redeclaration. Deciding stage: Print_CRCs 0x221b90 and
  Spread_Units_Around_Cell 0x220ac0 latch reloads follow the TU-wide C1 symbol sequence number (FE +0x28, W54), period 64
  (pcr1 dead-local gauge K 0..70: exact at 0-2, 48, 51, 64-66). It replaces five STEERING-COUNT forms with natural / archive
  texts: SyncState `(void)` lists, no redeclaration, `((char *)buf) + pos` (meastes ECE text, no packet view),
  `Session.MaxMaxAhead` (no snapshot), `HousesType house;` with the other locals (TibSun). It also absorbs tube.h Get_Exit /
  Get_Count / Shift, velocity.h Magnitude and the removed foot.h / unit.h anchors. Re-gauge rule: after a declaration change before
  Print_CRCs, resize this one anchor (pcr1 tools/agauge.py or var.py ANCHOR_<n>; all queue.cpp claims must stay exact).
  Supersedes: REMATCH "queue.cpp Extract_Compressed_Events ... `char *packet` view ... COUNT-FRAGILE" (the view is gone; the
  2-D-array rework note stands, our flat array now has the meastes spelling), "queue.cpp SyncState ... `()` instead of `(void)`",
  the table row "queue.cpp line 510 Debug_Window_Get_Page redeclaration", and the Print_CRCs `ahead` / `house` STEERING-COUNT
  lines (REMATCH 212 window note).
- **COUNT ANCHOR (end phase, pcr1): house.cpp `enum CountAnchorAIBuildDefense` (5 numbers)** replaces the unused
  `extern int MuteSWLaunches` anchor (link8 / endB) and the foot.h `On_Ground_Anchor` / unit.h `Get_Max_Speed_Anchor` member
  declarations (trace1). The shared headers no longer carry fake members; full check: no includer moved. Supersedes the trace1
  entries "m85 foot.h `bool On_Ground_Anchor(void) const;`" and "m85 unit.h `int Get_Max_Speed_Anchor(void) const;`" (their trace
  stays the evidence for the count) and the endB MuteSWLaunches note.
- tube.h: TubeClass::Get_Exit / Get_Count / Shift are declared members with inline definitions after the class (meastes @2280483
  and gibbo101 @e2e29f9 include/tube.h). walk.cpp Tube_Exit / Tube_Count (STEERING), mech.cpp Tube_Height_Step (INFERRED) and
  map.cpp Shift_Tube (INFERRED; it was TubeClass::Shift's 1.001 expansion) are gone; hover.cpp reads `tube->Get_Exit()`.
  Kept: mech.cpp `Cell exit = tubeptr->Exit;` (Get_Exit there: 853 B), hover.cpp Tube_Height_Step INFERRED (meastes line: 2712 B).
- velocity.h: the (planar, z) constructor for every TU IN PLACE OF the unused `TVelocity3D(double angle, T magnitude)` (meastes'
  own note; count-neutral: FE delta 0, all 18 includers exact): bullet.cpp's RA2_VELOCITY_PLANAR per-TU switch (STEERING) is gone.
  `T Magnitude(void) const` added (meastes / gibbo text): missile.cpp's MotionVector and MotionMagnitude STEERING structs are gone.
  Kept: missile.cpp Motion_Turn and the copy-constructor assignment (each natural form: 113 B, DirType::operator+ COMDAT lost).
- event.h: MegaMission byte +6 is `char Slot` (meastes include/event.h); the five `(char)...Unused_6` casts in
  Extract_Compressed_Events are gone (85 includers exact).
- queue.cpp new-run split field copy: relabelled community form (meastes has the same text); not steering.
- Kept with evidence: queue.cpp SUAC `closest` (STEERING-COUNT; first-use form 4 B at every anchor size that fixes Print_CRCs);
  techno.cpp Fire_At dead Z store (meastes Set / Nonzero_Check / scale form: 3084 B); abstract.h CountAnchorSetNotice, super.h
  CurrentSuperWeaponType, connect.h PacketRouterConnection (their removal moves Control_Proc, Reposition_Sidebar, WinMain,
  SelectClass::Action, Draw_Player_List, OnChannelJoin); mono.cpp Clear pointer locals (gibbo101 needs an extern alias too).

## DEFERRED_TO_END.md

- DONE (pcr1): the inl1 items "tube.h Get_Exit / Get_Count" and "velocity.h planar constructor and Magnitude" (Print_CRCs solved
  by the queue.cpp anchor; see above). Also the end-phase note "TVelocity3D(BASECLASS const & planar, T z) ... deferred because
  of V10".
- CORRECTION: inl1's "file-scope enum probes after `#include \"tube.h\"` never move Print_CRCs" was a probe artefact: the enum
  was written on the #include line, where the preprocessor ignores it. On its own line an enum moves the counter (+10 for 9
  enumerators).
- Open: mono.h true form (four out-of-line Clear calls and two inline expansions in Debug_Window_Proc) - no community form
  without an alias; the Print_CRCs part is now only a re-gauge of the queue.cpp anchor.
- Open: building.cpp NorthLaunchVelocity (count-type commutative order) unchanged.
- 2026-12-02 ownrdraw.cpp clean-up (AIStation f31ba513, community forms gibbo101 e2e29f9 / meastes 2280483, max one hour per function): labelled lines 34 -> 25 (COUNT ANCHOR 2 -> 1, STEERING-COUNT 1 -> 0): Session_Busy anchor removed, typing sound assigned directly, community text local and modal loop form, paint colour scoped to its use, two redundant drawer casts removed, the cell-destructor annotation dropped (matches the community text). 26 ownrdraw globals moved from LinkGlobals.cpp into ownrdraw.cpp. All 265 ownrdraw functions unchanged (bytes + 5,028 relocations). Per-line decisions: batch_reports/ownrdraw_cleanup_STEERING_REVIEW.md.
- 2026-12-02 REVERTED: the ownrdraw.cpp clean-up above (data moves) lowered the linked-image exact count 17,740 -> 17,738; ownrdraw.cpp and LinkGlobals.cpp are back to the state before it (all functions exact, linked image 17,740 exact). The batch reports stay as a record of what was tried.

## Queue ownership and CountAnchorPrintCRCs (round 12)

At commit b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5, queue.cpp defined the global queue. With that definition, its established counts were 61 enumerators in CountAnchorPrintCRCs and seven immediately before the Print_CRCs definition. Moving the definition beside DoList in TU_4D2270 restores the 48-byte initializer at retail RVA 0xd3e00 to its original translation unit. Historical commit dd90268 removed the prior definition there under the alias MirrorEventQueue.

The trace below varies only the existing named enum after the Print_CRCs prototype. The separate seven-enumerator window immediately before the function body stays fixed. All top-level includes preceding the moved declaration are identical between the two probes. This isolates the ownership change within the established pcr1 window. W54 documents the VC6 counter period of 64, and W67 documents that a named enum with N enumerators supplies N+1 C1 numbers. No front-end debugger trace was captured in this run.

| Ordered probe after moving the definition | Spread_Units_Around_Cell, RVA 0x220ac0 (3,056 bytes) | Print_CRCs, RVA 0x221b90 (11,232 bytes) | Queue claims with exact instruction bytes |
|---|---|---|---:|
| 61 enumerators | Four differences at +0x290, +0x292, +0x294, +0x296 | Eight at +0x9a9, +0x9ab, +0x9ad, +0x9af, +0xd90, +0xd92, +0xd94, +0xd96 | 68/70 |
| 66 enumerators | Exact | Exact | 70/70 |

Select 66 enumerators, a five-number increase. The end-phase label identifies this window in queue.cpp. Re-gauge it after further declarations change before either function. This two-point test establishes a working size on this revision. It does not characterize all equivalent residues.

The owning object's initializer emits four DIR32 references to the queue at offsets +0x1, +0x16, +0x1c and +0x22. Subtracting each raw COFF addend from its retail operand gives VA 0xa1e260. The same calculation gives that base for all 32 references in Execute_DoList (0x21fff0), four in Update_Event_Destination (0x220a50) and 13 in Spread_Units_Around_Cell (0x220ac0). The surviving decorated name now has a data evidence record in level2_symbols.json. The preceding round-8 queue candidate lacked this external-data record and left these three claims unresolved.

The pinned Level 2 matcher verified all 714 claims of the changed translation units (70 queue and 644 globals), with zero symbol conflicts and zero unverified library-name bindings. The whole-image gates determine whether the candidate is accepted.

## Identical-exe round 14 (2026-12-03): fast-math borders and Ion order (REMATCH_ADD of job 59c6bf99)
# Round 14 data extent

The preferred image base is 0x400000. All ranges end exclusively. Static checks used retail SHA-256 `7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e`.

## Fast-math borders

| Neutral symbol | Retail RVA | Immediate left neighbor | Immediate right neighbor | Initialized values |
|---|---|---|---|---|
| Global_7E98F8 | [0x3e98f8, 0x3ea104) | End of detproc's 24-byte initialized contribution, beginning with UseCMOV at VA 0x7e98e0 | sin_tab at VA 0x7ea104 | One DWORD equal to 1 and 514 DWORDs equal to 0. Total 2,060 bytes. |
| Global_810144 | [0x410144, 0x410944) | End of the five fast-math tables and their two declared zero trailer DWORDs | olsosdec's wCODECIndexTab at VA 0x810944, followed by wCODECStepTab | 512 initialized DWORDs equal to 0. Total 2,048 bytes. |

The detproc and olsosdec anchors each match their entire reconstructed relocation-free contributions at those addresses. The latter is 210 bytes long. The lookup tables including their two declared trailer DWORDs match the complete 155,712-byte OpenTS-derived contribution with SHA-256 `7e72fdf8ae722fca69d552c23f7e4665220ff3932d907431b415e8cb4580362a`. The two border declarations reside beside the table solely to preserve the measured order. Their source owners and purpose remain open. Replace each neutral name when a real owner is established.

A new unaligned numeric scan finds one .text and four .data hits into the prefix and eight .text and three .rsrc hits into the suffix. Neither span has any .rdata hit or numeric hit to its base. The relocation and instruction checks in exe10_DATA9 identify the nine text hits as indexed-store encodings and relative calls. The four data hits are consecutive sqrt coefficients at VAs 0x80fe70 through 0x80fe7c. The .rsrc hits are in dialog resources. No confirmed consumer or original declaration identifies either range. The existing full-contribution scan of 549 direct COFFs and 2,912 library members reports no owner, including after testing winasm's mapped data ranges.

The candidate reproduces the four-byte table input section alignment used in mathKeepTrial8. That trial's object has a paragraph-aligned empty .text. Its next isoasm input has an empty .data aligned to four bytes, and olsosdec's .data is also aligned to four. No alignment gap is required between these inputs. The object acquires 4,108 initialized bytes, with a potential eight-byte saving from the incoming paragraph alignment after the 24-byte detproc contribution. Later link alignment and section rounding are separate measurements.

## SESSION interval

A fresh static read of the retail stores confirms that the QWORD store at VA 0x664dd7 targets 0xa9ecf8, and the next TU's COORD_NONE store at VA 0x664e62 targets 0xaa0c40. This fixes a zero-filled bracket [0xa9ed00, 0xaa0c40) of exactly 8,000 bytes. Both the SESSION source and header declare one char[100][40]. In the rebuilt object its first byte follows CellSlopeAngle immediately. exe12_SESSION11 records the same total bracket in RA2 1.006 and YR 1.001, and the same narrow declaration in their headers.

The new static scan reproduces the four incidental .text values, 43 .rdata values and one .data value into the 8,000-byte interval. None points to its base. The text hits at VAs 0x4d3fa0, 0x5b9556, 0x63f955 and 0x74e857 were decoded in exe11_SESSION10 as overlapping immediates and relative calls. The .data value starts between adjacent initialized integers at 0x7cd8fe. The named array has no incoming COFF relocation from the inspected game objects. A first-half or second-half assignment of that array produces the same two retail stores. Inserting a named neutral allocation at 0x69ed00 or 0x69fca0 RVA would therefore assert an unproven interior boundary. The 4,000-byte residual remains unassigned pending a symbol, an interior consumer, or explicit authority for a layout hypothesis.

## Other ledger entries

exe10_DATA9 and exe9_DATA8 track object displacement between const, GLOBALS, queue, radar and CRT commons. Corresponding retail and rebuilt globals already account for part of those movements. The first audio BSS storage and AudioEventsCount have the same physical separation (0x4fc) in both images. The reported +0x2e4 offset is relative to the metric's page boundary. Neither difference supplies a new independently bracketed missing allocation.

## Identical-exe structural job 1 (2026-12-03, job 83cd61a9)
# Rematch and ownership changes

The baseline already contains the round-14 Ion initializer order and fast-math border changes. No count anchor was adjusted in the proposed family patches. Each family's claim-moves.json identifies its source and decorated-symbol changes relative to the pin. A source ownership move does not prove that downstream relocations still bind to their original addresses.

## Identical-exe structural job 2 (2026-12-03, job 91582f36)
# Rematch and ownership

Each candidate and accepted state supplies its cumulative claim-moves.json against the integrated source pin. Section deltas and changes to individual linked function classifications are measured against the immediate accepted parent. For families stopped at an object-level mismatch the linked result is unmeasured.

- netshare, cand1: 6 changed claim records against the pin.
- mpcoop, cand2: 1 changed claim records against the pin.
- wdtsel, cand3: 2 changed claim records against the pin.
- beacon, state1: 1 changed claim records against the pin.
- netdlg2, cand4: 3 changed claim records against the pin.
- uicmnds, cand5: 10 changed claim records against the pin.
- bitfont, cand6: 2 changed claim records against the pin.
- abstract, cand7: 27 changed claim records against the pin.
- abstype, cand8: 1 changed claim records against the pin.
- event, state2: 8 changed claim records against the pin.
- coopcamp, state3: 14 changed claim records against the pin.
- dropship, state4: 14 changed claim records against the pin.
