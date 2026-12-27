#ifndef __CORE2_1EA3AA0_H__
#define __CORE2_1EA3AA0_H__

#include <ultra64.h>
#include "core1/mlmtx.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core1/mlmtx.h"
#include "core2/1EB2C90.h"
#include "core2/1EC8070.h"

typedef struct {
    f32 unk0[3];
    u8 padC[0x10];
    f32 unk1C;
    u8 pad20[0xA4 - 0x20];
    MtxF unkA4;
    f32 unkE4;
    u8 padE8[0xF4 - 0xE8];
    f32 unkF4;
    u8 padF8[0x164 - 0xF8];
    f32 unk164;
} unkStruct800CA334;

// camera_setYawBasis
// camera_setPitchYawBasis
// camera_updateRotationBasis
void camera_copy(void*, void*);
s32 camera_newView(void);
void camera_freeView(void*);
void* camera_defragView(void*);
// camera_moveForward
void camera_moveTowardPoint(f32*, f32*, f32);
// camera_init
// camera_setAspectRatio
#ifndef MERGE_OWN_func_800CA558
void camera_setFieldOfView(unkStruct800CA334*, f32);
#endif
void ml_vec3f_copy_dupe(f32*, f32*);
void ml_vec3i_to_vec3f_dupe(f32*, s32*);
// camera_setPosition
#ifndef MERGE_OWN_func_800CA628
void camera_setTransform(f32*, s32*, s32*);
#endif
// camera_setRotationVector
// camera_setRotation
#ifndef MERGE_OWN_func_800CA6C0
void camera_setClipPlanes(s32, f32, f32);
#endif
// func_800CA6D4
f32 camera_getProjectionScale(f32*);
// camera_setProjectionScale
// camera_getAspectRatio
// camera_getPointDepth
void camera_getRotation(f32*, f32*);
// func_800CA768
// camera_getFieldOfView
// camera_getFieldOfViewScale
// camera_getModelViewMatrix
MtxF* camera_getProjectionMatrix(s32);
// camera_getNearClip
// camera_getProjectionSettings
void ml_vec3f_copy_reversed(f32[3], f32[3]);
void camera_roundPosition(f32[3], s32[3]);
// camera_getTransform
// camera_getPositionAndRotation
// camera_getRoundedPosition
void camera_getTargetRotation(f32 *, s32 *);
// camera_getPitchYawRoll
f32 camera_getYaw(s32 arg0);
// camera_isBoxVisible
// func_800CAB70
// camera_isSphereVisible
// camera_isPointVisible
// camera_isPointInsideNearPlane
f32 camera_getYawWithOffset(f32 [3], f32);
#ifndef MERGE_OWN_func_800CB124
u16 camera_makeProjectionMatrix(s32, MtxF*);
#endif

#endif // __CORE2_1EA3AA0_H__
