#include "bs/mum.h"

void bsmum_updateSpeed(PlayerState *self);

void bsmum_playSound(PlayerState *self) {
    basfx_play(self, 0x511, rand_fBounded(0.8f, 1.1f));
}

void bsmum_playRandomSound(PlayerState *self) {
    if (rand_f() < 0.5f) {
        basfx_play(self, 0x50F, 1.0f);
        return;
    }

    basfx_play(self, 0x510, 1.0f);
}

void bsmum_handleInterrupt(PlayerState *self) {
    s32 temp_v0;

    if (bs_getInterruptType(self) == 0x43) {
        temp_v0 = bs_getCurrentState(self);
        if ((temp_v0 == 0xE5) || (temp_v0 == 0xE6) || (temp_v0 == 0xE7) || (temp_v0 == 0xF7)) {
            bs_setState(self, BS_STATE_11E);
            bs_setInterruptResponse(self, 2);
            return;
        }

        bs_setInterruptResponse(self, 1);
        return;
    }

    bainterrupt_applyDefaultReaction(self);
}

void bsmum_updateDrone(PlayerState *self) {
    if (bs_getInterruptType(self) == 0x3F) {
        bainterrupt_applyDefaultReaction(self);
    }

    _bsdrone_updateOptional(self);
}

void bsmum_exit(PlayerState *self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_6_MUMBO) != 0) {
        return;
    }
    
    player_setFlag(self, 1, 0);
    player_restoreHitSpheres(self);
    bastick_resetZones(self);
    player_setModelScale(self, 1.0f);
    _bamum_setParticleMode(self, 0);
    func_80092864(self, 1.0f);
}

void bsmum_enter(PlayerState *self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_6_MUMBO) != 0) {
        return;
    }

    player_saveHitSpheres(self);
    player_setHitSphereRadius(self, 0, 38.0f);
    player_setHitSphereHeightOffset(self, 0, 15.0f);
    player_setHitSphereRadius(self, 1, 32.0f);
    player_setHitSphereHeightOffset(self, 1, 5.0f);
    player_setHitSphereModelPoint(self, 2, 0xA);
    bastick_func_8009F2A4(self);
    func_800A0DAC(self, 1);
    player_setModelScale(self, 0.5f);
    _bamum_setParticleMode(self, 1);
    player_setFlag(self, 1, 1);
    func_80092864(self, 2.399994f);
}

void bsmum_setDeathState(PlayerState *self, s32 arg1) {
    AnimCtrl *anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    self->unk15C.word = arg1;
    switch (self->unk15C.word) {                                 
        case 0:
            _basudie_endDeath(self);
            return;
        case 1:
            self->unk16C = 250.0f;
            _basudie_startFall(self, 250.0f, 520.0f, -1200.0f);
            anctrl_reset(anim_ctrl);
            anctrl_setSmoothTransition(anim_ctrl, 0);
            anctrl_setIndex(anim_ctrl, ASSET_B8_ANIM_BSMUM_UNKNOWN);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.4359f);
            anctrl_setDuration(anim_ctrl, 1.9f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            basfx_play(self, 0x50E, 1.0f);
            return;
        case 2:
            baanim_setEnd(self, 0.812f);
            basfx_playSecondWithVolume(self, 0x417, 0.8f, 18000);
            bsmum_playRandomSound(self);
            baphysics_set_vertical_velocity(self, 400.0f);
            return;
        case 3:
            baanim_setEnd(self, 1.0f);
            basfx_playSecondWithVolume(self, 0x417, 0.8f, 18000);
            bsmum_playRandomSound(self);
            return;
    }
}

void bsmum_endDeath(PlayerState *self) {
    bsmum_setDeathState(self, 0);
    bsmum_exit(self);
}

void bsmum_startDeath(PlayerState *self) {
    bsmum_enter(self);
    self->unk15C.word = 0;
    bsmum_setDeathState(self, 1);
}

void bsmum_updateDeath(PlayerState *self) {
    _basudie_updateDeath(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.word) {
        case 1:
            if (player_isStable(self) != 0) {
                bsmum_setDeathState(self, 2);
            }
            return;
        case 2:
            if (player_isStable(self) != 0) {
                bsmum_setDeathState(self, 3);
            }
            break;
        case 3:
            if (self->unk16C > 0.0f) {
                self->unk16C = ml_max_f(0.0f, self->unk16C - 10.0f);
            }
            break;
    }
}

s32 bsmum_stateEB_getScript(s32 idx) {
    return D_80801140_bsmum[idx];
}

void bsmum_endDrone(PlayerState *self) {
    _bsdrone_endMode(self);
    bsmum_exit(self);
}

void bsmum_startDrone(PlayerState *self) {
    bsmum_enter(self);
    _bsdrone_initMode(self);
}

void bsmum_updateDroneMode(PlayerState *self) {
    _bsdrone_updateMode(self);
}

s32 bsmum_stateF5_getScript(s32 idx) {
    return D_80801150_bsmum[idx];
}

void bsmum_endJump(PlayerState *self) {
    bsmum_exit(self);
}

void bsmum_startJump(PlayerState *self) {
    bsmum_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_BB_ANIM_BSMUM_UNKNOWN, 0.6f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    self->unk15C.word = 0;
}

void bsmum_updateJump(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp28[3];

    next_state = BS_STATE_0_INVALID;
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    } else {
        bsmum_updateSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp28);
    switch (self->unk15C.word) {
        case 1:
            break;
        case 0:
            if (player_isAboutToLand(self, 0x5A) != 0) {
                self->unk15C.word = 1;
            }
            break;
    }
    if (baflag_isFalse(self, BA_FLAG_F) != 0) {
        if (func_8008E260(self) != 0) {
            next_state = BS_STATE_EE;
        }
        if (player_inWater(self) != 0) {
            next_state = BS_STATE_F4;
        }
    } else if (player_inWater(self) != 0) {
        player_exitJiggyDance(self);
    }
    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        baanim_playForDuration_onceSmoothStartingAt(self, ASSET_BD_BSMUM_ANIM_UNKNOWN, 0.5f, 0.65f);
        next_state = BS_STATE_EF;
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateE9_getScript(s32 idx) {
    return D_80801160_bsmum[idx];
}

void bsmum_setJumpState(PlayerState *self, s32 arg1) {
    AnimCtrl *anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    self->unk15C.word = arg1;
    switch (arg1) {
        case 1:
            anctrl_reset(anim_ctrl);
            anctrl_setIndex(anim_ctrl, ASSET_BD_BSMUM_ANIM_UNKNOWN);
            anctrl_setDuration(anim_ctrl, 1.2f);
            anctrl_setTransitionDuration(anim_ctrl, 0.134f);
            anctrl_setStart(anim_ctrl, 0.144f);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.57f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
            }
            baphysics_set_target_yaw(self, yaw_getIdeal(self));
            bsmum_updateSpeed(self);
            baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
            baphysics_set_vertical_velocity(self, 710.0f);
            baphysics_set_gravity(self, -1350.0f);
            bsmum_playSound(self);
            break;
        case 2:
            baanim_setEndAndDuration(self, 0.6064f, 8.0f);
            break;
        case 3:
            baanim_setEndAndDuration(self, 1.0f, 1.3f);
            break;
        case 4:
            baanim_setEndAndDuration(self, 1.0f, 0.9f);
            break;
        case 0:
            baphysics_reset_gravity(self);
            break;
    }
}

void bsmum_stateE8_end(PlayerState *self) {
    bsmum_exit(self);
    bsmum_setJumpState(self, 0);
    if (bs_getNextState(self) == BS_STATE_EF) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
}

void bsmum_stateE8_init(PlayerState *self) {
    bsmum_enter(self);
    self->unk15C.word = 0;
    bsmum_setJumpState(self, 1);
}

void bsmum_stateE8_update(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *anim_ctrl;
    f32 sp24[3];

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (baflag_isTrue(self, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(self);
    } else {
        bsmum_updateSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp24);
    if (((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f)) || (player_canFullJump(self) == 0)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 3:
        case 4:
            break;
        case 1:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsmum_setJumpState(self, 2);
            }
            if (player_isAboutToLand(self, 0x82) != 0) {
                bsmum_setJumpState(self, 4);
            }
            break;
        case 2:
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_E9;
            }
            if (player_isAboutToLand(self, 0x5A) != 0) {
                bsmum_setJumpState(self, 3);
            }
            break;
    }
    if (func_8008E260(self) != 0) {
        next_state = BS_STATE_EE;
    }
    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        next_state = BS_STATE_EF;
    }
    if ((sp24[1] < 0.0f) && (player_inWater(self) != 0)) {
        next_state = BS_STATE_F4;
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateE8_getScript(s32 idx) {
    return D_80801170_bsmum[idx];
}

void bsmum_endBounce(PlayerState *self) {
    _babounce_restorePhysics(self);
    bsmum_exit(self);
}

void bsmum_startBounce(PlayerState *self) {
    bsmum_enter(self);
    _babounce_start(self, 1);
    _babounce_startAnimation(self, 0xB7, 0.5569f);
}

void bsmum_updateBounce(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.5f) != 0) {
        baeyes_open(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        next_state = BS_STATE_E5;
    }
    if ((player_inWater(self) != 0) && (baphysics_get_vertical_velocity(self) <= 0.0f)) {
        next_state = BS_STATE_F4;
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateEA_getScript(s32 idx) {
    return D_80801180_bsmum[idx];
}

void bsmum_stateEC_end(PlayerState *self) {
    _babounce_restorePhysics(self);
    bsmum_exit(self);
}

void bsmum_stateEC_init(PlayerState *self) {
    bsmum_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0xB7, 0.5569f);
}

void bsmum_stateEC_update(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_babounce_updateAnimation(self) != 0) {
        next_state = BS_STATE_E5;
    }
    if ((player_inWater(self) != 0) && (baphysics_get_vertical_velocity(self) <= 0.0f)) {
        next_state = BS_STATE_F4;
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateEC_getScript(s32 idx) {
    return D_80801190_bsmum[idx];
}

void bsmum_endRest(PlayerState *self) {
    _bsrest_resetOrientation(self);
    bsmum_exit(self);
}

void bsmum_startRest(PlayerState *self) {
    bsmum_enter(self);
    _bsrest_startDefault(self);
}

void bsmum_updateRest(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        next_state = _bsrest_getNextState(self);
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateF6_getScript(s32 idx) {
    return D_808011A0_bsmum[idx];
}

void bsmum_updateSpeed(PlayerState *self) {
    f32 zone_position;
    s32 stick_zone;
    s32 pad0[3];
    f32 min_velocity;

    zone_position = bastick_getZonePosition(self);
    stick_zone = bastick_getZone(self);
    if ((player_should_wade(self) != 0) && (player_isStable(self) != 0)) {
        if (stick_zone == BS_STICK_ZONE_ID_0) {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            return;
        }
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(bastick_distance(self), 30.0f, 150.0f));
        return;
    }
    switch (stick_zone) {
        case BS_STICK_ZONE_ID_0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            return;
        case BS_STICK_ZONE_ID_1:
            min_velocity = _bsmummove_getMinSpeed(self);
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(zone_position, min_velocity, _bsmummove_getWalkSpeed(self)));
            return;
        case BS_STICK_ZONE_ID_2:
            min_velocity = _bsmummove_getWalkSpeed(self);
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(zone_position, min_velocity, _bsmummove_getRunSpeed(self)));
            return;
    }
}

void bsmum_endFall(PlayerState *self) {
    bsmum_exit(self);
    player_resetPitchAndRoll(self);
    player_setModelOffsetY(self, 0.0f);
    basfx_stopLoopingSound(self);
}

void bsmum_startFall(PlayerState *self) {
    bsmum_enter(self);
    baanim_playForDuration_loop(self, 0xBC, 0.35f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    player_setModelOffsetY(self, 60.0f);
    basfx_playWithVolume(self, 0x5A3, 1.0f, 0x7FFF);
}

void bsmum_updateFall(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsmum_updateSpeed(self);
    if (player_isAboutToLand(self, 0x190) != 0) {
        bapitch_setIdeal(self, 180.0f);
    } else {
        bapitch_setIdeal(self, bapitch_getIdeal(self) + 20.0f);
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_F4;
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_FF;
    }
    bs_setState(self, next_state);
}

s32 bsmum_stateEE_getScript(s32 idx) {
    return D_808011B0_bsmum[idx];
}
