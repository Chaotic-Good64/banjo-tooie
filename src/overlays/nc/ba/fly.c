#include "nc/ba/fly.h"

s32 ncbafly_getStructSize() 
{
    return 0x4;
}

void func_80111590(PlayerState *, f32, f32, f32, f32);
void ncbafly_entrypoint_4(PlayerState *, f32, f32, f32);
void ncbafly_entrypoint_5();
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitMode(PlayerState *, s32);
void bacamera_setYawLimitTracking(PlayerState *, f32);
void bacamera_setFocusMode(PlayerState *, s32);
void ncbafly_init(PlayerState *arg0) {
    func_80111590(arg0, 10.0f, 20.0f, 120.0f, 200.0f);
    ncbafly_entrypoint_4(arg0, 2.0f, 800.0f, 350.0f);
    ncbafly_entrypoint_5(arg0, 0);
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setYawLimitMode(arg0, 0.0f);
    bacamera_setYawLimitTracking(arg0, 0);
    bacamera_setFocusMode(arg0, 1);
}

void ncbafly_end(s32 arg0) 
{
}

void ncbafly_getFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterFocus(arg0,arg1);
}

f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_getPitchYawFromVector(f32*, f32*);
f32 ml_normalizeAngle_f(f32);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
f32 bacamera_clampYaw(PlayerState *, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
f32 bacamera_getCharacterYaw(PlayerState *);
f32 character_getPitch(s32);

void ncbafly_update(PlayerState *arg0) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 temp_f0;
    f32 sp44[2];
    f32 sp40;
    f32 sp34[3];
    s32 sp30 = func_80110840(arg0);

    func_8011607C(arg0, 1);
    bacamera_getPosition(arg0, sp60);
    ncbafly_getFocus(arg0, sp6C);
    bacamera_getFocusDistanceBounds(arg0, &sp50, &sp40);
    temp_f0 = ml_balancedNormalizeAngle_f(character_getPitch(sp30));
    if (temp_f0 < 0.0f) {
        temp_f0 = ml_map_f(temp_f0, -30.0f, -60.0f, 0.0f, 84.0f);
        bacamera_setYawLimits(arg0, temp_f0, temp_f0);
    } else {
        bacamera_setYawLimits(arg0, temp_f0, temp_f0);
    }
    ml_getdiff_vec3f(sp34, sp60, sp6C);
    ml_getPitchYawFromVector(sp34, sp44);
    sp44[0] = bacamera_clampYaw(arg0, sp44[0]);
    sp44[1] = ml_normalizeAngle_f(bacamera_getCharacterYaw(arg0) + 180.0f);
    ml_getOffsetFromRotation(sp34, sp44, sp50);
    ml_vec3f_sum(sp60, sp6C, sp34);
    if (bacamera_updateOffsetSpringFollow(arg0, sp60)) {
        bacamera_followCharacterFocus(arg0);
    }
    bacamera_getFocusPosition(arg0, sp6C);
    bacamera_getLookRotation(arg0, sp54, sp6C);
    bacamera_setRotation(arg0, sp54);
}

void ncbafly_entrypoint_4(PlayerState *arg0, f32 arg1, f32 arg2, f32 arg3) {

}

void ncbafly_entrypoint_5(PlayerState *arg0) {

}
