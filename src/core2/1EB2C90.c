#include "core2/1EB2C90.h"

// Hand-written assembly: the callers take the cosine from $f0 and the sine from $f2 after one ml_cosf call, and the
// second function keeps $f20-$f24 in t registers. They have no C source.

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/ml_quat_fromEulerYXZ.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/ml_quat_multiply.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/ml_quat_fromEulerZYX.s")
