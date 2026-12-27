#include "nc/ba/bee.h"

void bacamera_setMoveSpeedLimits(PlayerState *, f32, f32, f32);
void bacamera_setYawLimitTracking(void *, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);

void ncbabee_init(PlayerState *self) {
    bacamera_setMoveSpeedLimits(self, 2000.0f, 4000.0f, -4000.0f);
    bacamera_setSpringStrength(self, 4.0f, 8.0f);
    bacamera_setYawLimitMode(self, 0);
    bacamera_setYawLimitTracking(self, 0.0f);
    bacamera_setFocusMode(self, 1);
}

void ncbabee_end(s32 arg0) 
{
}
void ncbabee_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterFocus(arg0,arg1);
}

s32 func_80110840(PlayerState *);
void func_8011607C(PlayerState *, s32);
void bacamera_getPosition(PlayerState *, f32 *);
void bacamera_getFocusDistanceBounds(PlayerState *, f32 *, f32 *);
f32 character_getPitch(s32);
f32 ml_balancedNormalizeAngle_f(f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_getPitchYawFromVector(f32 *, f32 *);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_getCharacterYaw(PlayerState *);
f32 ml_normalizeAngle_f(f32);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_updateOffsetApproach(PlayerState *, f32 *);
void bacamera_followCharacterFocus(PlayerState *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);

void ncbabee_update(PlayerState *self) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp48;
    f32 sp3C[3];
    f32 sp38;
    f32 sp2C[3];
    s32 sp28;
    f32 yaw;

    sp28 = func_80110840(self);
    func_8011607C(self, 1);
    bacamera_getPosition(self, sp58);
    ncbabee_getCameraFocus(self, sp64);
    bacamera_getFocusDistanceBounds(self, &sp48, &sp38);
    yaw = ml_balancedNormalizeAngle_f(character_getPitch(sp28));
    bacamera_setYawLimits(self, yaw, yaw);
    ml_getdiff_vec3f(sp2C, sp58, sp64);
    ml_getPitchYawFromVector(sp2C, sp3C);
    sp3C[0] = bacamera_clampYaw(self, sp3C[0]);
    sp3C[1] = ml_normalizeAngle_f(bacamera_getCharacterYaw(self) + 180.0f);
    ml_getOffsetFromRotation(sp2C, sp3C, sp48);
    ml_vec3f_sum(sp58, sp64, sp2C);
    if (bacamera_updateOffsetApproach(self, sp58)) {
        bacamera_followCharacterFocus(self);
    }
    bacamera_getFocusPosition(self, sp64);
    bacamera_getLookRotation(self, sp4C, sp64);
    bacamera_setRotation(self, sp4C);
}
