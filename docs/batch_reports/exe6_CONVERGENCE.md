# Accepted builds

| Build | Equal file bytes | Virtual text delta | At retail (.text / .rdata / .data / .bss / .rsrc) |
|---|---:|---:|---|
| pin | 579,245 | +157 | 2323 / 383 / 2568 / 0 / 0 |
| state1 | 579,364 | -3 | 2323 / 383 / 2581 / 0 / 0 |
| state2 | 603,847 | -3 | 2690 / 423 / 2591 / 0 / 0 |
| state3 | 605,016 | -3 | 2703 / 423 / 2596 / 0 / 0 |
| state4 | 605,865 | -3 | 2713 / 423 / 2596 / 0 / 0 |
| state5 | 678,911 | -3 | 3182 / 423 / 2596 / 0 / 0 |

All counts use the same function and contribution maps. Each state directory contains its cumulative source changes against the pin and its first divergence in each section.
