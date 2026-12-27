#include "nc/ba/die.h"

s32 ncbadie_getStructSize() 
{
    return 0x4;
}

void ncbadie_getFocusPositionWithHeight(PlayerState *arg0, f32 *arg1) {
    bacamera_getFocusPosition(arg0, arg1);
    arg1[1] += **(f32 **)((u8 *)arg0 + 0x10);
}

void ncbadie_getFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbadie_setHeightOffset(u8 *, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(void *, f32);

void ncbadie_init(PlayerState *self) {
    ncbadie_setHeightOffset((u8 *)self, 30.0f);
    bacamera_setSpringStrength(self, 1.4f, 14.0f);
    bacamera_setYawLimitMode(self, 0);
    bacamera_setYawLimitTracking(self, 5.0f);
    bacamera_setFocusMode(self, 4);
}

void ncbadie_end(s32 arg0) 
{
}
void ncbadie_setHeightOffset(u8 *arg0, f32 arg1) {
    **(f32 **)(arg0 + 0x10) = arg1;
}

f32 func_80013AAC(f32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32*);
void ml_getPitchYawFromVector(f32*, f32*);

void ml_getOffsetFromRotation(f32[3], f32[2], f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_setNearestZoomLevel(PlayerState*);

void ncbadie_update(PlayerState *arg0) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 temp_f0;

    ncbadie_getFocusPosition(arg0, sp54);
    bacamera_getPosition(arg0, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    ml_getPitchYawFromVector(sp48, sp24);
    sp2C = bacamera_clampFocusDistance(arg0, sp2C);
    if (sp2C > 220.0f) {
        sp2C = 220.0f;
    }
    temp_f0 = func_80013AAC((120.0f - **(f32 **)((u8 *)arg0 + 0x10)) / 220.0f);
    bacamera_setYawLimits(arg0, temp_f0, temp_f0);
    sp24[0] = bacamera_clampYaw(arg0, sp24[0]);
    sp24[1] = bacamera_clampRotation(arg0, sp24[1]);
    ml_getOffsetFromRotation(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (bacamera_updateOffsetSpringFollow(arg0, sp3C) && bacamera_isCollisionStable(arg0) && bacamera_followCharacterFocus(arg0)) {
        bacamera_setNearestZoomLevel(arg0);
    }
    ncbadie_getFocusPositionWithHeight(arg0, sp54);
    bacamera_getLookRotation(arg0, sp30, sp54);
    bacamera_setRotation(arg0, sp30);
}
