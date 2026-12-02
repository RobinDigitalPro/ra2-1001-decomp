# RA2 1.001 List_Proc reproduction

Use result/ListProc_best.cpp as the complete m85/src/ownrdraw.cpp translation unit. In a private build tree, copy m85/include to include and overlay the two supplied files from result/headers/src/include. These are the lp9 header state used for the recorded build. Keep the translation unit in its separate source directory as shown. Use the supplied source bytes as-is.

## VC6 compile command

Recorded working directory is D:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\build_d7aqv6ic. Substitute the equivalent isolated paths on your machine. The command below uses Windows cmd.exe quoting.

```bat
"D:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\build_d7aqv6ic/bin/CL.EXE" -nologo -c -O2 -Ob2 -Gr -GR -DNDEBUG -Gy -DWIN32 -W0 "-ID:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\source\kit/m85/src" "-ID:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\build_d7aqv6ic/include" "-FoD:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\build_d7aqv6ic/winner.obj" "D:\NetworkShare\AIWorkstation\execution\ra2_recovery\list_proc_xhigh\handler_comparison\w1_insert_width_context\build_d7aqv6ic/winner/ownrdraw.cpp"
```

Use the kit's VC98/BIN copy with COMMON/MSDEV98/BIN/MSPDB60.DLL beside CL.EXE. Prepend that private bin to PATH. Set INCLUDE to VC98/INCLUDE then VC98/ATL/INCLUDE, separated by a semicolon, LIB to VC98/LIB, TEMP and TMP to the private build directory. Clear CL and _CL_. The recorded smoke test emitted an i386 object.

## Linked measurement

The recorded winner replay has 13,955 equal bytes at the same offsets in the original 14,526-byte List_Proc section. The candidate is 14,528 bytes, with 571 mismatches in the overlap and two excess bytes. The measurement applied the station phase3 relocations with zero unresolved references. All 277 other function signatures match the co-built P. The linked candidate SHA-256 is 48e8f1248dda633a1a8d2d3bf6d7595fc708559c4044e1391430d080ab444dab. Target executable SHA-256 is 7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e. This is a byte comparison, with no new gameplay test for this delivery.

The narrow string path counts actual characters in a size_t loop and passes the length to Add_Node. The wide path uses wcslen. This change adds no dummy local, padding, inline assembly or injected bytes.

## SHA-256 verification

```text
3500cce0f350b485e2756b2cc61e2d5ce53eb0ea793f09368f9c4a8c99b54262  ownrdraw.cpp
df448bc6e8cf234e4df7ed179aefc183cac1b0dc65d9abf24bda9b175acc3053  src/include/arraylist.h
c6ed970e587377160e9b054ef94a1d56ea6077793bf7de2368824c7dcbb2e093  src/include/dict.h
d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c  CL.EXE
4095e9e8de5ac4b13dbfe310abb8de711475b1a92c5f94375919947937f3237e  C1XX.DLL
45187b0b6288240f73272a7c61e6329c50048a76e57db3bb87b6f0229e09e27d  C2.DLL
7c90b80d42914562332e28c253415e72a80c6651003d08a9ffdc4ba6e27fc37c  MSPDB60.DLL
```


For ListProc_best_valid.cpp use the identical command and include overlay in a separate scratch tree, substituting this translation unit for winner/ownrdraw.cpp and a distinct object path. The row/height steering label is present in the compiled archived source.
