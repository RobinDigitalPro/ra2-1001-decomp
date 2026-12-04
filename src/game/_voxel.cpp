// SPDX-License-Identifier: GPL-3.0-or-later
// New file of the level-2 reconstruction of GAME.EXE 1.001 (not part of upstream mischa85/RedAlert2).
// It defines the global object(s) that the adopted upstream header _voxel.h declares; the included headers are
// derived from Electronic Arts source code, EA's GPL Section 7 terms apply (LICENSE.md).
// level-2 1.001: RECT_NONE initializer 0xf020; three empty initializers 0xf040/0xf050/0xf060 (VoxelShadowLightVector, VoxelLightSource and VoxelCameraMatrix have constructors without code; which of the no-init globals of the header they are is an assumption); VoxelStaticBuffer 0x821de0 (initializer 0xf070, atexit destructor 0xf090)

#include "always.h"
#include "rect.h"
#include "index.h"
#include "_voxel.h"

bool UseVoxelCache;                          // level-2 1.001: .bss 0x821d98 (U group, bucket 282)
float VoxelCameraAngle;                      // level-2 1.001: .bss 0x821d9c (U group, bucket 317)
const float DefaultLightAngle = 0.785375f;   // level-2 1.001: .rdata 0x785cf0 (0x3f490e56)
const float DefaultCameraAngle = 0.959902763f;   // level-2 1.001: .rdata 0x785cf4 (0x3f75bc30)
Vector3 VoxelShadowLightVector;
Vector3 VoxelLightSource;
Matrix3D VoxelCameraMatrix;
StaticBufferClass VoxelStaticBuffer(4000000);
float VoxelLightAngle = 0; // level-2 1.001: .bss 0x821dec, this module by retail data order (end phase, data2)
