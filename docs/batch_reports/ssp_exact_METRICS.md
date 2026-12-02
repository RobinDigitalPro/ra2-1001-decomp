# Send_Statistics_Packet verification

Retail RVA 0x28e3f0, 5,051 body bytes. Baseline 2 opcode differences and isd2 2. Delivery 5,051/5,051 with retail layout replayed, 0 opcode differences, isd2 0 (all classes zero). Both builds and retail have 235 call instructions. The five section-alignment bytes after the function are excluded. Target body SHA-256 after relocation: 17e38d64520e93a368efc16f3577fed14ee4e3d89ccc92caedff0163d8f9e689. Retail file SHA-256: 7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e.

The final object differs from the baseline target section at exactly +0x300 (8a -> 8b) and +0x340 (c1 -> c0). All 371 relocation records, operands, offsets, types, targets and addends are identical between the objects. The replay applied the baseline's retail operand values to the candidate and compared every byte. This proves equality at the original placement. It is not a new whole-game link. Independent lookup checked 363 bindings from named claims and literal contents. Eight operands use baseline retail bindings in the replay. Four of those have corroborating address annotations for GameHostName, the second server host and port, and RawFileClass's vtable. Register_Game_End_Time stores GameEndTime at VA 0xaa4fe8. The two references to packet_size have the same binding and addend before and after the edit.

Clean repeat compile produced identical machine code and symbolic relocation lists in all 26 functions. The following 25 other function sections were checked against P, including compiler-generated peers.

- `??_EWstring@@QAEPAXI@Z`
- `??_GRawFileClass@@UAEPAXI@Z`
- `??_H@YGXPAXIHP6EX0@Z@Z`
- `??_I@YGXPAXIHP6EX0@Z@Z`
- `?DebugString@@YAXPBDZZ`
- `?File_Name@RawFileClass@@UBEPBDXZ`
- `?Get_Unit_Count@@YIHPAHH@Z`
- `?Is_Open@RawFileClass@@UBE_NXZ`
- `?Register_Game_End_Time@@YIXXZ`
- `?Register_Game_Start_Time@@YIXXZ`
- `_$E106`
- `_$E108`
- `_$E11`
- `_$E14`
- `_$E17`
- `_$E2`
- `_$E20`
- `_$E23`
- `_$E26`
- `_$E29`
- `_$E32`
- `_$E35`
- `_$E38`
- `_$E5`
- `_$E8`
