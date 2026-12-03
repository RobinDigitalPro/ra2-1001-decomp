# Uniform GScreenClass header diagnosis

Compared the round-7 clean state 3 with the corrected uniform-header trial. All six function starts and section lengths stayed the same across these two builds. Offsets are relative to the function start. RVAs in the witness column give the common linked target followed by the retail target.

| Function (retail RVA) | First instruction change | Named relocation witness |
|---|---|---|
| Print_CRCs 0x221b90 | +0xb9e stack load changes from edi,[esp+60h] to eax,[esp+34h] | +0xb9a REL32 fprintf, 0x370ea8 / 0x36f318 |
| WinMain 0x283970 | +0x6f0 conditional target changes from +0x268c to +0x2692 | +0x6ea REL32 Parse_Command_Line, 0x114650 / 0x114700 |
| Emergency_Exit 0x286a10 | No changed instruction or named relocation | +0x3d,+0x51 DIR32 dwRegisterMap, 0x3de678 / 0x3de564 |
| Draw_Player_List 0x334590 | +0x10a1 load changes from esi,[esp+2ch] to ebp,[esp+0ach] | +0x10ae DIR32 SendDlgItemMessageA import, 0x385484 / 0x385484 |
| Pick_Lobby 0x3384e0 | +0x2a8 load changes from edi,[esp+18h] to esi,[esp+24h] | +0x2b2 DIR32 Session, 0x61d178 / 0x6255c8 |
| OnChannelJoin 0x34cb20 | +0xd4d immediate changes from mov esi,4 to mov edi,2 | +0xd36 DIR32 g_UserList+8, 0x70a688 / 0x70fc08 |

WinMain's shifted dwRegisterMap operands at +0x26d9 and +0x26ed coincide with unrelated retail instruction fields. Its RevokeActiveObject import at +0x26e7 coincides with a retail dwRegisterMap operand. These three sites affect the shared verifier pairing used by Emergency_Exit. Compiler-local labels in WinMain and Draw_Player_List advanced by five. That observation motivated a bounded test reducing the existing queue, startup and wonline enumerations by five in the uniform-header build.
