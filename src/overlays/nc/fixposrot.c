#include "common.h"

typedef struct {
    f32 position[3];
    f32 rotation[3];
    s16 unk18;
} Struct_ncfixposrot;

Struct_ncfixposrot *ncfixposrot_alloc(void) {
    Struct_ncfixposrot *data = heap_alloc(sizeof(Struct_ncfixposrot));

    ml_vec3f_clear(data->position);
    ml_vec3f_clear(data->rotation);
    data->unk18 = 0;
    return data;
}

void ncfixposrot_free(void* arg0) 
{
    heap_free(arg0);
}
f32 ml_normalizeAngle_f(f32);

void ncfixposrot_getAnglesToTarget(Struct_ncfixposrot *data, f32 *target) {
    ml_getAnglesBetween(target, data->position, data->rotation);
    data->rotation[0] = ml_normalizeAngle_f(-data->rotation[0]);
    data->rotation[2] = 0.0f;
}

f32 ml_normalizeAngle_f(f32);

void ncfixposrot_setYaw(u8 *arg0, f32 arg1) {
    *(f32 *)(arg0 + 0x14) = ml_normalizeAngle_f(arg1);
}


void ncfixposrot_entrypoint_4(s32 arg0) {
    ml_vec3f_copy(arg0 + 0xC);
}

void ncfixposrot_copyVector(f32* dst, f32* src)
{
    ml_vec3f_copy(dst,src);
}

s32 camera_setPositionRotation(s32, s32, s32, s32);                    /* extern */

void ncfixposrot_applyCamera(s32 arg0, s32 arg1) {
    camera_setPositionRotation(arg1, arg0, arg0 + 0xC, arg1);
}

s32 _cadbfunc_getPosition(s32);                      /* extern */
s32 _cadbfunc_getRotation(s32);                      /* extern */
s32 cadbmgr_setCurrentNode(s32);                                 /* extern */

void ncfixposrot_setTransformFromNode(s32 arg0, s32 arg1) {
    cadbmgr_setCurrentNode(arg1);
    _cadbfunc_getPosition(arg0);
    _cadbfunc_getRotation(arg0 + 0xC);
}

void ncfixposrot_setTarget(s32 arg0, s32 arg1) {
    camera_setMode(arg0, 3);
    ncfixposrot_setTransformFromNode(camera_getFixPosRot(arg0), arg1);
}


typedef struct {
    u8 pad0[0x18];
    s16 unk18;
} Struct_nc_fixposrot_temp_v0;

void ncfixposrot_clearMode(s32 arg0) {
    Struct_nc_fixposrot_temp_v0 *temp_v0;

    temp_v0 = camera_getFixPosRot();
    if (temp_v0->unk18 != 0) {
        camera_stopLetterbox(0, 0);
        temp_v0->unk18 = 0;
    }
    camera_setMode(arg0, 2);
}


void ncfixposrot_setPositionRotation(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    camera_setMode(arg0, 3);
    temp_v0 = camera_getFixPosRot(arg0);
    ml_vec3f_copy(temp_v0, arg1);
    ml_vec3f_copy(temp_v0 + 0xC, arg2);
}


void ncfixposrot_setPositionTarget(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    camera_setMode(arg0, 3);
    temp_v0 = camera_getFixPosRot(arg0);
    ml_vec3f_copy(temp_v0, arg1);
    ncfixposrot_getAnglesToTarget(temp_v0, arg2);
}

void ncfixposrot_getEyePosition(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, arg0);
}

void ncfixposrot_getPosition(u8 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, (f32 *)(arg0 + 0xC));
}

void ncfixposrot_startLetterbox(u8 *arg0) {
    camera_startLetterbox(0, 0);
    *(s16 *)(arg0 + 0x18) = 1;
}
