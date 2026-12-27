#include "common.h"

#include "bs/kaz/still.h"

extern u8 D_808008A0_bskazstill[];
extern s32 D_808008A4_bskazstill[];
extern s32 D_808008B4_bskazstill[];
extern s32 D_808008C4_bskazstill[];
extern s32 D_808008D4_bskazstill[];

u8 bskazstill_getNextAnim(PlayerState *self) {
    if (self->unk160.word >= 4U) {
        self->unk160.word = 0;
    }
    return D_808008A0_bskazstill[self->unk160.word++];
}

void bskazstill_setPhase(PlayerState* self, s32 arg1)
{

    if (self->unk15C.word == 0)
    {
        self->unk160.word = 0;
        self->unk164.word = 0;
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        bablink_startDefaultSequence(self);
        bastick_func_8009F258(self);
    }
    self->unk15C.word = arg1;
    switch (arg1)
    {
    case 0:
        break;
    case 1:
        baanim_playForDuration_onceSmooth(self, ASSET_A4_ANIM_BSKAZSHOESSUCKSPLINE, 6.5f);
        return;
    case 2:
        baanim_playForDuration_onceSmooth(self, 0xA5, 6.5f);
        return;
    case 3:
        baanim_playForDuration_onceSmooth(self, 0xAC, 5.7f);
        return;
    case 4:
        baanim_playForDuration_onceSmooth(self, 0xAD, 5.3f);
        return;
    case 5:
        self->unk168.word = _bashoes_getType(self);
        switch (self->unk168.word)
        {
        case 3:
            baanim_playForDuration_loopSmooth(self, ASSET_A4_ANIM_BSKAZSHOESSUCKSPLINE, 6.5f);
            return;
        case 4:
            baanim_playForDuration_loopSmooth(self, 0x24E, 1.4f);
            return;
        case 5:
            baanim_playForDuration_loopSmooth(self, 0x24B, 1.4f);
        default:
            return;
        }
        break;

    }
}

BanjoStateId bskazstill_getNextState(PlayerState *self, BanjoStateId nextState) {
    s32 sp24;
    s32 temp_v0;

    sp24 = player_isWearingSpecialShoes(self);
    temp_v0 = bastick_getZone(self);
    switch (temp_v0) {
        case BS_STICK_ZONE_ID_0:
            break;
        case BS_STICK_ZONE_ID_1:
            if (sp24 != 0) {
                nextState = BS_STATE_C7;
            } else {
                nextState = BS_STATE_BC;
            }
            break;
        case BS_STICK_ZONE_ID_2:
            nextState = BS_STATE_C7;
            break;
    }
    if (sp24 != 0) {
        if (player_wearingTurboTrainers(self) != 0) {
            _bashoes_spawnShoeDust(self);
        }
        if (bakey_pressed(self, BUTTON_B) != 0) {
            _bashoes_setState(self, 2);
        }
    } else {
        if (bakey_held(self, BUTTON_Z) != 0) {
            nextState = BS_STATE_DD;
        }
        if (bainput_func_80097FB8(self) != 0) {
            nextState = _bskaz_getAttackState(self);
        }
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        if (player_canSwap(self) != 0) {
            _baduo_swapCharacters(self);
        } else {
            nextState = _bskaz_getJumpState(self);
        }
    }
    if (bainput_should_enter_first_person(self) != 0) {
        nextState = _badrone_entrypoint_24(self);
    }
    if (bs_trotSlideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0) {
        nextState = BS_STATE_15D;
    }
    if (player_shouldFall(self) != 0) {
        nextState = BS_STATE_DF;
    }
    return bs_getStateFromPendingFlags(self, nextState);
}

void bskazstill_exit(PlayerState *self) {
    bskazstill_setPhase(self, 0);
    bablink_stop(self);
    baeyes_open(self);
    _bskaz_end(self);
}

void bskazstill_enter(PlayerState *self) {
    _bskaz_init(self);
    self->unk15C.word = 0;
    if (player_isWearingSpecialShoes(self) != 0) {
        bskazstill_setPhase(self, 5U);
        return;
    }
    bskazstill_setPhase(self, 1U);
}

void bskazstill_update(PlayerState *self) {
    s32 var_v1;
    AnimCtrl *animCtrl;
    s32 sp24;

    animCtrl = baanim_getAnimCtrlPtr(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (bastick_distance(self) > 0.0f)) {
        self->unk164.word = 1;
        yaw_setUpdateType(self, 3);
        yaw_setVelocityBounded(self, 200, 14);
    } else {
        if (self->unk164.word != 0) {
            yaw_setIdeal(self, yaw_get(self));
        }
        self->unk164.word = 0;
        yaw_setUpdateType(self, 1);
    }
    sp24 = player_isWearingSpecialShoes(self);
    var_v1 = self->unk15C.word;
    switch (var_v1) {
        case 2:
            if (anctrl_isAt(animCtrl, 0.3587) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (anctrl_isAt(animCtrl, 0.3859) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (anctrl_isAt(animCtrl, 0.5109) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (anctrl_isAt(animCtrl, 0.5598) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (anctrl_isAt(animCtrl, 0.8587) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (anctrl_isAt(animCtrl, 0.8913) != 0) {
                basfx_playWithVolume(self, 0x418, 1.8, 16000);
            }
            if (sp24 != 0) {
                bskazstill_setPhase(self, 5U);
            }
            break;
        case 5:
            if (sp24 != 0) {
                if (_bashoes_getType(self) != self->unk168.word) {
                    bskazstill_setPhase(self, 5U);
                }
            } else {
                bskazstill_setPhase(self, 1U);
            }
            break;
        default:
        case 1:
            if (sp24 != 0) {
                bskazstill_setPhase(self, 5U);
            }
            break;
    }
    if (anctrl_isStopped(animCtrl) != 0) {
        bskazstill_setPhase(self, bskazstill_getNextAnim(self));
    }
    bs_setState(self, bskazstill_getNextState(self, BS_STATE_0_INVALID));
}

s32 bskazstill_stateBB_getScript(s32 idx) {
    return D_808008A4_bskazstill[idx];
}

BanjoStateId bskazstill_entrypoint_4(PlayerState *self, BanjoStateId arg1) {
    bskazstill_getNextState(self, arg1);
}

void bskazstill_stateDE_end(PlayerState *self) {
    _bskaz_end(self);
}

void bskazstill_stateDE_init(PlayerState *self) {
    _bskaz_init(self);
    player_setUpdateTypes(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0);
}

void bskazstill_stateDE_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_BB;
    }
    bs_setState(self, bskazstill_getNextState(self, next_state));
}

s32 bskazstill_stateDE_getScript(s32 idx) {
    return D_808008B4_bskazstill[idx];
}

void bskazstill_endDroneMode(PlayerState *self) {
    _bskaz_end(self);
    _bsdrone_endMode(self);
}

void bskazstill_startDroneMode(PlayerState *self) {
    _bskaz_init(self);
    _bsdrone_initMode(self);
}

void bskazstill_updateDroneMode(PlayerState *self) {
    _bsdrone_updateMode(self);
}

s32 bskazstill_state93_getScript(s32 idx) {
    return D_808008C4_bskazstill[idx];
}

void bskazstill_exitRestOrientation(PlayerState *self) {
    _bsrest_resetOrientation(self);
    _bskaz_end(self);
}

void bskazstill_startRest(PlayerState *self) {
    _bskaz_init(self);
    _bsrest_startDefault(self);
}

void bskazstill_updateRest(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        next_state = _bsrest_getNextState(self);
    }
    bs_setState(self, next_state);
}

s32 bskazstill_entrypoint_10(s32 idx) {
    return D_808008D4_bskazstill[idx];
}
