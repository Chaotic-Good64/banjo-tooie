#include "common.h"

#include "bs/kaz/paddle.h"

extern s32 D_80800A50_bskazpaddle[];
extern s32 D_80800A60_bskazpaddle[];
extern s32 D_80800A70_bskazpaddle[];
extern s32 D_80800A80_bskazpaddle[];
extern s32 D_80800A90_bskazpaddle[];
extern s32 D_80800AA0_bskazpaddle[];

void bskazpaddle_exit(PlayerState *self) {
    if (bs_hasNextStateFlags(self, 1) == 0) {
        baphysics_reset_terminal_velocity(self);
        baphysics_reset_gravity(self);
        player_setCollisionMode(self, 1);
        bastick_func_8009F258(self);
        player_restoreSwimDepth(self);
        _bskaz_end(self);
    }
}

void bskazpaddle_enter(PlayerState *self) {
    if (bs_hasPreviousStateFlags(self, 1) == 0) {
        _bskaz_init(self);
        baphysics_set_gravity(self, 100);
        baphysics_set_terminal_velocity(self, 133.33);
        bastick_setZoneMax(self, 0, 0.03);
        bastick_setZoneMax(self, 1, 1);
        player_setCollisionMode(self, 3);
        player_overrideSwimDepth(self, 30, 50);
    }
}

void bskazpaddle_setSpeedFromStick(PlayerState *self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30, 350));
}

void bskazpaddle_resetPhysics(PlayerState *self) {
    baphysics_reset_terminal_and_grav(self);
    player_setCollisionMode(self, 1);
}

void bskazpaddle_enterFall(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 sp28;

    animCtrl = baanim_getAnimCtrlPtr(self);
    baphysics_set_gravity(self, 0);
    baphysics_set_terminal_velocity(self, -399.99);
    player_setCollisionMode(self, 3);
    baphysics_set_velocity_ease_rate(self, 2);
    player_exitJiggyDance(self);
    sp28 = player_getPeakHeightAboveWater(self);
    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, ASSET_139_ANIM_BSKAZPADDLE_UNKNOWN);
    anctrl_setPlaybackType(animCtrl, 2);
    anctrl_setDuration(animCtrl, 1.2);
    anctrl_setStart(animCtrl, 0.6412);
    anctrl_start(animCtrl);
    self->unk16C = ml_map_f(sp28, 40, 1000, -300, -1200.0f);
    baphysics_set_vertical_velocity(self, self->unk16C);
    player_setUpdateTypes(self, 1, 3, 3, 6);
}

void bskazpaddle_updateFall(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp40[3];
    s32 sp3C;

    next_state = BS_STATE_0_INVALID;
    player_getCoords(self, sp40);
    sp40[1] = sp40[1] + 60.0f;
    sp3C = player_spawnWaterBubbles(self, sp40, 20);
    particleEmitter_setVelocityRange(sp3C, -30, -30, -30, 30, 30, 30);
    particleEmitter_emitN(sp3C, 1);
    if (self->unk16C < 0.0f) {
        self->unk16C += ml_max_f(mlAbsF(self->unk16C) * 0.1f, 50);
        baphysics_set_vertical_velocity(self, self->unk16C);
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_15D;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (baphysics_get_vertical_velocity(self) >= 0.0f) {
        next_state = BS_STATE_15D;
    }
    bs_setState(self, next_state);
}

s32 bskazpaddle_state160_getScript(s32 idx) {
    return D_80800A50_bskazpaddle[idx];
}

void bskazpaddle_spawnBubbles(PlayerState *self, f32 arg1[3]) {
    s32 sp2C;

    sp2C = player_spawnWaterBubbles(self, arg1, 40);
    particleEmitter_setVelocityRange(sp2C, 0, 100, 0, 0, 100, 0);
    particleEmitter_emitN(sp2C, 1);
}

void bskazpaddle_state15E_end(PlayerState *self) {
    bskazpaddle_exit(self);
}

void bskazpaddle_enterPaddle(PlayerState *self) {
    bskazpaddle_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_139_ANIM_BSKAZPADDLE_UNKNOWN, 0.7);
    baanim_setUpdateType(self, 2);
    baanim_setDurationRange(self, 0.3, 1.5);
    baanim_setSpeedDurationRange(self, 30, 350, 1, 0.5f);
    yaw_setUpdateType(self, 3);
    yaw_setVelocityBounded(self, 500, 5);
    yaw_setStickMode(self, 1);
    baphysics_set_type(self, 2);
}

void bskazpaddle_updatePaddle(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 sp24[3];

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    func_80092C24(self, sp24);
    bskazpaddle_spawnBubbles(self, sp24);
    func_80092C00(self, sp24);
    bskazpaddle_spawnBubbles(self, sp24);
    if (anctrl_isAt(animCtrl, 0.2) != 0) {
        basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
    }
    if (anctrl_isAt(animCtrl, 0.7) != 0) {
        basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
    }
    bskazpaddle_setSpeedFromStick(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        next_state = BS_STATE_15D;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_15F;
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_BD_KAZ_JUMP;
    }
    bs_setState(self, next_state);
}

s32 bskazpaddle_state15E_getScript(s32 idx) {
    return D_80800A60_bskazpaddle[idx];
}

void bskazpaddle_exitAndClearCamera(PlayerState *self) {
    bskazpaddle_exit(self);
    bacamctrl_clearOverrideState(self);
}

void bskazpaddle_enterIdle(PlayerState *self) {
    bskazpaddle_enter(self);
    baanim_playForDuration_loopSmooth(self, ASSET_139_ANIM_BSKAZPADDLE_UNKNOWN, 2.8);
    player_setUpdateTypes(self, 1, 3, 3, 2);
    yaw_setVelocityBounded(self, 500, 5);
    baphysics_set_target_horizontal_velocity(self, 0);
    bacamctrl_setOverrideState(self, 8);
}

void bskazpaddle_updateIdle(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f)) {
        player_spawnWaterRipple(self, 1);
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1) {
        next_state = BS_STATE_15E;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_15F;
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_BD_KAZ_JUMP;
    }
    bs_setState(self, next_state);
}

s32 bskazpaddle_state15D_getScript(s32 idx) {
    return D_80800A70_bskazpaddle[idx];
}

void bskazpaddle_state15F_end(PlayerState *self) {
    bskazpaddle_exit(self);
}

void bskazpaddle_enterAction(PlayerState *self) {
    bskazpaddle_enter(self);
    baanim_playForDuration_onceSmooth(self, ASSET_13A_ANIM_BSKAZPADDLE_UNKNOWN, 2.4);
    player_setUpdateTypes(self, 1, 3, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0);
}

void bskazpaddle_updateAction(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.9) != 0) {
        next_state = BS_STATE_15D;
    }
    bs_setState(self, next_state);
}

s32 bskazpaddle_state15F_getScript(s32 idx) {
    return D_80800A80_bskazpaddle[idx];
}

void bskazpaddle_state65_end(PlayerState *self) {
    _bsrest_resetOrientation(self);
    bskazpaddle_exit(self);
}

void bskazpaddle_state65_init(PlayerState *self) {
    bskazpaddle_enter(self);
    _bsrest_startDefault(self);
}

void bskazpaddle_updateRest(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        next_state = _bsrest_getNextState(self);
    }
    bs_setState(self, next_state);
}

s32 bskazpaddle_state65_getScript(s32 idx) {
    return D_80800A90_bskazpaddle[idx];
}

void bskazpaddle_startDroneMode(PlayerState *self) {
    bskazpaddle_enter(self);
    _bsdrone_initMode(self);
}

void bskazpaddle_updateDroneMode(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_badrone_isDryMode(self) != 0) {
        next_state = BS_STATE_BB;
    }
    _bsdrone_updateMode(self);
    bs_setState(self, next_state);
}

void bskazpaddle_endDroneMode(PlayerState *self) {
    _bsdrone_endMode(self);
    bskazpaddle_exit(self);
}

s32 bskazpaddle_state66_getScript(s32 idx) {
    return D_80800AA0_bskazpaddle[idx];
}
