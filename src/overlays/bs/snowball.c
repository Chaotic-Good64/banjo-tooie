#include "bs/snowball.h"

extern s32 D_80800F30_bssnowball[];
extern s32 D_80800F84_bssnowball[];
extern s32 D_80801028_bssnowball[];
extern s32 D_80801054_bssnowball[];
extern s32 D_80801064_bssnowball[];
extern s32 D_80801074_bssnowball[];
extern s32 D_80801084_bssnowball[];
extern s32 D_80801094_bssnowball[];
extern s32 D_808010A4_bssnowball[];
extern s32 D_808010B4_bssnowball[];
extern s32 D_808010C4_bssnowball[];
extern s32 D_808010D4_bssnowball[];

f32 bssnowball_setAnimationTimer(PlayerState* self) {
    f32 sp20;
    f32 temp_f0;

    temp_f0 = ml_remainder_f(ml_map_f(_basnowball_getAngle(self), 0.0f, 360.0f, 0.0f, 1.0f), 1.0f);
    sp20 = temp_f0;
    baanim_setAnimTimer(self, temp_f0);
    return temp_f0;
}

void bssnowball_setSpeedFromStick(PlayerState* self, s32 arg1) {
    f32 sp24;

    sp24 = bastick_getZonePosition(self);
    if ((arg1 != 0) && (bakey_held(self, BUTTON_B) != 0)) {
        baphysics_set_target_horizontal_velocity(self, 1400.0f);
        _basnowball_enableStickSpeed(self);
        return;
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 30.0f, 700.0f));
}

BanjoStateId bssnowball_getInputState(PlayerState* self, BanjoStateId arg1)
{

    if (bainput_should_enter_first_person(self) != 0)
    {
        arg1 = _badrone_entrypoint_24(self);
    }

    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = 0x17F;
    }
    return arg1;
}

void bssnowball_setTurnSpeed(PlayerState* self) {
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 300.0f, 6.0f);
}

void bssnowball_exitSnowball(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_16_SNOWBALL) == 0) {
        player_setFlag(self, 1, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_popZone(self);
        baflag_clear(self, BA_FLAG_3);
        baflag_clear(self, BA_FLAG_4);
        _basnowball_reset(self);
        func_80092864(self, 1.0f);
    }
}

void bssnowball_enterSnowball(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_16_SNOWBALL) == 0) {
        _basnowball_init(self);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        baflag_set(self, BA_FLAG_3);
        baflag_set(self, BA_FLAG_4);
        player_setFlag(self, 1, 1);
        self->unk164.bytes[1] = 0;
        func_80092864(self, 1.0999908f);
    }
}

void bssnowball_update(PlayerState* self) {
    if (player_getTransformation(self) == TRANSFORM_2_SNOWBALL) {
        if (self->unk164.bytes[1] != 0) {
            _basnowball_setRollSpeed(self, 0.0f);
        }
        else {
            _basnowball_setRollSpeed(self, baphysics_get_horizontal_velocity(self));
        }
        if ((self->unk164.bytes[1] != 0) || (baphysics_get_target_horizontal_velocity(self) == 0.0f)) {
            _basnowball_setGrowthEnabled(self, 1);
        }
        else {
            _basnowball_setGrowthEnabled(self, 0);
        }
        _basnowball_update(self);
    }
}

void bssnowball_exitDeath(PlayerState* self)
{
    _basudie_clearDeathCamera(self);
    bssnowball_exitSnowball(self);
}

void bssnowball_state182_init(PlayerState* self) {
    f32 sp2C[3];
    s32 sp28;

    sp28 = func_800B53A4(0x32);
    bssnowball_enterSnowball(self);
    _basudie_startExplosiveDeath(self, 90.0f);
    player_getCoords(self, sp2C);
    basfx_playWorldSound(self, 0x694, 1.0f, 0x7FFF);
    basfx_playStateSoundSequence(self);
    particleEmitter_spawnFromCommands(&sp2C, NULL, 1.0f, 1, D_80801028_bssnowball);
    particleEmitter_spawnFromCommands(&sp2C, NULL, 1.0f, 1, D_80800F30_bssnowball);
    func_800BABB8(sp28, sp2C, sp2C, 1.0f, D_80800F84_bssnowball);
    _basnowball_spawnLandingEffects(self);
}

void bssnowball_updateExplosiveDeath(PlayerState* self)
{
    _basudie_updateExplosiveDeath(self);
}

s32 bssnowball_state182_getScript(s32 arg0) {
    return D_80801054_bssnowball[arg0];
}

void bssnowball_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bssnowball_exitSnowball(self);
}

void bssnowball_startDrone(PlayerState* self)
{
    bssnowball_enterSnowball(self);
    _bsdrone_initMode(self);
}

void bssnowball_state183_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bssnowball_update(self);
}

s32 bssnowball_state183_getScript(s32 arg0) {
    return D_80801064_bssnowball[arg0];
}

void bssnowball_exitJump(PlayerState* self) {
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bssnowball_exitSnowball(self);
}

void bssnowball_enterJump(PlayerState* self) {
    bssnowball_enterSnowball(self);
    baanim_playForDuration_loopSmooth(self, 0x5F, 10.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(self), 3);
    bssnowball_setTurnSpeed(self);
}

void bssnowball_updateJump(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssnowball_setSpeedFromStick(self, 1);
    bssnowball_setAnimationTimer(self);
    if (player_isAboutToLand(self, 0xC8) != 0) {
        player_tiltToFullFloorSlope(self, 0);
    }
    if (player_isStable(self) != 0) {
        player_resetStepFx(self);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        nextState = 0x17E;
    }
    bssnowball_update(self);
    bs_setState(self, nextState);
}

s32 bssnowball_state180_getScript(s32 arg0) {
    return D_80801074_bssnowball[arg0];
}

void bssnowball_startRoll(PlayerState* self) {
    s32 pad[2];
    f32 sp2C;

    bssnowball_enterSnowball(self);
    baanim_playForDuration_loopSmooth(self, 0x5F, 10.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(self), 3);
    bssnowball_setTurnSpeed(self);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bssnowball_setSpeedFromStick(self, 1);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -2400.0f);
    basfx_playNextSound(self, 1.35f, 1.45f);
}

void bssnowball_updateRoll(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssnowball_setSpeedFromStick(self, 1);
    bssnowball_setAnimationTimer(self);
    if ((bakey_released(self, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(self) > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    if (player_isAboutToLand(self, 0xC8) != 0) {
        player_tiltToFullFloorSlope(self, 0);
    }
    if (player_isStable(self) != 0) {
        player_resetStepFx(self);
        nextState = 0x17E;
    }
    bssnowball_update(self);
    bs_setState(self, nextState);
}

void bssnowball_exitFall(PlayerState* self) {
    baphysics_reset_gravity(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bssnowball_exitSnowball(self);
}

s32 bssnowball_state17F_getScript(s32 arg0) {
    return D_80801084_bssnowball[arg0];
}

void bssnowball_applyDefaultInterrupt(PlayerState* self)
{
    bainterrupt_applyDefaultReaction(self);
}

void bssnowball_state17E_end(PlayerState* self)
{
    bssnowball_exitSnowball(self);
}

void bssnowball_enterRoll(PlayerState* self) {
    bssnowball_enterSnowball(self);
    baanim_playForDuration_loopSmooth(self, 0x5F, 10.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    anctrl_setPlaybackType(baanim_getAnimCtrlPtr(self), 3);
    bssnowball_setTurnSpeed(self);
    self->unk164.bytes[0] = 0;
    self->unk174 = 1.0f;
}

void bssnowball_updateIdle(PlayerState* self) {
    BanjoStateId sp2C;
    f32 sp28;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f2;

    sp2C = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    bssnowball_setSpeedFromStick(self, 1);
    temp_f0 = bssnowball_setAnimationTimer(self);
    sp28 = temp_f0;
    if ((temp_f0 > 0.67f) && (self->unk174 < 0.67f)) {
        temp_f0_2 = ml_map_f(baphysics_get_horizontal_velocity(self), 0.0f, 700.0f, 0.9f, 1.1f);
        if (self->unk164.bytes[0] != 0) {
            var_f2 = temp_f0_2 - 0.1f;
        }
        else {
            var_f2 = temp_f0_2 + 0.1f;
        }
        basfx_playWorldSoundRandom(self, 0x5F2, var_f2 - 0.03f, var_f2 + 0.03f, 0x6D60);
        self->unk164.bytes[0] ^= 1;
    }
    self->unk174 = sp28;
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (_basnowball_getAngle(self) == 0.0f)) {
        sp2C = 0x17D;
    }
    if (player_shouldFall(self) != 0) {
        sp2C = 0x180;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        sp2C = 0x17F;
    }
    bssnowball_update(self);
    bs_setState(self, sp2C);
}

s32 bssnowball_state17E_getScript(s32 arg0) {
    return D_80801094_bssnowball[arg0];
}

void bssnowball_exitSpin(PlayerState* self) {
    _baspin_end(self);
    self->unk164.bytes[1] = 0;
    bssnowball_exitSnowball(self);
}

void bssnowball_startSpin(PlayerState* self) {
    bssnowball_enterSnowball(self);
    self->unk164.bytes[1] = 1;
    _basnowball_spawnLandingEffects(self);
    _baspin_start(self, 0x5E, 1.8f, 3, 0);
}

void bssnowball_updateSpin(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssnowball_update(self);
    if (_baspin_update(self) == 2) {
        nextState = 0x17D;
    }
    bs_setState(self, nextState);
}

s32 bssnowball_state181_getScript(s32 arg0) {
    return D_808010A4_bssnowball[arg0];
}

void bssnowball_state184_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bssnowball_exitSnowball(self);
}

void bssnowball_startBounce(PlayerState* self) {
    bssnowball_enterSnowball(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x5E, 0.5128f);
    anctrl_setAnimTimer(baanim_getAnimCtrlPtr(self), 0.1026f);
}

void bssnowball_updateBounce(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(self) != 0) {
        bssnowball_setSpeedFromStick(self, 0);
    }
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x17D;
    }
    bs_setState(self, nextState);
}

s32 bssnowball_state184_getScript(s32 arg0) {
    return D_808010B4_bssnowball[arg0];
}

void bssnowball_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bssnowball_exitSnowball(self);
}

void bssnowball_startRest(PlayerState* self)
{
    bssnowball_enterSnowball(self);
    _bsrest_startDefault(self);
}

void bssnowball_updateRest(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bssnowball_update(self);
    bs_setState(self, nextState);
}

s32 bssnowball_state185_getScript(s32 arg0) {
    return D_808010C4_bssnowball[arg0];
}

void bssnowball_exitBlink(PlayerState* self)
{
    bablink_stop(self);
    bssnowball_exitSnowball(self);
}

void bssnowball_enterIdle(PlayerState* self) {
    bssnowball_enterSnowball(self);
    baanim_playForDuration_loopSmooth(self, 0x5E, 1.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    bssnowball_setTurnSpeed(self);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bssnowball_updateWalk(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bssnowball_setSpeedFromStick(self, 1);
    player_tiltToFullFloorSlope(self, 0);
    if (player_shouldFall(self) != 0) {
        nextState = 0x180;
    }
    if (baphysics_get_target_horizontal_velocity(self) > 0.0f) {
        nextState = 0x17E;
    }
    nextState = bs_getStateFromPendingFlags(self, bssnowball_getInputState(self, nextState));
    bssnowball_update(self);
    bs_setState(self, nextState);
}

s32 bssnowball_entrypoint_11(s32 arg0) {
    return D_808010D4_bssnowball[arg0];
}
