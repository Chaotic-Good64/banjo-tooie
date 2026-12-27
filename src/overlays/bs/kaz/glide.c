#include "common.h"

#include "bs/kaz/glide.h"

void bskazglide_exit(PlayerState *self) {
    if (bs_hasNextStateFlags(self, 0x200) == 0) {
        baphysics_reset_gravity(self);
        baphysics_reset_terminal_velocity(self);
        player_setModelOffsetY(self, 0);
        player_resetPitchAndRoll(self);
        yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
        player_resetBodySize(self);
        player_setCollisionMode(self, 1);
        bacamctrl_clearOverrideState(self);
        _bafly_freeSound(self);
        _bskaz_end(self);
    }
}

void bskazglide_enter(PlayerState *self) {
    if (bs_hasPreviousStateFlags(self, 0x200) == 0) {
        _bskaz_init(self);
        _bafly_init(self);
        _bafly_setSoundMode(self, 0);
        player_setModelOffsetY(self, 60);
        yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
        yaw_setVelocityBounded(self, 500, 2);
        baroll_setAngularVelocity(self, 500, 2);
        bapitch_setAngularVelocity(self, 500, 1.2);
        baphysics_set_gravity(self, -300);
        baphysics_set_terminal_velocity(self, -50.0f);
        player_setBodySize(self, 60, 45);
        player_setCollisionMode(self, 4);
        bacamctrl_setOverrideState(self, 0x17);
        baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
        baflag_clear(self, BA_FLAG_5_HAS_PECKED);
    }
}

void bskazglide_handleInterrupt(PlayerState *self) {
    if (bs_getInterruptType(self) == 0x23) {
        bainterrupt_setPositionFromSource(self, 1);
        bs_setState(self, BS_STATE_15B);
        bs_setInterruptResponse(self, 2);
        return;
    }
    bainterrupt_applyDefaultReaction(self);
}

void bskazglide_setInterruptResponse(PlayerState *self) {
    if (bs_getInterruptType(self) == 0x23) {
        bs_setInterruptResponse(self, 2);
        return;
    }
    bainterrupt_applyDefaultReaction(self);
}

void bskazglide_stateBE_end(PlayerState *self) {
    bskazglide_exit(self);
}

void bskazglide_enterGlide(PlayerState *self) {
    s32 sp2C;
    s32 isAboveMaximumVelocity;

    bskazglide_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_13D_ANIM_KAZGLIDE_UNKNOWN, 0.8f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    if (baflag_isTrue(self, BA_FLAG_9) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, 600.0f);
    }

    sp2C = player_getHeightAboveGroundOrWater(self) < 100.0f;
    isAboveMaximumVelocity = baphysics_get_vertical_velocity(self) > 150;
    if (sp2C || isAboveMaximumVelocity) {
        baphysics_set_vertical_velocity(self, 150);
    }

    _batimer_set(self, 0, 0.38);
    self->unk15C.bytes[1] = 0;
    self->unk15C.bytes[0] = 0;
}

void bskazglide_update(PlayerState *self) {
    BanjoStateId next_state;
    s32 sp30;

    next_state = BS_STATE_0_INVALID;
    _batimer_decrement(self, 0);
    if (_batimer_get(self, 0) == 0.0f) {
        sp30 = 1;
    } else {
        sp30 = 0;
    }
    _bafly_updateYawRoll(self);
    _bafly_updatePitchFromStick(self, 300, 80);
    _bafly_updateSound(self);
    _bafly_updatePhysics(self, 300, 80, 600, -300.0f, -50.0f, -700.0f, -1000.0f);
    if ((player_isAboutToLand(self, 0x28) != 0) || ((bakey_released(self, BUTTON_Z) != 0) && (sp30 != 0))) {
        next_state = BS_STATE_DF;
    }
    if (sp30 != 0) {
        if ((bainput_should_feathery_flap(self) != 0) || (self->unk15C.bytes[0] != 0)) {
            next_state = BS_STATE_15C;
        }
        if ((bainput_func_80097FB8(self) != 0) || (self->unk15C.bytes[1] != 0)) {
            next_state = BS_STATE_C4;
        }
    } else {
        if (bainput_should_feathery_flap(self) != 0) {
            self->unk15C.bytes[0] = 1U;
            self->unk15C.bytes[1] = 0U;
        }
        if (bainput_func_80097FB8(self) != 0) {
            self->unk15C.bytes[0] = 0U;
            self->unk15C.bytes[1] = 1U;
        }
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

s32 bskazglide_stateBE_getScript(s32 idx) {
    return D_80800AB0_bskazglide[idx];
}

void bskazglide_restorePhysics(PlayerState *self) {
    baphysics_reset_terminal_and_grav(self);
    player_enableCollision(self);
    player_startDamageTimer(self);
    bskazglide_exit(self);
}

void bskazglide_enterDive(PlayerState *self) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;

    bskazglide_enter(self);
    baanim_playForDuration_once(self, 0x11C, 1.1);
    basfx_playStateSoundSequence(self);
    player_getCoords(self, sp3C);
    func_800A32C4(self, sp30);
    ml_getYawBetweenIfDistinct(sp30, sp3C, &sp2C);
    yaw_setIdeal(self, ml_normalizeAngle_f(sp2C + 180.0f));
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, 400);
    baphysics_set_target_yaw(self, sp2C);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, 1, 1, 2, 3);
    baphysics_set_vertical_velocity(self, 800);
    baphysics_set_gravity(self, -1200);
    baphysics_set_terminal_velocity(self, -4000.0f);
    player_disableCollision(self);
}

void bskazglide_updateDive(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0) {
        next_state = BS_STATE_BE;
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_BB;
    }
    bs_setState(self, next_state);
}

s32 bskazglide_state15B_getScript(s32 idx) {
    return D_80800AC0_bskazglide[idx];
}

void bskazglide_exitDive(PlayerState *self) {
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    _bskaz_end(self);
}

void bskazglide_enterFall(PlayerState *self) {
    _bskaz_init(self);
    baanim_playForDuration_loopSmooth(self, 0x13E, 0.4);
    player_setUpdateTypes(self, 1, 1, 1, 2);
    baphysics_set_gravity(self, -1100);
    baphysics_set_vertical_velocity(self, 0);
    _batimer_set(self, 0, 1.7);
    baflag_set(self, 0x12);
}

void bskazglide_updateFall(PlayerState *self) {
    s32 sp34;
    BanjoStateId next_state;
    f32 sp2C;
    f32 temp_f0;

    sp34 = baanim_getAnimCtrlPtr(self);
    next_state = BS_STATE_0_INVALID;
    _bskazmove_updateSpeed(self);
    _batimer_decrement(self, 0);
    temp_f0 = _batimer_get(self, 0);
    sp2C = temp_f0;
    baphysics_set_terminal_velocity(self, ml_map_f(temp_f0, 0, 1.2, -1000, -10.0f));
    anctrl_setDuration(sp34, ml_map_f(sp2C, 0, 1.2, 0.7, 0.2f));
    if (anctrl_isAt(sp34, 0.65) != 0) {
        basfx_playSecondWithVolume(self, 0x3FF, rand_fBounded(0.92f, 1.08f), 9000);
    }
    if (anctrl_isAt(sp34, 0.72) != 0) {
        basfx_playWithVolume(self, 0x4431, rand_fBounded(0.95f, 1.05f), 17000);
    }
    if ((sp2C < 1.2f) && (bakey_released(self, 8) != 0)) {
        next_state = BS_STATE_DF;
    }
    if (player_isAboutToLand(self, 0x28) != 0) {
        next_state = BS_STATE_DF;
    }
    if (bainput_func_80097FB8(self) != 0) {
        next_state = BS_STATE_C4;
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

s32 bskazglide_state15C_getScript(s32 idx) {
    return D_80800AD0_bskazglide[idx];
}

void bskazglide_state18D_end(PlayerState *self) {
    bskazglide_exit(self);
}

void bskazglide_enterAim(PlayerState *self) {
    bskazglide_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_13D_ANIM_KAZGLIDE_UNKNOWN, 0.8);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
}

void bskazglide_updateAim(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (bs_isUncontrolled(self) == 0) {
        next_state = BS_STATE_BE;
    }
    bs_setState(self, next_state);
}

s32 bskazglide_state18D_getScript(s32 idx) {
    return D_80800AE0_bskazglide[idx];
}

void bskazglide_endDroneMode(PlayerState *self) {
    _bsdrone_endMode(self);
    bskazglide_exit(self);
}

void bskazglide_startDroneMode(PlayerState *self) {
    bskazglide_enter(self);
    _bsdrone_initMode(self);
}

void bskazglide_updateDroneMode(PlayerState *self) {
    _bsdrone_updateMode(self);
}

s32 bskazglide_state18E_getScript(s32 idx) {
    return D_80800AF0_bskazglide[idx];
}
