# Round 12 verification

Every change starts from b3d91113ca928b35ecaa6cd8f995ccb0ed24f1f5. The comparison build is the independently reproduced round-11 state1. The source and outputs for each trial have their own directory. The cache for screening is copied from the verified floor. The canonical build hashes source dependencies. The final reproducibility check uses two fresh object directories and the unmodified linker pipeline. Loader preflight checks the actual private CL.EXE with its adjacent matching MSPDB60.DLL and a new i386 object.

The raw matcher checks the COFF inputs identified by the build receipt. The linked matcher checks each RVA against its original classification. The placement measurements count identical bytes at identical file offsets and exact starts in each section. The pre-link audit compares individual cellfix, pickfix, label, fold and alias operations against the floor. A byte-count increase alone cannot qualify a state. All measurements are static.
