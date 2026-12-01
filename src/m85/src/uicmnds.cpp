/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/*
**	RA2: the commands the keyboard and the interface give the player: deploy, stop, guard, the
**	control groups, attack move, selection by type, state or rank. TibSun has no such file; the
**	code is the executable's from 0x006F57E0.
*/
#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h" // RA2: the includes this file needs
#include <string.h> // RA2: as above
#include "vector.h" // RA2: as above
#include "_tactica.h" // RA2: as above
#include "globals.h" // RA2: as above
#include "house.h" // RA2: as above
#include "tactical.h" // RA2: as above
#include "techno.h" // RA2: as above
#include "foot.h" // RA2: as above
#include "infantry.h" // RA2: as above
#include "building.h" // RA2: as above
#include "event.h" // RA2: as above
#include "target.h" // RA2: as above
#include "msglist.h" // RA2: as above
#include "session.h" // RA2: as above
#include "scenario.h" // RA2: as above
#include "voc.h" // RA2: as above
#include "_rules.h" // RA2: as above
#include "rules.h" // RA2: as above
#include "queue.h" // RA2: as above
#include "_map.h" // RA2: as above
#include "display.h" // RA2: as above
#include "planmgr.h" // RA2: as above

#include "_keyboar.h" // RA2: as above
#include "goptions.h" // RA2: as above
#include "mouse.h" // RA2: as above
#include "planning.h" // RA2: as above
#include "stringtable.h" // RA2: as above
#include "beacon.h" // RA2: as above
#include <wchar.h> // RA2: as above
#include <stdio.h> // RA2: as above
#include "tab.h" // RA2: the declarations of the commands this file defines

typedef DynamicVectorClass<TechnoClass *> TechnoList; // RA2: as above
typedef bool (__fastcall * TechnoTest)(TechnoClass * techno, int argument); // RA2: a test the selection routines apply to an object
typedef void (__fastcall * TechnoAction)(TechnoClass * techno, int argument); // RA2: an action the selection routines apply to an object
typedef bool (__fastcall * TechnoFilterFunc)(TechnoClass * techno, void const * argument); // level-2 1.001: LINK names6 2026-12-01: the test type of the claimed src/ra2/UICmnds.cpp helpers (Collect_Visible, Is_Own_Active_Unit)

extern TechnoList * TypeSelectList; // level-2 1.001: defined in ra2 UICmnds.cpp, 0xaa8dc0 (datatwin1); RA2: 0x00AC1344; the objects a selection by type or state works on

// level-2 1.001: MuteSWLaunches is Session.MultiplayerObserver (Session+0x2B0, offsetof probe; link8). // RA2: 0x00A3D548, nonzero while the launch announcements are muted
extern PlanningNodeClass * Planning_Selected_Node(void); // RA2: 0x00617A00 (planmgr); the planned node the player has selected, if any
extern void __fastcall Planning_Show_Help(bool sound, bool enable); // RA2: 0x00616EC0 (planmgr); shows the help text of planning mode (when it is turned on or off), the number of times per kind it allows
extern void __fastcall Planning_Refuse_Area_Guard(void); // RA2: 0x00616E70 (planmgr); refuses the guard command while planning mode is on

/// <summary>
/// Frees the list of objects a type, state or rank selection works on.
/// </summary>
void Free_Type_Select_List(void) // RA2: 0x006F57E0
{
	if (TypeSelectList != NULL) { // RA2: as above
		delete TypeSelectList; // RA2: the list is deleted through its virtual destructor (the call at 0x006F57EE passes 1) and the pointer cleared
		TypeSelectList = NULL; // RA2: as above
	}
}

/// <summary>
/// Whether an object belongs to the player's side, which depends on the game type.
/// </summary>
static inline bool Is_Player_Side(TechnoClass * techno) // RA2: no function of its own
{
	if (Session.Type == GAME_NORMAL) { // RA2: as above
		return techno->House->IsPlayerControl; // RA2: a normal game reads the house flag at +0x135 directly, any other game type calls HouseClass::Is_Player_Control (0x004F52B0)
	}
	return techno->House->Is_Player_Control(); // RA2: as above
}

/// <summary>
/// Whether every object of the player's control group is selected.
/// </summary>
bool __fastcall Group_Is_All_Selected(int group); // level-2 1.001: twin of 0x2ea7f0 (claimed in src/ra2/UICmnds.cpp as Group_Is_All_Selected; twins1)











/// <summary>
/// Counts the player's objects in a control group.
/// </summary>
int __fastcall Group_Count(int group); // level-2 1.001: twin of 0x2ea860 (claimed in src/ra2/UICmnds.cpp as Group_Count; twins1)












/// <summary>
/// Puts a text on the player's message list in the player's color.
/// </summary>
inline void __fastcall Show_Player_Message(wchar_t const * text, int delay) // level-2 1.001: INLINE COPY of the claimed ra2 Show_Command_Message 0x2ea8d0; the claimed Select_By_Cost inlines it (port3); RA2: 0x006F58E0
{
	if (delay == -1) { // RA2: as above
		delay = 240; // RA2: -1 stands for the default time, 240 frames
	}
	int color = 3; // RA2: as above
	if (PlayerPtr != NULL) { // RA2: as above
		color = PlayerPtr->Scheme; // RA2: as above
	}
	Session.Messages.Add_Message(NULL, 0, text, color, TextPrintType(0x4046), delay, true); // RA2: as above
}

/// <summary>
/// The style the player's messages are printed in.
/// </summary>
int Message_Style(void) // RA2: 0x006F5920; no caller in the executable, Show_Player_Message has the value inline
{
	return 0x4046; // RA2: as above
}

/// <summary>
/// How many frames the player's messages stay by default.
/// </summary>
int Message_Delay(void) // RA2: 0x006F5930; no caller in the executable, Show_Player_Message has the value inline
{
	return 240; // RA2: as above
}

// level-2 1.001: Deploy_Command (0x2ea930) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Command_Deploy) was removed and its callers use the claimed name (twins3)



















































/// <summary>
/// Orders the selected objects to guard the area they stand in.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)























// level-2 1.001: Stop_Command (0x2eabb0) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Command_Stop) was removed and its callers use the claimed name (twins3)






















int CheerFrame; // RA2: 0x00AC134C; the frame the last cheer was queued, plus the cheer rate

/// <summary>
/// Queues a cheer event once the cheer rate allows another one.
/// </summary>
// level-2 1.001: twin of the claimed ra2 All_To_Cheer_Command 0x2eac40 removed (port3, W51)
void __fastcall Show_Command_Message(wchar_t const * text, int delay); // level-2 1.001: 0x2ea8d0, defined in src/ra2/UICmnds.cpp (port3)






/// <summary>
/// Orders the selected objects that can move to scatter.
/// </summary>
// level-2 1.001: Command_Scatter has the same body as ?Scatter_Command@@YIXXZ in src/ra2/UICmnds.cpp (claimed 0x2eacf0); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Makes the selected objects the control group, taking them out of any other group first.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)















/// <summary>
/// Takes every object of the player out of a control group.
/// </summary>
void __fastcall Group_Clear(int group); // level-2 1.001: twin of 0x2eadf0 (claimed in src/ra2/UICmnds.cpp as Group_Clear; twins1)











/// <summary>
/// Whether the selection is exactly the control group: every member selected and nothing else.
/// </summary>
bool __fastcall Group_Is_Selection(int group) // RA2: 0x006F5E80
{
	for (int index = Technos.Count() - 1; index >= 0; index--) { // RA2: as above
		TechnoClass * techno = Technos[index]; // RA2: walks the object list from the end; an object of the group that is not selected, or a selected one outside it, ends it
		if (techno != NULL && !techno->IsInLimbo && Is_Player_Side(techno)) { // RA2: as above
			if (techno->Group == group - 1 && !techno->IsSelected) { // RA2: as above
				return false; // RA2: as above
			}
			if (techno->Group != group - 1 && techno->IsSelected) { // RA2: as above
				return false; // RA2: as above
			}
		}
	}
	return true; // RA2: as above
}

int GroupSelectFrame = -100; // RA2: 0x007F8BCC; the frame the last control group was selected
int GroupSelectGroup = -1; // RA2: 0x007F8BD0; the control group that was selected last
int RadarJumpFrame = -100; // RA2: 0x007F8BD4; the frame of the last jump to a radar event

/// <summary>
/// Leaves the modes that wait for a click on the map (power, waypoint, repair, sell and beacon).
/// </summary>
static inline void Cancel_Click_Modes(void) // RA2: no function of its own
{
	Map.Power_Mode_Control(0); // RA2: as above
	Map.Waypoint_Mode_Control(0, false); // RA2: as above
	Map.Repair_Mode_Control(0); // RA2: as above
	Map.Sell_Mode_Control(0); // RA2: as above
	Map.Place_Beacon_Mode_Control(0); // RA2: as above
}

/// <summary>
/// Selects the control group; a second press within 25 frames centers the view on it.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)






















/// <summary>
/// Selects the control group on top of the selection and centers the view on it.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)




















/// <summary>
/// Adds the control group to the selection.
/// </summary>
// level-2 1.001: Group_Select_Members has the same body as ?Add_Team_Command@@YIXH@Z in src/ra2/UICmnds.cpp (claimed 0x2eb060); this unreferenced second copy is removed (dedupe twin1)

// level-2 1.001: Request_Alliance (0x2eb140) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Send_Ally_Event) was removed and its callers use the claimed name (twins3)









/// <summary>
/// Asks for an alliance with the owner of the selected object when that owner is another human player.
/// </summary>
// level-2 1.001: Command_Ally has the same body as ?Alliance_Command@@YIXXZ in src/ra2/UICmnds.cpp (claimed 0x2eb1f0); this unreferenced second copy is removed (dedupe twin1)


/// <summary>
/// Deletes the planned node the player has selected, or else the player's beacon.
/// </summary>
void __cdecl Command_Delete_Plan_Or_Beacon(void) // RA2: 0x006F6490
{
	PlanningNodeClass * node = Planning_Selected_Node(); // RA2: 0x00617A00 returns the planned node the player picked (PlanningSelectedNode)
	if (node != NULL) { // RA2: as above
		node->Send_Delete_Event(); // RA2: as above
	} else {
		BeaconManager.Remove_Beacon(-1, -1); // RA2: as above
	}
}

/// <summary>
/// Starts placing a beacon.
/// </summary>
// level-2 1.001: twin of the claimed ra2 Place_Beacon_Command 0x2eb320 removed (port3, W51)






/// <summary>
/// Turns planning mode on.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)







/// <summary>
/// Turns planning mode off.
/// </summary>
// level-2 1.001: twin of the claimed src/ra2/UICmnds.cpp body (one definition; tab.cpp calls the ra2 name, twins2)







/// <summary>
/// Whether planning mode is on.
/// </summary>
bool __fastcall Is_Planning_Mode_On(void) // RA2: 0x006F6510
{
	return Planning_Is_Active(); // RA2: a plain jump to Planning_Is_Active (0x00614840)
}

/// <summary>
/// Whether every selected object can attack while moving.
/// </summary>
// level-2 1.001: Selection_Can_Attack_Move has the same body as ?All_Can_Attack_Move@@YI_NXZ in src/ra2/UICmnds.cpp (claimed 0x2eb380); this unreferenced second copy is removed (dedupe twin1)

extern bool AttackMoveMode; // level-2 1.001: defined in ra2 UICmnds.cpp, 0xaa8db8 (datatwin1); RA2: 0x00AC1330; the next order the player gives is an attack move

// level-2 1.001: Attack_Move_Command (0x2eb3d0) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Command_Attack_Move) was removed and its callers use the claimed name (twins3)



















/// <summary>
/// Ends the attack move mode.
/// </summary>
void __cdecl Cancel_Attack_Move(void) // RA2: 0x006F6660
{
	AttackMoveMode = false; // RA2: the same store as Clear_Attack_Move_Flag, at its own address with no caller in the executable
}

/// <summary>
/// Whether an order is given as a forced attack move: the mode is on, or both the force-fire and force-move keys are held and every selected object can attack while moving.
/// </summary>
bool __fastcall Can_Force_Order(void); // level-2 1.001: twin of 0x2eb4d0 (claimed in src/ra2/UICmnds.cpp as Can_Force_Order; twins1)



















/// <summary>
/// A cursor number, 71, that the display class sets at 0x0049B924.
/// </summary>
MouseType Cursor_Type_71(void) // RA2: 0x006F6730
{
	return MouseType(71); // RA2: the executable returns the constant 71, a cursor number (the display class passes it on at 0x0049B924)
}

/// <summary>
/// The area guard cursor.
/// </summary>
MouseType Cursor_Area_Guard(void) // RA2: 0x006F6740
{
	return MouseType(22); // RA2: the executable returns the constant 22 (the area guard cursor)
}

// level-2 1.001: Attack_Move_Mouse (0x2eb5b0) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Cursor_Start_Frame_77) was removed and its callers use the claimed name (twins3)







// level-2 1.001: Attack_Move_Mouse_Small (0x2eb5c0) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Cursor_Start_Frame_76) was removed and its callers use the claimed name (twins3)







// level-2 1.001: Attack_Move_Cancel (0x2eb5d0) is defined and claimed in src/ra2/UICmnds.cpp; this 1.006 twin (Clear_Attack_Move_Flag) was removed and its callers use the claimed name (twins3)







extern int TypeSelectMode; // level-2 1.001: defined in ra2 UICmnds.cpp, 0xaa8db4 (datatwin1); RA2: 0x00AC132C; what the last selection by type, state or rank selected by, 0 for none

/// <summary>
/// Sets how the next selection by type works and ends the attack move mode.
/// </summary>
// level-2 1.001: LINK names5 2026-12-01: Set_Last_Command is defined out of line once, as the claim 0x2eb5e0 in src/ra2/UICmnds.cpp (was Set_Type_Select_Mode(unsigned)); this same-body copy is inline
inline void __fastcall Set_Last_Command(int mode) // RA2: 0x006F6780
{
	TypeSelectMode = mode; // RA2: stores the mode (0xAC132C) and clears the attack move flag (0xAC1330)
	AttackMoveMode = false; // RA2: as above
}

extern bool SelectAcrossMap; // level-2 1.001: defined in ra2 UICmnds.cpp, 0xaa8db9 (datatwin1); RA2: 0x00AC133C; a selection by type or state reaches over the whole map, not only the screen

/// <summary>
/// Puts the message that says what the last selection by type or state covered in the buffer.
/// </summary>
// level-2 1.001: LINK Get_Selection_Scope_Text is defined out of line once, as ?Selection_Scope_Message@@YIXPAG@Z in src/ra2/UICmnds.cpp (claimed 0x2eb5f0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void __fastcall Get_Selection_Scope_Text(wchar_t * buffer) // RA2: 0x006F6790
{
	if (CurrentObject.Count() == 0) { // RA2: as above
		wcscpy(buffer, StringTable::LoadString("MSG:NothingSelected", NULL, "C:\\RA2\\UICmnds.cpp", 817)); // level-2 1.001: lines 817, 819, 821 (1.006: 898, 900, 902). RA2: MSG:NothingSelected, MSG:SelAcrossMap or MSG:SelAcrossScreen by UICmnds.cpp lines 898, 900 and 902
		return; // RA2: as above
	}
	if (SelectAcrossMap) { // RA2: as above
		wcscpy(buffer, StringTable::LoadString("MSG:SelAcrossMap", NULL, "C:\\RA2\\UICmnds.cpp", 819)); // RA2: as above
		return; // RA2: as above
	}
	wcscpy(buffer, StringTable::LoadString("MSG:SelAcrossScreen", NULL, "C:\\RA2\\UICmnds.cpp", 821)); // RA2: as above
}

/// <summary>
/// Puts the message that says how many objects of a kind are selected and what they are worth in the buffer.
/// </summary>
void __fastcall Get_Selection_Info_Text(wchar_t * buffer, wchar_t const * name); // level-2 1.001: twin of 0x2eb670 (claimed in src/ra2/UICmnds.cpp as Get_Selection_Info_Text; twins1)

























/// <summary>
/// Collects every object of the game that passes the test.
/// </summary>
// level-2 1.001: LINK Collect_Technos is defined out of line once, as ?Collect_Technos@@YIPAV?$DynamicVectorClass@PAVTechnoClass@@@@P6I_NPAVTechnoClass@@PBX@Z1@Z in src/ra2/UICmnds.cpp (claimed 0x2eb790); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline TechnoList * __fastcall Collect_Technos(TechnoTest test, int argument) // RA2: 0x006F6930
{
	TechnoList * list = new TechnoList(0, NULL); // RA2: the same walk as the group functions: the test decides, nothing is skipped here
	int count = Technos.Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		TechnoClass * techno = Technos[index]; // RA2: as above
		if (test(techno, argument)) { // RA2: as above
			list->Add(techno); // RA2: as above
		}
	}
	return list; // RA2: as above
}

/// <summary>
/// Collects every object on the screen that passes the test.
/// </summary>
// level-2 1.001: LINK names6 2026-12-01: Collect_Visible is defined out of line once, as the claim 0x2eb850 in src/ra2/UICmnds.cpp (was Collect_Visible_Technos(TechnoTest, int)); this same-body copy is inline (Select_Type and Refresh_Type_Select_List expand it; a copy emitted for an out-of-line call is pick-any and retired by finallink --pickfix)
inline TechnoList * __fastcall Collect_Visible(TechnoFilterFunc test, void const * argument) // RA2: 0x006F69F0
{
	TechnoList * list = new TechnoList(0, NULL); // RA2: walks the objects of the last render pass (Tactical 0x006AC7B0 and 0x006AC7C0)
	int count = TacticalMap->Selectable_Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		ObjectClass * object = TacticalMap->Selectable_Object(index); // RA2: the cast to TechnoClass is taken inside the if, so the executable keeps no register for it (matters for Select_Type, which expands this function)
		if (object->Is_Techno()) { // RA2: as above
			TechnoClass * techno = (TechnoClass *)object; // RA2: as above
			if (test(techno, argument)) { // RA2: as above
				list->Add(techno); // RA2: as above
			}
		}
	}
	return list; // RA2: as above
}

/// <summary>
/// Collects the selected objects that are technos.
/// </summary>
// level-2 1.001: LINK names6 2026-12-01: Collect_Selected is defined out of line once, as the claim 0x2eb930 in src/ra2/UICmnds.cpp (was Collect_Selected_Technos); this same-body copy is inline (a copy emitted for an out-of-line call is pick-any and retired by finallink --pickfix)
inline TechnoList * Collect_Selected(void) // RA2: 0x006F6AD0
{
	TechnoList * list = new TechnoList(0, NULL); // RA2: the selected objects that are technos, in selection order
	int count = CurrentObject.Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		ObjectClass * object = CurrentObject[index]; // RA2: as above
		if (object != NULL && object->Is_Techno()) { // RA2: as above
			list->Add((TechnoClass *)object); // RA2: as above
		}
	}
	return list; // RA2: as above
}

/// <summary>
/// Applies the action to every object of the list.
/// </summary>
// level-2 1.001: For_Each_Techno has the same body as ?For_Each@@YIXAAV?$DynamicVectorClass@PAVTechnoClass@@@@P6IXPAVTechnoClass@@PBX@Z2@Z in src/ra2/UICmnds.cpp (claimed 0x2eb9f0); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Applies the action to every object of the list that passes the test.
/// </summary>
// level-2 1.001: LINK For_Each_Techno_If is defined out of line once, as ?For_Each_If@@YIXAAV?$DynamicVectorClass@PAVTechnoClass@@@@P6I_NPAVTechnoClass@@PBX@ZP6IX12@Z22@Z in src/ra2/UICmnds.cpp (claimed 0x2eba20); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline void __fastcall For_Each_Techno_If(TechnoList * list, TechnoTest test, TechnoAction action, int test_argument, int argument) // RA2: 0x006F6BC0
{
	int count = list->Count(); // RA2: the test runs first, the action only for objects that pass it
	for (int index = 0; index < count; index++) { // RA2: as above
		TechnoClass * techno = (*list)[index]; // RA2: as above
		if (test(techno, test_argument)) { // RA2: as above
			action(techno, argument); // RA2: as above
		}
	}
}

/// <summary>
/// Whether every object of the list passes the test.
/// </summary>
// level-2 1.001: LINK All_Technos_Pass is defined out of line once, as ?All_Of@@YI_NAAV?$DynamicVectorClass@PAVTechnoClass@@@@P6I_NPAVTechnoClass@@PBX@Z2@Z in src/ra2/UICmnds.cpp (claimed 0x2eba70); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline bool __fastcall All_Technos_Pass(TechnoList * list, TechnoTest test, int argument) // RA2: 0x006F6C10
{
	int count = list->Count(); // RA2: stops at the first object that fails the test
	for (int index = 0; index < count; index++) { // RA2: as above
		if (!test((*list)[index], argument)) { // RA2: as above
			return false; // RA2: as above
		}
	}
	return true; // RA2: as above
}

/// <summary>
/// Whether any object of the list passes the test.
/// </summary>
// level-2 1.001: Any_Techno_Passes has the same body as ?Any_Of@@YI_NAAV?$DynamicVectorClass@PAVTechnoClass@@@@P6I_NPAVTechnoClass@@PBX@Z2@Z in src/ra2/UICmnds.cpp (claimed 0x2ebab0); this unreferenced second copy is removed (dedupe twin1)

/// <summary>
/// Finds a name in a list of names; -1 when it is not there.
/// </summary>
// level-2 1.001: LINK names6 2026-12-01: Find_Name is defined out of line once, as the claim 0x2ebaf0 in src/ra2/UICmnds.cpp (was Find_Name_Index(... const &)); this same-body copy is inline (Collect_Selected_Type_Names expands it; a copy emitted for an out-of-line call is pick-any and retired by finallink --pickfix)
inline int __fastcall Find_Name(DynamicVectorClass<char const *> & names, char const * name) // RA2: 0x006F6C90
{
	for (int index = 0; index < names.Count(); index++) { // RA2: as above
		if (strcmp(name, names[index]) == 0) { // RA2: as above
			return index; // RA2: a plain strcmp search; -1 when the name is not in the list
		}
	}
	return -1; // RA2: as above
}

int __fastcall Is_Owned_Active(TechnoClass * techno, int argument); // RA2: 0x006F6FE0; defined below

static inline TechnoList * Collect_Owned_Visible(void) // RA2: no function of its own; the objects on the screen that are active and the player's
{
	TechnoList * list = new TechnoList(0, NULL); // RA2: as above
	int count = TacticalMap->Selectable_Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		ObjectClass * object = TacticalMap->Selectable_Object(index); // RA2: as above
		if (object->Is_Techno()) { // RA2: as above
			TechnoClass * techno = (TechnoClass *)object; // RA2: as above
			if (((TechnoTest)Is_Owned_Active)(techno, 0)) { // RA2: as above
				list->Add(techno); // RA2: as above
			}
		}
	}
	return list; // RA2: as above
}

static inline bool Has_Unselected_Combatants(TechnoList * list) // RA2: no function of its own
{
	int count = list->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		TechnoClass * techno = (*list)[index]; // RA2: as above
		if (techno->Fetch_RTTI() != RTTI_BUILDING && techno->Techno_Type_Class()->IsSelectableCombatant && !techno->IsSelected) { // RA2: as above
			return true; // RA2: as above
		}
	}
	return false; // RA2: as above
}

/// <summary>
/// Selects the player's combatants on the screen, or all over the map when none on the screen is left to select.
/// </summary>
void __fastcall Select_All_Combatants(bool clear) // RA2: 0x006F6D00
{
	// level-2 1.001: no MuteSWLaunches early return here
	TacticalMap->Unselect_Foreign_Object(); // RA2: as above
	if (TypeSelectMode != 1) { // RA2: as above
		SelectAcrossMap = false; // RA2: as above
	}
	TechnoTest test = (TechnoTest)Is_Owned_Active; // RA2: as above
	TechnoList * list; // RA2: as above
	if (SelectAcrossMap) { // RA2: as above
		list = Collect_Technos(test, 0); // RA2: as above
	} else {
		list = Collect_Owned_Visible(); // RA2: as above
		if (!Has_Unselected_Combatants(list)) { // RA2: as above
			SelectAcrossMap = true; // RA2: as above
		}
		if (SelectAcrossMap) { // RA2: as above
			delete list; // RA2: as above
			list = Collect_Technos(test, 0); // RA2: as above
		}
	}
	if (clear) { // RA2: as above
		TacticalMap->Unselect_All(); // RA2: as above
	}
	int count = list->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		TechnoClass * techno = (*list)[index]; // RA2: as above
		if (techno->Fetch_RTTI() != RTTI_BUILDING && techno->Techno_Type_Class()->IsSelectableCombatant) { // RA2: as above
			techno->Select(); // RA2: as above
		}
	}
	wchar_t buffer[256]; // RA2: as above
	Get_Selection_Scope_Text(buffer); // RA2: as above
	Show_Command_Message(buffer, -1); // RA2: as above (level-2 1.001: the claimed ra2 body, port3)
	delete list; // RA2: as above
	TypeSelectMode = 1; // RA2: as above
	AttackMoveMode = false; // RA2: as above
}

/// <summary>
/// Whether the object is active and belongs to the player's side.
/// </summary>
int __fastcall Is_Owned_Active(TechnoClass * techno, int argument) // RA2: 0x006F6FE0
{
	if (techno != NULL && techno->IsActive && Is_Player_Side(techno)) { // RA2: as above
		return 1; // RA2: the executable returns 1 or 0 as an int, not as a bool
	}
	return 0; // RA2: as above
}

bool __fastcall Is_Type_Match(TechnoClass * techno, void const * name); // RA2: 0x006F7190; level-2 1.001: LINK names5 2026-12-01: defined once, as the claim 0x2ebfe0 in src/ra2/UICmnds.cpp (was Is_Player_Alive_Unit_Of, int / char const *)

/// <summary>
/// Takes every object of a kind out of the selection: those on the screen, or on the whole map after a selection by type reached over it.
/// </summary>
void __fastcall Unselect_Type(char const * name) // RA2: 0x006F7020
{
	TechnoTest test = (TechnoTest)Is_Type_Match; // RA2: the test pointer Is_Player_Alive_Unit_Of gets the name as its second argument
	TechnoList * list; // RA2: as above
	if (SelectAcrossMap) { // RA2: as above
		list = Collect_Technos(test, (int)name); // RA2: as above
	} else {
		list = Collect_Visible((TechnoFilterFunc)test, name); // RA2: as above
	}
	int count = list->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		(*list)[index]->Unselect(); // RA2: as above
	}
	delete list; // RA2: as above
}

/// <summary>
/// Whether the object is active, the player's, and of the kind of the name.
/// </summary>
#if 0 // level-2 1.001: LINK names5 2026-12-01: Is_Type_Match is defined once, as the claim 0x2ebfe0 in src/ra2/UICmnds.cpp (bool); this int twin body is compiled out
int __fastcall Is_Player_Alive_Unit_Of(TechnoClass * techno, char const * name) // RA2: 0x006F7190
{
	if (techno != NULL && techno->IsActive && Is_Player_Side(techno) && techno->Is_Type_Named(name)) { // RA2: as above
		return 1; // RA2: returns an int, 1 or 0, like Is_Owned_Active
	}
	return 0; // RA2: as above
}
#endif

/// <summary>
/// Selects every object of a kind: those on the screen, or on the whole map after a selection by type reached over it.
/// </summary>
void __fastcall Select_Type(char const * name) // RA2: 0x006F71E0
{
	bool voice = AllowVoice; // RA2: the voice flag is saved, switched off while the objects are selected and put back at the end
	AllowVoice = false; // RA2: as above
	TechnoTest test = (TechnoTest)Is_Type_Match; // RA2: as above
	TechnoList * list = SelectAcrossMap ? Collect_Technos(test, (int)name) : Collect_Visible((TechnoFilterFunc)test, name); // RA2: as above
	int count = list->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		(*list)[index]->Select(); // RA2: as above
	}
	delete list; // RA2: as above
	AllowVoice = voice; // RA2: as above
}

/// <summary>
/// Whether the object is of any of the kinds in the list.
/// </summary>
// level-2 1.001: Matches_Any_Name has the same body as ?Has_Type_Name@@YI_NPAVTechnoClass@@PAV?$DynamicVectorClass@PBD@@@Z in src/ra2/UICmnds.cpp (claimed 0x2ec450); this unreferenced second copy is removed (dedupe twin1)

bool TypeSelectKeyHeld; // RA2: 0x00AC133D; the type select key is down (set by Type_Select_Key_Down)
unsigned long TypeSelectKeyTime; // RA2: 0x00AC1340; timeGetTime when the type select key went down



/// <summary>
/// Whether the type select key is down.
/// </summary>
bool Is_Type_Select_Key_Held(void); // level-2 1.001: twin of 0x2ec4f0 (claimed in src/ra2/UICmnds.cpp as Is_Type_Select_Key_Held; twins1)




/// <summary>
/// Collects the type names of the selected objects, each once.
/// </summary>
// level-2 1.001: LINK Collect_Selected_Type_Names is defined out of line once, as ?Collect_Selected_Names@@YIPAV?$DynamicVectorClass@PBD@@XZ in src/ra2/UICmnds.cpp (claimed 0x2ec500); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline DynamicVectorClass<char const *> * Collect_Selected_Type_Names(void) // RA2: 0x006F76C0
{
	DynamicVectorClass<char const *> * names = new DynamicVectorClass<char const *>(0, NULL); // RA2: the kind names of the selected objects, each once; Find_Name_Index and Add are expanded here
	int count = CurrentObject.Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		char const * name = CurrentObject[index]->Class_Of()->Name(); // RA2: as above
		if (Find_Name(*names, name) == -1) { // RA2: as above
			names->Add(name); // RA2: as above
		}
	}
	return names; // RA2: as above
}

/// <summary>
/// Applies the action to every object of a kind: those on the screen, or on the whole map after a selection by type reached over it.
/// </summary>
void __fastcall For_Each_Of_Type(char const * name, TechnoAction action, int argument) // RA2: 0x006F7800
{
	TechnoTest test = (TechnoTest)Is_Type_Match; // RA2: the same two walks as Unselect_Type, then the action for each object (a call through the pointer, the argument on the stack)
	TechnoList * list; // RA2: as above
	if (SelectAcrossMap) { // RA2: as above
		list = Collect_Technos(test, (int)name); // RA2: as above
	} else {
		list = Collect_Visible((TechnoFilterFunc)test, name); // RA2: as above
	}
	int count = list->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		action((*list)[index], argument); // RA2: as above
	}
	delete list; // RA2: as above
}

/// <summary>
/// Takes an object that is going away out of the list a type, state or rank selection works on.
/// </summary>
void __fastcall Detach_From_Command_List(AbstractClass * object) // RA2: 0x006F7970
{
	if (TypeSelectList != NULL) { // RA2: the list is searched from its end and the first hit is removed with Delete_Index
		for (int index = TypeSelectList->Count() - 1; index >= 0; index--) { // RA2: the executable searches from the end
			if ((*TypeSelectList)[index] == object) { // RA2: as above
				TypeSelectList->Delete_Index(index); // RA2: as above
				return; // RA2: as above
			}
		}
	}
}

bool __fastcall Is_Own_Active_Unit(TechnoClass * techno, void const * data); // RA2: 0x006F7DF0; defined below; level-2 1.001: LINK names6 2026-12-01: the claim 0x2ecc20 in src/ra2/UICmnds.cpp (was Is_Selectable_Player_Techno, int / int)

/// <summary>
/// Makes the list a state or rank selection works on: the selected objects, or when none is a techno, the player's objects on the screen that are not buildings.
/// </summary>
void __cdecl Refresh_Type_Select_List(void) // RA2: 0x006F79C0
{
	if (TypeSelectList != NULL) { // RA2: the old list is deleted, the selected technos are collected and, when there are none, the player technos on the screen that are not buildings
		delete TypeSelectList; // RA2: as above
		TypeSelectList = NULL; // RA2: as above
	}
	TypeSelectList = Collect_Selected(); // RA2: as above
	if (TypeSelectList->Count() == 0) { // RA2: as above
		delete TypeSelectList; // RA2: as above
		TypeSelectList = NULL; // RA2: as above
		TypeSelectList = Collect_Visible(Is_Own_Active_Unit, NULL); // RA2: as above
	}
}



/// <summary>
/// Whether the object is active, the player's, and not a building.
/// </summary>
// level-2 1.001: LINK names6 2026-12-01: Is_Own_Active_Unit is defined out of line once, as the claim 0x2ecc20 in src/ra2/UICmnds.cpp (bool; was Is_Selectable_Player_Techno, int / int); this same-body copy is inline (Refresh_Type_Select_List expands it through the constant test pointer; its address is taken, so a pick-any copy is emitted and retired by finallink --pickfix)
inline bool __fastcall Is_Own_Active_Unit(TechnoClass * techno, void const * data) // RA2: 0x006F7DF0
{
	if (techno != NULL && techno->IsActive && Is_Player_Side(techno) && techno->Fetch_RTTI() != RTTI_BUILDING) { // RA2: the test the function above passes to Collect_Visible_Technos; RA2 expands it there
		return 1; // RA2: returns an int, 1 or 0, like Is_Owned_Active
	}
	return 0; // RA2: as above
}

/// <summary>
/// The message that says which health state a selection by health picked.
/// </summary>
wchar_t const * __fastcall Health_Message(int kind) // RA2: 0x006F7E40
{
	if (kind == 0) { // RA2: MSG:Critical, MSG:HeavilyDamaged, MSG:Healthy by UICmnds.cpp lines 1454, 1456, 1458; an empty string otherwise
		return StringTable::LoadString("MSG:Critical", NULL, "C:\\RA2\\UICmnds.cpp", 1454); // RA2: UICmnds.cpp lines 1454, 1456 and 1458
	}
	if (kind == 1) { // RA2: as above
		return StringTable::LoadString("MSG:HeavilyDamaged", NULL, "C:\\RA2\\UICmnds.cpp", 1456); // RA2: as above
	}
	if (kind == 2) { // RA2: as above
		return StringTable::LoadString("MSG:Healthy", NULL, "C:\\RA2\\UICmnds.cpp", 1458); // RA2: as above
	}
	return L""; // RA2: as above
}

// level-2 1.001: REMOVED Next_Health_Kind - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller














/// <summary>
/// The message that says which rank a selection by rank picked.
/// </summary>
wchar_t const * __fastcall Rank_Message(int kind) // RA2: 0x006F8130
{
	if (kind == 0) { // RA2: MSG:Elite, MSG:Veteran, MSG:LittleExperience by UICmnds.cpp lines 1528, 1530, 1532; an empty string otherwise
		return StringTable::LoadString("MSG:Elite", NULL, "C:\\RA2\\UICmnds.cpp", 1528); // RA2: UICmnds.cpp lines 1528, 1530 and 1532
	}
	if (kind == 1) { // RA2: as above
		return StringTable::LoadString("MSG:Veteran", NULL, "C:\\RA2\\UICmnds.cpp", 1530); // RA2: as above
	}
	if (kind == 2) { // RA2: as above
		return StringTable::LoadString("MSG:LittleExperience", NULL, "C:\\RA2\\UICmnds.cpp", 1532); // RA2: as above
	}
	return L""; // RA2: as above
}

// level-2 1.001: REMOVED Next_Rank_Kind - no 1.001 counterpart (1.006 source; every 1.001 function of this range is claimed); no caller














char * __fastcall Pick_Type_By_Cost(TechnoList const & objects, char const * name, int limit, int * best);

static char PreviousCostType[100];
static int PreviousCost;

// level-2 1.001: INFERRED predicate shared by the selection and mixed-name checks.
static inline bool __fastcall Cost_Type_Matches(TechnoClass * object, int argument)
{
	char const * const & id = object->Class_Of()->Name();
	return argument && strcmp(id, (char const *)argument) == 0;
}

// level-2 1.001: INFERRED callback for For_Each_Techno_If.
static inline void __fastcall Select_Cost_Member(TechnoClass * object, int)
{
	object->Select();
}

// Selects the object type with the next lower total cost, wrapping to the most valuable type.
void __fastcall Select_By_Cost(bool clear)
{
	int best;
	char * name;
	if (TypeSelectMode != 5) {
		Refresh_Type_Select_List();
		TacticalMap->Unselect_All();
		name = Pick_Type_By_Cost(*TypeSelectList, NULL, 0x7fffffff, &best);
	} else {
		name = Pick_Type_By_Cost(*TypeSelectList, PreviousCostType, PreviousCost, &best);
		if (clear) {
			TacticalMap->Unselect_All();
		}
	}

	For_Each_Techno_If(TypeSelectList, Cost_Type_Matches, Select_Cost_Member, (int)name, 0);

	wchar_t const * label = NULL;
	TechnoList * selected = Collect_Selected();
	if (!All_Technos_Pass(selected, Cost_Type_Matches, (int)name)) {
		label = StringTable::LoadString("MSG:Mixed", NULL, "C:\\RA2\\UICmnds.cpp", 1485);
	}
	if (label == NULL && CurrentObject.Count() > 0) {
		label = CurrentObject[0]->Class_Of()->UIName;
	}
	wchar_t buffer[256];
	Get_Selection_Info_Text(buffer, label);
	Show_Player_Message(buffer, -1);
	PreviousCost = best;
	strcpy(PreviousCostType, name);
	if (name != NULL) {
		delete [] name;
	}
	if (selected->Count() == 0) {
		Set_Last_Command(0);
	} else {
		Set_Last_Command(5);
	}
	delete selected;
}


/// <summary>
/// Collects the type names of a list of objects, each once.
/// </summary>
// level-2 1.001: LINK Collect_Type_Names is defined out of line once, as ?Collect_Type_Names@@YIPAV?$DynamicVectorClass@PBD@@PAV?$DynamicVectorClass@PAVTechnoClass@@@@@Z in src/ra2/UICmnds.cpp (claimed 0x2ed2c0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline DynamicVectorClass<char const *> * __fastcall Collect_Type_Names(TechnoList const & objects) // RA2: 0x006F84A0
{
	DynamicVectorClass<char const *> * names = new DynamicVectorClass<char const *>(0, NULL); // RA2: the same walk as Collect_Selected_Type_Names over a list the caller gives
	int count = objects.Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		char const * name = objects[index]->Class_Of()->Name(); // RA2: as above
		if (Find_Name(*names, name) == -1) { // RA2: as above
			names->Add(name); // RA2: as above
		}
	}
	return names; // RA2: as above
}

/// <summary>
/// Picks the kind of the list's objects that is worth the most but still less than the limit, or the one worth the most; returns its name in a new buffer.
/// </summary>
char * __fastcall Pick_Type_By_Cost(TechnoList const & objects, char const * name, int limit, int * best) // RA2: 0x006F85E0
{
	DynamicVectorClass<char const *> * names = Collect_Type_Names(objects); // RA2: the kinds of the list with what the objects of each cost (Cost_Of of the type for the house of the object, vtable offset 132)
	DynamicVectorClass<int> * costs = new DynamicVectorClass<int>(0, NULL); // RA2: the cost of the objects of each kind
	int count = names->Count(); // RA2: as above
	for (int index = 0; index < count; index++) { // RA2: as above
		costs->Add(0); // RA2: as above
	}
	int total = objects.Count(); // RA2: as above
	for (int item = 0; item < total; item++) { // RA2: as above
		TechnoClass * object = objects[item]; // RA2: as above
		char const * id = object->Class_Of()->Name(); // RA2: as above
		int found = Find_Name(*names, id); // RA2: as above
		HouseClass * house = object->House; // RA2: as above
		int sum = (*costs)[found]; // RA2: as above
		int cost = ((TechnoTypeClass const *)object->Class_Of())->Cost_Of(house); // RA2: as above
		(*costs)[found] = sum + cost; // RA2: as above
	}
	*best = 0; // RA2: as above
	int pick = -1; // RA2: as above
	if (name != NULL) { // RA2: as above
		for (int entry = 0; entry < count; entry++) { // RA2: as above
			if (strcmp(name, (*names)[entry]) != 0) { // RA2: as above
				int cost = (*costs)[entry]; // RA2: as above
				if (cost < limit && cost > *best) { // RA2: as above
					*best = cost; // RA2: as above
					pick = entry; // RA2: as above
				}
			}
		}
	}
	if (name == NULL || *best == 0) { // RA2: as above
		int most = 0; // RA2: as above
		int which = -1; // RA2: as above
		for (int slot = 0; slot < count; slot++) { // RA2: as above
			if ((*costs)[slot] > most) { // RA2: as above
				most = (*costs)[slot]; // RA2: as above
				which = slot; // RA2: as above
			}
		}
		*best = most; // RA2: as above
		pick = which; // RA2: as above
	}
	char const * selected = name; // RA2: as above
	if (pick != -1) { // RA2: as above
		selected = (*names)[pick]; // RA2: as above
	}
	char * result = new char[100]; // RA2: as above
	if (selected != NULL) { // RA2: as above
		strcpy(result, selected); // RA2: as above
	}
	delete names; // RA2: as above
	delete costs; // RA2: as above
	return result; // RA2: as above
}

// level-2 1.001: REMOVED Reset_Group_Select - uncalled extra, m85 1.006 definition, no 1.001 counterpart (extra1 class 2m); extra2 qualified-name review + whole-object gate









TechnoClass * SidebarStructureTabObject; // RA2: 0x00AC1334; the building the structure tab shows
TechnoClass * SidebarDefenseTabObject; // RA2: 0x00AC1338; the building the defense tab shows

/// <summary>
/// Makes a building the one the structure tab or the defense tab shows, by the building type's build category.
/// </summary>
void __fastcall Set_Tab_Building(BuildingClass * building) // RA2: 0x006F8A00
{
	if (building->Class->BuildCat == 5) { // RA2: build category 5 (BuildCat at +0xBA0 of the type) goes to the defense tab slot, any other to the structure tab slot
		SidebarDefenseTabObject = building; // RA2: as above
	} else {
		SidebarStructureTabObject = building; // RA2: as above
	}
}

// level-2 1.001: REMOVED Clear_Sidebar_Tab_Object - uncalled extra, m85 1.006 definition, no 1.001 counterpart (extra1 class 2m); extra2 qualified-name review + whole-object gate


















/// <summary>
/// The building the structure tab shows.
/// </summary>
TechnoClass * Get_Structure_Tab_Object(void) // RA2: 0x006F8A50
{
	return SidebarStructureTabObject; // RA2: returns the slot at 0x00AC1334
}

/// <summary>
/// The building the defense tab shows.
/// </summary>
TechnoClass * Get_Defense_Tab_Object(void) // RA2: 0x006F8A60
{
	return SidebarDefenseTabObject; // RA2: returns the slot at 0x00AC1338
}

// level-2 1.001: AbstractClass::Is_Techno is now inline in abstract.h (HEADER_BATCH #26); out-of-line definition removed
