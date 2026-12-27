#include "nc/ba/glide.h"

void func_80111590(PlayerState *, f32, f32, f32, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitMode(PlayerState *, s32);
void bacamera_setYawLimitTracking(PlayerState *, f32);
void bacamera_setFocusMode(PlayerState *, s32);
void ncbaglide_init(PlayerState *arg0) {
    func_80111590(arg0, 10.0f, 20.0f, 120.0f, 200.0f);
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setYawLimitMode(arg0, 0);
    bacamera_setYawLimitTracking(arg0, 0.0f);
    bacamera_setFocusMode(arg0, 1);
}

void ncbaglide_end(s32 arg0) 
{
}
void ncbaglide_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterFocus(arg0, arg1);
}

f32 ml_balancedNormalizeAngle_f(f32);
f32 character_getPitch(s32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_getPitchYawFromVector(f32*, f32*);
f32 ml_normalizeAngle_f(f32);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 func_80110840(PlayerState *);
void func_8011607C(PlayerState *, s32);
void bacamera_getPosition(PlayerState *, f32 *);
void bacamera_getFocusDistanceBounds(PlayerState *, f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_getCharacterYaw(PlayerState *);
s32 bacamera_updateOffsetSpringFollow(PlayerState *, f32 *);
void bacamera_followCharacterFocus(PlayerState *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);

void ncbaglide_update(PlayerState *self) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 sp44[3];
    f32 sp40;
    f32 sp34[3];
    s32 sp30;
    f32 pitch;

    sp30 = func_80110840(self);
    func_8011607C(self, 1);
    bacamera_getPosition(self, sp60);
    ncbaglide_getCameraFocus(self, sp6C);
    bacamera_getFocusDistanceBounds(self, &sp50, &sp40);
    pitch = ml_balancedNormalizeAngle_f(character_getPitch(sp30));
    if (pitch < 0.0f) {
        pitch = ml_map_f(pitch, -30.0f, -60.0f, 0.0f, 84.0f);
        bacamera_setYawLimits(self, pitch, pitch);
    } else {
        bacamera_setYawLimits(self, pitch, pitch);
    }
    ml_getdiff_vec3f(sp34, sp60, sp6C);
    ml_getPitchYawFromVector(sp34, sp44);
    sp44[0] = bacamera_clampYaw(self, sp44[0]);
    sp44[1] = ml_normalizeAngle_f(bacamera_getCharacterYaw(self) + 180.0f);
    ml_getOffsetFromRotation(sp34, sp44, sp50);
    ml_vec3f_sum(sp60, sp6C, sp34);
    if (bacamera_updateOffsetSpringFollow(self, sp60)) {
        bacamera_followCharacterFocus(self);
    }
    bacamera_getFocusPosition(self, sp6C);
    bacamera_getLookRotation(self, sp54, sp6C);
    bacamera_setRotation(self, sp54);
}
