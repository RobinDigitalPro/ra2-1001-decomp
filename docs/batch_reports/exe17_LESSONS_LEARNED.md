# Lessons from structural phase 2

## netshare

Putting Set_Player_Has_Scenario after Net2DecodeGameopt in one TU still enlarged the caller from 5600 to 5936 bytes. Keeping its implementation in the companion TU restores the REL32 at +0x69f to RVA 0x1bea40. Six other functions can move.

Full-image trial cand1 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## mpcoop

Moving AssignTeamsAtStart preserved 100 local claims and 831 relocations. Moving the constructor too removed 14 claimed emissions. The wider Fill_List_Box transfer altered the body from 944 to 960 bytes.

Full-image trial cand2 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## wdtsel

Two functions moved and all 69 local claims survived. Five string COMDATs totalling 80 bytes changed supplier. Their global placement is a separate link-time effect.

Full-image trial cand3 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## beacon

Restored inline geometry expressions give Draw_On_Radar its 608-byte body and expected Map references; 41/41 local claims survived.

Full-image trial state1 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +26 at-retail starts.

## netdlg2

Two function definitions moved, preserving all 45 local bodies and relocation semantics.

Full-image trial cand4 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## uicmnds

Nine definitions moved. All 85 local claims survived. Existing declarations were sufficient.

Full-image trial cand5 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## bitfont

Moving Load_Data alone preserves consumer headers and 31 local claims. Adding the shared Set_Background declaration in the wider experiment changed USER32 import operands in Control_Proc.

Full-image trial cand6 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## abstract

The donor owns thirteen initializer claims with same-named local variables in a second group. Both sets and ordinary/deleting destructors exist after the merge (58/58 locally). Use section identity alongside symbol spelling.

Full-image trial cand7 measured 17891 exact raw claims, 31 conflicts, 17743 exact linked claims and a change of -511 at-retail starts.

## abstype

The donor emitted one unclaimed vector constructor. Removing it kept the ordinary destructor and all 21 claimed local bodies.

Full-image trial cand8 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +0 at-retail starts.

## event

Moving seven consecutive bodies without changing the shared header preserves 31 local claims. A wider animation-constructor declaration reproduced the four changed bytes in Split_Region.

Full-image trial state2 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +3 at-retail starts.

## coopcamp

Keeping the three campaign helpers in the measured form preserves the Clear/Load/Save sizes and relocations. Check actual captured references before treating a change of reported canonical provider as an object rewrite.

Full-image trial state3 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +13 at-retail starts.

## dropship

A narrower declaration-only move keeps data-public order in all 30 surviving publics. In the broader build the first order change occurs in building.cpp, where two RTTI type descriptors exchange positions.

Full-image trial state4 measured 17891 exact raw claims, 0 conflicts, 17743 exact linked claims and a change of +3 at-retail starts.
