# Measured trials

| Candidate | Equal absolute bytes | Linked exact | Observation |
|---|---:|---:|---|
| Previous accepted step 4 | 571,651 | 17,743 | Reported reference at 67b8964e… |
| P local build | 572,769 | 17,743 | Remote measurement daec8be8… |
| Strict default, checkout A | 570,525 | 17,743 | 17,891 object claims, zero conflicts |
| Strict default, second checkout with LF | 570,832 | 17,743 | Different hash before normalization |
| BitText single-TU cached screen on A objects | 570,425 | 17,743 | All 17,891 claims pass. One fewer pickfix entry. |
| BitText without folding | 330,223 | 17,743 | Loss of 240,202 bytes relative to the BitText screen |

Removing cellfix gives 140 duplicate definitions. Removing pickfix gives 4. Removing labels gives 4 unresolved symbols. Folding processed nine groups and retired ten definitions in the BitText screen. The 60 pickfix plan entries represent a different quantity from the four link failures.

The first BitText link exposed a missing initializer under its old name _$E3. Inspection of the new raw object identified _$E19 at the same retail claim. Updating the key restored the missing exact match.

## Final normalized state and rejected trials

| Trial | Outcome |
|---|---|
| Final state, two empty-cache compiles | 572,163 equal, 17,743 linked exact, full 17,891 and zero conflicts in both |
| Remove cellfix | 140 duplicate definitions, LNK2005 |
| Remove pickfix | 4 duplicate definitions, LNK2005 |
| Remove labels | 4 unresolved symbols, LNK2001 |
| Remove fold | 332,422 equal, loss of 239,741, linked exact stays 17,743 |
| Join WDTSel | Full checker 17,890, linked exact 17,742. Rejected. |
| Swap ionblast.cpp / audfile.cpp | 16 more predicted correct initializer ordinals, 572,133 equal, loss of 30 |
| Swap light.cpp / lightcalc.cpp | 15 more predicted correct initializer ordinals, 572,158 equal, loss of 5 |

The CRT screen considered 3,582 initializer positions. Both trials preserved the linked classes. Both checkouts rebuilt to the accepted digest after the experiments. The accepted fold plan still covers nine groups and retires ten definitions. WDTSel lowered the fold count to four groups, but the missing scalar destructor at RVA 0x31c880 ruled out acceptance.
