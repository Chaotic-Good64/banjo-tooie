#include "nc/ba/pan.h"

s32 ncbapan_getStructSize() 
{
    return 0x4;
}

void ncbapan_getFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbapan_getPlayerFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbapan_updateYaw(PlayerState *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    bacamera_getPosition(arg0, sp34);
    ncbapan_getPlayerFocusPosition(arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    ml_getYawFromVector(sp28, arg0->unk38);
}

void bacamera_setMoveSpeedLimits(PlayerState *, f32, f32, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);

void ncbapan_init(PlayerState *arg0) {
    bacamera_setMoveSpeedLimits(arg0, 2000.0f, 4000.0f, -4000.0f);
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
    ncbapan_updateYaw(arg0);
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

void ncbapan_end(s32 arg0) 
{
}
f32 ml_vec3f_magnitude(f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_getPitchYawFromVector(f32 *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
s32 bacamera_updateOffsetApproach(PlayerState *, f32 *);
f32 bacamera_clampRotation(PlayerState *, f32);
s32 bacamera_isCollisionStable(PlayerState *);
s32 bacamera_followCharacterFocus(PlayerState *);
void bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
s32 bacamera_isBeyondFocusDistance(PlayerState *, f32 *);
f32 bacamera_clampYaw(PlayerState *, f32);

void ncbapan_update(PlayerState *self) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 temp_f0;

    ncbapan_getPlayerFocusPosition(self, sp54);
    bacamera_getPosition(self, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    ml_getPitchYawFromVector(sp48, sp24);
    bacamera_updateCollisionAvoidance(self, 1, 0);
    sp2C = bacamera_clampFocusDistance(self, sp2C);
    sp24[0] = bacamera_clampYaw(self, sp24[0]);
    temp_f0 = bacamera_clampRotation(self, sp24[1]);
    if (temp_f0 != sp24[1]) {
        *(f32 *)self->unk38 = temp_f0;
    }
    sp24[1] = *(f32 *)self->unk38;
    ml_getOffsetFromRotation(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (bacamera_updateOffsetApproach(self, sp3C)) {
        if ((bacamera_isCollisionStable(self) || bacamera_isBeyondFocusDistance(self, sp54)) && bacamera_followCharacterFocus(self)) {
            bacamera_setNearestZoomLevel(self);
        }
        ncbapan_updateYaw(self);
    }
    ncbapan_getFocusPosition(self, sp54);
    bacamera_getLookRotation(self, sp30, sp54);
    bacamera_setRotation(self, sp30);
}
