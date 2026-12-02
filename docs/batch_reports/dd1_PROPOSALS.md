# Proposals (dd1, 2026-12-02)

1. **GUIDE rule (one line):** "A COUNT ANCHOR that SUPPLIES numbers can only be replaced by a real missing declaration of the same
   cost in the same header (tools missall.py); removing 1.006 reserves only absorbs additions. A member declaration costs 2, or 3
   when its name already exists in the TU; parameter names cost 0; an anonymous one-enumerator enum costs 2 (dd1)."
2. **DEFERRED_TO_END / REMATCH:**
   - Mark the 13 in-scope anchors as reviewed by dd1, with no natural replacement (ANCHORS.md). They stay labelled kind-2 end
     phase.
   - Reclassify "CCINIClass getters x5" from count-type to an inline / lowering difference. The next step is a C2 inline trace
     (which call gets the extra expansion) of 0x902f0, base against variant C3 (result/tools/spec/C3.py).
3. **Keep SuperClass::Deactivate_Firestorm ready.** It is the one real 1.001 declaration missing from super.h. Its addition costs
   +3 in house.cpp, so it can replace the super.h anchor only together with a later -2 in super.h (for example a future proof that
   a SuperClass declaration is 1.006-only). Note it beside the anchor label when super.h is next edited.
4. **Use missall.py when a header next needs numbers.** Any later count ADDITION problem in one of the 19 headers that missall
   lists can first look there for a real member to declare. Examples: power.h Usable_Segments etc. (6), tooltip.h (8),
   bitfont.h (8). This avoids inventing anchors.
5. **Not adopted here:**
   - TibSun-only declarations (Enable / Disable_Sensor_Array, Is_Powered_On, Drop_Pods, ANIMATION_STAGES) as count fillers. They
     have no 1.001 evidence, and choosing a subset to hit 25 or 1 would be count fitting.
   - Renaming m85 Detach_Animation to the claimed Remove_Animation (W67 one name) is count-neutral by the cost model, because both
     names are unique. It is a separate small cleanup outside this brief and should be checked with level2_check.
