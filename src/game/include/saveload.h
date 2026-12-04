// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.; 2026 OpenTS contributors
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
#pragma once

#include <stddef.h>
#include "win.h"

struct IStream;
class SaveVersionInfo;

int Load_Misc_Values(IStream * stream);
int Save_Misc_Values(IStream * stream);
bool Get_Savefile_Info(char const * name, SaveVersionInfo * info);
bool Load_Game(const char *file_name);
bool Save_Game(const char *file_name, wchar_t const * descr, bool bargraph=false);

extern unsigned int ExpectedGameVersion;

// level-2 1.001: the save-file header is one class, SaveVersionInfo (savever.h, TS name); the separate
// SavegameInformation declaration that held its constructor and Set/Get_Version was merged into it (names2).
// derived from mischa85/RedAlert2 include/saveload.h
