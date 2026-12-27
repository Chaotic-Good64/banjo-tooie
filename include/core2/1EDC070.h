#ifndef __CORE2_1EDC070_H__
#define __CORE2_1EDC070_H__

#include "common.h"
#include "core2/1ECB0F0.h"

#ifndef MERGE_OWN_func_80102924
void actor_setIdealYaw(Actor*, f32);
#endif
void actor_turnToIdealYaw(Actor*, f32);
void actor_turnToIdealPitch(Actor*, f32);
void actor_turnToIdealYawWithEase(Actor*, f32, f32, f32);
void func_80102BF8(Actor*, f32, f32, f32);
s32 actor_isNearIdealYaw(Actor*, f32);
#ifndef MERGE_OWN_func_80102D4C
s32 actor_isNearIdealPitch(Actor*, f32);
#endif
f32 func_80102D78(Actor*, f32*);
s32 actor_snapToGround(Actor*);
int actor_isWithinRegion(Actor*, f32*);

#endif
