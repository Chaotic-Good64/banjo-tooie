#ifndef __CORE2_1EBAA10_H__
#define __CORE2_1EBAA10_H__

#include <ultra64.h>
#include "common.h"
#include "memory.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EBAA10.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECD170.h"


void camShake_addVerticalOffset(f32 dst[3], f32 src[3], f32 dy);
void camShake_addDepthOffset(f32 dst[3], f32 src[3], f32 dz);
void camShake_addLateralOffset(f32 dst[3], f32 src[3], f32 dx);
void camShake_applyOffset(s32 arg0, f32 position[3], f32 rotation[3], f32 delta);
f32 camShake_getCurrentStrength(s32 arg0);
s32 func_800E1354(s32 arg0);
void camShake_setDefaults(s32 arg0);
void camShake_setStrength(s32 arg0, f32 arg1);
void camShake_rampStrength(s32 arg0, f32 arg1, f32 arg2);
void camShake_setDecay(s32 arg0, f32 arg1);
void camShake_setMinFalloff(s32 arg0, f32 arg1);
void camShake_setFalloffRange(s32 arg0, f32 arg1, f32 arg2);
void camShake_setPosition(s32, f32*);
void camShake_setCurve(s32, void*, s32);
s32 camShake_new(s32);
s32 camShake_play(s32, f32, f32);
s32 func_800E1610(s32, f32, f32, f32*);
s32 camShake_playCurve(s32 arg0, f32 arg1, f32 arg2, f32* arg3, void* arg4, s16 arg5);
void camShake_stop(s32 arg0);
void camShake_stopAll(void);
void camShake_resetAll(void);
// camShake_update
// camShake_applyToCamera

#endif
