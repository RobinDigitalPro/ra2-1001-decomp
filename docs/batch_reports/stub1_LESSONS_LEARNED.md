# Lessons learned (stub1, 2026-12-02)

1. **A count addition does not always need an anchor. Check first for a declaration that 1.001 does not have, in the same header.**
   The batch-76 stubs had been parked for a week as "count-type, end phase". The fix was that infantry.h and unit.h still declared
   three 1.006-only members. Earlier passes had removed their bodies ("REMOVED ... no 1.001 counterpart") but left the
   declarations. Replacing these one-for-one with the three real 1.001 members keeps the count of every includer at net 0 and adds
   no kind-2 construct. Search: `tools/deaddecl.py <tree>/src` (member declarations with no out-of-line definition anywhere).
2. **Balance a count change inside the same header, not in another header.** Variant D took the 6 numbers from existing dummy anchors
   in foot.h, unit.h and building.h. Print_CRCs (queue.cpp, which includes all of them) stayed at 0. sidebar.cpp includes
   building.h but neither infantry.h nor unit.h, so Reposition_Sidebar saw -2 and broke by 2 bytes. Each includer sees only the
   headers it includes, so the balance has to hold per header (or per include set), not only for the canary TU.
3. **The C1 cost of a member declaration (W54: 2 numbers) is exactly additive here.** One infantry member plus two unit members
   gave +6 for all 244 Print_CRCs locals. Three declarations removed in the same headers gave 0 for every local and every named
   global, including the globals between the edited lines. Within a class, moving a declaration's position changed nothing
   measurable for the claimed code.
4. **For tiny claims, check identity with a retail reference scan before choosing a name.** All three stubs have no reference at
   all: no call or jmp, no dword, no catalogued vtable slot. Their names therefore rest only on source order (rule 14 ORDER_PLACED):
   YR GAMEMD Try_To_Deploy, Deploy, Undeploy, Per_Cell_Process for the unit pair, and the YR FUN_00522A50(int) slot between
   Enter_Occupiable and the INoticeSink virtual for the infantry stub.
