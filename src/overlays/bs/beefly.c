#include "bs/beefly.h"

extern s32 D_80800DC0_bsbeefly;
extern s32 D_80800DE8_bsbeefly;
extern s32 D_80800E18_bsbeefly[];
extern s32 D_80800E50_bsbeefly[];
extern s32 D_80800E60_bsbeefly[];
extern s32 D_80800E70_bsbeefly[];
extern s32 D_80800E80_bsbeefly[];
extern f32 D_80800E28_bsbeefly[5];
extern f32 D_80800E3C_bsbeefly[5];

/* .code */

void bsbeefly_spawnParticles(PlayerState* self) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    sp24[0] += rand_fBounded(-30.0f, 30.0f);
    sp24[1] += 30.0f + rand_fBounded(0, 30.0f);
    sp24[2] += rand_fBounded(-30.0f, 30.0f);
    particleEmitter_spawnFromCommands(sp24, 0, 1.0f, 1, &D_80800DC0_bsbeefly);
}

void bsbeefly_spawnWeatherParticles(PlayerState* self) {
    f32 sp24[3];
    s32 sp20;

    sp20 = graphics_getWeatherEmitter(0x22);
    player_getCoords(self, sp24);
    sp24[1] += 45.0f;
    func_800BABB8(sp20, sp24, 0, 1.0f, &D_80800DE8_bsbeefly);
}

void bsbeefly_enterLaunch(PlayerState* self) {
    _bsbee_enter(self);
    baanim_playForDuration_once(self, 0x1DF, 1.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    baphysics_set_gravity(self, -1200.0f);
    self->unk15C.word = 0;
}

void bsbeefly_updateLaunch(PlayerState* self) 
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsbee_end(self);
    switch (self->unk15C.word) 
    {
        case 0:
            if (anctrl_isAt(anim_ctrl, 0.266f)) 
            {
                baphysics_set_vertical_velocity(self, 1600.0f);
                basfx_play(self, 0x406, 0.7f);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            bsbeefly_spawnParticles(self);
            if (anctrl_isStopped(anim_ctrl)) {
                baanim_playForDuration_loopSmooth(self, 0x1DC, 0.38f);
            }
            if (baphysics_get_vertical_velocity(self) < 0.0f) {
                next_state = 0x8C;
            }
            break;
    }
    bs_setState(self, next_state);
}

void bsbeefly_exitBeeMode(PlayerState* self)
{
    _bsbee_exit(self);
}

s32 bsbeefly_state8B_getScript(s32 arg0) {
    return D_80800E18_bsbeefly[arg0];
}

void bsbeefly_exit(PlayerState* self) {
    if (bs_hasStateFlags(self, bs_getNextState(self), 0x4000) == 0) {
        player_setModelOffsetY(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_setIdeal(self, 0.0f);
        bacamctrl_clearOverrideState(self);
        baphysics_reset_gravity(self);
        baphysics_reset_terminal_velocity(self);
        _baboost_setEnabled(self, 0);
        _babuzz_freeSound(self);
        _babee_popFireSettings(self);
        _bafly_freeSound(self);
        _bafpctrl_setFirstPersonState(self, 0);
        player_setFlag(self, 1, 1);
    }
}

void bsbeefly_enter(PlayerState* self) {
    if (bs_hasStateFlags(self, bs_getPreviousState(self), 0x4000) == 0) {
        _bafly_init(self);
        _babee_pushFireSettings(self);
        _babee_setFireSettings(self, 6000.0f, 0.2f, 12000.0f);
        player_setModelOffsetY(self, 65.0f);
        yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
        baroll_setAngularVelocity(self, 500.0f, 2.0f);
        _bafly_updateTurnSpeed(self);
        baphysics_set_gravity(self, -300.0f);
        baphysics_set_terminal_velocity(self, -99.9f);
        _baboost_reset(self);
        _baboost_setEnabled(self, 1);
        _babuzz_initSound(self);
        _bafpctrl_setFirstPersonState(self, 1);
    }
}

void bsbeefly_updateSteering(PlayerState* self) {
    f32 sp34;
    f32 sp30;
    f32 sp28[3];
    f32 var_f0;

    sp28[1] = bastick_getX(self);
    _ncbafly_entrypoint_4(bacamctrl_getPlayerCamera(self), 2.0f, 2000.0f, 350.0f);
    if (bakey_held(self, BUTTON_R)) {
        yaw_setVelocityBounded(self, 500.0f, 30.0f);
        sp30 = 6.0f;
        var_f0 = 85.0f;
    } else {
        yaw_setVelocityBounded(self, 500.0f, 2.0f);
        sp30 = 3.0f;
        var_f0 = 65.0f;
    }
    baroll_setIdeal(self, ml_map_f(sp28[1], -1.0f, 1.0f, -var_f0, var_f0));
    sp34 = ml_map_f(sp28[1], -1.0f, 1.0f, sp30, -sp30);
    sp34 *= _bafpctrl_getZoomTurnScale(self);
    yaw_setIdeal(self, yaw_getIdeal(self) + sp34);
}

void bsbeefly_handleInterrupt(PlayerState* self) {
    if (bs_getInterruptType(self) == 0x18) {
        _baboost_addBoost(self, 1.0f);
        bs_setInterruptResponse(self, 2);
        return;
    }
    bainterrupt_applyDefaultReaction(self);
}

void bsbeefly_enterFlight(PlayerState* self) {
    s32 sp34;
    f32 sp2C[2];

    _bsbee_enter(self);
    sp34 = bs_getPreviousState(self);
    baanim_playForDuration_loopSmooth(self, 0x1DC, 0.38f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    if (baflag_isTrue(self, BA_FLAG_9) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, 600.0f);
    }
    sp2C[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C[0], baphysics_get_target_horizontal_velocity(self));
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bacamctrl_setOverrideState(self, 0x16);
    bsbeefly_enter(self);
    if (sp34 != 0x8B) {
        _baboost_addBoost(self, 1.0f);
        self->unk15C.word = 0;
        return;
    }
    self->unk15C.word = 1;
}

void bsbeefly_updateFlight(PlayerState* self) {
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;
    s32 flap_count;
    f32 volume;
    f32 pitch;
    f32 var_f0;
    f32 var_f2_3;
    f32 angle_degrees;
    f32 *sp30; // used

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsbee_end(self);
    _bafly_updateTurnSpeed(self);
    bsbeefly_updateSteering(self);
    _bafly_updatePitchFromStick(self, 300.0f, 80.0f);
    _bafly_updateSound(self);
    bapitch_get(self);
    if (bakey_pressed(self, BUTTON_A)
        && (player_getCoordVertical(self) < 27500.0f)) // playerPosition_getY
    {
        _baboost_addBoost(self, 1.0f); // baflap_add()
    }
    if ((_baboost_countActiveBoosts(self) == 0) && player_inWater(self)) {
        _baboost_addBoost(self, 1.0f); // baflap_add()
    }
    flap_count = _baboost_countActiveBoosts(self); // baflap_getCount()
    anctrl_setDuration(anim_ctrl, D_80800E28_bsbeefly[flap_count]);
    sp30 = &D_80800E3C_bsbeefly[flap_count];
    volume = 0.9f;
    volume += *sp30;
    pitch = bapitch_get(self); // pitch_get
    var_f2_3 = 0.0f;
    if (baphysics_get_vertical_velocity(self) < 0/*.0f*/) {
        if (pitch < 300.0f) {
            // ml_map_f
            var_f2_3 = ml_map_f(pitch, 0/*.0f*/, 80.0f, 0.0f, 0.23f);
        }
        if (pitch > 80.0f) {
            // ml_map_f
            var_f2_3 = ml_map_f(pitch, 300.0f, 360.0f, -0.2f, 0.0f);
        }
    }
    volume += var_f2_3;
    if ((flap_count == 0) && bakey_held(self, BUTTON_B)) {
        volume += 0.12f;
    }
    _babuzz_setTargetVolume(self, volume);
    _babuzz_updateSound(self);
    switch (self->unk15C.word) {                            /* irregular */
        case 0:
            if ((s32)sp30 != (s32)&D_80800E3C_bsbeefly)
            {
                self->unk15C.word = 1;
            }
            break;
        case 1:
            // bapitch_getIdeal -> pitch_getIdeal()
            // ml_normalizeAngle -> mlNormalizeAngle
            angle_degrees = ml_normalizeAngle_f(bapitch_getIdeal(self) - 30.0f);
            if ((angle_degrees > 80.0f) && (angle_degrees < 300.0f)) {
                angle_degrees = 300.0f;
            }
            bapitch_setIdeal(self, angle_degrees);
            _bafly_updateFastTurnSpeed(self);
            if (flap_count != 0) {
                baphysics_set_vertical_velocity(self, (f32) flap_count * 400.0f);
                bsbeefly_spawnParticles(self);
            }
            if ((s32)sp30 == (s32)&D_80800E3C_bsbeefly) {
                _bafly_updateTurnSpeed(self);
                self->unk15C.word = 0;
            }
            break;
    }
    if (bakey_held(self, BUTTON_B)) {
        var_f0 = -1500.0f;
        var_f2_3 = -1800.0f;
    } else {
        var_f0 = -700.0f;
        var_f2_3 = -1000.0f;
    }
    _bafly_updatePhysics(self, 300.0f, 80.0f, 600.0f, -300.0f, -99.9f, var_f0, var_f2_3);
    if (bakey_held(self, BUTTON_B)) {
        bsbeefly_spawnWeatherParticles(self);
        baphysics_set_target_horizontal_velocity(self, baphysics_get_target_horizontal_velocity(self) * 3.5f);
    }
    if (bakey_held(self, BUTTON_Z)) {
        _babee_fireStinger(self);
    }
    if (_bafly_canStart(self) && !player_inWater(self)) {
        next_state = 0x85; // Bee Idle?
    }
    _baboost_updateTimers(self);
    bs_setState(self, next_state);
}

void bsbeefly_exitBeeFlight(PlayerState* self)
{
    bsbeefly_exit(self);
    _bsbee_exit(self);
}

s32 bsbeefly_state8C_getScript(s32 arg0) {
    return D_80800E50_bsbeefly[arg0];
}

void bsbeefly_enterRest(PlayerState* self)
{
    _bsbee_enter(self);
    bsbeefly_enter(self);
    _bsrest_startDefault(self);
    baphysics_set_gravity(self, 0.0f);
    baphysics_set_velocity(self, NULL);
}

void bsbeefly_state8D_update(PlayerState* self) {
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    _bsbee_end(self);
    if (_bsrest_isReleasedDefault(self) != 0) {
        sp1C = 0x8C;
    }
    bs_setState(self, sp1C);
}

void bsbeefly_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbeefly_exit(self);
    _bsbee_exit(self);
}

s32 bsbeefly_state8D_getScript(s32 arg0) {
    return D_80800E60_bsbeefly[arg0];
}

void bsbeefly_resetGravity(PlayerState* self)
{
    _bafly_resetGravity(self);
    bsbeefly_exit(self);
    _bsbee_exit(self);
}

void bsbeefly_enterFlightAction(PlayerState* self) {
    _bsbee_enter(self);
    bsbeefly_enter(self);
    _bafly_startFlight(self, 0x1E0, 1.0f);
}

void bsbeefly_selectFlightEndState(PlayerState* self) {
    s32 sp1C;

    sp1C = 0;
    _bsbee_end(self);
    _bafly_selectFlightEndState(self, 0x8C, 0x85, &sp1C);
}

s32 bsbeefly_stateC0_getScript(s32 arg0) {
    return D_80800E70_bsbeefly[arg0];
}

void bsbeefly_state18C_end(PlayerState* self)
{
    _bafly_resetFlight(self);
    bsbeefly_exit(self);
    _bsbee_exit(self);
}

void bsbeefly_startDive(PlayerState* self) {
    _bsbee_enter(self);
    bsbeefly_enter(self);
    _bafly_startDive(self, 1, 0xD3, 1.2f);
}

void bsbeefly_selectLandingState(PlayerState* self) {
    _bsbee_end(self);
    _bafly_selectLandingState(self, 0x8C, 0x85);
}

s32 bsbeefly_state18C_getScript(s32 arg0) {
    return D_80800E80_bsbeefly[arg0];
}
