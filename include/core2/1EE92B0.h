#ifndef __CORE2_1EE92B0_H__
#define __CORE2_1EE92B0_H__

#include "common.h"
#include "ba/playerstate.h"
#include "nc/pod.h"

void camera_setMode(s32, s32);
s32 camera_getMode(s32);
void camera_drawSelectedFloorEffect(GraphicsBuffers*, s32);
void camera_free(s32);
void camera_update(s32);
#ifndef MERGE_OWN_func_8010FD38
void func_8010FD38(s32, f32);
#endif
#ifndef MERGE_OWN_func_8010FD60
void camera_setClipOverride(s32, s32);
#endif
void func_8010FD88(s32);
void camera_setEnabled(s32, s32, s32);
#ifndef MERGE_OWN_func_8010FE14
void camera_setPositionRotation(s32, f32*, f32*);
#endif
void camera_placeAtStartPosition(s32, s32);
void camera_getPositionRotation(s32, s32, s32);
PlayerState* camera_getPlayerCamera(s32);
void* camera_getPod(s32);
void camera_copyState(s32, s32);
void camera_updateClipPlanes(s32);
void bacamera_update(PlayerState*);

#endif
