# OwnerDraw data verification

The supplied owner ledger assigns 26 distinct addresses to this translation unit. Two hold pointers to strings and 24 hold zero-initialized objects. Reading each original definition by retail address resolves the three rows labelled OwnerDraw to their qualified names. All 26 use existing extern declarations of the correct scope. The first Caret_Hidden declaration becomes the definition; its later redeclaration remains valid. No appended declaration was necessary.

VC6 12.00.8168 compiled the canonical and edited versions of both translation units using the same switches. Each external decoration appeared once as a definition in the original LinkGlobals object, once as an undefined reference in the original ownrdraw object, once as a definition in the result ownrdraw object, and zero times in the result LinkGlobals object. The complete other externally defined symbol set is unchanged apart from the two literal COMDATs associated with the moved pointers. The absolute data offsets within each translation unit can change with ownership.

Read-only COFF checks compared the full storage range, raw contents, pointer addend, relocation offset and type, decorated string target, and null-terminated literal contents. A separate PE read at each listed retail address confirmed both literal pointer destinations and all 24 zero-filled storage ranges, including the 10,240-byte Edit_Buffer.

For the data candidate, dropping Session_Busy and the first redundant Get_Button_Anim_Drawer cast retained all 265 ownrdraw functions, full raw code sections and all relocation targets. Compiler-private branch labels were identified by their owning function and destination offset. The standalone data move with all steering untouched changed two Control_Proc instruction bytes and reversed two import targets. Its raw code length was unchanged. These results precede combining the other steering edits.

Source line numbers refer to the unmodified inputs.

| Retail address | Definition | External COFF name | ownrdraw line | LinkGlobals line | Verified payload |
|---|---|---|---:|---:|---|
| 0x7d2e84 | Dialog_Back_Name | `?Dialog_Back_Name@@3PBDB` | 387 | 78 | 4-byte DIR32 to "dbak6440.pcx" (retail 0x7d2f2c) |
| 0x7d2ea4 | Listed_Kind_Art_Name | `?Listed_Kind_Art_Name@@3PBDB` | 1377 | 79 | 4-byte DIR32 to "SDWRNANM.SHP" (retail 0x7d2eb8) |
| 0xa5aeec | White_Color | `?White_Color@@3HA` | 361 | 189 | 4 zero bytes |
| 0xa5af30 | Glow_Color | `?Glow_Color@@3HA` | 348 | 190 | 4 zero bytes |
| 0xa5af44 | Text_Color | `?Text_Color@@3HA` | 358 | 191 | 4 zero bytes |
| 0xa5b230 | Brown_Color | `?Brown_Color@@3HA` | 335 | 192 | 4 zero bytes |
| 0xa5b340 | Frame_Color | `?Frame_Color@@3HA` | 346 | 193 | 4 zero bytes |
| 0xa5b344 | Visible_Free_Buttons | `?Visible_Free_Buttons@@3HA` | 360 | 194 | 4 zero bytes |
| 0xa5b348 | Disabled_Text_Color | `?Disabled_Text_Color@@3HA` | 344 | 195 | 4 zero bytes |
| 0xa5b470 | Edit_Buffer | `?Edit_Buffer@@3PAGA` | 367 | 196 | 10,240 zero bytes |
| 0xa5dc80 | Border_Width | `?Border_Width@@3HA` | 334 | 197 | 4 zero bytes |
| 0xa5dc98 | Fill_Color | `?Fill_Color@@3HA` | 345 | 198 | 4 zero bytes |
| 0xa5dc9c | Olive_Color | `?Olive_Color@@3HA` | 352 | 199 | 4 zero bytes |
| 0xa5dca8 | Tab_Text_Color | `?Tab_Text_Color@@3HA` | 357 | 200 | 4 zero bytes |
| 0xa5dcac | Default_Frame_Color | `?Default_Frame_Color@@3HA` | 342 | 201 | 4 zero bytes |
| 0xa5dcb0 | Grey_Color | `?Grey_Color@@3HA` | 349 | 202 | 4 zero bytes |
| 0xa5df08 | Visible_Default_Buttons | `?Visible_Default_Buttons@@3HA` | 359 | 203 | 4 zero bytes |
| 0xa5df0c | Dim_Alpha | `?Dim_Alpha@@3HA` | 343 | 204 | 4 zero bytes |
| 0xa5df20 | Current_Dialog | `?Current_Dialog@@3PAUHWND__@@A` | 363 | 205 | 4 zero bytes |
| 0xa5df28 | Dark_Brown_Color | `?Dark_Brown_Color@@3HA` | 339 | 206 | 4 zero bytes |
| 0xa5df2c | Surface_Count | `?Surface_Count@@3HA` | 365 | 207 | 4 zero bytes |
| 0xa5df40 | OwnerDraw::Caret_Hidden | `?Caret_Hidden@OwnerDraw@@3HA` | 6997 | 208 | 4 zero bytes |
| 0xa5df44 | Classes_Registered | `?Classes_Registered@@3HA` | 362 | 209 | 4 zero bytes |
| 0xa5df4c | OwnerDraw::Masks_Ready | `?Masks_Ready@OwnerDraw@@3HA` | 5374 | 210 | 4 zero bytes |
| 0xa5df50 | OwnerDraw::ODLastTooltipTime | `?ODLastTooltipTime@OwnerDraw@@3JA` | 5553 | 211 | 4 zero bytes |
| 0xa5df64 | Mouse_Release_Depth | `?Mouse_Release_Depth@@3HA` | 374 | 212 | 4 zero bytes |
