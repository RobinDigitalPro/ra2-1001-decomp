# lp14 proposals

1. Keep P's List_Proc. Tell the job (in the next List_Proc information/follow-up, if the user allows one) that its 13,362 gain is
   the rollback-block move + branch shortening compensating the `wide`-web 8 bytes (HUNKS.md "Why A's 0x3730 is not
   structure"), so the real target is the 0x4cc `wide` web: 1.001 loads `wide` once into ebp at 0x26b7 and tests ebp at
   0x26d0/0x2728; P reloads it through eax/ebp four times. Removing those reloads should give 0x3730 with the block in place.
2. Add a "block move" detector to the List_Proc measure (paired delete/insert hunks of equal canonical text) and print it with
   isd2 and calldiff, so size compensations are flagged automatically (proposal for the tool owner; not done here, W/tools is
   out of scope).
3. Treat retail far-`je` targets as arm-order witnesses when reviewing if/else forms in other handlers (lesson 2).
