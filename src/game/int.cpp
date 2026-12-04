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

// level-2 1.001: the Westwood INT.CPP module (twins1, 2026-12-01). GAME.EXE has it between INIT.CPP and INTERPAL.CPP:
// its only code is the dynamic initializer 0x11dd30 (XMP_Init(&Remainder, 0, 64)), its data the Int<64> statics
// 0xa29300 (Remainder, 0x100 bytes), 0xa29400 (Error), 0xa29404 (Carry), 0xa29405 (Borrow), as in RA1's INT.CPP
// (bignum statics). Every other Int<64> member is an inline COMDAT of int.h.

#include "int.h"

int bignum::Error = 0;
bool bignum::Carry = false;
bool bignum::Borrow = false;
bignum bignum::Remainder;
