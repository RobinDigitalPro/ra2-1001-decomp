# dead2 inventory: linked code that retail does not have (2026-12-02)

Source: P link check receipt 2026-12-02T04:04:53Z (report check_2026-12-02T040038Z), reach.json rows; classes by tools/inventory.py (check-report bindings, plan.pickfix, level2_symbols). `removed` = removed by dead2 batch_all; `still linked after` = row present in the dead2 link check reach.json.

## Summary by proof class and cause

| proof | cause | bodies | bytes | removed by dead2 | removed bytes |
|---|---|---:|---:|---:|---:|
| near_equal | near_equal | 4 | 21680 | 0 | 0 |
| no_retail_address | explicit_template | 367 | 28816 | 0 | 0 |
| no_retail_address | plain_unreached | 54 | 7936 | 40 | 5296 |
| no_retail_address | template_member | 25 | 2416 | 0 | 0 |
| no_retail_address | twin_of_claim | 13 | 1008 | 0 | 0 |
| no_retail_address | virtual_slot | 42 | 2736 | 2 | 400 |
| no_retail_address_static | crt_initialiser | 1 | 48 | 0 | 0 |
| retail_named_unclaimed | explicit_template | 1 | 1552 | 0 | 0 |
| retail_named_unclaimed | plain_unreached | 7 | 1312 | 4 | 800 |
| retail_named_unclaimed | template_member | 1 | 224 | 0 | 0 |
| retail_named_unclaimed | twin_of_claim | 8 | 656 | 0 | 0 |
| static_name_of_other_claim | crt_initialiser | 11 | 416 | 0 | 0 |
| static_name_of_other_claim | local_initialiser | 3 | 48 | 0 | 0 |
| static_name_of_other_claim | pickfix_copy | 70 | 5536 | 0 | 0 |

## Causes

- **plain_unreached**: ordinary function, no linked referrer (1.006 / TibSun body, or a merge leftover twin of a claim)
- **virtual_slot**: virtual referenced only from linked vtables; its retail slot holds another body (1.006 virtual, or a twin claimed under another name)
- **explicit_template**: member of an explicit `template class` instantiation whose sibling members are claimed (VC6 cannot trim one; dead1 LESSONS 2-3)
- **template_member**: implicit template instantiation emitted out of line by its TU
- **twin_of_claim**: a claim calls it, and the check binds that call to a retail address claimed under another (template) name: second linked copy of one retail body
- **pickfix_copy**: module-local pick-any copy localised by finallink --pickfix because it differs from the claimed COMDAT (retail has one copy)
- **crt_initialiser**: unclaimed `_$E` startup initialiser (ownrdraw, held for List_Proc)
- **local_initialiser**: `_$E` helper referenced by a claim; its name is claimed in another object
- **near_equal**: near-equal function (level2_near_equal.json)

## Rows by TU (largest first)

| TU | function | bytes | proof | reach (how) | cause | detail | status |
|---|---|---:|---|---|---|---|---|
| m85/ownrdraw.cpp | `?List_Proc@OwnerDraw@@YGJPAUHWND__@@IIJ@Z` | 14544 | near_equal | REACHED_FROM_CLAIM (address) | near_equal | listed in level2_near_equal.json | kept |
| m85/ownrdraw.cpp | `?Init_Control_Animation@OwnerDraw@@YGHPAUHWND__@@J@Z` | 1024 | near_equal | REACHED_FROM_CLAIM (address) | near_equal | listed in level2_near_equal.json | kept |
| m85/ownrdraw.cpp | `?Get_Control_Tip_Text@OwnerDraw@@YI?AVWideWstring@@PAUHWND__@@H@Z` | 96 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/ownrdraw.cpp | `_$E38` | 64 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E5` | 48 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E74` | 48 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E77` | 48 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E80` | 48 | no_retail_address_static | REACHED_FROM_CLAIM (crt_table) | crt_initialiser |  | kept |
| m85/ownrdraw.cpp | `?keyHash@?$Dictionary@PAUHWND__@@P6GJPAU1@IIJ@Z@@AAEIABQAUHWND__@@@Z` | 32 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?keyHash@?$Dictionary@PAUHWND__@@P6GJPAU to 0x5f98e0 = claim ?keyHash@?$Dictionary@IUWinData@OwnerDraw@@@@AAEIABI@Z | kept |
| m85/ownrdraw.cpp | `_$E11` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E14` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E17` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E20` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E8` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E86` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/ownrdraw.cpp | `_$E83` | 16 | static_name_of_other_claim | REACHED_FROM_CLAIM (crt_table) | crt_initialiser | module-local initialiser whose name is claimed in another object | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?BlitForward@?$BlitTranslucentWriteAlpha@G@@UBEXPAXPBXHH00HH@Z` | 480 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 480 != claimed 512 (claimed copy in o00120.obj) | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent25AlphaZReadWarp@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 448 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent75AlphaZReadWarp@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 448 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent25AlphaZRead@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 432 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent50AlphaZRead@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 432 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent50AlphaZReadWarp@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 432 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent75AlphaZRead@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 432 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransZRemapXlatAlphaZRead@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 432 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent25AlphaZReadWrite@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 416 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent50AlphaZReadWrite@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 416 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent75AlphaZReadWrite@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 416 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransZRemapXlatAlphaZReadWrite@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 416 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransXlatAlphaZReadWrite@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 384 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransXlatAlphaZRead@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 368 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent25Alpha@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 304 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent50Alpha@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 304 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransLucent75Alpha@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 304 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransZRemapXlatAlpha@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 304 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?Blit@?$RLEBlitTransXlatAlpha@G@@UBEXPAXPBXHHHPAG2HHPBC@Z` | 272 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?BlitForward@?$BlitTransZRemapXlatAlphaZReadWrite@G@@UBEXPAXPBXHH00HH@Z` | 256 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 256 != claimed 224 (claimed copy in o00120.obj) | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?BlitForward@?$BlitPlainXlatZReadWrite@G@@UBEXPAXPBXHH00HH@Z` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 102 bytes differ (claimed copy in o00120.obj) | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?BlitForward@?$BlitTransXlatMultWriteAlpha@G@@UBEXPAXPBXHH00HH@Z` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 50 bytes differ (claimed copy in o00120.obj) | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `?BlitForward@?$BlitTransXlatWriteAlpha@G@@UBEXPAXPBXHH00HH@Z` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 47 bytes differ (claimed copy in o00120.obj) | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent25Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent25AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent25AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent25AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent50Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent50AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent50AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent50AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent75Alpha@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent75AlphaZRead@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent75AlphaZReadWarp@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent75AlphaZReadWrite@G@@QAE@PBG0G@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitPlainXlatAlpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatAlpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatAlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatAlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlatAlpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlatAlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlatAlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent25Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent25AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent25AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent25AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent50Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent50AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent50AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent50AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent75Alpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent75AlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent75AlphaZReadWarp@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent75AlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransXlatAlpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransXlatAlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransXlatAlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransZRemapXlatAlpha@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransZRemapXlatAlphaZRead@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransZRemapXlatAlphaZReadWrite@G@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitPlainXlat@E@@QAE@PBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitPlainXlat@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitPlainXlatAlpha@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitPlainXlatZRead@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitPlainXlatZReadWrite@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransDarken@G@@QAE@G@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransDarkenZRead@G@@QAE@G@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransDarkenZReadWrite@G@@QAE@G@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25ZRead@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25ZReadWarp@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent25ZReadWrite@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50ZRead@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50ZReadWarp@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent50ZReadWrite@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75ZRead@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75ZReadWarp@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransLucent75ZReadWrite@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransRemapDest@E@@QAE@PBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransRemapXlat@E@@QAE@PBE0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlat@E@@QAE@PBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlat@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatAlpha@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatAlphaZRead@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatAlphaZReadWrite@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatZRead@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatZReadWrite@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlat@E@@QAE@PBQBEPBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlat@G@@QAE@PBQBEPBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlatAlpha@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlatAlphaZRead@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlatAlphaZReadWrite@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlatZRead@G@@QAE@PBQBEPBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransZRemapXlatZReadWrite@G@@QAE@PBQBEPBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTranslucent50NonzeroAlpha@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTranslucent50ZeroAlpha@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTranslucentWriteAlpha@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransDarken@G@@QAE@G@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent25@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent50@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransLucent75@G@@QAE@PBGG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransRemapDest@E@@QAE@PBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransRemapXlat@E@@QAE@PBE0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransXlat@E@@QAE@PBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransXlat@G@@QAE@PBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransXlatAlpha@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransXlatAlphaZRead@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransXlatAlphaZReadWrite@G@@QAE@PBG0@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransZRemapXlat@E@@QAE@PBQBEPBE@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransZRemapXlat@G@@QAE@PBQBEPBG@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransZRemapXlatAlpha@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransZRemapXlatAlphaZRead@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$RLEBlitTransZRemapXlatAlphaZReadWrite@G@@QAE@PBQBEPBG1@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatMultWriteAlpha@G@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??0?$BlitTransXlatWriteAlpha@G@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitPlainXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitPlainXlat@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitPlainXlatZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitPlainXlatZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransDarken@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransDarkenZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransDarkenZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25ZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25ZReadWarp@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent25ZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50ZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50ZReadWarp@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent50ZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75ZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75ZReadWarp@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransLucent75ZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransRemapDest@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransRemapXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlat@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatMultWriteAlpha@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatWriteAlpha@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransXlatZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlat@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlatZRead@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTransZRemapXlatZReadWrite@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTranslucent50NonzeroAlpha@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTranslucent50ZeroAlpha@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$BlitTranslucentWriteAlpha@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransDarken@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent25@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent50@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransLucent75@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransRemapDest@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransRemapXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransXlat@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransZRemapXlat@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/templates/BLIT_INSTANCES.cpp | `??1?$RLEBlitTransZRemapXlat@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@ABV_variant_t` | 496 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??4?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEAAV0@ABV_varia` | 496 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?QueryStdInterfaces@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@` | 496 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@PBDPAUIUnknow` | 352 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?CreateInstance@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEJ` | 352 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?GetActiveObject@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE` | 272 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@PAGPAUIUnknow` | 240 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?CreateInstance@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEJ` | 224 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@ABU_GUID@@PAU` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??8?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NAAV0@@Z` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??8?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NPAUIStream@@` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??9?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NPAUIStream@@` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?CreateInstance@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEJ` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?GetActiveObject@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?_CompareUnknown@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@AAE` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?_CompareUnknown@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@AAE` | 144 | no_retail_address | UNREACHED (call) | explicit_template |  | kept |
| m85/savever.cpp | `?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@AAE` | 128 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@AAE` | 128 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?GetActiveObject@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@ABQAV0@@Z` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??8?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NV0@@Z` | 64 | no_retail_address | UNREACHED (call) | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@H@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@PAUIStream@@_` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??4?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEAAV0@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??4?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEAAV0@H@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??4?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEAAV0@PAUIStrea` | 48 | no_retail_address | UNREACHED (call) | explicit_template |  | kept |
| m85/savever.cpp | `??9?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NAAV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??9?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE_NH@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?Attach@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEXPAUIStre` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?Attach@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEXPAUIStre` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?Release@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEXXZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??C?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QBEPAUIStream@@XZ` | 32 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??C?$_com_ptr_t@V?$_com_IIID@UIStream@@$ to 0x652310 = claim ??B?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c00; retail-named: 0 | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@ABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@PAUIStream@@@` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??D?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QBEAAUIStream@@XZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??I?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEPAPAUIStream@@` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?AddRef@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEXXZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??0?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??1?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `??B?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QBEPAUIStream@@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?Detach@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QAEPAUIStrea` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?GetIID@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@SIABU_GUID@@` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/savever.cpp | `?GetInterfacePtr@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c000_000000000046@@3U__s_GUID@@A@@@@QBE` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/stats.cpp | `?Send_Statistics_Packet@@YIX_N@Z` | 5056 | near_equal | REACHED_FROM_CLAIM (call) | near_equal | listed in level2_near_equal.json | kept |
| m85/stats.cpp | `??_GRawFileClass@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 128 (claimed copy in o00335.obj) | kept |
| ra2/WDTSel.cpp | `?Show_State@Selection@WorldDominationTour@@QAEXABV?$rc_ptr@VState@WorldDominationTour@@@@_N1@Z` | 1552 | retail_named_unclaimed | UNREACHED | explicit_template | retail-named: 0x723340 | kept |
| ra2/WDTSel.cpp | `?Choose_Territory@Selection@WorldDominationTour@@QAE?AV?$rc_ptr@VTerritory@WorldDominationTour@@@@XZ` | 1088 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Enter_Back@Selection@WorldDominationTour@@QAEXXZ` | 272 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| ra2/WDTSel.cpp | `?Play_Sound@Selection@WorldDominationTour@@QAEXABVWstring@@@Z` | 160 | retail_named_unclaimed | UNREACHED (call) | plain_unreached | retail-named: 0x724a50 | kept |
| ra2/WDTSel.cpp | `?Select_At@Selection@WorldDominationTour@@QAE_NABVPoint2D@@@Z` | 160 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| ra2/WDTSel.cpp | `?Leave_Back@Selection@WorldDominationTour@@QAEXXZ` | 96 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| ra2/WDTSel.cpp | `?Show_Description@Selection@WorldDominationTour@@QAEXXZ` | 80 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QAE@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VMap@WorldDominationTour@@@@QAE@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??1?$VectorClass@PAVMSSfxEntry@@@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??_G?$rc_ptr@VTerritory@WorldDominationTour@@@@UAEPAXI@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QAE@PAVCampaignProperties@WorldDominationTour@@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QAE@XZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VMap@WorldDominationTour@@@@QAE@PAVMap@WorldDominationTour@@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VMap@WorldDominationTour@@@@QAE@XZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0?$rc_ptr@VTerritory@WorldDominationTour@@@@QAE@PAVTerritory@WorldDominationTour@@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0TargetSoundRange@@QAE@AAV?$DynamicVectorClass@PAVMSSfxEntry@@@@H@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??0TargetTerritoryRange@@QAE@AAV?$DynamicVectorClass@V?$rc_ptr@VTerritory@WorldDominationTour@@@@@@H@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??4?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QAEAAV0@ABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??4?$rc_ptr@VMap@WorldDominationTour@@@@QAEAAV0@ABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??4?$rc_ptr@VTerritory@WorldDominationTour@@@@QAEAAV0@ABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??8?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??8?$rc_ptr@VMap@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??8?$rc_ptr@VTerritory@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??9?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??9?$rc_ptr@VMap@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??9?$rc_ptr@VTerritory@WorldDominationTour@@@@QBE_NABV0@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/WDTSel.cpp | `??1?$VectorCursor@PAVMSSfxEntry@@V?$DynamicVectorClass@PAVMSSfxEntry@@@@@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??1?$VectorCursor@V?$rc_ptr@VTerritory@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VTerritory@WorldDomination` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??1?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??1?$rc_ptr@VMap@WorldDominationTour@@@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??A?$VectorClass@PAVMSSfxEntry@@@@QAEAAPAVMSSfxEntry@@I@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??A?$VectorClass@PAVMSSfxEntry@@@@QBEABQAVMSSfxEntry@@I@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??D?$VectorCursor@PAVMSSfxEntry@@V?$DynamicVectorClass@PAVMSSfxEntry@@@@@@QBEAAPAVMSSfxEntry@@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `??D?$VectorCursor@V?$rc_ptr@VTerritory@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VTerritory@WorldDomination` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Clear@?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QAEXXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Clear@?$rc_ptr@VMap@WorldDominationTour@@@@QAEXXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Clear@?$rc_ptr@VTerritory@WorldDominationTour@@@@QAEXXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Get@?$rc_ptr@VCampaignProperties@WorldDominationTour@@@@QBEPAVCampaignProperties@WorldDominationTour@@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Get@?$rc_ptr@VMap@WorldDominationTour@@@@QBEPAVMap@WorldDominationTour@@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?Get@?$rc_ptr@VTerritory@WorldDominationTour@@@@QBEPAVTerritory@WorldDominationTour@@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/WDTSel.cpp | `?ID@?$DynamicVectorClass@PAVMSAnim@@@@UAEHPBQAVMSAnim@@@Z` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00279.obj) | kept |
| ra2/WDTSel.cpp | `?ID@?$DynamicVectorClass@PAVMSSfxEntry@@@@UAEHPBQAVMSSfxEntry@@@Z` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00276.obj) | kept |
| ra2/WDTSel.cpp | `?Length@?$VectorClass@PAVMSSfxEntry@@@@QBEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/unnamed/TU_75F270.cpp | `?Draw_Ellipse@XSurface@@UAEXHHHHV?$TRect@H@@I@Z` | 1440 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| ra2/unnamed/TU_75F270.cpp | `?Clip_Line@@YI_NAAVPoint2D@@0ABV?$TRect@H@@@Z` | 736 | no_retail_address | UNREACHED (call) | explicit_template |  | kept |
| ra2/unnamed/TU_75F270.cpp | `?Draw_Dashed_Line@XSurface@@UAEHAAVPoint2D@@0IPA_NH@Z` | 624 | no_retail_address | UNREACHED (vtable) | virtual_slot |  | kept |
| ra2/unnamed/TU_75F270.cpp | `?Plot_Line@XSurface@@UAE_NAAV?$TRect@H@@AAVPoint2D@@1P6IX1@Z@Z` | 512 | no_retail_address | UNREACHED (vtable) | explicit_template |  | kept |
| m85/movies.cpp | `?Insert@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NHABQAVMovieHandle@@@Z` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Insert@?$DynamicVectorClass@PBD@@QAE_NHABQBD@Z` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Insert_After@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABQAVMovieHandle@@H@Z` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Insert_After@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NHABQAVMovieHandle@@@Z` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Insert_After@?$DynamicVectorClass@PBD@@QAE_NABQBDH@Z` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Insert_After@?$DynamicVectorClass@PBD@@QAE_NHABQBD@Z` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$VectorClass@PAVMovieHandle@@@@QAE@ABV0@@Z` | 128 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$VectorClass@PBD@@QAE@ABV0@@Z` | 128 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??4?$VectorClass@PAVMovieHandle@@@@QAEAAV0@ABV0@@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??4?$VectorClass@PBD@@QAEAAV0@ABV0@@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Add_Head@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABQAVMovieHandle@@@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Add_Head@?$DynamicVectorClass@PBD@@QAE_NABQBD@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$DynamicVectorClass@PAVMovieHandle@@@@QAE@IPBQAVMovieHandle@@@Z` | 96 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$VectorClass@PAVMovieHandle@@@@QAE@HPBQAVMovieHandle@@@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Add@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABQAVMovieHandle@@@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABQAVMovieHandle@@@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete@?$DynamicVectorClass@PBD@@QAE_NABQBD@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete_Index@?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NH@Z` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete_Index@?$DynamicVectorClass@PBD@@QAE_NH@Z` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Uninitialized_Add@?$DynamicVectorClass@PAVMovieHandle@@@@QAEPAPAVMovieHandle@@XZ` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Uninitialized_Add@?$DynamicVectorClass@PBD@@QAEPAPBDXZ` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??1?$DynamicVectorClass@PAVMovieHandle@@@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??1?$DynamicVectorClass@PBD@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??1?$VectorClass@PAVMovieHandle@@@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??1?$VectorClass@PBD@@UAE@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete_All@?$DynamicVectorClass@PAVMovieHandle@@@@QAEXXZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Delete_All@?$DynamicVectorClass@PBD@@QAEXXZ` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$DynamicVectorClass@PAVMovieHandle@@@@QAE@ABVNoInitClass@@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$DynamicVectorClass@PBD@@QAE@ABVNoInitClass@@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$VectorClass@PAVMovieHandle@@@@QAE@ABVNoInitClass@@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??0?$VectorClass@PBD@@QAE@ABVNoInitClass@@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??8?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABV0@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??8?$DynamicVectorClass@PBD@@QAE_NABV0@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??9?$DynamicVectorClass@PAVMovieHandle@@@@QAE_NABV0@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??9?$DynamicVectorClass@PBD@@QAE_NABV0@@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??A?$VectorClass@PAVMovieHandle@@@@QAEAAPAVMovieHandle@@H@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??A?$VectorClass@PAVMovieHandle@@@@QBEABQAVMovieHandle@@H@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??A?$VectorClass@PBD@@QAEAAPBDH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `??A?$VectorClass@PBD@@QBEABQBDH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Count@?$DynamicVectorClass@PAVMovieHandle@@@@QBEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Count@?$DynamicVectorClass@PBD@@QBEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Growth_Step@?$DynamicVectorClass@PAVMovieHandle@@@@QAEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Growth_Step@?$DynamicVectorClass@PBD@@QAEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Length@?$VectorClass@PAVMovieHandle@@@@QBEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Length@?$VectorClass@PBD@@QBEHXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Reset_Active@?$DynamicVectorClass@PAVMovieHandle@@@@QAEXXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Reset_Active@?$DynamicVectorClass@PBD@@QAEXXZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Set_Active@?$DynamicVectorClass@PAVMovieHandle@@@@QAEXH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Set_Active@?$DynamicVectorClass@PBD@@QAEXH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Set_Growth_Step@?$DynamicVectorClass@PAVMovieHandle@@@@QAEHH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/movies.cpp | `?Set_Growth_Step@?$DynamicVectorClass@PBD@@QAEHH@Z` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransLucent25@G@@UBEXPAXPBXHHH00HH0@Z` | 160 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransLucent50@G@@UBEXPAXPBXHHH00HH0@Z` | 160 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransLucent75@G@@UBEXPAXPBXHHH00HH0@Z` | 160 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransZRemapXlat@G@@UBEXPAXPBXHHH00HH0@Z` | 160 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransRemapXlat@E@@UBEXPAXPBXHHH00HH0@Z` | 144 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransXlat@G@@UBEXPAXPBXHHH00HH0@Z` | 144 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransZRemapXlat@E@@UBEXPAXPBXHHH00HH0@Z` | 144 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransDarken@G@@UBEXPAXPBXHHH00HH0@Z` | 128 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransRemapDest@E@@UBEXPAXPBXHHH00HH0@Z` | 128 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?Blit@?$RLEBlitTransXlat@E@@UBEXPAXPBXHHH00HH0@Z` | 128 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/convert.cpp | `?BlitForward@?$BlitTransLucent50@G@@UBEXPAXPBXHH00HH@Z` | 96 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 84 bytes differ (claimed copy in o00121.obj) | kept |
| m85/uicmnds.cpp | `?Select_All_Combatants@@YIX_N@Z` | 736 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/uicmnds.cpp | `?Collect_Visible@@YIPAV?$DynamicVectorClass@PAVTechnoClass@@@@P6I_NPAVTechnoClass@@PBX@Z1@Z` | 224 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: pick-any copy next to a NODUPLICATES claim (LNK2005) (claimed copy in o00419.obj) | kept |
| m85/uicmnds.cpp | `?Collect_Selected@@YIPAV?$DynamicVectorClass@PAVTechnoClass@@@@XZ` | 192 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: pick-any copy next to a NODUPLICATES claim (LNK2005) (claimed copy in o00419.obj) | kept |
| m85/uicmnds.cpp | `?Group_Is_Selection@@YI_NH@Z` | 128 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/uicmnds.cpp | `?Find_Name@@YIHAAV?$DynamicVectorClass@PBD@@PBD@Z` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: pick-any copy next to a NODUPLICATES claim (LNK2005) (claimed copy in o00419.obj) | kept |
| m85/uicmnds.cpp | `?Is_Own_Active_Unit@@YI_NPAVTechnoClass@@PBX@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: pick-any copy next to a NODUPLICATES claim (LNK2005) (claimed copy in o00419.obj) | kept |
| m85/uicmnds.cpp | `?Is_Owned_Active@@YIHPAVTechnoClass@@H@Z` | 64 | no_retail_address | UNREACHED (call) | plain_unreached |  | kept |
| m85/missile.cpp | `?Pitch@?$TVelocity3D@N@@QAEXABVDirType@@0@Z` | 464 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@ABVDirType@@0N@Z` | 272 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@W4Dir256@@0N@Z` | 240 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `?Set_Speed@?$TVelocity3D@N@@QAEXN@Z` | 144 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@NNN@Z` | 96 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@ABV?$TPoint3D@H@@@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@ABV0@@Z` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@NN@Z` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??X?$TVelocity3D@N@@QAEAAV0@N@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `?Set@?$TVelocity3D@N@@QAEXNNN@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/missile.cpp | `??0?$TVelocity3D@N@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Normalize@?$TPoint3D@H@@QBE?BV1@XZ` | 160 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Distance_To@?$TPoint3D@H@@QBEHABV1@@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Distance_YZX@?$TPoint3D@H@@QBEHABV1@@Z` | 112 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Cross_Product@?$TPoint3D@H@@QBE?BV1@ABV1@@Z` | 96 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Distance_To@?$TPoint3D@H@@QBEHABV?$TPoint2D@H@@@Z` | 80 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Length_YZX@?$TPoint3D@H@@QBEHXZ` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??9?$TPoint3D@H@@QBE_NABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??D?$TPoint3D@H@@QBE?BV0@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??D?$TPoint3D@H@@QBE?BV0@H@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??G?$TPoint3D@H@@QBE?BV0@ABV?$TPoint2D@H@@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??G?$TPoint3D@H@@QBE?BV0@XZ` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??H?$TPoint3D@H@@QBE?BV0@ABV?$TPoint2D@H@@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??X?$TPoint3D@H@@QAEABV0@H@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??Y?$TPoint3D@H@@QAEABV0@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??Z?$TPoint3D@H@@QAEABV0@ABV0@@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??_0?$TPoint3D@H@@QAEABV0@H@Z` | 48 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??0?$TPoint3D@H@@QAE@ABV?$TPoint2D@H@@H@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??Y?$TPoint3D@H@@QAEABV?$TPoint2D@H@@ABV1@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `?Dot_Product@?$TPoint3D@H@@QBEHABV1@@Z` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/blight.cpp | `??0?$TPoint3D@H@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/srfcache.cpp | `?CachePCX@SurfaceCacheClass@@QAE_NPBDHH@Z` | 1056 | near_equal | REACHED_FROM_CLAIM (call) | near_equal | listed in level2_near_equal.json | kept |
| ra2/WDTTerr.cpp | `??0Territory@WorldDominationTour@@QAE@HAAVINIClass@@ABVWstring@@11@Z` | 544 | retail_named_unclaimed | UNREACHED | plain_unreached | retail-named: 0x7257a0 | removed |
| ra2/WDTTerr.cpp | `?Set_State@Territory@WorldDominationTour@@QAEXHAAVMSEngine@@H@Z` | 336 | retail_named_unclaimed | UNREACHED (call) | plain_unreached | retail-named: 0x725b70 | kept |
| ra2/WDTTerr.cpp | `?Show_Highlight@Territory@WorldDominationTour@@QAEX_NAAVMSEngine@@@Z` | 112 | retail_named_unclaimed | UNREACHED | plain_unreached | retail-named: 0x725ce0 | removed |
| ra2/WDTTerr.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| ra2/WDTTerr.cpp | `?Set_Pending@Territory@WorldDominationTour@@QAEXH@Z` | 16 | retail_named_unclaimed | UNREACHED (call) | plain_unreached | retail-named: 0x725d50 | kept |
| ra2/WDTTerr.cpp | `?Take_Pending@Territory@WorldDominationTour@@QAEHXZ` | 16 | retail_named_unclaimed | UNREACHED | plain_unreached | retail-named: 0x725d60 | removed |
| m85/mpcoop.cpp | `?vt_entry_64@MPCooperative@@UAEXIPAD@Z` | 576 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?StartingPositionsToHouseBaseCells@MPCooperative@@UAE_ND@Z` | 224 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?vt_entry_9C@MPCooperative@@UAE_NV?$DynamicVectorClass@H@@PAH@Z` | 80 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/mpcoop.cpp | `?IsAIAllowed@MPCooperative@@UAE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?vt_entry_04@MPCooperative@@UAE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?vt_entry_08@MPCooperative@@UAE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?vt_entry_24@MPCooperative@@UAEXXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/mpcoop.cpp | `?vt_entry_80@MPCooperative@@UAEHXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/wonline.cpp | `?remove@?$ArrayList@VWstring@@@@QAEDAAVWstring@@H@Z` | 240 | no_retail_address | UNREACHED | template_member |  | kept |
| m85/wonline.cpp | `?expand@?$Dictionary@VWstring@@I@@AAEXXZ` | 160 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?expand@?$Dictionary@VWstring@@I@@AAEXXZ to 0x753d70 = claim ?expand@?$Dictionary@VWstring@@H@@AAEXXZ | kept |
| m85/wonline.cpp | `?growVector@?$ArrayList@I@@AAEDXZ` | 144 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?growVector@?$ArrayList@I@@AAEDXZ to 0x754430 = claim ?growVector@?$ArrayList@VWstring@@@@AAEDXZ | kept |
| m85/wonline.cpp | `?shrinkVector@?$ArrayList@VWstring@@@@AAEDXZ` | 144 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?shrinkVector@?$ArrayList@VWstring@@@@AA to 0x753bc0 = claim ?shrinkVector@?$ArrayList@H@@AAEDXZ; retail-named: 0x753bc0 | kept |
| m85/wonline.cpp | `?getPointer@?$Dictionary@VWstring@@I@@QAEDABVWstring@@PAPAI@Z` | 112 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?getPointer@?$Dictionary@VWstring@@I@@QA to 0x753c50 = claim ?getPointer@?$Dictionary@VWstring@@H@@QAEDABVWstring@@PAPAH@Z | kept |
| m85/wonline.cpp | `?keyHash@?$Dictionary@VWstring@@I@@AAEIABVWstring@@@Z` | 32 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?keyHash@?$Dictionary@VWstring@@I@@AAEIA to 0x753e10 = claim ?keyHash@?$Dictionary@VWstring@@H@@AAEIABVWstring@@@Z | kept |
| m85/gamedlg.cpp | `?Set@GameControlsClass@@AAEXXZ` | 512 | no_retail_address | UNREACHED (call) | plain_unreached |  | removed |
| m85/gamedlg.cpp | `?Dialog@GameControlsClass@@QAEXXZ` | 224 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netshare.cpp | `?Lobby_Update_Dialog@@YI_NPAUHWND__@@H_N1@Z` | 368 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netshare.cpp | `?Is_Observer_Slot_Occupied@@YI_NXZ` | 96 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netshare.cpp | `?Set_Slot_Country@@YIXPAUHWND__@@H@Z` | 80 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/netshare.cpp | `?Combo_Selected_Data@@YIHPAUHWND__@@HH@Z` | 64 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netshare.cpp | `?Is_Seated_Entry@@YI_NPAUNodeNameType@@@Z` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netshare.cpp | `?keyHash@?$Dictionary@VWideWstring@@_N@@AAEIABVWideWstring@@@Z` | 32 | no_retail_address | UNREACHED | template_member |  | kept |
| m85/multiplayer.cpp | `?StartingPositionsToHouseBaseCells@MultiplayerGameMode@@UAE_ND@Z` | 224 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/multiplayer.cpp | `?CreateMPTeams@MultiplayerGameMode@@UAEXPAV?$DynamicVectorClass@PAVMultiplayerTeam@@@@@Z` | 192 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/multiplayer.cpp | `?DrawTeamDropdown@MultiplayerGameMode@@UAEXPAUHWND__@@PAV?$DynamicVectorClass@PBVMultiMission@@@@PBVMultiMission@@@Z` | 128 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/multiplayer.cpp | `?PopulateTeamDropdown@MultiplayerGameMode@@UAEXPAUHWND__@@PAV?$DynamicVectorClass@PAVMultiplayerTeam@@@@PAVMultiplayerTe` | 112 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/netdlg2.cpp | `?Options_Dialog_Proc@@YGJPAUHWND__@@IIJ@Z` | 656 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/ini.cpp | `??_GINIClass@@UAEPAXI@Z` | 224 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 224 != claimed 32 (claimed copy in o00041.obj) | kept |
| m85/ini.cpp | `?Add_Index@?$IndexClass@HPAUINIEntry@INIClass@@@@QAE_NABHABQAUINIEntry@INIClass@@@Z` | 208 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?Add_Index@?$IndexClass@HPAUINIEntry@INI to 0x510150 = claim ?Add_Index@?$IndexClass@HPBVCommandClass@@@@QAE_NABHABQBVCommandClass@; retail-named: 0 | kept |
| m85/ini.cpp | `?Increase_Table_Size@?$IndexClass@HPAUINISection@INIClass@@@@AAE_NH@Z` | 144 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?Increase_Table_Size@?$IndexClass@HPAUIN to 0x510620 = claim ?Increase_Table_Size@?$IndexClass@HPBVCommandClass@@@@AAE_NH@Z; retail-named: 0x510620 | kept |
| m85/ini.cpp | `??0?$IndexClass@HPAUINIEntry@INIClass@@@@QAE@XZ` | 32 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??0?$IndexClass@HPAUINIEntry@INIClass@@@ to 0x510130 = claim ??0?$IndexClass@HPAUINISection@INIClass@@@@QAE@XZ; retail-named: 0x510130 | kept |
| m85/nullmgr.cpp | `?Detect_Port@NullModemClass@@QAE?AW4DetectPortType@@PAUSerialSettingsType@@@Z` | 400 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/nullmgr.cpp | `??_GNullModemClass@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 160 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Get_Private_Message@NullModemClass@@UAEHPAXPAH1@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 48 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Send_Private_Message@NullModemClass@@UAEHPAXHHH@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 64 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Global_Num_Receive@NullModemClass@@UAEHXZ` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Global_Num_Send@NullModemClass@@UAEHXZ` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Private_Num_Receive@NullModemClass@@UAEHH@Z` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00296.obj) | kept |
| m85/nullmgr.cpp | `?Private_Num_Send@NullModemClass@@UAEHH@Z` | 16 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 16 != claimed 32 (claimed copy in o00296.obj) | kept |
| m85/textbtn.cpp | `?Draw_Background@TextButtonClass@@MAEXXZ` | 208 | no_retail_address | UNREACHED (vtable) | virtual_slot |  | removed |
| m85/textbtn.cpp | `?Draw_Text@TextButtonClass@@MAEXPBG@Z` | 192 | no_retail_address | UNREACHED (vtable) | virtual_slot |  | removed |
| m85/textbtn.cpp | `??0TextButtonClass@@QAE@IPBGW4TextPrintType@@HHHH_N2@Z` | 144 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/textbtn.cpp | `?Set_Style@TextButtonClass@@UAEXW4TextPrintType@@@Z` | 16 | no_retail_address | UNREACHED (vtable) | virtual_slot |  | kept |
| ra2/Multiplayer.cpp | `?Resize@?$VectorClass@VCell@@@@UAE_NHPBVCell@@@Z` | 192 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 192 != claimed 208 (claimed copy in o00068.obj) | kept |
| ra2/Multiplayer.cpp | `??0?$List@PAUINISection@INIClass@@@@QAE@XZ` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 6 bytes differ (claimed copy in o00122.obj) | kept |
| ra2/Multiplayer.cpp | `??0GenericList@@QAE@XZ` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 6 bytes differ (claimed copy in o00122.obj) | kept |
| ra2/Multiplayer.cpp | `?Link@GenericNode@@QAEXPAV1@@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 6 bytes differ (claimed copy in o00041.obj) | kept |
| ra2/Multiplayer.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/Multiplayer.cpp | `??_GGenericList@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| m85/beacon.cpp | `?Remove_Beacon@BeaconManagerClass@@QAEXHH@Z` | 544 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/xsurface.cpp | `?Put_Pixel_Clip@XSurface@@UAE_NABVPoint2D@@HABV?$TRect@H@@@Z` | 144 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Get_Pixel_Clip@XSurface@@UBEHABVPoint2D@@ABV?$TRect@H@@@Z` | 128 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Draw_Depth_Antialiased_Line@XSurface@@UAE_NABV?$TRect@H@@ABVPoint2D@@1AAVRGBClass@@HH_N333M@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Draw_Depth_Glow_Line@XSurface@@UAE_NABV?$TRect@H@@ABVPoint2D@@1HHH_N@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Draw_Depth_Shaded_Line@XSurface@@UAE_NABV?$TRect@H@@ABVPoint2D@@1IHH_N@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Draw_Masked_Dashed_Line@XSurface@@UAEHABVPoint2D@@0IQA_NH_N@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/xsurface.cpp | `?Draw_Masked_Line@XSurface@@UAE_NABVPoint2D@@0I_N@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/xsurface.cpp | `?Draw_RGB_Multiplying_Line@XSurface@@UAE_NABV?$TRect@H@@ABVPoint2D@@1ABVRGBClass@@MHH@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `?Fill_Rect_Trans@XSurface@@UAE_NABV?$TRect@H@@ABVRGBClass@@I@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | explicit_template |  | kept |
| m85/xsurface.cpp | `??0?$BlitPlain@E@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??0?$BlitPlain@G@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??0?$BlitTrans@E@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??0?$BlitTrans@G@@QAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??1?$BlitPlain@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??1?$BlitPlain@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??1?$BlitTrans@E@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/xsurface.cpp | `??1?$BlitTrans@G@@UAE@XZ` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/bfiofile.cpp | `?Cache@BufferIOFileClass@@QAE_NHPAX@Z` | 464 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/Super.CPP | `??_GSuperClass@@UAEPAXI@Z` | 432 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 432 != claimed 32 (claimed copy in o00386.obj) | kept |
| m85/house.cpp | `?Fetch_Factory@HouseClass@@QBEPAVFactoryClass@@W4RTTIType@@@Z` | 128 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/house.cpp | `?ID@?$VectorClass@VBaseNodeClass@@@@UAEHABVBaseNodeClass@@@Z` | 96 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 96 != claimed 80 (claimed copy in o00068.obj) | kept |
| m85/house.cpp | `??8?$VectorClass@VBaseNodeClass@@@@UBE_NABV0@@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 96 (claimed copy in o00068.obj) | kept |
| m85/house.cpp | `?ID@?$DynamicVectorClass@VBaseNodeClass@@@@UAEHABVBaseNodeClass@@@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 64 (claimed copy in o00068.obj) | kept |
| m85/house.cpp | `?GetItem@?$VectorClass@UScoutStruct@@@@UBE?AUScoutStruct@@H@Z` | 32 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| ra2/netshare.cpp | `?Select_Random_Map@@YIHXZ` | 384 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?From_Name@BulletTypeClass@@SI?AW4BulletType@@PBD@Z` | 144 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?Coord_Fixup@BulletTypeClass@@UBE?BVCoord@@ABV2@@Z` | 112 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?Detach@BulletTypeClass@@UAEXPBVAbstractClass@@_N@Z` | 32 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?Name_From@BulletTypeClass@@SIPBDW4BulletType@@@Z` | 32 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?Fetch_Object_Size@BulletTypeClass@@UBEHXZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bullettype.cpp | `?Fetch_RTTI@BulletTypeClass@@UBE?AW4RTTIType@@XZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/ipxmgr.cpp | `?Send_Global_Message_To_Name@IPXManagerClass@@QAEHPAXHHPBG@Z` | 256 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/MPCoop.cpp | `?Resize@?$VectorClass@VCell@@@@UAE_NHPBVCell@@@Z` | 192 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 192 != claimed 208 (claimed copy in o00068.obj) | kept |
| ra2/MPCoop.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/MPCoop.cpp | `??_GGenericList@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| m85/netdlg.cpp | `?Compute_Name_CRC@@YIIPAD@Z` | 128 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/netdlg.cpp | `?Compute_Name_CRC@@YIIPBG@Z` | 128 | retail_named_unclaimed | UNREACHED | plain_unreached | retail-named: 0x5b6c30 | removed |
| m85/wdtconflict.cpp | `?Cur@?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDomina` | 64 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??0?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??0?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 32 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/wdtconflict.cpp | `??1?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??C?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??D?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??E?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `??F?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDominati` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| m85/wdtconflict.cpp | `?Cur_Ref@?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VGameOption@WorldDo` | 16 | no_retail_address | UNREACHED | explicit_template |  | kept |
| ra2/unnamed/TU_410A40.cpp | `??0ABufferClass@@QAE@V?$TRect@H@@@Z` | 224 | retail_named_unclaimed | UNREACHED | template_member | retail-named: 0x410a60 | kept |
| ra2/LinkExtras.cpp | `??1GenericList@@UAE@XZ` | 160 | no_retail_address | UNREACHED (call) | plain_unreached |  | kept |
| ra2/LinkExtras.cpp | `??1GenericNode@@UAE@XZ` | 64 | no_retail_address | UNREACHED (call) | plain_unreached |  | kept |
| m85/abstract.cpp | `?As_Coord@AbstractClass@@UBE?AVCoord@@XZ` | 48 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Detach@AbstractClass@@UAEXPBV1@_N@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Fetch_Heap_ID@AbstractClass@@UBEHXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?In_Air@AbstractClass@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Is_Inactive@AbstractClass@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?On_Ground@AbstractClass@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Owner@AbstractClass@@UBE?AW4HousesType@@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Owner_HouseClass@AbstractClass@@UBEPAVHouseClass@@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Set_Notice@AbstractClass@@UAEXH@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/abstract.cpp | `?Unknown_Virtual_0@AbstractClass@@UAE_NHH@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| ra2/unnamed/TU_5A7F90.cpp | `?Resize@?$VectorClass@VCell@@@@UAE_NHPBVCell@@@Z` | 192 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 192 != claimed 208 (claimed copy in o00068.obj) | kept |
| m85/tooltip.cpp | `?Process@ToolTipManager@@QAE_NXZ` | 176 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/tooltip.cpp | `?Get_Count@ToolTipManager@@QAEHXZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/WOLPersonaInformation.cpp | `??0GenericList@@QAE@XZ` | 64 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 64 != claimed 112 (claimed copy in o00122.obj) | kept |
| ra2/WOLPersonaInformation.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/WOLPersonaInformation.cpp | `??_GGenericList@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/WOLPersonaInformation.cpp | `??_GGenericNode@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 80 (claimed copy in o00042.obj) | kept |
| ra2/WOLPersonaInformation.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/firewall.cpp | `?Rank_A@FirewallHelperClass@@QAEHH@Z` | 64 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/firewall.cpp | `?Read_Settings@FirewallHelperClass@@QAEXXZ` | 64 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/firewall.cpp | `?Rank_B@FirewallHelperClass@@QAEHH@Z` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/firewall.cpp | `?Clear@FirewallHelperClass@@QAEXXZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/teamtype.cpp | `??4?$VectorClass@PBVTeamTypeClass@@@@QAEAAV0@ABV0@@Z` | 112 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??4?$VectorClass@PBVTeamTypeClass@@@@QAE to 0x6b5f80 = claim ??4?$VectorClass@H@@QAEAAV0@ABV0@@Z | kept |
| m85/teamtype.cpp | `??_E?$DistributionObject@PAVAITriggerTypeClass@@@?$DiscreteDistributionClass@VAITriggerTypeClass@@@@QAEPAXI@Z` | 64 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??_E?$DistributionObject@PAVAITriggerTyp to 0x6b5ee0 = claim ??_E?$DistributionObject@PAVCellClass@@@?$DiscreteDistributionClass@VC | kept |
| m85/display.cpp | `?Lock@BSurface@@UBEPAXVPoint2D@@@Z` | 64 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?Bytes_Per_Pixel@BSurface@@UBEHXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?Can_Lock@Surface@@UBE_NHH@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?Lock@XSurface@@UBEPAXVPoint2D@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?Stride@BSurface@@UBEHXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?Unlock@XSurface@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/display.cpp | `?entry_64@Surface@@UBE_NVPoint2D@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/terrtype.cpp | `?Coord_Fixup@TerrainTypeClass@@UBE?BVCoord@@ABV2@@Z` | 112 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/terrtype.cpp | `?Fetch_Heap_ID@TerrainTypeClass@@UBEHXZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/terrtype.cpp | `?Fetch_Object_Size@TerrainTypeClass@@UBEHXZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/terrtype.cpp | `?Fetch_RTTI@TerrainTypeClass@@UBE?AW4RTTIType@@XZ` | 16 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/skirmish.cpp | `?Skirmish_Player_Combo_ID@@YIHH@Z` | 96 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/skirmish.cpp | `?Skirmish_Is_Computer@@YIHPAUHWND__@@H@Z` | 64 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/queue.cpp | `?Increase_Table_Size@?$IndexClass@HPAVObjectClass@@@@AAE_NH@Z` | 144 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?Increase_Table_Size@?$IndexClass@HPAVOb to 0x6260d0 = claim ?Increase_Table_Size@?$IndexClass@HPAVAbstractClass@@@@AAE_NH@Z | kept |
| m85/wdtsel.cpp | `??0?$VectorClass@PAVMSAnim@@@@QAE@HPBQAVMSAnim@@@Z` | 80 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??0?$VectorClass@PAVMSAnim@@@@QAE@HPBQAV to 0x725030 = claim ??0?$VectorClass@PAVMSAnim@@@@QAE@IPBQAVMSAnim@@@Z | kept |
| m85/wdtsel.cpp | `??B?$VectorCursor@PAVMSAnim@@V?$DynamicVectorClass@PAVMSAnim@@@@@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/wdtsel.cpp | `??B?$VectorCursor@PAVMSSfxEntry@@V?$DynamicVectorClass@PAVMSSfxEntry@@@@@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/wdtsel.cpp | `??B?$VectorCursor@V?$rc_ptr@VTerritory@WorldDominationTour@@@@V?$DynamicVectorClass@V?$rc_ptr@VTerritory@WorldDomination` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| ra2/LINK.CPP | `??_GLinkClass@@UAEPAXI@Z` | 112 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 112 != claimed 32 (claimed copy in o00177.obj) | kept |
| m85/combuf.cpp | `?Add_Delay@CommBufferClass@@QAEXI@Z` | 112 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/techno.cpp | `?Advance_Waypoint_Path@TechnoClass@@UAEXXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/techno.cpp | `?Draw_Action_Line@TechnoClass@@UBEX_NH@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/techno.cpp | `?Get_Z_Gradient@TechnoClass@@UBE?AW4ZGradientType@@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/techno.cpp | `?Is_Allowed_To_Leave_Map@TechnoClass@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/techno.cpp | `?Is_In_Same_Zone_As@TechnoClass@@UBE_NPBVObjectClass@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/techno.cpp | `?Is_In_Team@TechnoClass@@UBE_NXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/bench.cpp | `?Step@Benchmark@@QAEIXZ` | 64 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/bench.cpp | `?Value@Benchmark@@QBEIXZ` | 32 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/pkstraw.cpp | `?Encrypted_Key_Length@PKStraw@@ABEHXZ` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| m85/pkstraw.cpp | `?Plain_Key_Length@PKStraw@@ABEHXZ` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/coopcamp.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/coopcamp.cpp | `??_GGenericList@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/coopcamp.cpp | `??_GGenericNode@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 80 (claimed copy in o00042.obj) | kept |
| m85/super.cpp | `?Detach@SuperClass@@UAEXPBVAbstractClass@@_N@Z` | 48 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/super.cpp | `?Fetch_Object_Size@SuperClass@@UBEHXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/super.cpp | `?Fetch_RTTI@SuperClass@@UBE?AW4RTTIType@@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/xpipe.cpp | `??_GFilePipe@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00102.obj) | kept |
| m85/xstraw.cpp | `??_GFileStraw@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00102.obj) | kept |
| ra2/PIPE.CPP | `??_GPipe@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00029.obj) | kept |
| ra2/SHAPEBTN.CPP | `??_GShapeButtonClass@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00147.obj) | kept |
| ra2/SLIDER.CPP | `??_GSliderClass@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00235.obj) | kept |
| m85/straw.cpp | `??_GStraw@@UAEPAXI@Z` | 80 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 80 != claimed 32 (claimed copy in o00029.obj) | kept |
| m85/mplayer.cpp | `?Surrender_Dialog@@YIHPBG@Z` | 80 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/unnamed/BitText.cpp | `?Free_Font@BitText@@QAEXXZ` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/unnamed/BitText.cpp | `??_GBitText@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 80 (claimed copy in o00079.obj) | kept |
| m85/goptions.cpp | `??B?$CDTimerClass@VSystemTimerClass@@@@QBEHXZ` | 64 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??B?$CDTimerClass@VSystemTimerClass@@@@Q to 0x4dd890 = claim ?Value@?$CDTimerClass@VSystemTimerClass@@@@QBEHXZ | kept |
| m85/fly.cpp | `??8?$_com_ptr_t@V?$_com_IIID@UIFlyControl@@$1?_GUID_820f501c_4f39_11d2_9b70_00104b972fe8@@3U__s_GUID@@A@@@@QAE_NH@Z` | 48 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??8?$_com_ptr_t@V?$_com_IIID@UIFlyContro to 0x4bf800 = claim ??8?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_0000_c00; retail-named: 0 | kept |
| m85/fly.cpp | `?_Release@?$_com_ptr_t@V?$_com_IIID@UIFlyControl@@$1?_GUID_820f501c_4f39_11d2_9b70_00104b972fe8@@3U__s_GUID@@A@@@@AAEXXZ` | 16 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?_Release@?$_com_ptr_t@V?$_com_IIID@UIFl to 0x4bf830 = claim ?_Release@?$_com_ptr_t@V?$_com_IIID@UILocomotion@@$1?_GUID_070f3290_98; retail-named: 0 | kept |
| m85/wdtmap.cpp | `??4?$VectorCursor@V?$TRect@H@@V?$VectorClass@V?$TRect@H@@@@@@QAEAAV0@ABV0@@Z` | 32 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??4?$VectorCursor@V?$TRect@H@@V?$VectorC to 0x71fb10 = claim ??4?$VectorCursor@V?$rc_ptr@VGameOption@WorldDominationTour@@@@V?$Dyna | kept |
| m85/wdtmap.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/waypoint.cpp | `??_EWaypointClass@@QAEPAXI@Z` | 64 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 64 != claimed 112 (claimed copy in o00020.obj) | kept |
| m85/edit.cpp | `??_GEditClass@@UAEPAXI@Z` | 64 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 64 != claimed 32 (claimed copy in o00147.obj) | kept |
| m85/wdtterr.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/wdtterr.cpp | `??_GTerritory@WorldDominationTour@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 64 (claimed copy in o00453.obj) | kept |
| m85/link.cpp | `??0LinkClass@@QAE@ABV0@@Z` | 48 | no_retail_address | UNREACHED | plain_unreached |  | removed |
| ra2/WDTGameOptions.cpp | `??_GGameOption@WorldDominationTour@@UAEPAXI@Z` | 48 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 48 != claimed 32 (claimed copy in o00444.obj) | kept |
| m85/loco.cpp | `??_GLocomotionClass@@UAEPAXI@Z` | 48 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 48 != claimed 32 (claimed copy in o00172.obj) | kept |
| m85/tactical.cpp | `??ZPoint2D@@QAEABV0@ABV0@@Z` | 32 | retail_named_unclaimed | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ??ZPoint2D@@QAEABV0@ABV0@@Z to 0x6a1ea0 = claim ??Z?$TPoint3D@H@@QAEABV?$TPoint2D@H@@ABV1@@Z; retail-named: 0x6a1ea0 | kept |
| m85/coopcamp.cpp | `?Hex_Digit@@YIDH@Z` | 32 | static_name_of_other_claim | REACHED_FROM_CLAIM (call) | pickfix_copy | static copy of a claimed name (no plan.pickfix row) | kept |
| m85/mpfreeforall.cpp | `?vt_entry_44@MultiplayerGameMode@@UAE_NHV?$DynamicVectorClass@H@@@Z` | 32 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/grphmenu.cpp | `??E?$VectorCursor@PAVGraphicMenuItem@@V?$DynamicVectorClass@PAVGraphicMenuItem@@@@@@UAEAAV0@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/grphmenu.cpp | `??F?$VectorCursor@PAVGraphicMenuItem@@V?$DynamicVectorClass@PAVGraphicMenuItem@@@@@@UAEAAV0@XZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/msengine.cpp | `?Do_Custom_Draw@MSEngine@@UAEXPAVSurface@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| m85/msengine.cpp | `?GetItem@?$VectorClass@PAVMSAnim@@@@UBEPAVMSAnim@@H@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| ra2/Restate.cpp | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| ra2/SendFile.CPP | `??_G?$List@PAUINISection@INIClass@@@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 192 (claimed copy in o00042.obj) | kept |
| m85/taskforc.cpp | `??_GAbstractClass@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 64 (claimed copy in o00050.obj) | kept |
| m85/sidebar.cpp | `??_GRadarClass@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: size 32 != claimed 240 (claimed copy in o00278.obj) | kept |
| m85/wdtcampaign.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/wdthistory.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| ra2/WDTProps.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| ra2/unnamed/TU_7250F0.cpp | `??_GReferenceCounted@@UAEPAXI@Z` | 32 | static_name_of_other_claim | UNREACHED | pickfix_copy | pickfix: same size, 30 bytes differ (claimed copy in o00338.obj) | kept |
| m85/bitfont.cpp | `?Missing_Char@BitFont@@QAEPAXPAG@Z` | 32 | no_retail_address | UNREACHED | plain_unreached |  | kept |
| m85/mschoice.cpp | `?GetItem@?$VectorClass@PAVMSSfxEntry@@@@UBEPAVMSSfxEntry@@H@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | template_member |  | kept |
| m85/aitrig.cpp | `?Init_Theater@AbstractTypeClass@@UAEXW4TheaterType@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (vtable) | virtual_slot |  | kept |
| ra2/UICmnds.cpp | `?Is_Techno@@YI_NPBVObjectClass@@@Z` | 16 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?Is_Techno@@YI_NPBVObjectClass@@@Z to 0x6ed710 = claim ?Is_Techno@AbstractClass@@QBE_NXZ | kept |
| m85/unit.cpp | `?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIPiggyback@@$1?_GUID_92fea800_a184_11d1_b70a_00a024ddafd1@@3U__s_GUID@@A@@@@AAEXXZ` | 16 | no_retail_address | REACHED_FROM_CLAIM (call) | twin_of_claim | claims bind ?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIPig to 0x632430 = claim ?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIStream@@$1?_GUID_0000000c_0000_00 | kept |
| m85/astar.cpp | `_$E153` | 16 | static_name_of_other_claim | REACHED_FROM_CLAIM (address) | local_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/scroll.cpp | `_$E162` | 16 | static_name_of_other_claim | REACHED_FROM_CLAIM (address) | local_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/mainloop.cpp | `_$E177` | 16 | static_name_of_other_claim | REACHED_FROM_CLAIM (address) | local_initialiser | module-local initialiser whose name is claimed in another object | kept |
| m85/progress.cpp | `?Get_Current_Progress@ProgressScreenClass@@QBENH@Z` | 16 | no_retail_address | UNREACHED | plain_unreached |  | kept |

## The 17 retail_named_unclaimed bodies: why a retail-named body is unclaimed

| body | retail name address | why unclaimed | dead2 |
|---|---|---|---|
| ra2 WDTTerr `Territory::Territory` (Wstring form) | 0x7257a0 | merge leftover: claim moved to m85 wdtterr.cpp (`??0Territory@...ABVWstring@@11@Z` HABV form) | removed |
| ra2 WDTTerr `Territory::Show_Highlight` | 0x725ce0 | merge1 old name; claim Set_Highlight (m85 wdtterr.cpp) | removed |
| ra2 WDTTerr `Territory::Take_Pending` | 0x725d60 | merge1 old name; claim Remove_Target_Anim (m85 wdtterr.cpp) | removed |
| ra2 WDTTerr `Territory::Set_State` | 0x725b70 | old name; claim Set_Owner_State (m85 wdtterr.cpp); called by kept WDTSel bodies | kept (LNK2001 without it) |
| ra2 WDTTerr `Territory::Set_Pending` | 0x725d50 | merge1 old name; claim Set_Target_Anim; called by kept WDTSel bodies | kept (LNK2001 without it) |
| m85 netdlg `Compute_Name_CRC(wchar_t const *)` | 0x5b6c30 | twin of claim `Compute_Name_CRC(wchar_t *)` (unsigned long) in ra2 NetDlg.CPP; m85 netdlg.cpp is a claimless linked TU | removed |
| ra2 WDTSel `Selection::Play_Sound` | 0x724a50 | merge1 old name of claim Play_SFX (m85 wdtsel.cpp); claimed Enter_Map / Leave_Map call it | kept (removal = not_matched x2) |
| ra2 WDTSel `Selection::Show_State` | 0x723340 | genuine 1.001 function, 12-byte near miss (DEFERRED_TO_END: scratch-register pick + commutative add) | kept |
| ra2 TU_410A40 `ABufferClass::ABufferClass(TRect<int>)` | 0x410a60 | merge1 old name; claim `ABuffer::ABuffer` in m85 abuffer.cpp; no referrer | kept (not attempted in time; same pattern, next batch) |
| m85 ini `IndexClass<int,INIEntry*>::Add_Index`, `::IndexClass()`, `IndexClass<int,INISection*>::Increase_Table_Size` | 0x510150 / 0x510130 / 0x510620 | claimed callers bind them to the CommandClass / INISection instance claims (icf_fold name pairs) | kept (PROPOSALS 2) |
| m85 wonline `ArrayList<Wstring>::shrinkVector` | 0x753bc0 | claimed as `ArrayList<int>::shrinkVector`; wonline claims call it (icf_fold) | kept |
| m85 fly `_com_ptr_t<IFlyControl>::operator==(int)`, `::_Release` | 0x4bf800 / 0x4bf830 | claimed under the IStream / ILocomotion instance names (icf_fold) | kept |
| m85 savever `_com_ptr_t<IStream>::operator->` | 0x652310 | claimed as `operator IStream*` (same body) | kept |
| m85 tactical `Point2D::operator+=` | 0x6a1ea0 | claimed as `TPoint3D<int>::operator+=(TPoint2D<int> const &)` (same body, 8 claimed callers) | kept |

## Main kept groups (why they stay)

- **explicit_template (368 rows, 30.4 KB)**: BLIT_INSTANCES (185), WDTSel (rc_ptr / VectorCursor), movies (51), savever (43),
  blight (20), missile (11), wdtconflict (10), xsurface, TU_75F270. Every instantiation line holds claimed members; VC6 cannot
  instantiate a single member (dead1 LESSONS 2-3). Route: dissolve the aggregator (dead1 PROPOSALS 5).
- **virtual_slot (40 left, 2.3 KB)**: m85 abstract.cpp (10, reached from 71 vtables), mpcoop / multiplayer (12), display (9),
  techno (6), super (3), xsurface (2), TU_75F270 Draw_Dashed_Line (vtable of BSurface/XSurface), aitrig, msengine. The retail
  vtables point at bodies claimed under 1.001 names (AbstractClass: rtti_catalog 0x785dd8); our m85 headers keep TibSun names,
  so the linked slots run these twins. Header rename batch (PROPOSALS 1). textbtn's 2 virtuals went with its constructor.
- **twin_of_claim (21, 1.7 KB)**: second copies of retail bodies claimed under another template argument / name; claimed
  callers reach them. Link-step folding (PROPOSALS 2).
- **pickfix_copy (70, 5.5 KB)**: link-step localised COMDAT copies (PROPOSALS 3); `??_GReferenceCounted` of WDTTerr.cpp left
  the link with the removed Territory constructor (83 rows after).
- **plain_unreached kept (14)**: wonline (count-type, end phase), ownrdraw Get_Control_Tip_Text (held for List_Proc), uicmnds
  Select_All_Combatants / Group_Is_Selection / Is_Owned_Active and BitFont::Missing_Char, netshare Set_Slot_Country (dead1:
  claims inline them / sole emitter of a claimed COMDAT), m85 netdlg2 Options_Dialog_Proc (656 B, not attempted in time),
  progress Get_Current_Progress(int) (inlined use), WDTSel Enter_Back / Leave_Back / Select_At / Show_Description
  (inline-budget count-type: REMATCH_ADD), LinkExtras ??1GenericList / ??1GenericNode (called by pickfix copies).
- **crt_initialiser / local_initialiser (15)**: ownrdraw `_$E` (held); astar `_$E153`, mainloop `_$E177`, scroll `_$E162`
  are referenced by their claims (static-local init helpers whose names are claimed in another object).
