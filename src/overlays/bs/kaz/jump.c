#include "common.h"

#include "bs/kaz/jump.h"

extern s32 D_80800C40_bskazjump[];
extern s32 D_80800C50_bskazjump[];
extern s32 D_80800C60_bskazjump[];
extern s32 D_80800C70_bskazjump[];

void bskazjump_startJump(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 unk0[2];
    f32 pad0;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    self->unk164.word = baflag_isTrue(self, BA_FLAG_2_ON_SPRING_PAD);
    self->unk160.word = 0;
    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN);
    anctrl_setDuration(animCtrl, 1.9);
    anctrl_setTransitionDuration(animCtrl, 0.134);
    anctrl_setStart(animCtrl, 0.3);
    anctrl_setSubrange(animCtrl, 0, 0.5042);
    anctrl_setPlaybackType(animCtrl, 1);
    anctrl_start(animCtrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    _bskazmove_updateSpeed(self);
    unk0[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, unk0[0], baphysics_get_target_horizontal_velocity(self));
    if (self->unk160.word != 0) {
        baphysics_set_vertical_velocity(self, 610);
    } else {
        baphysics_set_vertical_velocity(self, 610);
    }
    baphysics_set_gravity(self, -1000);
    if (self->unk164.word != 0) {
        basfx_play(self, 0x4432, 1);
    } else {
        basfx_play(self, 0x4432, 1);
    }
    baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
    baflag_clear(self, BA_FLAG_5_HAS_PECKED);
    self->unk15C.word = 0;
}

void bskazjump_updateJump(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    s32 pad0;
    f32 sp28;
    f32 sp24;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    if (self->unk164.word != 0) {
        _bskazshock_spawnImpact(self);
    }
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    } else {
        _bskazmove_updateSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, &sp24);
    if (((bakey_released(self, BUTTON_A) != 0) && (sp28 > 0.0f) && (self->unk164.word == 0)) || (player_canFullJump(self) == 0)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 2:
            break;
        case 0:
            if (anctrl_isStopped(animCtrl) != 0) {
                baanim_setEndAndDuration(self, 0.6667, 4);
                self->unk15C.word = 1;
            }
            if (player_isAboutToLand(self, 0x82) != 0) {
                baanim_setEndAndDuration(self, 1, 1.4);
                self->unk15C.word = 2;
            }
            break;
        case 1:
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_DF;
            }
            if (self->unk164.word != 0) {
                self->unk164.word = 0;
                next_state = BS_STATE_C3_KAZ_SHOCK_SPRING_READY;
            }
            if (player_isAboutToLand(self, 0x5A) != 0) {
                baanim_setEndAndDuration(self, 1, 2);
                self->unk15C.word = 2;
            }
            break;
    }
    if (bakey_released(self, BUTTON_A) != 0) {
        self->unk164.word = 0;
    }
    if (bainput_should_feathery_flap(self) != 0) {
        next_state = BS_STATE_15C;
    }
    if (bainput_func_80097FB8(self) != 0) {
        next_state = BS_STATE_C4;
    }
    if ((bainput_func_80097E74(self) != 0) && (baphysics_get_vertical_velocity(self) < 0.0f)) {
        next_state = BS_STATE_BE;
    }
    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
            next_state = BS_STATE_DE;
        } else if (player_isWearingSpecialShoes(self) != 0) {
            next_state = BS_STATE_C7;
        } else {
            next_state = BS_STATE_BC;
        }
    }
    if ((sp28 < 0.0f) && (player_inWater(self) != 0)) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazjump_resetJump(PlayerState *self) {
    if (ability_getValue(ABILITY_0A_BK_FULL_JUMP_HEIGHT) != 0) {
        ability_markFirstUse(0x3C);
    }
    baphysics_reset_gravity(self);
    _bskaz_end(self);
}

s32 bskazjump_stateBD_getScript(s32 idx) {
    return D_80800C40_bskazjump[idx];
}

void bskazjump_setJumpPhase(PlayerState *self, s32 arg1) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    switch (arg1) {
        case 1:
            baanim_playForDuration_loopSmooth(self, 0x13B, 0.4);
            break;
        case 2:
            anctrl_reset(animCtrl);
            anctrl_setIndex(animCtrl, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN);
            anctrl_setStart(animCtrl, 0.6922);
            anctrl_setDuration(animCtrl, 2);
            anctrl_setPlaybackType(animCtrl, 1);
            anctrl_start(animCtrl);
            break;
    }
    self->unk15C.word = arg1;
}

void bskazjump_stateDF_end(PlayerState *self) {
    _bskaz_end(self);
}

void bskazjump_startLanding(PlayerState *self) {
    _bskaz_init(self);
    self->unk168.word = bs_getPreviousState(self) == 0xC6;
    if ((baflag_isTrue(self, BA_FLAG_7) != 0) && (baphysics_get_vertical_velocity(self) > 700.0f)) {
        baphysics_set_vertical_velocity(self, 700.0f);
    }
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    self->unk15C.word = 0;
    if (player_isAboutToLand(self, 0x64) != 0) {
        bskazjump_setJumpPhase(self, 2);
        return;
    }
    bskazjump_setJumpPhase(self, 1);
}

void bskazjump_updateLanding(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp28[3];
    s32 temp_v0;

    next_state = BS_STATE_0_INVALID;
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    } else {
        _bskazmove_updateSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp28);
    switch (self->unk15C.word) {
    case 2:
        break;
    case 1:
        if (func_8008E260(self) != 0) {
            next_state = BS_STATE_E0;
        }
        if (bainput_func_80097E74(self) != 0) {
            if (self->unk168.word == 0) {
                next_state = BS_STATE_BE;
            } else if (bakey_pressed(self, BUTTON_Z) != 0) {
                next_state = BS_STATE_BE;
            }
        }
        if (bainput_should_feathery_flap(self) != 0) {
            next_state = BS_STATE_15C;
        }
        if (player_isAboutToLand(self, 0x64) != 0) {
            bskazjump_setJumpPhase(self, 2);
        }
        break;
    }
    if (baflag_isFalse(self, BA_FLAG_F) != 0) {
        if ((player_isStable(self) == 0) && (bainput_func_80097FB8(self) != 0)) {
            next_state = BS_STATE_C4;
        }
        if (player_inWater(self) != 0) {
            next_state = BS_STATE_160;
        }
    } else if (player_inWater(self) != 0) {
        player_exitJiggyDance(self);
    }
    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
            next_state = BS_STATE_DE;
        } else if (player_isWearingSpecialShoes(self) != 0) {
            next_state = BS_STATE_C7;
        } else {
            next_state = BS_STATE_BC;
        }
    }
    bs_setState(self, next_state);
}

s32 bskazjump_stateDF_getScript(s32 idx) {
    return D_80800C50_bskazjump[idx];
}

void bskazjump_startFall(PlayerState *self) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    _bskaz_init(self);
    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN);
    anctrl_setTransitionDuration(animCtrl, 0.3);
    anctrl_setDuration(animCtrl, 1.9);
    anctrl_setStart(animCtrl, 0.6667);
    anctrl_setPlaybackType(animCtrl, 3);
    anctrl_start(animCtrl);
    yaw_setIdeal(self, player_getYawToTarget(self));
    baanim_setUpdateType(self, 1);
    yaw_setUpdateType(self, 1);
    yaw_setStickMode(self, 3);
    baphysics_set_type(self, 6);
    baphysics_set_target_horizontal_velocity(self, 0);
    baphysics_set_velocity(self, 0);
    self->unk15C.word = 1;
    player_disableCollision(self);
}

void bskazjump_updateFall(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    s32 pad0[2];
    f32 sp24;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    baphysics_get_velocity_vec3f(self, &sp24);
    switch (self->unk15C.word) {
    case 2:
        break;
    case 1:
        if (player_isAboutToLand(self, 0x5A) != 0) {
            anctrl_setSubrange(animCtrl, 0, 1);
            anctrl_setDuration(animCtrl, 2);
            anctrl_setPlaybackType(animCtrl, 1);
            self->unk15C.word = 2;
        }
        break;
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_BB;
    }
    bs_setState(self, next_state);
}

void bskazjump_exit(PlayerState *self) {
    player_enableCollision(self);
    _bskaz_end(self);
}

s32 bskazjump_stateE1_getScript(s32 idx) {
    return D_80800C60_bskazjump[idx];
}

void bskazjump_resetTilt(PlayerState *self) {
    player_resetPitchAndRoll(self);
    player_setModelOffsetY(self, 0);
    basfx_stopLoopingSound(self);
    _bskaz_end(self);
}

void bskazjump_stateE0_init(PlayerState *self) {
    _bskaz_init(self);
    baanim_playForDuration_loop(self, 0x13C, 0.4);
    player_setUpdateTypes(self, 1, 1, 3, 6);
    player_setModelOffsetY(self, 60);
    if (player_getFallState(self) == 1) {
        _batimer_set(self, 0, 0.5);
        _batimer_set(self, 1, 0.41);
        basfx_playWithVolume(self, 0x4668, 1, 22000);
    } else {
        _batimer_set(self, 0, 0);
        _batimer_set(self, 1, 0.01);
    }
    self->unk15C.word = 1;
}

void bskazjump_stateE0_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_batimer_decrement(self, 1) != 0) {
        basfx_playWithVolume(self, 0x4667, 1, 32000);
    }
    _batimer_decrement(self, 0);
    _bskazmove_updateSpeed(self);
    if (_batimer_isZero(self, 1) != 0) {
        bapitch_setIdeal(self, bapitch_getIdeal(self) + 20.0f);
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_160;
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_176;
    }
    bs_setState(self, next_state);
}

s32 bskazjump_stateE0_getScript(s32 idx) {
    return D_80800C70_bskazjump[idx];
}
