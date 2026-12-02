# Lessons learned

A Boolean expression cast to unsigned char and an explicit assignment of 0 or 1 to an unsigned-char local are semantically interchangeable for these unsigned one-bit fields. VC6 8168 selected different operand widths. With the destination assigned in both arms, SHAD emitted mov edx,[Special] and and dl,1. FLAG emitted mov edx,[Special], shr dl,4 and and dl,1. Each change corrected a single opcode independently before combination.

For width residues, inspect the load, shift and mask separately. Narrowing the declaration corrected one instruction while changing the preceding instruction. Keep the member definitions and packet overload fixed when testing expression shape.
