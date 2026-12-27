#ifndef __CORE2_1ECBCC0_H__
#define __CORE2_1ECBCC0_H__

#include "common.h"
#include "core1/mlmtx.h"

void ml_transformPoint(MtxF*, f32*, f32*);
void ml_vec3i_copy_dupe(s32[3], s32[3]);
void ml_vec4i_copy(s32[4], s32[4]);
void ml_vec3u8_toVec3i(s32*, u8*);
void ml_vec3i_set(s32*, s32, s32, s32);
void ml_vec4u8_set(u8*, s32, s32, s32, s32);
s32 ml_lerpColor(u32*, s32*, s32*, f32);
int ml_vec4i_isEqual(s32[4], s32[4]);
#endif
