# endF: the two virtual-decorated claims without a vtable reference (tools5 PROPOSALS 3)

Evidence sources: GAME.EXE (rel32 call / jmp and absolute-dword scan for each VA, capstone disassembly of DiskSwap::Force_Available),
analysis/level2/rtti_catalog.json, the tree sources, the read-only community checkouts (gibbo101 YR 1.001, meastes RA2 1.006).

## DiskSwap::Request_Disk 0x98530 (`mov al, 1; ret 4`), src/m85/src/diskswap.cpp: name and virtual decoration SUPPORTED, kept

- DiskSwap::Force_Available (0x983a0, claimed, repack-patched) calls `call dword ptr [eax + 4]` at 0x49848e and
  `call dword ptr [edx + 8]` at 0x4984c2: virtual slots 1 and 2 of DiskSwap's own interface, so Request_Disk (slot 1) and Swap
  (slot 2) ARE virtual in 1.001.  A non-virtual Request_Disk would be a direct call to 0x498530.
- The only vtable of the hierarchy is CD's (0x788868, 3 slots: CD::Force_Available 0x6e0f0, CD::Request_Disk 0x6e120,
  CD::Swap 0x6e350; RTTI bases CD, DiskSwap).  The catalogue has no DiskSwap vtable / locator: DiskSwap is never constructed as a
  complete object, so its vtable was never emitted, while its out-of-line virtual bodies are (retail keeps unreferenced
  functions: 169 unreferenced tiny claims, tools5).
- Module order: Get_Disk_ID 0x981c0, Force_Available 0x983a0, Swap 0x984f0, Request_Disk 0x98530 = the definition order of
  diskswap.cpp; 0x98530 is the module's last body (display.cpp follows).  Swap is a 0x40-byte body, so the `return true` body is
  the remaining DiskSwap virtual.
- Community: gibbo101 YR 1.001 claims the same 5-byte body as `?Request_Disk@DiskSwap@@UAE_NW4DiskID@@@Z` at 0x4A8410 (MATCH),
  with the same header (EA / OpenTS-derived diskswap.h: three virtuals) and the same virtual call in Force_Available; meastes'
  rebuild-diskswap manifest has the same symbol.
- No fix.  Not ORDER_PLACED: the name is tied to the slot that Force_Available calls and CD overrides.

## WorldDominationTour::PlayerCountGameOption::Get_Status 0x31d530 (`xor eax, eax; ret 4`), src/ra2/WDTGameOptions.cpp: name UNPROVEN, labelled ORDER_PLACED

- No reference in GAME.EXE (no rel32 call / jmp, no absolute dword; 0x31d540 Describe is unreferenced too).
- The rtti catalogue has no PlayerCountGameOption class at all (FlagGameOption, MapSizeGameOption, ValueGameOption<unsigned char>,
  GameOption only); the TU header already says "ThresholdGameOption and PlayerCountGameOption have no vtable in the binary
  (never constructed) ... all other names are provisional".
- The name rests on the module pattern: each option class has Get_Status + Describe (FlagGameOption 0x31d410 / 0x31d430,
  MapSizeGameOption 0x31d730 / 0x31d670), and 0x31d530 sits directly before the claimed Describe 0x31d540.
- meastes (RA2 1.006) names the same 5-byte body `unknown_return_zero_00728970` (a free __stdcall seed) right before its
  `PlayerCountGameOption::Describe` 0x728980 - no community name for it.
- A generic body: any `xor eax, eax; ret 4` method of the module fits the bytes.  Result: entry added to
  metadata/level2_order_placed.json (status ORDER_PLACED, evidence text), no claim / source change.  Promote or rename when a
  reference, RTTI or community name appears.
