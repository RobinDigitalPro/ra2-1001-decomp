;******************************************************************************
;*                               O P E N  T S
;******************************************************************************
;* SPDX-License-Identifier: GPL-3.0-or-later
;* Copyright 2025 Electronic Arts Inc.
;* Copyright 2026 OpenTS contributors
;* Copyright 2026 ra2-decomp contributors
;*
;* Contains material derived from Electronic Arts source code.
;* Modified by OpenTS contributors, 2026.
;* EA's GPLv3 Section 7 additional terms and supplemental warranty
;* disclaimers apply; see LICENSE.md.
;******************************************************************************

; repack_nocd.asm -- link-step data of the repack's no-CD patches (non-game; AGENTS rules 15 and 22).
;
; History: from 2026-11-21 to 2026-12-01 this file held DiskSwap::Get_Disk_ID (0x4981C0), DiskSwap::Force_Available
; (0x4983A0) and VolumeCheck (0x709C50) as hand-written asm of the SHIPPED (repacked) bytes, plus the pooled literals they use.
; repack2 (2026-12-01) retired that code: the three functions are now their ORIGINAL 1.001 C++ in diskswap.cpp and volinfo.cpp,
; labelled "level-2 1.001: REPACK PATCH <rva>", and every in-place edit of the repack is an entry of
; metadata/level2_repack_patches.json (original bytes = our compile, patched bytes = GAME.EXE), applied after linking.
; The "%c:\\" literal that the repack overwrote with ".\\" is likewise original source in cdcntrl.cpp plus data entry 0x3bd334.
; level2_check.py verifies the claims against GAME.EXE with the table reverted (unpatched-image mode).
;
; What remains here is the one thing the repack added that is not an in-place edit of 1.001 bytes:
;
;   RepackNoCD_LastDisk   VA 0xB11EE0   dword in the zero-filled page slack after the .data VirtualSize (0xB11E44).
;   The patched Force_Available window (table entry 0x983d4) reads and writes it ("already accepted this disk?").
;   GAME.EXE has no file bytes for it.
;
; level-2 1.001: LINK STEP (non-game, repack) RepackNoCD_LastDisk -- link this object only into a build to which the repack
; table is applied at a different placement: the two absolute 0x00B11EE0 operands of entry 0x983d4 (window offsets +10 and +21,
; RVAs 0x983de and 0x983e9) are then fixed up to this dword.  A layout-exact build leaves this object out and keeps the dword in
; the .data page slack at VA 0xB11EE0, as GAME.EXE does (linking it would grow the .data VirtualSize).  A retail-style 1.001
; build without the repack table needs neither.

		.386
		.model	flat
		option	casemap:none

PUBLIC	_RepackNoCD_LastDisk

_BSS		SEGMENT DWORD PUBLIC FLAT 'BSS'
_RepackNoCD_LastDisk	dd	?
_BSS		ENDS

		END
