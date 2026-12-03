# Address convergence

| State | Equal file bytes | .text delta | .text | .rdata | .data | .bss | .rsrc | First misplaced offset, in section order |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| round3 | 572237 | +1629 | 2270 | 3 | 2551 | 0 | 0 | 0x580 / 0x0 / 0x19c / 0x2e4 / 0x0 |
| state1 | 572229 | +1629 | 2270 | 3 | 2568 | 0 | 0 | 0x580 / 0x0 / 0xdc8 / 0x2e4 / 0x0 |
| state2 | 574291 | +285 | 2270 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state3 | 574418 | +285 | 2273 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state4 | 575632 | +285 | 2273 | 63 | 2568 | 0 | 0 | 0x580 / 0x4 / 0xdc8 / 0x2e4 / 0x0 |
| state5 | 575638 | +285 | 2273 | 71 | 2568 | 0 | 0 | 0x580 / 0x28 / 0xdc8 / 0x2e4 / 0x0 |
| state6 | 576048 | +285 | 2273 | 383 | 2568 | 0 | 0 | 0x580 / 0x600 / 0xdc8 / 0x2e4 / 0x0 |
| state7 | 579245 | +157 | 2323 | 383 | 2568 | 0 | 0 | 0x580 / 0x600 / 0xdc8 / 0x2e4 / 0x0 |

state1 — CRT contribution order.

state2 — CRT order, duplicate-dialog removal, 64-byte assembly segment alignment, SDK GUID definitions and import order.

state3 — State 2 plus A* constructor provider and static initialization order.

state4 — Expanded independently sourced SDK definitions with A-star.

state5 — Nine ADVAPI import entries in the original sequence.

state6 — Restore the original IAT order for all fifteen DLLs through the link response.

state7 — Preserve the control-tip helper declaration and definition as inline C++ and omit its unused out-of-line body.
