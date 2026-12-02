# dd1 ANCHORS (Claude agent dd1, 2026-12-02): the in-scope COUNT ANCHORs, what they supply, what was tried, outcome

Scratch only: dd1/base = P src + P/metadata level2_*.json copied 2026-12-02 (base/COPIED_UTC.txt); full check
chk_base/check_2026-12-02T121010Z.json = 17,887 / 17,887 matched, symbol_conflicts 0, vtable_class_conflicts 0.
Traces: result/trace (fe.py from stub1/endA, FE record +0x28 = C1 symbol sequence number; `fe_delta_<tag>.txt` = per-class
histogram of the shift against the base dump, plus the named globals). Variants: result/tools/variants.json + spec/*.py
(built by result/tools/mk.py; never stacked).

## Search for natural replacements (applies to every anchor)

Every in-scope anchor SUPPLIES numbers (+1 .. +25); none removes numbers. A natural replacement therefore has to be a real
declaration that our headers lack and that adds exactly the same count in the same header (W73: per header, includers differ).

1. **Real 1.001 members missing from the m85 headers** (tools/missall.py: claimed `?m@Class@@` whose name does not occur in the
   header that defines Class). Over all 613 m85 headers: 102 such members (trace/missall.txt), mostly ra2-tree classes (BitFont, CampScor, cpoint,
   power, tooltip, mpcoop, multiplayer ...). In the anchor headers only **super.h** has any: SuperClass::Deactivate_Firestorm
   (0x293fe0, `c2 08 00`, no retail reference, order between Can_Place and Is_Charging; TibSun and gibbo YR super.h declare
   `void Deactivate_Firestorm(int, bool player) const;`) and Remove_Animation (= m85 Detach_Animation, a name difference only).
   abstract.h, building.h, connect.h, firewall.h, foot.h, unit.h: none.
2. **Inverse (1.006-only "reserves")** (tools/deadall.py): unit.h Reload_AI / Jellyfish_AI, building.h Charge_Turret /
   Discharge_Turret / Charging_AI, foot.h Optimize_Moves / Unknown_Virtual_4D0 (has occurrences). Removing them takes numbers
   away, so they cannot replace an anchor that supplies numbers; they are the material for Part B (absorbing additions).
3. **TibSun declaration forms** (tools/tsdiff.py, opents_TibSun class bodies vs ours): unit.h Get_Max_Speed / Is_Immobilized and
   foot.h On_Ground are exactly the overrides the retail vtables prove absent (they are why the anchors exist); abstract.h
   Get_Object_Size_Delta is virtual (would change the vtable); building.h only Disable/Enable_Sensor_Array, Is_Powered_On
   (2 numbers each, unused, no RA2 evidence) and the virtual Scatter_Incoming_Infantry; super.h Drop_Pods (TibSun only) and
   the anonymous `enum { ANIMATION_STAGES=54 };` that our Unused_64 replaced.
4. **Measured cost model** (house.cpp AI_Build_Defense locals, all 137 move by the same amount):
   - removing super.h's anchor extern: -1 (S0);
   - plus `void Deactivate_Firestorm(int, bool player) const;` in SuperClass: net +2, i.e. the declaration costs **3** when the
     name already exists earlier in the TU (HouseClass::Deactivate_Firestorm in house.h), not 2 (S1);
   - the same without the parameter name: identical (S2) - **parameter names in declarations cost 0**;
   - plus TibSun `enum { ANIMATION_STAGES=54 };` instead: net +1, an anonymous one-enumerator enum costs **2** (S4).
   So the available natural additions are 2 / 3 numbers each and no combination reaches -1 + x = 0 without a removal.

## Per anchor

| anchor | supplies | victims (label / trace) | tried | outcome |
|---|---|---|---|---|
| abstract.h `enum CountAnchorSetNotice { }` | 1 (lost overload pair Unknown_Virtual_0 after the Set_Notice rename) | Print_CRCs | real INoticeSink name: none known (gibbo `INoticeSink_Unknown` is a placeholder and unique, 0); no missing real member in abstract.h; TibSun-only Get_Object_Size_Delta is virtual | KEEP |
| building.h `enum CountAnchorVirt1` (tag + 24) | 25 (six removed 1.006 in-class inline overrides) | Print_CRCs, Spread_Units_Around_Cell, Reposition_Sidebar, SelectClass::Action, WinMain | no missing real BuildingClass member; TibSun-only non-virtuals give at most 6 and have no RA2 evidence; reaching 25 with unused TibSun declarations would be count fitting, not evidence | KEEP |
| connect.h `extern ConnectionClass * PacketRouterConnection` | 1 | label: count-type (session.h includes connect.h, so every session.h includer) | no missing real ConnectionClass member (missall / tsdiff empty) | KEEP |
| firewall.h `FirewallHelperClass(void);` | 1 (ctor overload) | OnChannelJoin, OnGameStart | 1.001 has no constructor or initialiser; 1.006 / gibbo / meastes define a 4-store ctor (would emit code); no missing real member | KEEP |
| foot.h `On_Ground_Anchor` | 2 | Print_CRCs, AI_Build_Defense | the only TibSun-only FootClass member is the On_Ground override itself (retail slot = ObjectClass::On_Ground) | KEEP |
| super.h `extern SuperWeaponType CurrentSuperWeaponType` | 1 | AI_Build_Defense, Reposition_Sidebar | S0 -1; S1/S2 real Deactivate_Firestorm +3 (net +2); S4 TibSun ANIMATION_STAGES +2 (net +1); super.h has no 1.006-only member to remove (every SuperClass declaration is claimed or a used inline) | KEEP; Deactivate_Firestorm documented as a ready real declaration that needs a -2 partner |
| unit.h `Get_Max_Speed_Anchor` | 2 | Print_CRCs, AI_Build_Defense | the only TibSun-only UnitClass members are virtual overrides (Get_Max_Speed: retail slot = TechnoClass body; Is_Immobilized: an override would change the emitted UnitClass vtable); no missing real member | KEEP |
| house.cpp `extern int MuteSWLaunches` | 1 | AI_Build_Defense (cls4 -1 x145, endB) | no file-scope declaration after AI_Build_Defense to move up (Normalize_Color / House_Index_From_Name are already declared in house.h); MuteSWLaunches is Session.MultiplayerObserver in 1.001 | KEEP |
| mapgen.cpp `enum CountAnchorLevelLeptonH` (5) | 6 (LEVEL_LEPTON_H dynamic initialiser dropped by RA2_GEO_DROP) | Split_Region, Create_Urban_Area | the 6 numbers belong to the generated initialiser (`_$E` helper and its temporaries); a form that keeps them must emit the initialiser, which 1.001 mapgen does not have | KEEP |
| sidebar.cpp `enum CountAnchorGeoZero` (5) | 6 (GeoZero static dropped) | SelectClass::Action, Reposition_Sidebar | same reasoning as mapgen | KEEP |
| sidebar.cpp `extern bool IsCameoTextShown` | 1 | Reposition_Sidebar | 1.006 global (mischa85 sidebar.cpp:191); 1.001 flag is Map.IsCameoText; no later file-scope declaration to move up | KEEP |
| sidebar.cpp 30 dead locals (~3224) | local symbol-ID chunk (not C1 numbers) | Reposition_Sidebar | not attempted beyond review: needs a real body with ~30 more symbols; meastes / mischa85 bodies have the same shape as ours | KEEP |
| wonline.cpp `enum CountAnchorLevelLeptonH` (5) | 6 | Draw_Player_List, OnChannelJoin | as mapgen | KEEP |

Result: **0 of 13 anchors replaced**; all kept unchanged (no source change delivered). None was weakened or moved.

## Part B

- **GetItem fold 0x4f6220** (ScoutStruct copy constructor, +2 in _house.h): _house.h has no 1.006-only declaration. One-for-one
  swap G1 (copy ctor in place of the TibSun `ScoutStruct(HouseClass *)` ctor) does NOT compile: house.cpp 467-468
  `ScoutNodes.Add(Houses[index])` converts through it (C2664). AngerStruct(HouseClass *) is used the same way (lines 464-465).
  The other two ScoutStruct members (operator== / != ) are used by claimed VectorClass members (G_swap, earlier). STILL OPEN.
  Side measurement (fe_delta_*_G1): the swap would have been -2 / -3 in sidebar / startup / wonline, so even a compiling swap
  would not balance.
- **CCINIClass getters x5 (coopcamp 0x902f0)**: NOT a count tie. C1 (five const declarations moved into the INIClass stub after
  Put_String), C2 (after the data members) and C3 (C2 without const) all leave every NAMED local of the ctor at 0 and the TU total
  at 0 (the +17 is transient, only the INIClass / List<INISection *> vtable records between the two classes); all three add 2
  unnamed cls4 and 9 cls3 temporaries and a reference to `??_7?$VectorClass@PAD@@6B@` (one more inline expansion inside the
  `new CoopCampaignType[Count]` path) and give the same 1,448-byte register-web difference. The trigger is the class scope of the
  callee declarations (CCINIClass -> INIClass), with or without const, i.e. a C1 lowering / inlining difference, not a sequence
  number shift. No count anchor can fix it. STILL OPEN (next step: a C2 inline trace of the ctor, base vs C3).
- **super 3 extra initialisers**: already RESOLVED by agent endD (DEFERRED_TO_END 2026-12-02: W29 merge into m85 super.cpp, 12
  GAMECONST initialisers + 2 ctors); nothing to do.
