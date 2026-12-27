#ifndef __CORE2_1ECBB80_H__
#define __CORE2_1ECBB80_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1ECB9F0.h"

f32 dbshift_cross2D(f32*, f32*);
void chwaterfallfx_setSinCos(f32*, f32);
void func_800F22EC(f32*);
f32 chwaterfallfx_getApproxVectorLength(f32*);
void vector_subtract2D(f32*, f32*, f32*);
void chwaterfallfx_getPerpendicular(f32*, f32*);

#endif
