/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/
#define RA2_GEO_DROP (GEO_LEVEL_LEPTON_H | GEO_RECT_NONE) // level-2 1.001: header statics without a copy in this module (RA2_GEO_BITS, globals.h)
#include "always.h"

#include "tooltip.h"

#include "data.h"
#include "dbgprint.h"
#include "globals.h"
#include "stringtable.h"

/*
**	RA2: the original path of this file, passed with each string table lookup (see stringtable.h).
*/
#define RA2_SOURCE "C:\\RA2\\ToolTip.cpp"








/// <summary>
/// Turns the tooltip system on or off.
/// A deactivated manager ignores the message traffic entirely, so no tooltip will appear
/// until it is switched back on. Anything on display is taken down as it goes off.
/// </summary>
/// <param name="state">Should tooltips be displayed?</param>
void ToolTipManager::Activate(bool state)
{
	if (IsActive != state) {
		IsActive = state;
		if (!IsActive) {
			KillTimer(Window, TOOLTIP_EVENT);
			Reset_Current();
		}

		DebugString("Tooltips are %s.\n", IsActive == true ? "on" : "off");
	}
}


/// <summary>
/// Handles the window messages that drive the tooltip display.
/// This routine must be fed the message pump's traffic. Mouse movement restarts the hover
/// countdown, a button press dismisses whatever is showing, and the timer message is what
/// brings a tooltip up and later takes it away again.
/// </summary>
/// <param name="msg">The window message to examine.</param>
void ToolTipManager::Message_Handler(MSG * msg)
{
	if (IsActive == true) {

		switch (msg->message) {
			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
			case WM_MBUTTONDOWN:
			case WM_MBUTTONUP:
				KillTimer(Window, TOOLTIP_EVENT);
				Reset_Current();
				break;

			case WM_MOUSEMOVE:
				if (ToolTipDelay != 0 && !CursorCheat) {
				KillTimer(Window, TOOLTIP_EVENT);
				SetTimer(Window, TOOLTIP_EVENT, ToolTipDelay, NULL);
				Reset_Current();
				} else {
					GetCursorPos((LPPOINT)&LastMousePos);
					ScreenToClient(Window, (LPPOINT)&LastMousePos);
					CurrentToolTip = Find_From_Pos((Point2D &)LastMousePos);
					if (Process()) {
						SetTimer(Window, TOOLTIP_EVENT, ToolTipLifetime, NULL);
					}
				}
				break;

			case WM_TIMER:
				if (msg->wParam == TOOLTIP_EVENT) {
					KillTimer(Window, TOOLTIP_EVENT);
					if (CurrentToolTip != NULL) {
						Reset_Current();
					} else {
						GetCursorPos((LPPOINT)&LastMousePos);
						ScreenToClient(Window, (LPPOINT)&LastMousePos);
						CurrentToolTip = Find_From_Pos((Point2D &)LastMousePos);
						if (Process()) {
							SetTimer(Window, TOOLTIP_EVENT, ToolTipLifetime, NULL);
						}
					}
				}
				break;

		}
	}
}


/// <summary>
/// Fetches how long the mouse must hover before a tooltip appears.
/// </summary>
/// <returns>Returns with the hover time, in milliseconds.</returns>
int ToolTipManager::Get_Timer_Delay(void)
{
	return(ToolTipDelay);
}


/// <summary>
/// Sets how long the mouse must hover before a tooltip appears.
/// </summary>
/// <param name="delay">The hover time, in milliseconds.</param>
// level-2 1.001: twin of 0x2e0ac0 (claimed in src/ra2/ToolTip.cpp as Set_Timer_Delay; twins1)





/// <summary>
/// RA2: keeps the tooltip delay so that Restore_Timer_Delay can put it back.
/// </summary>
// level-2 1.001: twin of 0x2e0ad0 (claimed in src/ra2/ToolTip.cpp as Save_Timer_Delay; twins1)





/// <summary>
/// RA2: puts back the tooltip delay kept by Save_Timer_Delay.
/// </summary>
// level-2 1.001: twin of 0x2e0ae0 (claimed in src/ra2/ToolTip.cpp as Restore_Timer_Delay; twins1)





/// <summary>
/// Fetches how long a tooltip stays on screen.
/// </summary>
/// <returns>Returns with the display time, in milliseconds.</returns>
int ToolTipManager::Get_Lifetime(void)
{
	return(ToolTipLifetime);
}


/// <summary>
/// Sets how long a tooltip stays on screen.
/// </summary>
/// <param name="lifetime">The display time, in milliseconds.</param>
void ToolTipManager::Set_Lifetime(int lifetime)
{
	ToolTipLifetime = lifetime;
}


/// <summary>
/// Fetches the number of tooltips registered with this manager.
/// </summary>
/// <returns>Returns with the count of tooltips currently registered.</returns>
int ToolTipManager::Get_Count(void)
{
	return(ToolTips.Count());
}


/// <summary>
/// Adds a tooltip to the manager.
/// The manager takes a copy, so the caller's record does not have to outlive the call.
/// Identifiers must be unique -- a duplicate is refused rather than displacing the tooltip
/// already registered under that identifier.
/// </summary>
/// <param name="tooltip">The tooltip to copy into the manager.</param>
/// <returns>bool; Was the tooltip added?</returns>
bool ToolTipManager::Add(ToolTip const * tooltip)
{
	if (!Find(tooltip->ID, NULL)) {
		ToolTip * tt = new ToolTip(*tooltip);
		if (tt != NULL) {
			if (ToolTips.Add(tt)) {
				ToolTipIndex.Add_Index(tt->ID, tt);
				return(true);
			}
			delete tt;
		}
	}
	return(false);
}





/// <summary>
/// Finds the tooltip with the identifier specified.
/// </summary>
/// <param name="id">Identifier of the tooltip to look for.</param>
/// <param name="tooltip">Optional destination to copy the tooltip found into.</param>
/// <returns>bool; Was a tooltip with that identifier registered?</returns>
// level-2 1.001: LINK ToolTipManager::Find is defined out of line once, as ?Get@ToolTipManager@@QAE_NIPAVToolTip@@@Z in src/ra2/ToolTip.cpp (claimed 0x2e0e60); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline bool ToolTipManager::Find(unsigned id, ToolTip * tooltip)
{
	if (!ToolTipIndex.Is_Present(id)) {
		return(false);
	}

	if (tooltip != NULL) {
		*tooltip = *ToolTipIndex[id];
	}

	return(true);
}


/// <summary>
/// Finds the tooltip whose region covers the point specified.
/// This routine is used to work out which tooltip, if any, the mouse is resting over.
/// </summary>
/// <param name="xy">The point, in client coordinates, to test the regions against.</param>
/// <returns>Returns with a pointer to the tooltip found, or NULL if the point is bare.</returns>
// level-2 1.001: LINK ToolTipManager::Find_From_Pos is defined out of line once, as ?Find@ToolTipManager@@QAEPBVToolTip@@ABUtagPOINT@@@Z in src/ra2/ToolTip.cpp (claimed 0x2e0fd0); this same-body copy is inline so that it emits no second definition (dedupe twin1)
inline ToolTip const * ToolTipManager::Find_From_Pos(Point2D &xy)
{
	for (int i = 0; i < ToolTips.Count(); i++) {
		Rect const & region = ToolTips[i]->Region;
		if (xy.X >= region.X &&
			xy.X <= region.X + region.Width &&
			xy.Y >= region.Y &&
			xy.Y <= region.Y + region.Height) {

			return(ToolTips[i]);
		}
	}
	return(NULL);
}


/// <summary>
/// Works out the display metrics for the tooltip text specified.
/// This is the hook a derived manager overrides in order to measure the text and decide
/// where the tooltip box will sit. The base manager takes the text as it stands.
/// </summary>
/// <param name="text">The tooltip display record to prepare.</param>
/// <returns>bool; Can the tooltip be displayed?</returns>
inline bool ToolTipManager::Update(ToolTipText *text)   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	return(true);
}


/// <summary>
/// Clears the pending tooltip display record.
/// A derived manager overrides this routine when it has display resources of its own to
/// give back as the tooltip is retired.
/// </summary>
/// <param name="text">The tooltip display record being retired.</param>
void ToolTipManager::Reset(const ToolTipText *text)
{
	CurrentToolTipInfo.Pos.x = 0;
	CurrentToolTipInfo.Pos.y = 0;
	CurrentToolTipInfo.TextWidth = 0;
	CurrentToolTipInfo.TextHeight = 0;
	CurrentToolTip = NULL;
}


/// <summary>
/// Prepares the current tooltip for display.
/// This routine gathers the text belonging to the tooltip the mouse is resting over and
/// positions it at the cursor. A tooltip with nothing to say is dropped rather than shown.
/// </summary>
/// <returns>bool; Is there a tooltip ready to be drawn?</returns>
bool ToolTipManager::Process(void)
{
	ToolTip const * cur = CurrentToolTip;
	if (cur != NULL) {
		const wchar_t *str = cur->Text == 0 ? (const wchar_t *)ToolTip_Text(cur->ID) : StringTable::LoadString((char const *)cur->Text, NULL, RA2_SOURCE, 563);
		if (str != NULL && wcslen(str) > 0) {
			wcsncpy(CurrentToolTipInfo.Text, str, 256);



			CurrentToolTipInfo.Pos.x = LastMousePos.x;
			CurrentToolTipInfo.Pos.y = LastMousePos.y;

			ToolTipText & txt = CurrentToolTipInfo;

			if (!Update(&CurrentToolTipInfo)) {
				txt.Pos.x = 0;
				txt.Pos.y = 0;
				txt.TextWidth = 0;
				txt.TextHeight = 0;
				CurrentToolTip = NULL;
			}

		} else {
			CurrentToolTipInfo.Pos.x = 0;
			CurrentToolTipInfo.Pos.y = 0;
			CurrentToolTipInfo.TextWidth = 0;
			CurrentToolTipInfo.TextHeight = 0;
			CurrentToolTip = NULL;
		}
	}

	return(CurrentToolTip != NULL);
}


/// <summary>
/// Draws the tooltip currently pending, if there is one.
/// This routine is called from the redraw path. Nothing is drawn unless the mouse has
/// rested long enough over a region that has a tooltip attached to it.
/// </summary>
/// <param name="refresh">Should the tooltip be prepared afresh before it is drawn?</param>
// level-2 1.001: twin of 0x2e1120 (claimed in src/ra2/ToolTip.cpp as Draw_Current; twins1)











/// <summary>
/// Draws the tooltip text specified.
/// This is the hook a derived manager overrides in order to render tooltips in the game's
/// own style. The base manager merely reports the text to the debug output.
/// </summary>
/// <param name="text">The tooltip text and placement to render.</param>
inline void ToolTipManager::Draw(const ToolTipText *text)   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	DebugString("ToolTip: %s\n", text->Text);
}


/// <summary>
/// Fetches the text for the tooltip specified.
/// This is the hook a derived manager overrides in order to supply text that does not come
/// from the string table. The base manager has no such text to offer.
/// </summary>
/// <param name="id">Identifier of the tooltip whose text is needed.</param>
/// <returns>Returns with a pointer to the text, or NULL if there is none to be had.</returns>
inline const char *ToolTipManager::ToolTip_Text(int id)   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	return(NULL);
}


/// <summary>
/// Clears the tooltip currently on display.
/// This routine is used whenever the tooltip must go away -- the mouse moved, a button was
/// pressed, or the tooltip simply outlived its welcome.
/// </summary>
inline void ToolTipManager::Reset_Current(void)   // level-2 1.001: INLINE-ONLY (end phase): every call in this TU is inlined; 1.001 has no out-of-line copy
{
	if (CurrentToolTip != NULL) {
		Reset(&CurrentToolTipInfo);
	}
}


/// <summary>
/// RA2: checks whether a tooltip is currently shown (YR name).
/// </summary>
bool ToolTipManager::IsToolTipShowing(void)
{
	return(CurrentToolTip != NULL);
}
