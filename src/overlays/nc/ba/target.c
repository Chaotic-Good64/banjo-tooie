#include "nc/ba/target.h"

s32 ncbatarget_getStructSize() 
{
    return 0x10;
}

void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_translate_scale(f32*, f32*, f32);

void ncbatarget_getBlendedFocusPosition(PlayerState *arg0, f32 *arg1) {
    u8 pad_stack[8];
    s32 sp1C;

    bacamera_getFocusPosition(arg0, arg1);
    ml_getdiff_vec3f(&sp1C, arg0->duo, arg1);
    ml_vec3f_translate_scale(arg1, &sp1C, arg0->duo->unk8[1]);
}

void ncbatarget_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setMoveSpeedLimits(PlayerState *, f32, f32, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);

void ncbatarget_init(PlayerState *arg0) {
    bacamera_setMoveSpeedLimits(arg0, 2000.0f, 4000.0f, -4000.0f);
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
    ml_vec3f_clear(arg0->duo);
    arg0->duo->unk8[1] = 0.5f;
    func_8011607C(arg0, 1);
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

void ncbatarget_end(s32 arg0) 
{
}
f32 ml_vec3f_magnitude(f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_getPitchYawFromVector(f32 *, f32 *);
s32 ml_getYawBetweenIfDistinct(f32 *, f32 *, f32 *);
void bacamera_getPosition(PlayerState *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
s32 bacamera_updateOffsetApproach(PlayerState *, f32 *);
f32 bacamera_clampRotation(PlayerState *, f32);
void bacamera_setRotationLimits(PlayerState *, s32, f32, f32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);

void ncbatarget_update(PlayerState *self) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 dist;
    f32 sp28[2];
    f32 sp24;

    func_8011607C(self, 1);
    ncbatarget_getCameraFocus(self, sp58);
    ncbatarget_getBlendedFocusPosition(self, sp64);
    bacamera_getPosition(self, sp40);
    ml_getdiff_vec3f(sp4C, sp40, sp58);
    dist = ml_vec3f_magnitude(sp4C);
    ml_getPitchYawFromVector(sp4C, sp28);
    dist = bacamera_clampFocusDistance(self, dist);
    sp28[0] = bacamera_clampYaw(self, sp28[0]);
    ml_getYawBetweenIfDistinct(self->duo, sp58, &sp24);
    bacamera_setRotationLimits(self, 5, sp24, sp24);
    sp28[1] = bacamera_clampRotation(self, sp28[1]);
    ml_getOffsetFromRotation(sp4C, sp28, dist);
    ml_vec3f_sum(sp40, sp58, sp4C);
    if (bacamera_updateOffsetApproach(self, sp40) && bacamera_isCollisionStable(self) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    bacamera_getLookRotation(self, sp34, sp64);
    bacamera_setRotation(self, sp34);
}

void ncbatarget_setFocusBlend(u8 *arg0, f32 arg1) {
    *(f32 *)(*(u8 **)(arg0 + 0x58) + 0xC) = arg1;
}

void ncbatarget_setFocusTarget(u8 *arg0, s32 arg1) {
    ml_vec3f_copy(*(void **)(arg0 + 0x58), arg1);
}
