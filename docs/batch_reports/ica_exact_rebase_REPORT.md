# RA2 1.001 current-header rebase

The complete translation unit is ownrdraw.cpp. It builds with stock VC6 on commit 73210136ee86dbee12f948f5dba243216a31f22e. Init_Control_Animation reproduces 1,021 reference bytes after applying its 41 relocations. Every one of the 264 other object functions matches current P in both raw bytes and relocation targets. This includes Control_Proc and List_Proc. The two reported conflicting import bindings were reproduced on the supplied round-5 source and both are gone in the final build.

The sole source edit relative to round 5 removes the named count in Control_Proc and reads hwndarray.length() at the guard and final-index calculation. The array is unchanged between the two reads. This removes an earlier reconstruction choice. The original source spelling remains unknown.

METRICS.md enumerates the peers and describes retail coverage. verification.json holds the machine-readable results. compile_command.txt records the exact final build.
