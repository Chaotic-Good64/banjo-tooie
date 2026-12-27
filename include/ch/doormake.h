#ifndef __CH_DOOR_MAKE_H__
#define __CH_DOOR_MAKE_H__

#include "common.h"

void _chdoormake_openAlongYaw(void*, f32, u32, s32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor*, s32, s32);

#endif
