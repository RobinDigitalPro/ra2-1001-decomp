// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#pragma once

class ReferenceCounted
{
	public:
		ReferenceCounted(void) : Count(0) {}
		virtual ~ReferenceCounted(void);
		virtual bool Is_Kind(int kind) const; // RA2: vtable +0x4; always false, no class overrides it; level-2 1.001: INVENTED NAME (vslots1; the name the ra2 stubs already used), the real name is not known
		virtual void Release(void); // RA2: drops a reference, deleting the object with the last one

		int Count;
};
// derived from mischa85/RedAlert2 include/refcount.h
