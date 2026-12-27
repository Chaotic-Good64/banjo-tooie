#include "bs/mum/swim.h"

void bsmumswim_spawnBubbles(PlayerState *self) {
    f32 sp2C[3];
    s32 sp28;

    if (player_isOverWater(self) != 0) {
        if (rand_f() > 0.5f) {
            func_80092C00(self, sp2C);
        } else {
            func_80092C24(self, sp2C);
        }
        sp28 = player_spawnWaterBubbles(self, sp2C, 0.0f);
        particleEmitter_setVelocityRange(sp28, -60, -100, -60, 60, 0, 60);
        particleEmitter_emitN(sp28, 1);
    }
}

void bsmumswim_setSpeedFromStick(PlayerState *self) {
    f32 zone_position;

    zone_position = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(zone_position, 30.0f, 350.0f));
}

void bsmumswim_enter(PlayerState *self) {
    _bsmum_enter(self);
    if (bs_hasPreviousStateFlags(self, 1) == 0) {
        baphysics_set_gravity(self, 100.0f);
        baphysics_set_terminal_velocity(self, 133.33f);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setCollisionMode(self, 3);
    }
}

void bsmumswim_exit(PlayerState *self) {
    if (bs_hasNextStateFlags(self, 1) == 0) {
        baphysics_reset_terminal_velocity(self);
        baphysics_reset_gravity(self);
        player_setCollisionMode(self, 1);
        bastick_func_8009F2A4(self);
    }
    _bsmum_exit(self);
}

void bsmumswim_resetPhysics(PlayerState *self) {
    baphysics_reset_terminal_and_grav(self);
    player_setCollisionMode(self, 1);
    _bsmum_exit(self);
}

void bsmumswim_enterFall(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    f32 sp28;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsmum_enter(self);
    baphysics_set_gravity(self, 0.0f);
    baphysics_set_terminal_velocity(self, -399.99f);
    player_setCollisionMode(self, 3);
    baphysics_set_velocity_ease_rate(self, 2.0f);
    player_exitJiggyDance(self);
    sp28 = player_getPeakHeightAboveWater(self);
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, ASSET_9D_ANIM_BSMUMSWIM_UNKNOWN);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_setDuration(anim_ctrl, 1.2f);
    anctrl_setStart(anim_ctrl, 0.6412f);
    anctrl_start(anim_ctrl);
    self->unk16C = ml_map_f(sp28, 40.0f, 1000.0f, -300.0f, -1200.0f);
    baphysics_set_vertical_velocity(self, self->unk16C);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
}

void bsmumswim_updateFall(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp40[3];
    s32 sp3C;

    next_state = BS_STATE_0_INVALID;
    player_getCoords(self, sp40);
    sp40[1] += 60.0f;
    sp3C = player_spawnWaterBubbles(self, sp40, 20.0f);
    particleEmitter_setVelocityRange(sp3C, -30, -30, -30, 30, 30, 30);
    particleEmitter_emitN(sp3C, 1);
    if (self->unk16C < 0.0f) {
        self->unk16C += ml_max_f(mlAbsF( self->unk16C) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(self, self->unk16C);
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_F0;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_E5;
    }
    if (baphysics_get_vertical_velocity(self) >= 0.0f) {
        next_state = BS_STATE_F0;
    }
    bs_setState(self, next_state);
}

s32 bsmumswim_stateF4_getScript(s32 idx) {
    return D_80800B30_bsmumswim[idx];
}

void bsmumswim_enterIdle(PlayerState *self) {
    AnimCtrl *anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsmumswim_enter(self);
    anctrl_reset(anim_ctrl);
    if (bs_getPreviousState(self) == 0xF1) {
        anctrl_setTransitionDuration(anim_ctrl, 0.8f);
    }
    anctrl_setIndex(anim_ctrl, ASSET_9D_ANIM_BSMUMSWIM_UNKNOWN);
    anctrl_setDuration(anim_ctrl, 2.8f);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bacamctrl_setOverrideState(self, 8);
}

void bsmumswim_updateIdle(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f)) {
        player_spawnWaterRipple(self, 1);
    }
    if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f)) {
        bsmumswim_spawnBubbles(self);
    }
    if ((anctrl_isAt(anim_ctrl, 0.01f) != 0) || (anctrl_isAt(anim_ctrl, 0.2f) != 0) || (anctrl_isAt(anim_ctrl, 0.4f) != 0) || (anctrl_isAt(anim_ctrl, 0.6f) != 0) || (anctrl_isAt(anim_ctrl, 0.8f) != 0)) {
        basfx_playRandomPitchAndVolume(self, 0x678, 0.85f, 1.15f, 18000, 18000);
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1) {
        next_state = BS_STATE_F1;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_E5;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_E8;
    }
    bs_setState(self, next_state);
}

void bsmumswim_exitAndClearCamera(PlayerState *self) {
    bsmumswim_exit(self);
    bacamctrl_clearOverrideState(self);
}

s32 bsmumswim_stateF0_getScript(s32 idx) {
    return D_80800B40_bsmumswim[idx];
}

void bsmumswim_enterPaddle(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    f32 sp28;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (bs_getPreviousState(self) == 0xF0) {
        sp28 = 0.8f;
    } else {
        sp28 = 0.2f;
    }
    bsmumswim_enter(self);
    anctrl_reset(anim_ctrl);
    anctrl_setTransitionDuration(anim_ctrl, sp28);
    anctrl_setIndex(anim_ctrl, ASSET_9C_ANIM_BSMUMSWIM_UNKNOWN);
    anctrl_setStart(anim_ctrl, 0.8f);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    baanim_setUpdateType(self, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 30.0f, 350.0f, 1.0f, 0.5f);
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    yaw_setStickMode(self, 1);
    baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
}

void bsmumswim_updatePaddle(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(anim_ctrl, 0.38f) != 0) {
        player_spawnSplash(self, 1);
    }
    if (anctrl_isAt(anim_ctrl, 0.88f) != 0) {
        player_spawnSplash(self, 0);
    }
    if (anctrl_isAt(anim_ctrl, 0.2f) != 0) {
        basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
    }
    if (anctrl_isAt(anim_ctrl, 0.7f) != 0) {
        basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
    }
    bsmumswim_setSpeedFromStick(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        next_state = BS_STATE_F0;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_E5;
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_E8;
    }
    bs_setState(self, next_state);
}

void bsmumswim_stateF1_end(PlayerState *self) {
    bsmumswim_exit(self);
}

s32 bsmumswim_stateF1_getScript(s32 idx) {
    return D_80800B50_bsmumswim[idx];
}

void bsmumswim_stateF2_end(PlayerState *self) {
    _bsrest_resetOrientation(self);
    bsmumswim_exit(self);
}

void bsmumswim_stateF2_init(PlayerState *self) {
    bsmumswim_enter(self);
    _bsrest_startDefault(self);
}

void bsmumswim_updateRest(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        next_state = BS_STATE_F0;
    }
    bs_setState(self, next_state);
}

s32 bsmumswim_stateF2_getScript(s32 idx) {
    return D_80800B60_bsmumswim[idx];
}

void bsmumswim_startDroneMode(PlayerState *self) {
    bsmumswim_enter(self);
    _bsdrone_initMode(self);
}

void bsmumswim_updateDroneMode(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_badrone_isDryMode(self) != 0) {
        next_state = BS_STATE_E5;
    }
    _bsdrone_updateMode(self);
    bs_setState(self, next_state);
}

void bsmumswim_endDroneMode(PlayerState *self) {
    _bsdrone_endMode(self);
    bsmumswim_exit(self);
}

s32 bsmumswim_stateF3_getScript(s32 idx) {
    return D_80800B70_bsmumswim[idx];
}
