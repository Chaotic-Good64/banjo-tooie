#include "core2/1E76880.h"
#include "ba/stick.h"
#include "ba/roll.h"
#include "core2/1E75710.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"

s32 func_8009CF90() 
{
    return 0x8;
}


void yaw_initStickControl(PlayerState *arg0) {
    yaw_init();
    arg0->unkFC->unk4 = 0.0f;
    arg0->unkFC->unk0 = 0;
    yaw_setStickMode(arg0, 1);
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

void yaw_setTurnThreshold(PlayerState *self, f32 arg1) {
    self->unkFC->unk4 = arg1;
}

f32 bastick_getX(PlayerState *);
f32 mlAbsF(f32);
f32 ml_mapRangeAbs_f(f32, f32, f32, f32, f32);
f32 yaw_getIdeal(PlayerState *);
void yaw_setIdeal(PlayerState *, f32);
void yaw_turnByStickX(PlayerState *arg0) {
    f32 sp24 = bastick_getX(arg0);
    f32 sp20;
    if (mlAbsF(sp24) > 0.03f) {
        sp20 = ml_mapRangeAbs_f(sp24, 0.0f, 1.0f, 1.0f, 6.0f);
    } else {
        sp20 = 0.0f;
    }
    yaw_setIdeal(arg0, yaw_getIdeal(arg0) + sp20);
}

f32 yaw_get(PlayerState *self);
f32 yaw_getIdeal(PlayerState *self);
void yaw_setIdeal(PlayerState *self, f32 arg1);
void yaw_set(PlayerState *self, f32 arg1);

void yaw_updateByStickMode(PlayerState *arg0) {
    f32 sp24;

    switch (arg0->unkFC->unk0) {
    case 1:
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
        }
        yaw_update(arg0);
        return;
    case 5:
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0) + 180.0f);
        }
        yaw_update(arg0);
        return;
    case 3:
        yaw_update(arg0);
        return;
    case 6:
        yaw_turnByStickX(arg0);
        yaw_update(arg0);
        return;
    case 4:
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
            yaw_set(arg0, yaw_getIdeal(arg0));
        }
        yaw_update(arg0);
        return;
    case 7:
        if (bastick_distance(arg0) != 0.0f) {
            sp24 = bastick_getAngleRelativeToBanjo(arg0);
            if (arg0->unkFC->unk4 <= mlAbsF(ml_balancedNormalizeAngle_diff_f(yaw_getIdeal(arg0), sp24))) {
                yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
            }
        }
        yaw_update(arg0);
        return;
    case 8:
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
        } else {
            yaw_setIdeal(arg0, yaw_get(arg0));
        }
        yaw_update(arg0);
        return;
    case 9:
        yaw_update(arg0);
        break;
    case 0:
        break;
    }
}

void yaw_setStickMode(PlayerState *self, s32 arg1) {
    self->unkFC->unk0 = arg1;
}

s32 yaw_getStickMode(PlayerState *self) {
    return self->unkFC->unk0;
}

void player_tiltToFloorSlope(PlayerState *self, s32 reverse, f32 scale) {
    f32 normal[3];
    f32 angles[3];
    if (player_getFloorProperties(self) & 2) { return; }
    player_getFloorNormal(self, normal);
    if (reverse) {
        ml_getSlopeRotation(angles, normal, ml_normalizeAngle_f(yaw_get(self) + 180.0f), scale);
    } else {
        ml_getSlopeRotation(angles, normal, yaw_get(self), scale);
    }
    bapitch_setIdeal(self, angles[0]);
    baroll_setIdeal(self, angles[2]);
}

void player_tiltToFullFloorSlope(PlayerState *self, s32 arg1) {
    player_tiltToFloorSlope(self, arg1, 1.0f);
}
