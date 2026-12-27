#include "bs/mum/move.h"

f32 bsmummove_getRunSpeed(PlayerState *self) {
    return 600.0f;
}

f32 bsmummove_getWalkSpeed(PlayerState *self) {
    return 120.0f;
}

f32 bsmummove_getMinSpeed(PlayerState *self) {
    return 80.0f;
}

void bsmummove_stateE7_end(PlayerState *self) {
    _bsmum_exit(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
}

void bsmummove_enterRun(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    f32 anim_start;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsmum_enter(self);
    anim_start = 0.0f;
    if (bs_getPreviousState(self) == 0xE6) {
        anim_start = baanim_getTimer(self);
        if (baphysics_get_horizontal_velocity(self) < 200.0f) {
            _badust_emitForwardDust(self, 0.0f, 0.0f);
        }
    }
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, ASSET_B4_ANIM_BSMUMMOVE_UNKNOWN);
    anctrl_setDuration(anim_ctrl, 0.66f);
    anctrl_setTransitionDuration(anim_ctrl, 0.1f);
    anctrl_setStart(anim_ctrl, anim_start);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 120.0f, 600.0f, 0.65f, 0.4f);
    baanim_setDurationScale(self, 1.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void bsmummove_updateRun(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    player_tiltToFloorSlope(self, 0, 0.5f);
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    _bsmum_updateSpeed(self);
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 18.0f) != 0) {
                next_state = BS_STATE_E5;
            }
            break;
        case BS_STICK_ZONE_ID_1:
            if (baphysics_is_horizontal_speed_within(self, 120.0f) != 0) {
                next_state = BS_STATE_E6;
            }
            break;
    }
    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_E9;
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_F7;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = BS_STATE_E8;
    }
    if (bs_slideTimerActive(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_F0;
    }
    bs_setState(self, next_state);
}

s32 bsmummove_stateE7_getScript(s32 idx) {
    return D_808005B0_bsmummove[idx];
}

void bsmummove_exit(PlayerState *self) {
    _bsmum_exit(self);
}

void bsmummove_enterWalk(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    f32 anim_start;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsmum_enter(self);
    if (bs_getPreviousState(self) == 0xE7) {
        anim_start = baanim_getTimer(self);
    } else {
        anim_start = 0.0f;
    }
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, ASSET_B3_ANIM_BSMUMMOVE_UNKNOWN);
    anctrl_setDuration(anim_ctrl, 0.43f);
    anctrl_setStart(anim_ctrl, anim_start);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.1f, 5.0f);
    baanim_setSpeedDurationRange(self, 80.0f, 120.0f, 0.9f, 0.5f);
    baanim_setDurationScale(self, 1.0f);
}

void bsmummove_updateWalk(PlayerState *self) {
    BanjoStateId next_state;
    s32 temp_v0;

    next_state = BS_STATE_0_INVALID;
    if (bastick_distance(self) == 0.0f) {
        yaw_setIdeal(self, yaw_get(self));
    }
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    _bsmum_updateSpeed(self);
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 3.0f) != 0) {
                next_state = BS_STATE_E5;
            }
            break;
        case BS_STICK_ZONE_ID_2:
            next_state = BS_STATE_E7;
            break;
    }
    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_E9;
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_F7;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = BS_STATE_E8;
    }
    if (bs_slideTimerActive(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_F0;
    }
    bs_setState(self, next_state);
}

s32 bsmummove_stateE6_getScript(s32 idx) {
    return D_808005C0_bsmummove[idx];
}
