# End phase plan: a byte-exact linked GAME.EXE (AGENTS rule 22, started 2026-11-30)

## First whole-tree link (Claude agent final1, 2026-11-30; tools W/analysis/level2/claude_agents/final1/tool: finallink.py, transitions.py,
## layout.py, gaps.py, exelink_v2/; measurements docs/level2/compare/final_link_final1_20261130.json)
- 685 objects (13 asm TUs built with UASM), LIBCMT, LIBCPMT, COMSUPP, OLDNAMES, 14 VC6 import libs, a generated binkw32.lib.
- Strict link: 156 LNK2005 (only CELL_NONE / COORD_NONE) and 4,925 LNK2001 references to 1,704 symbols: 761 names call a claimed
  function under ANOTHER name (704 RVAs; e.g. Fast_Sqrt vs fastmath::sqrt, BufferIOFileClass int vs long); 168 names with no retail
  address; 770 globals and 103 GUIDs defined in no TU.
- Diagnostic link (aliases for renamed calls, retail-byte stubs for gaps, 61 differing pick-any copies retired): 17,012 claims at their
  exact address + 751 through another object's same-size copy; 102 displaced (all in the asm tail). Delta transitions: 63 with gaps empty
  (40 missing code, 11 pick-any copies, 11 asm alignment, 1 repeated name), 10 with gaps reserved.
- Sections: .text 459 KB too large (3,324 extra functions: VECTOR_INSTANCES 85 KB, BLIT_INSTANCES 21 KB, m85 + ra2 netshare copies, ...);
  CRT / import-thunk order differs 152 times; .rdata / .data: 0 data symbols at their retail offset yet; .rsrc missing.
- CELL_NONE / COORD_NONE fix measured: one external owner (wolstart.cpp), static copies elsewhere -> LNK2005 156 -> 0; 49 of 51 (48 of
  50) per-module copies at their retail address; aircraft.cpp needs its own copy.

## Work steps (in order)
1. Names: unify the 761 caller names onto the claimed names (end-phase name unification; alias pairs in compare/twin_alias_pairs_20261129.json).
2. Missing definitions: globals TUs in retail order for the 770 globals and 103 GUIDs; the 168 names without a retail address.
3. Copies: give repeated template copies distinct instantiations; make the 61 differing inline copies identical to the claimed copy;
   drop the 3,324 extra functions (dead twin copies, instance files) so .text has the retail size.
4. Assembly: fix UASM vs MASM segment alignment for the 13 asm TUs.
5. Order: object order matching the retail CRT and import-thunk order (152 changes).
6. Data: .rdata / .data layout (data symbols at their retail offsets).
7. .rsrc: rebuild (no game assets in a repo; resources only as needed for a local byte compare).
8. Count anchors (agent anchor1) for the final-exe list in DEFERRED_TO_END.md; then the remaining near-equal functions (List_Proc etc.).
9. Apply the repack patch table (metadata/level2_repack_patches.json) and compare the whole file with RA2Original/GAME.EXE (never run it).
Lessons: a real link shows names as the first problem; VC6 LIB rejects raw short import objects (patch the short members of a .def-built
library); /OPT:REF cannot be judged until every reference resolves (it dropped 2,988 claims).

## Count anchors (agent anchor1, 2026-11-30)
- Closed: Reposition_Sidebar (30 dead initialised locals, fragile window).
- Not anchor-closable (measured): OnUserList (two induction temps in one 32-ID chunk; local anchors move both), Create_Game_Channel (needs about +96 IDs; 3+ anchors break +0x4a2, 4+ cut an inline), Exit_Object (needs about 420 more IDs), Send_Statistics_Packet / BulletClass::AI / CachePCX / Draw_Ellipse / Draw_Tile (flat: not ID ties), Init_Control_Animation (anchors cost inline budget). For OnUserList and Create_Game_Channel look for a construct that adds temporaries without code; otherwise matched-asm fallback at the very end (asm-fallback policy, reported separately).
- Lessons: check relocation addends before believing a 0 (gauges now must check them); anchor position and source operand order both matter; even unused locals shift count-sensitive functions later in the TU; anchors cost front-end units (inline budget).
