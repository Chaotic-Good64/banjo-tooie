#include "nc/ba/ledge.h"

void ncbaledge_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbaledge_getPlayerFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);

void ncbaledge_init(PlayerState *arg0) {
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_anim_s is not defined (only forward-declared) */
/* Warning: struct ba_attach_s is not defined (only forward-declared) */
/* Warning: struct ba_babykaz_s is not defined (only forward-declared) */
/* Warning: struct ba_backpack_s is not defined (only forward-declared) */
/* Warning: struct ba_bee_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_20_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_bounce_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_state_timer_list_s is not defined (only forward-declared) */
/* Warning: struct ba_key_s is not defined (only forward-declared) */
/* Warning: struct ba_cough_s is not defined (only forward-declared) */
/* Warning: struct ba_flag_s is not defined (only forward-declared) */
/* Warning: struct ba_input_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_C0_s is not defined (only forward-declared) */
/* Warning: struct ba_roll_s is not defined (only forward-declared) */
/* Warning: struct ba_yaw_s is not defined (only forward-declared) */
/* Warning: struct bs_state_s is not defined (only forward-declared) */
/* Warning: struct ba_stick_s is not defined (only forward-declared) */
/* Warning: struct ba_timer_s is not defined (only forward-declared) */
/* Warning: struct ba_translate_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void ncbaledge_end(s32 arg0) 
{
}
void bacamera_getPosition(PlayerState *, f32[3]);
f32 ml_vec3f_magnitude(f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
f32 bacamera_getCharacterYaw(PlayerState *);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
void bacamera_setRotationLimits(PlayerState *, s32, f32, f32);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);

void ncbaledge_update(PlayerState *self) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp2C[2];
    f32 angle;

    ncbaledge_getPlayerFocusPosition(self, sp5C);
    bacamera_getPosition(self, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    sp34 = ml_vec3f_magnitude(sp50);
    ml_getPitchYawFromVector(sp50, sp2C);
    sp34 = bacamera_clampFocusDistance(self, sp34);
    sp2C[0] = bacamera_clampYaw(self, sp2C[0]);
    sp2C[1] = bacamera_clampRotation(self, sp2C[1]);
    angle = ml_balancedNormalizeAngle_diff_f(bacamera_getCharacterYaw(self), 180.0f);
    bacamera_setRotationLimits(self, 5, angle - 45.0f, angle + 45.0f);
    sp2C[1] = bacamera_clampRotation(self, sp2C[1]);
    ml_getOffsetFromRotation(sp50, sp2C, sp34);
    ml_vec3f_sum(sp44, sp5C, sp50);
    if (bacamera_updateOffsetSpringFollow(self, sp44) && (bacamera_isCollisionStable(self) || bacamera_isBeyondFocusDistance(self, sp5C)) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    ncbaledge_getCameraFocus(self, sp5C);
    bacamera_getLookRotation(self, sp38, sp5C);
    bacamera_setRotation(self, sp38);
}
