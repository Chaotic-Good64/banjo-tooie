#include "common.h"

// Hand-written assembly: these functions keep $f20-$f30 in t registers, and mlMtx_transformVec3sArray changes the FPU mode bit
// of the status register. They have no C source.

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEFCA0/mlMtx_rotateNormals.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEFCA0/ml_vec3f_dotArrayInPlace.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEFCA0/ml_normals_unpackAndDot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEFCA0/mlMtx_transformVec3sArray.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEFCA0/mlMtx_toFixedArray.s")
