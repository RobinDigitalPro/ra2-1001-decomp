# endF lessons learned (2026-12-02)

1. **A CONST_COPY row has three different causes; read the entities before planning a fix.** (a) `__uuidof(X)` beside the
   MIDL `_i.c` identifier (a `__GUID_` COMDAT and `_CLSID_X` are two linked copies of one retail GUID): read the `_i.c` name, as
   the m85 bodies do; (b) a TU-static copy beside an external definition of the same module object (GameDlg, netshare,
   GDlgSupp) or two function-local statics that retail shares (mapgen): one definition, the others `extern` / one file-scope
   static; (c) a STALE symbol key: the audit adds a key's external entity at the key's address, so an old autobind address that
   now names another module's TU-static copy makes a row although nothing is linked twice (CELL_NONE, COORD_NONE,
   BRIDGE_LEPTON_HEIGHT, SIZE_CELL_DIAGONAL pointed at aircraft / building copies; the external definition the link keeps is
   wolstart's).
2. **Stale data keys also cost link-check exactness.** The four stale keys made wolstart's 7 `_$E` `equivalent_owner_copy`;
   the second copies of (a) / (b) made 13 claims `reloc_unmapped`.  All 20 became `exact` (17,676 -> 17,696).  A data key should
   name the address its claims actually bind (the check report's object-defined bindings show it).
3. **Removing a duplicate data definition was count-neutral every time here**: an `extern` declaration in place of a static
   definition, `CLSID_X` in place of `__uuidof(X)` (one added `extern "C"` line per TU) and one file-scope static in place of
   two function-local ones moved no claim in 12 TUs (mapgen 287/287 included).  Measure, but do not expect an anchor for these.
4. **level2_apply_batch cannot correct an existing key's address** (symbol_additions asserts an equal address; a removal needs
   another key at the old address or force_unused + gate report).  A key update needs its own exact step
   (result/tools/apply_symbol_updates.py) after the batch.
5. **A virtual call in the base body proves a virtual slot even without a vtable of that class.** DiskSwap::Force_Available's
   `call [eax+4]` / `[edx+8]` ties Request_Disk / Swap to DiskSwap slots 1 / 2; the class has no vtable in GAME.EXE because it is
   never constructed as a complete object.  A class with no RTTI at all (PlayerCountGameOption) gives no such anchor: label it.
6. A copy of level2_check.py outside W/tools cannot import its siblings (level2_lock, level2_datatwin_audit); run it through a
   launcher that puts W/tools on sys.path (tools/run_newcheck.py) instead of copying the siblings.
