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

/* $Header: /CounterStrike/TOGGLE.CPP 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : TOGGLE.CPP                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 01/15/95                                                     *
 *                                                                                             *
 *                  Last Update : February 2, 1995 [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   ToggleClass::ToggleClass -- Normal constructor for toggle button gadgets.                 *
 *   ToggleClass::Turn_Off -- Turns the toggle button to the "OFF" state.                      *
 *   ToggleClass::Turn_On -- Turns the toggle button to the "ON" state.                        *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#define RA2_GEO_DROP (GEO_RECT_NONE) // level-2 1.001: init1 2026-12-01: no header-static copies in this module (no claims; the 1.001 table has no initializer of them here, GUIDE W56)
#include "always.h"

#include "toggle.h"

#include "_xmouse.h"

/***********************************************************************************************
 * ToggleClass::ToggleClass -- Normal constructor for toggle button gadgets.                   *
 *                                                                                             *
 *    This is the normal constructor for toggle buttons. A toggle button is one that most      *
 *    closely resembles the Windows style. It has an up and down state as well as an on        *
 *    and off state.                                                                           *
 *                                                                                             *
 * INPUT:   id    -- ID number for this button.                                                *
 *                                                                                             *
 *          x,y   -- Pixel coordinate of upper left corner of this button.                     *
 *                                                                                             *
 *          w,h   -- Width and height of the button.                                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/15/1995 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * ToggleClass::Turn_On -- Turns the toggle button to the "ON" state.                          *
 *                                                                                             *
 *    This routine will turn the button on. The button will also be flagged to be redrawn      *
 *    at the next opportunity.                                                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/15/1995 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * ToggleClass::Turn_Off -- Turns the toggle button to the "OFF" state.                        *
 *                                                                                             *
 *    This routine will turn the toggle button "off". It will also be flagged to be redrawn    *
 *    at the next opportunity.                                                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/15/1995 JLB : Created.                                                                 *
 *=============================================================================================*/



/***********************************************************************************************
 * ToggleClass::Action -- Handles mouse clicks on a text button.                               *
 *                                                                                             *
 *    This routine will process any mouse or keyboard event that is associated with this       *
 *    button object. It detects and flags the text button so that it will properly be drawn    *
 *    in a pressed or raised state. It also handles any toggle state for the button.           *
 *                                                                                             *
 * INPUT:   flags -- The event flags that triggered this button.                               *
 *                                                                                             *
 *          key   -- The keyboard code associated with this event. Usually this is KN_LMOUSE   *
 *                   or similar, but it could be a regular key if this text button is given    *
 *                   a hotkey.                                                                 *
 *                                                                                             *
 * OUTPUT:  Returns whatever the lower level processing for buttons decides. This is usually   *
 *          true.                                                                              *
 *                                                                                             *
 * WARNINGS:   The button is flagged to be redrawn by this routine.                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/14/1995 JLB : Created.                                                                 *
 *   02/02/1995 JLB : Left press doesn't get passed to other buttons now                       *
 *=============================================================================================*/
// level-2 1.001: twin of src/ra2/TOGGLE.CPP 0x2e0440, removed (link6)

































































