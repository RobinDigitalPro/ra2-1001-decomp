# Next experiments

1. Rebuild the portable candidate on P with the same private toolchain hashes and record a source/flag/environment receipt, per-object hashes and the linker map. Compare the first differing raw COFF before changing any source. This distinguishes cross-machine behavior from the historical checkout difference.
2. Resolve high-run twins using one shared type declaration at a time. Start with recovered class layouts already used by both modules. Track retail RVAs, deleting destructors and compiler-generated initializers after each merge.
3. Use COFF selection type, provider sequence and observed map ownership to test alternate inline providers. Measure data placements after owner changes and remeasure each prelink workaround on the accepted build.
