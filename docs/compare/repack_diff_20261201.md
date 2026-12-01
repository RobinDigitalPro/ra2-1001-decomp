# REPACK_DIFF: every place where GAME.EXE differs from Westwood's checksummed 1.001 file (repack1, 2026-12-01)

Read-only investigation. No exe was run and nothing was compiled. Nothing was written outside `claude_agents/repack1/result`.

## Result in one line

The header CheckSum 0x435fbb is reproduced **exactly** when we revert:
- the 4 tabled patches;
- the 7 code regions of the 3 functions in `src/m85/src/asm/repack_nocd.asm`;
- one 4-byte literal;
- Westwood's own post-link build stamp (16 bytes).

That is 96 differing bytes in 14 regions; nothing else differs. Proof: `tool/checksum_proof.py` with `tool/regions.json`. It prints MATCH, and it checks first that every patched byte string is present in the file.

| state of the file | PE checksum |
| --- | --- |
| as-is | 0x433d72 |
| + the 4 tabled patches reverted | 0x43a48f |
| + the asm-TU repack deltas reverted | 0x434e64 |
| + the literal restored to `"%c:\\"` | 0x43b195 |
| + the build stamp reset to its placeholder | **0x435fbb = header** |

How strong the proof is:
- The checksum is a 16-bit one's-complement sum plus the file length, so a chance match is about 1 in 65,535.
- The check is also sensitive to the details. With the alternative encoding `39 C7` for `cmp edi,eax` in Force_Available the sum misses by 0x231; only VC6's usual `3B F8` matches.
- A clean Westwood build from the same pipeline has a valid header checksum. RA2 1.006 Steam game.exe and YR 1.001 gamemd.exe were both checked: four sections, the same header fields, header CheckSum = recomputed.
- Remaining risk: in theory, other edits could cancel each other out in the sum. That is very unlikely, given that the structural checks below found nothing else.

## Regions, per class

Offsets are RVAs. File offset = RVA for `.text`, `.rdata` and `.data` in this image.

### (a) Game-code repack patches: these belong in the repack table (rule 15). 8 regions, 66 bytes, not yet tabled

| # | rva | len | differing | function | what | proposed action |
|---|-----|-----|-----------|----------|------|-----------------|
| 1 | 0x981c0 | 14 | 14 | DiskSwap::Get_Disk_ID (0x981c0, 480 B) | The prologue becomes `cmp edi,1 / je / xor eax,eax / ret / mov eax,1 / ret`: it returns at once, depending on the caller's EDI | table entry + restore original C++ |
| 2 | 0x983d4 | 32 | 31 | DiskSwap::Force_Available (0x983a0, 336 B), +0x34..+0x53 | The cd_current/new_cd_drive/last-drive window becomes "result != disk -> true; [0xB11EE0] == disk -> true; [0xB11EE0] = disk; jmp Set_CD_Drive" | table entry + restore C++ + slack-variable note |
| 3 | 0x309ca8 | 12 | 12 | VolumeCheck (0x309c50, 416 B) +0x58 | `push esi; call ebx; cmp eax,5; jne +141` becomes `mov dword [esi],5C2Eh` + 6 NOPs | table entry + restore C++ |
| 4 | 0x309ce1 | 1 | 1 | VolumeCheck +0x91 | jne -> jmp | table entry |
| 5 | 0x309d06 | 2 | 2 | VolumeCheck +0xb6 | jne +100 -> NOP NOP | table entry |
| 6 | 0x309d40 | 1 | 1 | VolumeCheck +0xf0 | jne -> jmp | table entry |
| 7 | 0x309d88 | 1 | 1 | VolumeCheck +0x138 | je -> jmp | table entry |
| 8 | 0x3bd334 (.data) | 4 | 4 | data: pooled literal `"%c:\\"` (`??_C@_04POLC@?$CFc?3?2?$AA@`) | Overwritten with `".\\"`. Get_Disk_ID (2 refs) and CDControlClass::Open_Removable_Volume (5 inlined refs) read it | data table entry + fix cdcntrl.cpp |

Plus one runtime-only part of patch 2:
- The dword at VA 0xB11EE0 lies in the zero-filled page slack after the `.data` VirtualSize (0xB11E44). It has no file bytes. Today it is `_RepackNoCD_LastDisk` (BSS) in repack_nocd.asm.

The 3 existing tabled functions (CheckProtectedData 0x917f0 with 3 bytes, GetCDClass::GetCDClass 0xd2058/0xd2084/0xd208b with 11 bytes) are confirmed as correct and complete.

Why these 8 are class (a) and where the faithfulness problem lies:
- **Code.** Today these three functions exist **only** as hand-written asm of the repacked bytes (`repack_nocd.asm`, claims 0x981c0 / 0x983a0 / 0x309c50). The asm header says that "the ORIGINAL, unpatched logic of these functions remains in diskswap.cpp and volinfo.cpp". That is no longer true:
  - `src/m85/src/diskswap.cpp` (lines 47 and 79) and `volinfo.cpp` (line 29) now hold only the label comment, followed by empty lines. No definition of Get_Disk_ID, Force_Available or VolumeCheck is left in P.
  - So the reconstruction has **no faithful C++ for these three game functions**, which goes against rule 22 ("game code 100% faithful; the repack patch table stays the only exception").
  - The original text is still available in two places: mischa85 1.006 `src/diskswap.cpp` (Get_Disk_ID line 47, Force_Available line 172) and `src/volinfo.cpp` (VolumeCheck line 29), and the "original code" sections of repack_nocd.asm.
- **Data.** `src/m85/src/cdcntrl.cpp:154` has `_stprintf(rootname, _TEXT(".\\"), drive + 'A'); // level-2 1.001: the original format string is ".\\"`. That comment is wrong:
  - `".\\"` is the repack's overwrite.
  - The 8-byte slot at 0x7BD334 (5-byte literal + 3 zero pad), the `%c` argument still pushed, and the checksum all show that 1.001 had `"%c:\\"`.
  - No other `"%c:\\"` literal exists in the file. The only other hit is `"%c:\\RA%d.dsk"` at 0x7C0D88.

### (b) Non-game edits by the repack: none

None was found:
- **Imports.** The import directory is intact: 15 descriptors and 368 thunks, and IAT == INT entry for entry, as the linker leaves an unbound import table.
- **Sections and padding.** There are no extra sections, and the section slack is all zero. No references point into the `.text`, `.rdata` or `.rsrc` slack; the only slack reference is 0xB11EE0, which is part of patch 2.
- **Headers and resources.** The DOS stub and Rich header are normal. There are no crack tags (Myth, SPELCD, crack, no-cd) anywhere in the file, and the version resource is untouched.

### (c) Not repack changes / false alarms

| item | where | verdict |
|------|-------|---------|
| Westwood build stamp: BuildNumber `xxxx` -> `E9 00 00 00 'hyu' 00`, BuildDate `xxxx    ` -> FILETIME 0x01C03ED55AE09E00 | 0x3c39a0 (8 B), 0x3c39e0 (8 B), inside `BuildNumber[64]` 0x7c3984 / `BuildDate[64]` 0x7c39c4 | **Genuine retail 1.001 bytes, written by Westwood's stamp tool after the checksum was computed.** The date is 2000-10-25 22:46:04 local time, 32 s after the link TimeDateStamp 2000-10-26 05:45:32 UTC (Pacific time). TibSun globals.cpp shows the same placeholder/stamped pair. Not a repack change, but it is the second half of the checksum mystery. Proposed: a non-game "Westwood link stamp" record, separate from the repack table. |
| Overlay of 272 bytes at 0x42f000 | file end | IMAGE_DEBUG_TYPE_MISC record ("tsun.dbg", "SUN.exe") that the debug directory (0x385600) points to. It comes from Westwood's split-symbols step (Characteristics DEBUG_STRIPPED). Genuine; it is included in the matching checksum. |
| `RA2Original` is a cracked release (class.nfo/file_id.diz: SPELCD2000; GAME.EXE dated 2000-10-29, the same day as RA2-Trn-Myth.exe) | | Context only. GAME.EXE is **not** SafeDisc-wrapped: ra2.exe carries the stxt774/stxt371 sections, and game.exe has the 4 plain linker sections. So the only differences from Westwood's file are in-place edits. |
| Near-equal functions (List_Proc, Exit_Object, Init_Control_Animation, Send_Statistics_Packet, CachePCX) | .text | Not byte-compared here, but the checksum proof covers them: no repack bytes inside. |

## Coverage evidence (structural, independent of the checksum)

- **.text.** Claims (latest full check `check_2026-12-01T174637Z.json`, 17,881 matched), library functions (714), import thunks (370), the 2 table functions and the near-equal functions together cover all of `.text`.
  - Every one of the 121 remaining gaps is pure padding: 795 bytes of 0xCC and 15 of 0x90.
  - The only non-padding "gaps" were the three near-equal functions that have no Ghidra size.
- **Data, per symbol.** Object-defined data compared by content with GAME.EXE, relocations masked: 1,161 data symbols with a verified address (66 KB), 2 mismatches.
- **Data, whole sections.** Section contributions anchored by known symbols: 380 sections (83 KB). In sections with consistent anchors, 2 mismatches.
- None of these mismatches is a repack change. They are source-content findings for the data queue:
  - `?EventLength@EventClass@@2PAEA` (0x7c16cc): our table is shifted by one entry from +10;
  - `?PlayerColorTable@@3PAKA` (0x7d1178): 22 of 32 bytes differ;
  - `__AUD_system_master` +16 (0x7b7dc0): a four-character code in the wrong byte order (`mDUA` vs `AUDm`).

## Proposed actions

1. **Move the asm-TU repack deltas into the table (rule 15).**
   - Restore the original C++ of DiskSwap::Get_Disk_ID / Force_Available (diskswap.cpp) and VolumeCheck (volinfo.cpp), labelled `// level-2 1.001: REPACK PATCH <rva> ...`.
   - Verify with level2_check that our compile equals GAME.EXE outside the proposed ranges, and that the reverted ranges equal `original_hex` in `level2_repack_patches_PROPOSED_ADDITION.json`. Those bytes are reconstructed and checksum-proven, not yet compiled.
   - Then add the 8 entries and 3 function records, and retire the code part of `repack_nocd.asm`.
   - Note: the AGENTS line "Repack no-CD patches ... reconstructed like all other code, labelled as repack deltas (diskswap Get_Disk_ID/Force_Available, volinfo VolumeCheck)" predates rule 15. It should be updated to "original source + patch table". **This is the user's call**: confirm before editing AGENTS.
2. **Literal.**
   - Change cdcntrl.cpp:154 back to `"%c:\\"` with a REPACK PATCH label, and remove the wrong comment.
   - Add data entry 8.
   - level2_check must then verify literal content against the **unpatched** image (apply the table in reverse when reading GAME.EXE). Otherwise this claim fails on content. The same mode makes CheckProtectedData and GetCDClass ordinary claims.
3. **Slack variable 0xB11EE0.**
   - In the post-link step, Force_Available's patched bytes need a zero dword at a fixed VA.
   - For a placement-free build, store table entries as function+offset, and resolve the two 0x00B11EE0 operands to a labelled link-step dword. That would be the `_RepackNoCD_LastDisk` definition moved to a non-game "repack" link object.
4. **Build stamp and header checksum.**
   - Record the stamp as a non-game Westwood post-link stamp, not a repack entry.
   - For a whole-file-exact build, the most faithful route is to compile the placeholder (`"...Here4   xxxx" + spaces`, as Westwood's source had) and apply the stamp after linking.
   - LINK /RELEASE then yields the header CheckSum by itself, but only if the layout is identical. Otherwise patch the header CheckSum as a labelled link-stamp field.
   - Today TU_4D2270.cpp compiles the stamped bytes, which is behaviourally the same.
5. **END_PHASE_PLAN item (d).** "The header checksum shows more repack changes than tabled": this is resolved. The extra changes are the 4 asm-TU patch groups plus the literal; the remainder is Westwood's own stamp. No further unknown game-code edit exists.
6. **Data queue (side findings).** EventLength, PlayerColorTable and `__AUD_system_master` content mismatches (not repack).

## Deliverables
- `REPACK_DIFF.md` (this file)
- `level2_repack_patches_PROPOSED_ADDITION.json`: 8 entries + 3 function records in the existing schema, plus a separate `westwood_post_link_stamp` block. Not applied.
- `tool/checksum_proof.py`, `tool/regions.json`: reproducible proof (read-only; `python -I`).
- `LESSONS_LEARNED.md`, `PROPOSALS.md`
