#ifndef __PL_CAMERA_H__
#define __PL_CAMERA_H__

#include "common.h"

void _plcamera_resetToCurrentView(s32);
void _plcamera_resetBehindCharacter(s32);
s32 _plcamera_setTargetParams(u32, f32[3], f32);
s32 _plcamera_getCameraState(u32);
void _plcamera_entrypoint_12(s32, f32*, f32*);
void _plcamera_setPendingYaw(s32, f32);
s32 _plcamera_getPositionRotation(s32, f32*, f32*);

#endif
