#include "common.h"

#include "bs/kaz/move.h"

void bskazmove_getSpeedBounds(PlayerState *self, f32 *arg1, f32 *arg2) {
    switch ( _bashoes_getType(self)) {
        case 3:
            *arg1 = 250.0f;
            *arg2 = 1200.0f;
            return;
        case 4:
            *arg1 = 250.0f;
            *arg2 = 800.0f;
            return;
        case 5:
            *arg1 = 250.0f;
            *arg2 = 800.0f;
            return;
    }
}

void bskazmove_updateSpeed(PlayerState *self) {
    s32 temp_v0;
    f32 value;
    f32 max;
    f32 min;
    s32 zone;

    // Fake match?: Force self onto the stack by taking its address.
    if (&self) {
    }

    value = bastick_getZonePosition(self); 
    zone = bastick_getZone(self);
    temp_v0 = player_isWearingSpecialShoes(self);
    switch (zone) {
        case BS_STICK_ZONE_ID_0:
            value = 0;
            max = 0;
            min = 0;
            break;

        case BS_STICK_ZONE_ID_1:
            if (temp_v0 != 0) {
                bskazmove_getSpeedBounds(self, &min, &max);
                value = value * 0.5f;
            } else {
                min = 80;
                max = 250;
            }
            break;

        case BS_STICK_ZONE_ID_2:
            if (temp_v0 != 0) {
                bskazmove_getSpeedBounds(self, &min, &max);
                value = (value * 0.5f) + 0.5f;
            } else {
                min = 250;
                max = 800;
            }
            break;
    }

    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(value, min, max));
}

BanjoStateId bskazmove_checkMoveTransition(PlayerState *self, BanjoStateId nextState) {
    if (player_isWearingSpecialShoes(self) != 0) {
        return nextState;
    } 

    if (baphysics_get_target_horizontal_velocity(self) > 80.0f) {
        if (bainput_func_80097FB8(self) != 0) {
            nextState = BS_STATE_C4;
        }
    } else if (bainput_func_80097FB8(self) != 0) {
        nextState = _bskaz_getAttackState(self);
    }
    return nextState;
}

void bskazmove_useShoeAbility(PlayerState *self) {
    if (bakey_pressed(self, BUTTON_B) != 0) {
        _bashoes_setState(self, 2);
    }
}

void bskazmove_end(PlayerState *self) {
    _bskaz_end(self);
}

void bskazmove_initAnimation(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 animTimer;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    if (bs_getPreviousState(self) == 0xC7) {
        animTimer = baanim_getTimer(self);
    } else {
        animTimer = 0.0f;
    }
    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, ASSET_A7_ANIM_BSKAZMOVE_UNKNOWN);
    anctrl_setDuration(animCtrl, 0.43);
    anctrl_setStart(animCtrl, animTimer);
    anctrl_setPlaybackType(animCtrl, 2);
    anctrl_start(animCtrl);
    player_setUpdateTypes(self, 2, 1, 1, 2);
    baanim_setDurationRange(self, 0.3, 1.5);
    baanim_setSpeedDurationRange(self, 80, 250, 1.3, 0.45f);
    baanim_setDurationScale(self, 1);
}

void bskazmove_update(PlayerState *self) {
    BanjoStateId next_state;
    s32 temp_v0;

    next_state = BS_STATE_0_INVALID;
    if (bastick_distance(self) == 0.0f) {
        yaw_setIdeal(self, yaw_get(self));
    }
    player_playStepAtAnimTime(self, 0.47, 4);
    player_playStepAtAnimTime(self, 0.97, 3);
    bskazmove_updateSpeed(self);
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 3) != 0) {
                next_state = BS_STATE_BB;
            }
            break;
        case BS_STICK_ZONE_ID_2:
            next_state = BS_STATE_C7;
            break;
    }

    if (player_isWearingSpecialShoes(self) != 0) {
        next_state = BS_STATE_C7;
    }

    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_DF;
    }

    if ((bakey_held(self, BUTTON_Z) != 0) && (player_isWearingSpecialShoes(self) == 0)) {
        next_state = BS_STATE_DD;
    }

    if (player_isWearingSpecialShoes(self) != 0) {
        bskazmove_useShoeAbility(self);
    } else {
        next_state = bskazmove_checkMoveTransition(self, next_state);
    }

    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = _bskaz_getJumpState(self);
        if ((baphysics_get_target_horizontal_velocity(self) == 0.0f) && (player_canSwap(self) != 0)) {
            _baduo_swapCharacters(self);
            return;
        }
    }

    if (bs_trotSlideTimerActive(self)) {
        next_state = _badrone_entrypoint_25(self);
    }

    if (player_inWater(self) != 0) {
        next_state = BS_STATE_15D;
    }

    bs_setState(self, bs_getStateFromPendingFlags(self, next_state));
}

s32 bskazmove_stateBC_getScript(s32 idx) {
    return D_80800C70_bskazmove[idx];
}

void bskazmove_setShoeAnimation(PlayerState *self, s32 arg1) {
    s32 animIndex;
    s32 pad0;
    f32 animTimer;
    s32 pad1;
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    animTimer = baanim_getTimer(self);
    switch (arg1) {
        case 3:
            animIndex = ASSET_A6_ANIM_BSKAZMOVE_UNKNOWN;
            baanim_setSpeedDurationRange(self, 250.0f, 1200.0f, 0.54, 0.35f);
            break;
        case 4:
            animIndex = ASSET_24F_ANIM_BSKAZMOVE_UNKNOWN;
            baanim_setSpeedDurationRange(self, 250.0f, 800.0f, 0.8, 0.4f);
            break;
        case 5:
            animIndex = ASSET_24D_ANIM_BSKAZMOVE_UNKNOWN;
            baanim_setSpeedDurationRange(self, 250.0f, 800.0f, 1.1, 0.7f);
            break;
        default:
            animIndex = ASSET_A6_ANIM_BSKAZMOVE_UNKNOWN;
            baanim_setSpeedDurationRange(self, 250.0f, 800.0f, 0.54, 0.35f);
            break;
    }

    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, animIndex);
    anctrl_setDuration(animCtrl, 1);
    anctrl_setTransitionDuration(animCtrl, 0.1);
    anctrl_setStart(animCtrl, animTimer);
    anctrl_setPlaybackType(animCtrl, 2);
    anctrl_start(animCtrl);
    baanim_setDurationScale(self, 1);
    baanim_setDurationRange(self, 0.3, 1.5);
}

void bskazmove_updateShoeAnimation(PlayerState *self) {
    s32 temp_v0;

    temp_v0 = _bashoes_getType(self);
    if (temp_v0 != self->unk15C.word) {
        self->unk15C.word = temp_v0;
        bskazmove_setShoeAnimation(self, temp_v0);
    }
}

void bskazmove_playFootsteps(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 sp28;
    f32 sp24;
    s32 sp20;
    s32 temp_v0;

    animCtrl = baanim_getAnimCtrlPtr(self);
    sp20 = 1;
    sp28 = 0.7781f;
    sp24 = 0.2781f;
    switch (_bashoes_getType(self)) {
        case 3:
            _bashoes_spawnShoeDust(self);
            break;
        case 4:
            sp20 = 0;
            break;
        case 5:
            sp28 = 0.1;
            sp24 = 0.58;
            if (anctrl_isAt(animCtrl, sp24) != 0) {
                _bashoes_entrypoint_19(self);
            }
            if (anctrl_isAt(animCtrl, sp28) != 0) {
                _bashoes_entrypoint_18(self);
            }
            break;
        default:
            if ((anctrl_isAt(animCtrl, 0.2115f) != 0) || (anctrl_isAt(animCtrl, 0.7115f) != 0)) {
                _badust_updateRunningDust(self);
            }
            break;
    }

    if (sp20 != 0) {
        player_playStepAtAnimTime(self, sp24, 4);
        player_playStepAtAnimTime(self, sp28, 3);
        return;
    }

    player_setStepFxTypeAtTime(self, sp24, 4);
    player_setStepFxTypeAtTime(self, sp28, 3);
}

void bskazmove_resetTilt(PlayerState *self) {
    bapitch_setIdeal(self, 0);
    baroll_setIdeal(self, 0);
    _bskaz_end(self);
}

void bskazmove_init(PlayerState *self) {
    _bskaz_init(self);
    if ((bs_getPreviousState(self) == 0xBC) && (baphysics_get_horizontal_velocity(self) < 200.0f)) {
        _badust_emitForwardDust(self, 0.0f, 0.0f);
    }
    self->unk15C.word = 0;
    bskazmove_updateShoeAnimation(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    bapitch_setAngularVelocity(self, 1000, 12);
    baroll_setAngularVelocity(self, 1000, 12);
}

void bskazmove_updateShoeMovement(PlayerState *self) {
    BanjoStateId next_state;
    s32 sp20;

    next_state = BS_STATE_0_INVALID;
    sp20 = player_isWearingSpecialShoes(self);
    bskazmove_updateShoeAnimation(self);
    bskazmove_playFootsteps(self);
    player_tiltToFloorSlope(self, 0, 0.5);
    bskazmove_updateSpeed(self);
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            if (baphysics_is_horizontal_speed_within(self, 18) != 0) {
                next_state = BS_STATE_BB;
            }
            break;
        case BS_STICK_ZONE_ID_1:
            if ((sp20 == 0) && (baphysics_is_horizontal_speed_within(self, 250) != 0)) {
                next_state = BS_STATE_BC;
            }
            break;
    }

    if (player_shouldFall(self) != 0) {
        next_state = BS_STATE_DF;
    }

    if ((bakey_held(self, BUTTON_Z) != 0) && (player_isWearingSpecialShoes(self) == 0)) {
        next_state = BS_STATE_DD;
    }

    if (sp20 != 0) {
        bskazmove_useShoeAbility(self);
    } else {
        next_state = bskazmove_checkMoveTransition(self, next_state);
    }

    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = _bskaz_getJumpState(self);
        if ((baphysics_get_target_horizontal_velocity(self) == 0.0f) && (player_canSwap(self) != 0)) {
            _baduo_swapCharacters(self);
            return;
        }
    }

    if (bs_trotSlideTimerActive(self)) {
        next_state = _badrone_entrypoint_25(self);
    }

    if (player_inWater(self) != 0) {
        next_state = BS_STATE_15D;
    }

    bs_setState(self, bs_getStateFromPendingFlags(self, next_state));
}

s32 bskazmove_stateC7_getScript(s32 idx) {
    return D_80800C80_bskazmove[idx];
}

void bskazmove_updateShoeEffect(PlayerState *self, s32 arg1) {
    if ((arg1 == 3) && (bastick_getZone(self) == BS_STICK_ZONE_ID_2) && (bastick_getZonePosition(self) > 0.8f)) {
        player_setGroundStateFlag(self, 1);
        return;
    }
    player_setGroundStateFlag(self, 0);
}
