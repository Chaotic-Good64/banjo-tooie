#ifndef __CORE2_1ECB0F0_H__
#define __CORE2_1ECB0F0_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"

f32 ml_getPitchBetween(f32*, f32*);
void ml_getAnglesBetween(f32*, f32*, f32*);
void ml_getPitchYawFromVector(f32*, f32*);
s32 ml_getSlopeRotation(f32*, f32*, f32, f32);
f32 ml_vec3f_getSineBetween(f32[3], f32[3]);
f32 ml_getSignedYawSine(f32*, f32*);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_getYawBetween(f32[3], f32[3]);
s32 ml_getYawBetweenIfDistinct(f32[3], f32[3], f32 *target_yaw);
s32 ml_getYawFromVector(f32[3], f32 *);
f32 ml_getYawErrorToPosition(f32*, f32*, f32);
f32 ml_stepAngleTowards(f32, f32, f32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
s32 ml_isAngleWithin(f32, f32, f32);
#endif // __CORE2_1ECB0F0_H__
