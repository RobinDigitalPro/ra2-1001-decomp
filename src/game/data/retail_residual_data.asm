; Retained 1.001 data with no proven source-level owner or direct reference.
; The public labels identify the audited differing runs, including partial scalars.
; The retail layout places only their declared bytes. COFF offsets here are packed.
; Input at transcription: personal GAME.EXE, SHA-256
; 7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e

.386
.model flat
option casemap:none

.data

; level-2 1.001: DATA FALLBACK record 6 0x385abc-0x385abe verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _FRAMES at RVA 0x385ac0.
PUBLIC _RetailResidual6
_RetailResidual6 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 10 0x386f59-0x386f5a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVAlphaShapeClass@@@@6B@ at RVA 0x386f68.
; The 60 x 30 AlphaShape mask ends at RVA 0x386f58, before this run. Bytes 1 through 2 of the aligned DWORD at 0x386f58 (byte 0 is least significant).
PUBLIC _RetailResidual10
_RetailResidual10 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 11 0x386f5c-0x386f5e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVAlphaShapeClass@@@@6B@ at RVA 0x386f68.
; The 60 x 30 AlphaShape mask ends at RVA 0x386f58, before this run.
PUBLIC _RetailResidual11
_RetailResidual11 db 0FEh, 00h, 00h

; level-2 1.001: DATA FALLBACK record 12 0x386f60-0x386f62 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVAlphaShapeClass@@@@6B@ at RVA 0x386f68.
; The 60 x 30 AlphaShape mask ends at RVA 0x386f58, before this run.
PUBLIC _RetailResidual12
_RetailResidual12 db 0FEh, 00h, 00h

; level-2 1.001: DATA FALLBACK record 14 0x387048-0x38704a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x387040.
PUBLIC _RetailResidual14
_RetailResidual14 db 12h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 15 0x38704c-0x38704e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7AnimClass@@6BINoticeSource@@@ at RVA 0x387058.
PUBLIC _RetailResidual15
_RetailResidual15 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 16 0x387050-0x387052 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7AnimClass@@6BINoticeSource@@@ at RVA 0x387058.
PUBLIC _RetailResidual16
_RetailResidual16 db 03h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 26 0x388300-0x388302 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVBulletClass@@@@6B@ at RVA 0x388308.
PUBLIC _RetailResidual26
_RetailResidual26 db 3Ch, 00h, 00h

; level-2 1.001: DATA FALLBACK record 34 0x389860-0x389862 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?MAPPACK5@?M@??Write_INI@DisplayClass@@QAEXAAVCCINIClass@@@Z@4QBDB at RVA 0x38985c.
PUBLIC _RetailResidual34
_RetailResidual34 db 05h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 80 0x38bbc8-0x38bbc8 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x38bbc0.
PUBLIC _RetailResidual80
_RetailResidual80 db 00h

; level-2 1.001: DATA FALLBACK record 81 0x38bbca-0x38bbca verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x38bbc0.
; Byte 2 of the aligned DWORD at 0x38bbc8 (byte 0 is least significant).
PUBLIC _RetailResidual81
_RetailResidual81 db 00h

; level-2 1.001: DATA FALLBACK record 82 0x38bbcc-0x38bbce verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x38bbc0.
PUBLIC _RetailResidual82
_RetailResidual82 db 08h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 83 0x38bbd0-0x38bbd2 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x38bbc0.
PUBLIC _RetailResidual83
_RetailResidual83 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 84 0x38bbd4-0x38bbd6 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7DSurface@@6B@ at RVA 0x38bbe4.
PUBLIC _RetailResidual84
_RetailResidual84 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 85 0x38bbd8-0x38bbda verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7DSurface@@6B@ at RVA 0x38bbe4.
PUBLIC _RetailResidual85
_RetailResidual85 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 86 0x38bbdc-0x38bbde verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7DSurface@@6B@ at RVA 0x38bbe4.
PUBLIC _RetailResidual86
_RetailResidual86 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 95 0x38c228-0x38c228 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVFootClass@@@@6B@ at RVA 0x38c234.
; Near the indexed _simple_mzone table. An indexed read or an alias of this storage remains unproved.
PUBLIC _RetailResidual95
_RetailResidual95 db 0Ah

; level-2 1.001: DATA FALLBACK record 96 0x38c22c-0x38c22c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVFootClass@@@@6B@ at RVA 0x38c234.
; Near the indexed _simple_mzone table. An indexed read or an alias of this storage remains unproved.
PUBLIC _RetailResidual96
_RetailResidual96 db 0Bh

; level-2 1.001: DATA FALLBACK record 99 0x38dcb8-0x38dcba verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _RetainedNavalMinimumWaterCells at RVA 0x38dcbc.
; Separate from the three identified naval constants at RVAs 0x38dcbc through 0x38dcc7.
PUBLIC _RetailResidual99
_RetailResidual99 db 64h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 103 0x38dcc8-0x38dccc verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _RetainedNavalCandidateLimit at RVA 0x38dcc4.
; Separate from the three identified naval constants at RVAs 0x38dcbc through 0x38dcc7.
PUBLIC _RetailResidual103
_RetailResidual103 db 03h, 00h, 00h, 00h, 06h

; level-2 1.001: DATA FALLBACK record 104 0x38dccf-0x38dccf verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?wall_step_facings@?1??AI_Build_Wall@HouseClass@@QAEXXZ@4QBW4FacingType@@B at RVA 0x38dcd0.
; Separate from the three identified naval constants at RVAs 0x38dcbc through 0x38dcc7. Byte 3 of the aligned DWORD at 0x38dccc (byte 0 is least significant).
PUBLIC _RetailResidual104
_RetailResidual104 db 00h

; level-2 1.001: DATA FALLBACK record 112 0x38e50d-0x38e50e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7InfantryClass@@6BINoticeSource@@@ at RVA 0x38e514.
; After the 38 four-byte MasterDoControls rows. An additional row is unproved. Bytes 1 through 2 of the aligned DWORD at 0x38e50c (byte 0 is least significant).
PUBLIC _RetailResidual112
_RetailResidual112 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 123 0x390c00-0x390c02 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_count_maximum@?1??Build_Neighbor_Region_Mask@MapRegionClass@@QAEIABVCell@@AA_NHM@Z@4NB at RVA 0x390bf8.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual123
_RetailResidual123 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 124 0x390c04-0x390c06 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_count_maximum@?1??Build_Neighbor_Region_Mask@MapRegionClass@@QAEIABVCell@@AA_NHM@Z@4NB at RVA 0x390bf8.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual124
_RetailResidual124 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 125 0x390c08-0x390c0a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_count_maximum@?1??Build_Neighbor_Region_Mask@MapRegionClass@@QAEIABVCell@@AA_NHM@Z@4NB at RVA 0x390bf8.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual125
_RetailResidual125 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 126 0x390c0c-0x390c0e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual126
_RetailResidual126 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 127 0x390c10-0x390c12 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual127
_RetailResidual127 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 128 0x390c14-0x390c16 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual128
_RetailResidual128 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 129 0x390c18-0x390c1a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual129
_RetailResidual129 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 130 0x390c1c-0x390c1e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual130
_RetailResidual130 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 132 0x390c24-0x390c26 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual132
_RetailResidual132 db 03h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 133 0x390c28-0x390c28 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual133
_RetailResidual133 db 05h

; level-2 1.001: DATA FALLBACK record 134 0x390c2a-0x390c2a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapStartPointAttemptLimit at RVA 0x390c20.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration. Byte 2 of the aligned DWORD at 0x390c28 (byte 0 is least significant).
PUBLIC _RetailResidual134
_RetailResidual134 db 00h

; level-2 1.001: DATA FALLBACK record 135 0x390c2c-0x390c2e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapLandType1AttemptLimit at RVA 0x390c34.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual135
_RetailResidual135 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 136 0x390c30-0x390c32 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapLandType1AttemptLimit at RVA 0x390c34.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual136
_RetailResidual136 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 140 0x390c70-0x390c72 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_land_chunk@?1??Seed_Land_Type2@MapGeneratorClass@@QAEXXZ@4NB at RVA 0x390c68.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual140
_RetailResidual140 db 0Ah, 00h, 00h

; level-2 1.001: DATA FALLBACK record 141 0x390c74-0x390c76 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?scale@?1??Get_Spread_Score@MapGeneratorClass@@QBENABVCell@@0H@Z@4MB at RVA 0x390c7c.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual141
_RetailResidual141 db 01h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 142 0x390c78-0x390c7a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?scale@?1??Get_Spread_Score@MapGeneratorClass@@QBENABVCell@@0H@Z@4MB at RVA 0x390c7c.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual142
_RetailResidual142 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 143 0x390c88-0x390c88 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_step_weight@?1??Get_Spread_Score@MapGeneratorClass@@QBENABVCell@@0H@Z@4MB at RVA 0x390c84.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual143
_RetailResidual143 db 01h

; level-2 1.001: DATA FALLBACK record 149 0x390cb8-0x390cbf verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapLargeRegionCellThreshold at RVA 0x390cc0.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual149
_RetailResidual149 db 9Ah, 99h, 99h, 99h, 99h, 99h, 0C9h, 3Fh

; level-2 1.001: DATA FALLBACK record 153 0x390ce8-0x390cef verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?rough@?1??Seed_Vegetation@MapGeneratorClass@@QAEXXZ@4NB at RVA 0x390cf0.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual153
_RetailResidual153 db 0Ah, 00h, 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 156 0x390d38-0x390d3a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapRuralSiteAttemptLimit at RVA 0x390d40.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual156
_RetailResidual156 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 157 0x390d3c-0x390d3e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _MapRuralSiteAttemptLimit at RVA 0x390d40.
; In the map-generation scalar region. Equal folded immediates do not identify a source declaration.
PUBLIC _RetailResidual157
_RetailResidual157 db 05h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 168 0x3914a0-0x3914a2 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_07LMLG@Courier?$AA@ at RVA 0x3914a4.
PUBLIC _RetailResidual168
_RetailResidual168 db 20h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 169 0x3914ac-0x3914ae verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ISO_TILE_SIZE at RVA 0x3914b0.
PUBLIC _RetailResidual169
_RetailResidual169 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 182 0x392cd8-0x392cda verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __real@8@3feb8637bd05af6c6800 at RVA 0x392ce0.
PUBLIC _RetailResidual182
_RetailResidual182 db 32h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 183 0x392cdc-0x392cde verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __real@8@3feb8637bd05af6c6800 at RVA 0x392ce0.
PUBLIC _RetailResidual183
_RetailResidual183 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 185 0x392f18-0x392f1a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7ParticleSystemClass@@6BINoticeSource@@@ at RVA 0x392f20.
PUBLIC _RetailResidual185
_RetailResidual185 db 0Ch, 00h, 00h

; level-2 1.001: DATA FALLBACK record 189 0x393638-0x39363a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __real@4@c004f000000000000000 at RVA 0x39363c.
PUBLIC _RetailResidual189
_RetailResidual189 db 05h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 196 0x3943f8-0x3943f8 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x3943f0.
PUBLIC _RetailResidual196
_RetailResidual196 db 00h

; level-2 1.001: DATA FALLBACK record 197 0x3943fc-0x3943ff verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x3943f0.
PUBLIC _RetailResidual197
_RetailResidual197 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 198 0x394404-0x394404 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVPhoneEntryClass@@@@6B@ at RVA 0x39440c.
PUBLIC _RetailResidual198
_RetailResidual198 db 00h

; level-2 1.001: DATA FALLBACK record 203 0x3966ec-0x3966ee verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ISO_TILE_SIZE at RVA 0x3966f0.
PUBLIC _RetailResidual203
_RetailResidual203 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 206 0x397260-0x397262 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_shadow@?1??Cell_Shadow@Tactical@@QAEHABVCell@@_N@Z@4QBDB at RVA 0x397264.
; Precedes the 256-byte Cell_Shadow lookup table at RVA 0x397264.
PUBLIC _RetailResidual206
_RetailResidual206 db 06h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 207 0x397364-0x397366 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@UDirtyAreaStruct@@@@6B@ at RVA 0x39736c.
; Follows the exclusive end of the 256-byte Cell_Shadow lookup table at RVA 0x397364.
PUBLIC _RetailResidual207
_RetailResidual207 db 03h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 213 0x3979d8-0x3979da verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual213
_RetailResidual213 db 07h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 214 0x3979dc-0x3979de verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual214
_RetailResidual214 db 10h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 215 0x3979e0-0x3979e0 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual215
_RetailResidual215 db 0FEh

; level-2 1.001: DATA FALLBACK record 216 0x3979e2-0x3979e4 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual216
_RetailResidual216 db 0FFh, 0FFh, 0FFh

; level-2 1.001: DATA FALLBACK record 217 0x3979e6-0x3979f2 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual217
_RetailResidual217 db 0FFh, 0FFh, 0FDh, 0FFh, 0FFh, 0FFh, 0F2h, 0FFh, 0FFh, 0FFh, 32h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 218 0x3979f4-0x3979f7 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TechnoClass@@6BINoticeSource@@@ at RVA 0x3979fc.
; Within eight unassigned DWORD-sized slots after the 32 BodyShape entries. The vtable locator starts at RVA 0x3979f8.
PUBLIC _RetailResidual218
_RetailResidual218 db 0ECh, 0FFh, 0FFh, 0FFh

; level-2 1.001: DATA FALLBACK record 221 0x39823c-0x39823e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?INI_NAME@TerrainClass@@0QBDB at RVA 0x398238.
; One of two adjacent DWORD-sized slots. Both match a folded damage constant, leaving the original declaration ambiguous.
PUBLIC _RetailResidual221
_RetailResidual221 db 64h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 222 0x398240-0x398242 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7TerrainClass@@6BIRTTITypeInfo@@@ at RVA 0x398248.
; One of two adjacent DWORD-sized slots. Both match a folded damage constant, leaving the original declaration ambiguous.
PUBLIC _RetailResidual222
_RetailResidual222 db 64h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 228 0x398c1c-0x398c1e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _FRAMES at RVA 0x398c20.
PUBLIC _RetailResidual228
_RetailResidual228 db 0Fh, 00h, 00h

; level-2 1.001: DATA FALLBACK record 229 0x398c54-0x398c56 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?INI_NAME@UnitClass@@0QBDB at RVA 0x398c50.
PUBLIC _RetailResidual229
_RetailResidual229 db 10h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 230 0x3995b8-0x3995b8 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __real@8@3ffbccccccccccccd000 at RVA 0x3995b0.
PUBLIC _RetailResidual230
_RetailResidual230 db 05h

; level-2 1.001: DATA FALLBACK record 231 0x3995bc-0x3995bc verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVVeinholeMonsterClass@@@@6B@ at RVA 0x3995c4.
PUBLIC _RetailResidual231
_RetailResidual231 db 04h

; level-2 1.001: DATA FALLBACK record 232 0x3995be-0x3995bf verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7?$DynamicVectorClass@PAVVeinholeMonsterClass@@@@6B@ at RVA 0x3995c4.
; Bytes 2 through 3 of the aligned DWORD at 0x3995bc (byte 0 is least significant).
PUBLIC _RetailResidual232
_RetailResidual232 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 237 0x39a158-0x39a15e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _ONE_RAD at RVA 0x39a150.
PUBLIC _RetailResidual237
_RetailResidual237 db 0C0h, 30h, 0Ch, 03h, 1Ch, 00h, 00h

; level-2 1.001: DATA FALLBACK record 238 0x39a160-0x39a162 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_7WDTTerritory@@6B@ at RVA 0x39a168.
PUBLIC _RetailResidual238
_RetailResidual238 db 2Dh, 00h, 00h

; level-2 1.001: DATA FALLBACK record 269 0x39d2a9-0x39d2ab verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_02JHIA@TZ?$AA@ at RVA 0x39d2ac.
; Bytes 1 through 3 of the aligned DWORD at 0x39d2a8 (byte 0 is least significant).
PUBLIC _RetailResidual269
_RetailResidual269 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 285 0x39d4ec-0x39d4ef verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R2CDFileClass@@8 at RVA 0x39d4f0.
PUBLIC _RetailResidual285
_RetailResidual285 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 286 0x39da0c-0x39da0e verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R4MouseClass@@6BINoticeSink@@@ at RVA 0x39d9f8.
PUBLIC _RetailResidual286
_RetailResidual286 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 291 0x3ab064-0x3ab066 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R4PowerClass@@6B@ at RVA 0x3ab050.
PUBLIC _RetailResidual291
_RetailResidual291 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 347 0x3b829c-0x3b829c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@USubzoneConnectionStruct@@@@@8 at RVA 0x3b82a0.
; Low byte of the aligned four-byte value 1 preceding the _astar RTTI contribution.
PUBLIC _RetailResidual347
_RetailResidual347 db 01h

; level-2 1.001: DATA FALLBACK record 348 0x3b889a-0x3b889a verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_05BKOF@Sleep?$AA@ at RVA 0x3b8894.
; Byte 2 of the aligned DWORD at 0x3b8898 (byte 0 is least significant).
PUBLIC _RetailResidual348
_RetailResidual348 db 00h

; level-2 1.001: DATA FALLBACK record 349 0x3b889c-0x3b889c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PAVMixFileClass@@@@@8 at RVA 0x3b88a0.
PUBLIC _RetailResidual349
_RetailResidual349 db 00h

; level-2 1.001: DATA FALLBACK record 350 0x3b8e63-0x3b8e67 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$List@PAUINISection@INIClass@@@@@8 at RVA 0x3b8e68.
PUBLIC _RetailResidual350
_RetailResidual350 db 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 352 0x3b8f9c-0x3b8f9d verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PAVVoxelAnimClass@@@@@8 at RVA 0x3b8fa0.
PUBLIC _RetailResidual352
_RetailResidual352 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 359 0x3ba08c-0x3ba08f verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_table@?1??Facing_Between@@YI?AW4FacingType@@ABVCell@@0@Z@4PAY02W42@A at RVA 0x3ba090.
PUBLIC _RetailResidual359
_RetailResidual359 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 367 0x3ba5d1-0x3ba5d7 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_facing_bits@?7??Update_Laser_Fence_Connections@BuildingClass@@QAEXH@Z@4PAHA at RVA 0x3ba5d8.
PUBLIC _RetailResidual367
_RetailResidual367 db 00h, 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 369 0x3ba633-0x3ba633 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AVBuildingClass@@@8 at RVA 0x3ba638.
; Byte 3 of the aligned DWORD at 0x3ba630 (byte 0 is least significant).
PUBLIC _RetailResidual369
_RetailResidual369 db 00h

; level-2 1.001: DATA FALLBACK record 406 0x3c63dc-0x3c63df verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$Node@PAUINISection@INIClass@@@@@8 at RVA 0x3c63e0.
PUBLIC _RetailResidual406
_RetailResidual406 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 411 0x3c71a4-0x3c71a7 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AVView1CommandClass@@@8 at RVA 0x3c71a8.
PUBLIC _RetailResidual411
_RetailResidual411 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 424 0x3cb06c-0x3cb06c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PAVCellClass@@@@@8 at RVA 0x3cb070.
PUBLIC _RetailResidual424
_RetailResidual424 db 00h

; level-2 1.001: DATA FALLBACK record 426 0x3cb49a-0x3cb49b verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?RMGCallback@@3P6I_NXZA at RVA 0x3cb49c.
; Bytes 2 through 3 of the aligned DWORD at 0x3cb498 (byte 0 is least significant).
PUBLIC _RetailResidual426
_RetailResidual426 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 429 0x3cb66c-0x3cb66c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __access_max at RVA 0x3cb658.
; Low byte of one of five consecutive DWORDs between __access_max and __urban_max. The owning biome setting remains unknown.
PUBLIC _RetailResidual429
_RetailResidual429 db 64h

; level-2 1.001: DATA FALLBACK record 430 0x3cb670-0x3cb670 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __urban_max at RVA 0x3cb680.
; Low byte of one of five consecutive DWORDs between __access_max and __urban_max. The owning biome setting remains unknown.
PUBLIC _RetailResidual430
_RetailResidual430 db 64h

; level-2 1.001: DATA FALLBACK record 431 0x3cb674-0x3cb674 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __urban_max at RVA 0x3cb680.
; Low byte of one of five consecutive DWORDs between __access_max and __urban_max. The owning biome setting remains unknown.
PUBLIC _RetailResidual431
_RetailResidual431 db 64h

; level-2 1.001: DATA FALLBACK record 432 0x3cb678-0x3cb678 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __urban_max at RVA 0x3cb680.
; Low byte of one of five consecutive DWORDs between __access_max and __urban_max. The owning biome setting remains unknown.
PUBLIC _RetailResidual432
_RetailResidual432 db 64h

; level-2 1.001: DATA FALLBACK record 433 0x3cb67c-0x3cb67c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: __urban_max at RVA 0x3cb680.
; Low byte of one of five consecutive DWORDs between __access_max and __urban_max. The owning biome setting remains unknown.
PUBLIC _RetailResidual433
_RetailResidual433 db 64h

; level-2 1.001: DATA FALLBACK record 438 0x3cb734-0x3cb734 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?_names@?1??Generate_Rural_Buildings@MapGeneratorClass@@QAEXABVCell@@@Z@4PAPBDA at RVA 0x3cb738.
; Low byte of the fifth DWORD after four identified biome limits. The compiled prefix ends here and the historical fifth limit differs between versions.
PUBLIC _RetailResidual438
_RetailResidual438 db 00h

; level-2 1.001: DATA FALLBACK record 512 0x3cc53a-0x3cc53c verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_01PLJA@0?$AA@ at RVA 0x3cc538.
PUBLIC _RetailResidual512
_RetailResidual512 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 518 0x3ce26c-0x3ce26f verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PAUMPlayerScoreType@@@@@8 at RVA 0x3ce270.
PUBLIC _RetailResidual518
_RetailResidual518 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 527 0x3d13ac-0x3d13ac verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$DynamicVectorClass@PBVMultiMission@@@@@8 at RVA 0x3d13b0.
PUBLIC _RetailResidual527
_RetailResidual527 db 00h

; level-2 1.001: DATA FALLBACK record 530 0x3d23ac-0x3d23ae verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?IntroMovie@@3UMovieInfoStruct@@A at RVA 0x3d23b0.
; The eight-byte _addbits table ends here. Its modulo-eight lookup stays inside the table.
PUBLIC _RetailResidual530
_RetailResidual530 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 532 0x3d2e7f-0x3d2e83 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?Dialog_Back_Name@@3PBDB at RVA 0x3d2e84.
; Includes the full DWORD at RVA 0x3d2e80, immediately before the Dialog_Back_Name pointer series.
PUBLIC _RetailResidual532
_RetailResidual532 db 00h, 48h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 534 0x3d2ea9-0x3d2eab verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _?was_in_focus@?1??Control_Proc@OwnerDraw@@YGJPAUHWND__@@IIJ@Z@4_NA at RVA 0x3d2ea8.
; Bytes 1 through 3 of the aligned DWORD at 0x3d2ea8 (byte 0 is least significant).
PUBLIC _RetailResidual534
_RetailResidual534 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 554 0x3d64a9-0x3d64ab verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_07PCHH@Unknown?$AA@ at RVA 0x3d64ac.
; Bytes 1 through 3 of the aligned DWORD at 0x3d64a8 (byte 0 is least significant).
PUBLIC _RetailResidual554
_RetailResidual554 db 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 557 0x3d812b-0x3d812f verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _DEGREES_TO_RADIANS at RVA 0x3d8130.
PUBLIC _RetailResidual557
_RetailResidual557 db 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 567 0x3d8923-0x3d8924 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PBVTerrainTypeClass@@@@@8 at RVA 0x3d8928.
PUBLIC _RetailResidual567
_RetailResidual567 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 576 0x3dcd52-0x3dcd57 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@PAVMultiMission@@@@@8 at RVA 0x3dcd58.
PUBLIC _RetailResidual576
_RetailResidual576 db 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 577 0x3dd409-0x3dd409 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@VWstring@@@@@8 at RVA 0x3dd410.
; Byte 1 of the aligned DWORD at 0x3dd408 (byte 0 is least significant).
PUBLIC _RetailResidual577
_RetailResidual577 db 00h

; level-2 1.001: DATA FALLBACK record 578 0x3dd40c-0x3dd40f verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AV?$VectorClass@VWstring@@@@@8 at RVA 0x3dd410.
PUBLIC _RetailResidual578
_RetailResidual578 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 579 0x3dd5d8-0x3dd5da verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AVSBGadgetClass@SidebarClass@@@8 at RVA 0x3dd5e0.
; Part of an aligned four-byte value after the SideClass type descriptor. Ownership by the descriptor is unproved.
PUBLIC _RetailResidual579
_RetailResidual579 db 02h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 637 0x3e0082-0x3e0083 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?NoAdvancedCommand@@3HB at RVA 0x3e0084.
; Bytes 2 through 3 of the aligned DWORD at 0x3e0080 (byte 0 is least significant).
PUBLIC _RetailResidual637
_RetailResidual637 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 646 0x3e2532-0x3e2537 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?StrOption@@3HA at RVA 0x3e2538.
PUBLIC _RetailResidual646
_RetailResidual646 db 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 680 0x3e6941-0x3e6946 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_04MOFI@?$CFs?$CFd?$AA@ at RVA 0x3e693c.
; Between the WINFIX and WINSTUB contributions. Aligned scalar slots occur at RVAs 0x3e6944 and 0x3e6948.
PUBLIC _RetailResidual680
_RetailResidual680 db 00h, 00h, 00h, 01h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 681 0x3e6948-0x3e694b verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_C@_0CD@PHED@Focus_Loss?$CI?$CJ?3?5_MouseCaptured?5?$DN?5?$CF@ at RVA 0x3e694c.
; Between the WINFIX and WINSTUB contributions. Aligned scalar slots occur at RVAs 0x3e6944 and 0x3e6948.
PUBLIC _RetailResidual681
_RetailResidual681 db 0FFh, 0FFh, 0FFh, 0FFh

; level-2 1.001: DATA FALLBACK record 684 0x3e6bb0-0x3e6bb3 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ?g_WaitDialogDelay@@3HA at RVA 0x3e6bb4.
; A complete DWORD follows LastJoinRow and LastGameRow. There is no matching third named variable.
PUBLIC _RetailResidual684
_RetailResidual684 db 0FFh, 0FFh, 0FFh, 0FFh

; level-2 1.001: DATA FALLBACK record 686 0x3e7d21-0x3e7d27 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AVCreateGameDialogControl@@@8 at RVA 0x3e7d28.
PUBLIC _RetailResidual686
_RetailResidual686 db 00h, 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 687 0x3e89f4-0x3e89f7 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: ??_R0?AUIDownloadEvent@WOL@@@8 at RVA 0x3e89f8.
PUBLIC _RetailResidual687
_RetailResidual687 db 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 690 0x410a16-0x410a1f verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _DeformPointHeight at RVA 0x410a20.
; Between the exclusive end of the 89-word _wCODECStepTab and _DeformPointHeight. Four-byte alignment alone cannot explain this ten-byte gap.
PUBLIC _RetailResidual690
_RetailResidual690 db 00h, 00h, 00h, 00h, 00h, 00h, 00h, 00h, 00h, 00h

; level-2 1.001: DATA FALLBACK record 693 0x414ba4-0x414ba5 verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _VQA_dwDiffTable at RVA 0x414bb0.
; Between the exclusive end of the 640-DWORD LineBuffer and _VQA_dwDiffTable. The historical cause of the 12-byte gap is unresolved.
PUBLIC _RetailResidual693
_RetailResidual693 db 00h, 00h

; level-2 1.001: DATA FALLBACK record 694 0x414ba7-0x414baf verdict UNKNOWN (no direct reference)
; Nearest named neighbour: _VQA_dwDiffTable at RVA 0x414bb0.
; Between the exclusive end of the 640-DWORD LineBuffer and _VQA_dwDiffTable. The historical cause of the 12-byte gap is unresolved.
PUBLIC _RetailResidual694
_RetailResidual694 db 00h, 00h, 00h, 00h, 00h, 00h, 00h, 00h, 00h

END
