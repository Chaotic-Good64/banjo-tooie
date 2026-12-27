#include "bs/drone/slide.h"

void bapitch_setAngularVelocity(s32, f32, f32);
void _batimer_set(s32, s32, f32);
void baphysics_set_target_horizontal_velocity(s32, f32);
void baanim_playForDuration_loopSmooth(s32, s32, f32);

void bsdroneslide_startAnimation(s32 arg0, s32 arg1, f32 arg2) {
    baanim_playForDuration_loopSmooth(arg0, arg1, arg2);
    player_setUpdateTypes(arg0, 1, 1, 3, 3);
    bapitch_setAngularVelocity(arg0, 800.0f, 8.0f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    basfx_updateSlideSound(arg0);
    _batimer_set(arg0, 0xA, 1.0f);
}


typedef struct {
    u8 pad0[0x190];
    s8 unk190;
} Struct_drone_slide_arg0;

void bsdroneslide_setPhase(Struct_drone_slide_arg0 *arg0, s32 arg1) {
    f32 sp2C;
    s32 sp28;

    switch (arg1) {                                 /* irregular */
    case 1:
        _badata_entrypoint_13(arg0, &sp28, &sp2C);
        bsdroneslide_startAnimation(arg0, sp28, sp2C);
        break;
    case 2:
        _badata_entrypoint_12(arg0, &sp28, &sp2C);
        bsdroneslide_startAnimation(arg0, sp28, sp2C);
        break;
    }
    arg0->unk190 = (s8) arg1;
}


s32 bsdroneslide_getSlopeTilt(s32 arg0, s32 arg1, s32 arg2) {
    u8 pad_stack[8];
    s32 sp1C;

    player_getFloorNormal(arg0, &sp1C);
    return ml_getSlopeTiltAndYaw(&sp1C, arg1, arg2);
}

s32 baphysics_set_target_yaw(Struct_drone_slide_arg0 *, f32);
s32 bs_slideTimerActive();
f32 ml_normalizeAngle_f(f32);
f32 yaw_get(Struct_drone_slide_arg0 *);

void bsdroneslide_enter(Struct_drone_slide_arg0 *arg0)
{
  f32 *new_var;
  s32 sp30;
  f32 sp2C;
  s32 sp28;
  f32 temp_f0;
  arg0->unk190 = 0;
  sp28 = 1;
  new_var = &sp2C;
  if (bs_slideTimerActive() != 0)
  {
    bsdroneslide_getSlopeTilt((s32) arg0, (s32) (&sp30), (s32) new_var);
    temp_f0 = ml_normalizeAngle_f(yaw_get(arg0) - sp2C);
    if ((temp_f0 < 90.0f) || (temp_f0 > 270.0f))
    {
      sp28 = 2;
    }
    baphysics_set_target_yaw(arg0, sp2C);
  }
  bsdroneslide_setPhase(arg0, sp28);
}

f32 bastick_distance(s32);
f32 bastick_getAngleRelativeToBanjo(s32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_clamp_abs_f(f32, f32);
f32 baphysics_get_target_yaw(s32);
f32 time_getDelta(void);
void bacamctrl_setOverrideState(s32, s32);
void bsdroneslide_turnTowardYaw(s32 self, f32 yaw) {
    int hasInput;
    f32 delta;
    f32 target;
    f32 turn;
    hasInput = bastick_distance(self) != 0.0f;
    if (hasInput) {
        yaw += ml_clamp_abs_f(ml_balancedNormalizeAngle_diff_f(bastick_getAngleRelativeToBanjo(self), yaw), 60.0f);
    }
    target = baphysics_get_target_yaw(self);
    delta = ml_balancedNormalizeAngle_diff_f(yaw, target);
    delta *= time_getDelta();
    turn = delta;
    if (!turn) { }
    target += turn;
    baphysics_set_target_yaw(self, target);
    bacamctrl_setOverrideState(self, 8);
}

f32 ml_map_f(f32, f32, f32, f32, f32);
void yaw_setIdeal(s32, f32);
void bapitch_setIdeal(s32, f32);
void bsdroneslide_turnTowardYaw(s32, f32);

typedef struct {
    u8 pad0[0x190];
    u8 unk190;
} Struct_drone_slide_entrypoint_1;

void bsdroneslide_update(s32 arg0) {
    s32 next_state = 0;
    f32 yaw;
    f32 pitch;

    basfx_updateSlideSound(arg0);
    _batimer_decrement(arg0, 0xA);
    if (bs_slideTimerActive(arg0)) {
        if (bsdroneslide_getSlopeTilt(arg0, (s32)&pitch, (s32)&yaw)) {
            if (((Struct_drone_slide_entrypoint_1 *)arg0)->unk190 == 1) {
                yaw_setIdeal(arg0, yaw + 180.0f);
                bapitch_setIdeal(arg0, -pitch);
            } else {
                yaw_setIdeal(arg0, yaw);
                bapitch_setIdeal(arg0, pitch);
            }
            baphysics_set_target_horizontal_velocity(arg0, ml_map_f(pitch, 20.0f, 60.0f, 550.0f, 700.0f));
            bsdroneslide_turnTowardYaw(arg0, yaw);
        } else {
            baphysics_set_target_horizontal_velocity(arg0, 500.0f);
        }
        _badust_emitSlideDust(arg0);
    } else {
        next_state = _badata_entrypoint_24(arg0);
    }
    if (player_inWater(arg0)) {
        next_state = _badata_entrypoint_24(arg0);
    }
    if (_batimer_isZero(arg0, 0xA) && bakey_pressed(arg0, 8)) {
        next_state = _badata_getControlState(arg0);
    }
    bs_setState(arg0, next_state);
}

void bapitch_setIdeal(s32, f32);
void bsdroneslide_exit(s32 arg0) {
    bapitch_setIdeal(arg0, 0.0f);
    bacamctrl_clearOverrideState(arg0);
}
