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
 *                     $Archive:: /VSS_Sync/wwlib/mpmath.cpp                                  $*
 *                                                                                             *
 *                      $Author:: Vss_sync                                                    $*
 *                                                                                             *
 *                     $Modtime:: 3/21/01 12:01p                                              $*
 *                                                                                             *
 *                    $Revision:: 2                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   _Byte_Precision -- Determines the number of bytes significant in long integer.            *
 *   memrev -- Reverse the byte order of the buffer specified.                                 *
 *   XMP_Abs -- Perform an absolute value on the specified MP number.                          *
 *   XMP_Add -- Add two MP numbers with a carry option.                                        *
 *   XMP_Add_Int -- Add an integer to an MP number (with carry).                               *
 *   XMP_Compare -- Compare one MP number with another.                                        *
 *   XMP_Count_Bits -- Count the total number of bits (precision) in MP number.                *
 *   XMP_Count_Bytes -- Counts the number of precision bytes in MP number.                     *
 *   XMP_Dec -- Decrement the MP number by one.                                                *
 *   XMP_Decode_ASCII -- Convert ASCII into an MP number.                                      *
 *   XMP_DER_Decode -- Decode a DER number into an MP number.                                  *
 *   XMP_DER_Encode -- Encode a number into a buffer using DER.                                *
 *   XMP_DER_Length_Encode -- Output the length of a DER block.                                *
 *   XMP_Double_Mul -- Double precision MP multiply.                                           *
 *   XMP_Encode -- Encode MP number into buffer as compactly as possible.                      *
 *   XMP_Fermat_Test -- Performs Fermat's Little Theorem on an MP number.                      *
 *   XMP_Hybrid_Mul -- Special hybrid short multiply (with carry).                             *
 *   XMP_Inc -- Increment an MP number by one.                                                 *
 *   XMP_Init -- Initialize an MP number to a starting value.                                  *
 *   XMP_Inverse_A_Mod_B -- Inverts and performs modulus on an MP number.                      *
 *   XMP_Is_Prime -- Determine if the specified MP number is prime.                            *
 *   XMP_Is_Small_Prime -- Determine if MP number is a small prime.                            *
 *   XMP_Mod_Mult -- Perform a multiply - modulus operation.                                   *
 *   XMP_Mod_Mult_Clear -- Remove temporary values from memory.                                *
 *   XMP_Move -- Assign one MP number to another.                                              *
 *   XMP_Neg -- Negate the specified MP number.                                                *
 *   XMP_Not -- Perform bitwise NOT operation on MP number.                                    *
 *   XMP_Prepare_Modulus -- Prepare globals for modulus operation.                             *
 *   XMP_Rabin_Miller_Test -- Performs the Rabin Miller test for primality.                    *
 *   XMP_Randomize -- Generate a random MP number between the boundaries specified.            *
 *   XMP_Randomize -- Generate a random MP number.                                             *
 *   XMP_Reciprocal -- Compute the reciprocal (inverse) of the MP number.                      *
 *   XMP_Rotate_Left -- Rotate specified MP number leftward.                                   *
 *   XMP_Shift_Left_Bits -- Shifts the MP number left by the specified bit count.              *
 *   XMP_Shift_Right_Bits -- Shift the MP number right by specified bit count.                 *
 *   XMP_Signed_Decode -- Decode a number as if it were signed.                                *
 *   XMP_Signed_Div -- Signed divide of one MP number into another.                            *
 *   XMP_Signed_Mult -- A signed multiply between two MP numbers.                              *
 *   XMP_Signed_Mult_Int -- Multiply an MP number by a signed simple integer.                  *
 *   XMP_Significance -- Fetch the precision (bytes) of the MP number.                         *
 *   XMP_Small_Divisors_Test -- Perform the small divisors test on an MP number.               *
 *   XMP_Sub -- Subtract one MP number from another (with borrow).                             *
 *   XMP_Sub_Int -- Subtract an integer from an MP number (with borrow).                       *
 *   XMP_Unsigned_Decode -- Decode a number as if it were unsigned.                            *
 *   XMP_Unsigned_Div -- Unsigned divide of one MP number into another.                        *
 *   XMP_Unsigned_Div_Int -- Perform a short integer divide into an MP number.                 *
 *   XMP_Unsigned_Mult -- Multiply two unsigned MP numbers together.                           *
 *   XMP_Unsigned_Mult_Int -- Multiply an MP number by a simple integer.                       *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

// level-2 1.001: MPMATH merge (agent mpmath1, 2026-12-01). The retail MPMATH module (0x1a4120..0x1a711a: 54 functions and the
// modulus state 0xa58e54..0xa5918f) is compiled from src/ra2/unnamed/TU_5A4120.cpp, which now uses the mpmath.h decorations
// (digit = unsigned int, xmp_exponent_mod, mp_quo_digit) and holds the seven bodies first matched here plus this file's
// XMP_Inc / XMP_Not / XMP_Neg forms. This file held a second copy of every function and of the modulus statics (a data twin:
// XMP_Mod_Mult here read its own _scratch_modulus while TU_5A4120's XMP_Prepare_Modulus wrote the retail one). The mischa85
// 1.006 text stays in the reference checkout; nothing here is compiled.
