# Findings

An individually exact cleanup can change another function when combined. Removing the extra ICA lookup key after accepting the direct typing-sound assignment reduced Init_Control_Animation from 1,024 to 992 object bytes and also changed Control_Proc and Trackbar_Proc. The delivered source retains the key.

Moving just the 26 definitions changed two Control_Proc instruction bytes and two import bindings. Moving data and removing the obsolete Session_Busy declaration and redundant drawer cast together retained every function. Data ownership belongs inside the final integration gate.

In WM_PAINT the community declaration at the point of use reproduced the object and removed the redundant initial assignment. This is stronger evidence for that spelling than equality of the local painted result alone.
