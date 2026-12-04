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
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/wwlib/mono.h                                 $*
 *                                                                                             *
 *                      $Author:: Jani_p                                                      $*
 *                                                                                             *
 *                     $Modtime:: 5/04/01 7:36p                                               $*
 *                                                                                             *
 *                    $Revision:: 5                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "win.h"

/*
**	level-2 1.001: ONE class (agent mono1, 2026-12-01). The 1.006 / TibSun MonoClass and the 1.001 DebugPage of the
**	Debug_Window_* code are the same 0x2738-byte page (constructor 0x19AF80, Clear 0x19B080, Refresh 0x19B880 are called by both
**	sides). 1.001 keeps one set of window state: Enabled 0xA58B22 and Current 0xA58B24 below, and the Debug* globals of mono.cpp
**	(DebugWindow, DebugFont, DebugTextMetric, DebugTextColor, DebugBackColor), which Debug_Window_* writes; the 1.006 statics Enable,
**	Disable and Get_Page are the free functions Debug_Window_Show, Debug_Window_Hide and Debug_Window_Get_Page. The struct tag
**	DebugPage is the one the 1.001 callers decorate (PAUDebugPage); the member names are the TibSun / 1.006 ones.
*/
struct DebugPage {
	public:
		enum MonoClassPageEnums {
			COLUMNS=80,						// Number of columns.
			LINES=25,						// Number of lines.
			MAX_MONO_PAGES=8				// Maximum RAM pages on mono card.
		};

		enum MonoAttribute {
			INVISIBLE=0x00, // Black on black.
			UNDERLINE=0x01, // Underline.
			BLINKING=0x90,  // Blinking white on black.
			NORMAL=0x02,    // White on black.
			INVERSE=0x70    // Black on white.
		};

		DebugPage(int handle); // RA2: 0x0059E190, TibSun has a default constructor
		~DebugPage(void);

		void Sub_Window(int x=0, int y=0, int w=80, int h=25);
		void Fill_Attrib(int x, int y, int w, int h, MonoAttribute attrib);
		void Clear(void);
		void Blank(void); // level-2 1.001: STEERING helper form (gibbo101 DebugPage::Blank) of Clear's grid loop, inline in mono.cpp (see there)
		void Set_Cursor(int x, int y);
		void Print(char const *text);
		void Print(int text);
		void __cdecl Printf(char const *text, ...);
		void __cdecl Printf(wchar_t const *text, ...); // RA2: 0x0059E840, takes a wide format string where TibSun takes a text number
		void Text_Print(char const *text, int x, int y, MonoAttribute attrib=NORMAL);
		void Text_Print(wchar_t const *text, int x, int y, MonoAttribute attrib=NORMAL); // RA2: 0x0059E8E0, prints a wide string where TibSun takes a text number
		void View(void);
		void Scroll(int lines=1);
		void Pan(int cols=1);
		void Set_Default_Attribute(MonoAttribute attrib);
		int Get_Handle(void) const; // RA2: 0x0059E230, the page number
		bool Is_Changed(void) const; // RA2: 0x0059E2E0, set by Clear, cleared by Print
		char Map_Character(char character); // RA2: 0x0059E960, a member that does not use this: the IBM line drawing characters become + | - =
		void Refresh(int x, int y, int w, int h); // RA2: 0x0059EA90, redraws a block of cells on the mono window
		void Draw_Character(HDC dc, int x, int y); // RA2: 0x0059E9D0, draws one cell

		/*
		**	This merely makes a duplicate of the mono object into a newly created mono
		**	object.
		*/
		DebugPage (DebugPage const &);

		/*
		**	The page of RA2 is a grid of characters with an attribute for each, drawn on a
		**	window instead of a monochrome card.
		*/
		char Characters[COLUMNS][LINES]; // RA2: +0x0000, by column then line
		int Attributes[COLUMNS][LINES]; // RA2: +0x07D0
		int Attribute; // RA2: +0x2710, the attribute new text gets
		int DrawnAttribute; // RA2: +0x2714, the attribute the device context is set up for

		/*
		**	Handle of the mono page.
		*/
		int Handle; // RA2: +0x2718, the page number
		int X; // RA2: +0x271C, cursor column
		int Y; // RA2: +0x2720, cursor line
		int WindowX; // RA2: +0x2724, the sub-window
		int WindowY; // RA2: +0x2728
		int WindowWidth; // RA2: +0x272C
		int WindowHeight; // RA2: +0x2730
		bool Changed; // RA2: +0x2734

		/*
		**	level-2 1.001: the window state the Debug_Window_* functions write and the members read: output is allowed
		**	while Enabled is true (0xA58B22, set by Debug_Window_Show, cleared by Debug_Window_Hide), Current is the page
		**	on display (0xA58B24). The TibSun names; two static data members are also what the includers' VC6 counts
		**	require (queue.cpp `_$E` / `_$S` numbering, mono1), gibbo101's provisional globals were DebugVisible /
		**	CurrentDebugPage.
		*/
		static bool Enabled;
		static DebugPage * Current;

	private:
		DebugPage & operator = (DebugPage const & );
};

/*
**	level-2 1.001: the window functions of mono.cpp that the 1.006 code reached through MonoClass statics.
**	Output is allowed while DebugPage::Enabled (0xA58B22) is set; the page on display is DebugPage::Current (0xA58B24).
*/
void __fastcall Debug_Window_Show(void); // level-2 1.001: 0x19A7B0 (1.006 MonoClass::Enable)
void __fastcall Debug_Window_Hide(void); // level-2 1.001: 0x19A7F0 (1.006 MonoClass::Disable)
DebugPage * __fastcall Debug_Window_Get_Page(int index); // level-2 1.001: 0x19A840 (1.006 MonoClass::Get_Page)
// derived from mischa85/RedAlert2 include/mono.h
