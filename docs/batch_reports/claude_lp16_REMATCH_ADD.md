# REMATCH_ADD (lp16, for P/docs/level2/REMATCH.md, OwnerDraw::List_Proc 0x1ee640)

The lp16 List_Proc replaces P's List_Proc text and REMOVES all of its earlier List_Proc STEERING / STEERING-COUNT lines (case-order note,
shared goto exits list_tip_zero / list_column_error / invalidate_selection_done / list_mouse_zero, the paint row reference, the expanded
Get_Item_Text, the LB_GETITEMRECT row/height juggling, the get-text `text` copy, the bottom-after-top store order note, the named `cells`
reference, the function-level parent reuses, the Set_List_Font_Height helper). Their REMATCH entries can be closed when lp16 is integrated.

New kind-1 entries (both labelled in final.cpp):
1. `int height;` at function level, used by OD_GETCELLTIP and the paint loop's surface cell: STEERING (meastes [compiler-local], lanes
   O241/O247). In 1.001 it is worth 8 isd2 lines (10 with it, 18 without; without it the positional bytes are better: linked 14469 vs 5487,
   because the code is then exactly 0x3730 long). Count-type; re-judge in the end phase.
2. LB_GETITEMRECT `int top = relative * item_height; out->top = top; out->bottom = top + item_height;`: STEERING (lp16 search; meastes
   reads out->top back). Count-type (L76 operand order); re-judge in the end phase.

Real code, not steering (recorded for review): `node->Reserved_04 = 0;` after Add_Node (gibbo101 H7 / meastes [evidenced-no-op]); in
1.001 the store at 0x1f0e10 follows the list-head store only in List_Proc's inlined copy. Two row-list pointers in the delete and
reset cases (TibSun's text names two) are the natural form, not steering.

Remaining residue (count-type, end phase): 10 isd2 lines, all commutative operand / base-index orders (L76): reset loop 0x1224/0x12b3
(`mov esi,[edi+0x10]; add esi,ebx` vs ours `mov eax,..; mov esi,ebx; add esi,eax`, twice) and LB_GETITEMRECT 0x1928 (`add esi,eax` into
height's register vs ours `add eax,esi`). Code 0x3734 vs 0x3730 (the two extra movs). Steering-free alternative (no shared height,
meastes' out->top read-back): isd2 13, code 0x3730, linked 10093 (search3.tsv row ir=2).
