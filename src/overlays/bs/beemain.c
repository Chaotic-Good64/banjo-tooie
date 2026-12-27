#include "bs/beemain.h"

extern s32 D_80801260_bsbeemain[];
extern s32 D_80801270_bsbeemain[];
extern s32 D_80801280_bsbeemain[];
extern s32 D_80801290_bsbeemain[];
extern s32 D_808012A0_bsbeemain[];
extern s32 D_808012B0_bsbeemain[];
extern s32 D_808012C0_bsbeemain[];
extern s32 D_808012D0_bsbeemain[];
extern s32 D_808012E0_bsbeemain[];

/* .code */

void bsbeemain_playSound(PlayerState* self) {
    basfx_playWithVolume(self, 0x41F, 1.4f, 0x1F40);
}

void bsbeemain_playJumpSound(PlayerState* self) {
    basfx_playNextSound(self, 1.35f, 1.45f);
}

void bsbeemain_setSpeedFromStick(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 375.0f));
}

void bsbeemain_enterIdle(PlayerState* self) {
    _bsbee_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x1DE, 3.0f); // ASSET_1DE_ANIM_BEE_IDLE
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bsbeemain_updateIdle(PlayerState* self) {
    BanjoStateId var_s1;

    var_s1 = BS_STATE_0_INVALID;
    _bsbee_end(self);
    player_tiltToFullFloorSlope(self, 0);
    if (player_shouldFall(self) != 0) {
        var_s1 = 0x88;
    }
    if (bakey_held(self, BUTTON_Z) != 0) {
        _babee_fireStinger(self);
    }
    if (bainput_should_enter_first_person(self) != 0) {
        var_s1 = _badrone_entrypoint_24(self);
    }
    if (bastick_getZone(self) > 0) {
        var_s1 = 0x86;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        var_s1 = 0x87;
    }
    if (player_inWater(self) != 0) {
        var_s1 = 0x8C;
    }
    bs_setState(self, bs_getStateFromPendingFlags(self, var_s1));
}

void bsbeemain_exit(PlayerState* self)
{
    bablink_stop(self);
    _bsbee_exit(self);
}

s32 bsbeemain_state85_getScript(s32 arg0) {
    return D_80801260_bsbeemain[arg0];
}

void bsbeemain_enterWalk(PlayerState* self) {
    _bsbee_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x1DD, 0.38f); // ASSET_1DD_ANIM_BEE_WALK
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(self, 30.0f, 375.0f, 0.6f, 0.4f);
    bablink_startDefaultSequence(self);
}

void bsbeemain_updateWalk(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    _bsbee_end(self);
    player_tiltToFullFloorSlope(self, 0);
    bsbeemain_setSpeedFromStick(self);
    player_playStepAtAnimTime(self, 0.94f, 4);
    player_playStepAtAnimTime(self, 0.44f, 3);
    if (bakey_held(self, BUTTON_Z) != 0) {
        _babee_fireStinger(self);
    }
    if ((bastick_getZone(self) == 0) && (baphysics_is_horizontal_speed_within(self, 1.0f) != 0)) {
        sp24 = 0x85;
    }
    if (player_shouldFall(self) != 0) {
        sp24 = 0x88;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        sp24 = 0x87;
    }
    if (player_inWater(self) != 0) {
        sp24 = 0x8C;
    }
    bs_setState(self, sp24);
}

void bsbeemain_exitBeeMode(PlayerState* self)
{
    bablink_stop(self);
    _bsbee_exit(self);
}

s32 bsbeemain_state86_getScript(s32 arg0) {
    return D_80801270_bsbeemain[arg0];
}

void bsbeemain_startJump(PlayerState* self) {
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bsbee_enter(self);
    anctrl_reset(anim_ctrl);
    anctrl_setSmoothTransition(anim_ctrl, 0);
    anctrl_setIndex(anim_ctrl, 0x1E2);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.34f);
    anctrl_setStart(anim_ctrl, 0.1f);
    anctrl_setDuration(anim_ctrl, 1.2f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsbeemain_setSpeedFromStick(self);
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -1200.0f);
    bsbeemain_playJumpSound(self);
    self->unk15C.word = 0;
}

void bsbeemain_updateJump(PlayerState* self) {
    BanjoStateId sp34;
    AnimCtrl* sp30;
    f32 sp24[3];

    sp34 = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    _bsbee_end(self);
    bsbeemain_setSpeedFromStick(self);
    baphysics_get_velocity_vec3f(self, sp24);
    if ((bakey_released(self, BUTTON_A)) && (sp24[1] > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 0:
            if (player_isAboutToLand(self, 0x82)) {
                baanim_setEndAndDuration(self, 0.715f, 0.7f);
                self->unk15C.word = 2;
            } else if (anctrl_isStopped(sp30)) {
                baanim_setEndAndDuration(self, 0.51f, 4.0f);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            if (player_isAboutToLand(self, 0x82)) {
                baanim_setEndAndDuration(self, 0.715f, 1.2f);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            player_tiltToFullFloorSlope(self, 0);
            if (player_isStable(self)) {
                bsbeemain_playSound(self);
                baanim_setEndAndDuration(self, 1.0f, 0.7f);
                self->unk15C.word = 3;
            }
            break;
        case 3:
            player_tiltToFullFloorSlope(self, 0);
            if (anctrl_isStopped(sp30)) {
                baphysics_set_target_horizontal_velocity(self, 0.0f);
                sp34 = 0x85;
            }
            break;
    }
    if (bakey_held(self, BUTTON_Z)) {
        _babee_fireStinger(self);
    }
    if (player_isStable(self)) {
        if (bastick_getZone(self) > 0) {
            sp34 = 0x86;
        }
        if (bakey_pressed(self, BUTTON_A)) {
            sp34 = 0x87;
        }
    } else if (bakey_pressed(self, BUTTON_A)) {
        sp34 = 0x8C;
    }
    if (player_inWater(self)) {
        sp34 = 0x8C;
    }
    bs_setState(self, sp34);
}

void bsbeemain_exitJump(PlayerState* self)
{
    _bsbee_exit(self);
    baphysics_reset_gravity(self);
}

s32 bsbeemain_state87_getScript(s32 arg0) {
    return D_80801280_bsbeemain[arg0];
}

void bsbeemain_enterJump(PlayerState* self) {
    AnimCtrl* temp_s0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    _bsbee_enter(self);
    anctrl_reset(temp_s0);
    anctrl_setIndex(temp_s0, 0x1E2);
    anctrl_setStart(temp_s0, 0.34f);
    anctrl_setDuration(temp_s0, 8.0f);
    anctrl_setSubrange(temp_s0, 0.0f, 0.51f);
    anctrl_setPlaybackType(temp_s0, 1);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    self->unk15C.word = 0;
}

void bsbeemain_state88_update(PlayerState* self) {
    BanjoStateId sp34;
    AnimCtrl* sp30;
    f32 sp24[3];

    sp34 = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    _bsbee_end(self);
    player_tiltToFullFloorSlope(self, 0);
    bsbeemain_setSpeedFromStick(self);
    baphysics_get_velocity_vec3f(self, sp24);
    switch (self->unk15C.word) {
        case 0:
            if (player_isAboutToLand(self, 0x82)) {
                baanim_setEndAndDuration(self, 0.715f, 0.7f);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            player_tiltToFullFloorSlope(self, 0);
            if (player_isStable(self)) {
                bsbeemain_playSound(self);
                baphysics_set_target_horizontal_velocity(self, 0.0f);
                baanim_setEndAndDuration(self, 1.0f, 0.7f);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            player_tiltToFullFloorSlope(self, 0);
            if (anctrl_isStopped(sp30)) {
                baphysics_set_target_horizontal_velocity(self, 0.0f);
                sp34 = 0x85;
            }
            break;
    }
    if (bakey_held(self, BUTTON_Z)) {
        _babee_fireStinger(self);
    }
    if (player_isStable(self)) {
        if (baflag_isTrue(self, BA_FLAG_19)) {
            sp34 = _badrone_entrypoint_28(self);
        } else {
            if (bastick_getZone(self) > 0) {
                sp34 = 0x86;
            }
            if (bakey_pressed(self, BUTTON_A)) {
                sp34 = 0x87;
            }
            sp34 = bs_getStateFromPendingFlags(self, sp34);
        }
    } else if ((baflag_isFalse(self, BA_FLAG_F)) && (bakey_pressed(self, BUTTON_A))) {
        sp34 = 0x8C;
    }
    if (player_inWater(self)) {
        sp34 = 0x8C;
    }
    bs_setState(self, sp34);
}

void bsbeemain_state88_end(PlayerState* self)
{
    _bsbee_exit(self);
}

s32 bsbeemain_state88_getScript(s32 arg0) {
    return D_80801290_bsbeemain[arg0];
}

void bsbeemain_exitBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    _bsbee_exit(self);
}

void bsbeemain_state89_init(PlayerState* self)
{
    _bsbee_enter(self);
    _babounce_start(self, 1);
    _babounce_startAnimation(self, 0x1E0, 0.7518f);
}

void bsbeemain_state89_update(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    _bsbee_end(self);
    if (_babounce_updateAnimation(self) != 0) {
        next_state = 0x85;
    }
    bs_setState(self, next_state);
}

s32 bsbeemain_state89_getScript(s32 arg0)
{
    return D_808012A0_bsbeemain[arg0];
}

void bsbeemain_stateA3_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    _bsbee_exit(self);
}

void bsbeemain_stateA3_init(PlayerState* self)
{
    _bsbee_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x1E0, 0.7518f);
}

void bsbeemain_stateA3_update(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    _bsbee_end(self);
    if (_babounce_updateAnimation(self) != 0) {
        next_state = 0x85;
    }
    bs_setState(self, next_state);
}

s32 bsbeemain_stateA3_getScript(s32 arg0)
{
    return D_808012B0_bsbeemain[arg0];
}

void bsbeemain_enterFall(PlayerState* self)
{
    AnimCtrl* anim_ctrl;
    f32 sp48;
    f32 sp3C[3];
    f32 sp30[3];

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    self->unk160.word = map_hasSectionFlag(0x40);
    if (self->unk160.word) {
        soundEffect_play(0x19);
    } else {
        _basudie_startGlobalDeath(self);
        player_disableCollision(self);
        baeyes_close(self);
        bacamctrl_setOverrideState(self, 0xA);
        _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30.0f);
        player_startDeathMusic(self);
    }
    _bsbee_enter(self);
    anctrl_reset(anim_ctrl);
    anctrl_setSmoothTransition(anim_ctrl, 0);
    anctrl_setIndex(anim_ctrl, 0x1E1); // ASSET_1E1_ANIM_BEE_DIE
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.3966f);
    anctrl_setDuration(anim_ctrl, 1.7f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    player_getCoords(self, sp3C);
    func_800A32C4(self, sp30);
    ml_getYawBetweenIfDistinct(sp30, sp3C, &sp48);
    yaw_setIdeal(self, ml_normalizeAngle_f(sp48 + 180.0f));
    yaw_applyIdeal(self);
    self->unk16C = 250.0f;
    baphysics_set_target_horizontal_velocity(self, 250.0f);
    baphysics_set_target_yaw(self, sp48);
    baphysics_set_horizontal_velocity(self, sp48, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 420.0f);
    baphysics_set_gravity(self, -1200.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    basfx_playRandomSound(self, 1.8f);
    _batimer_set(self, 0, 2.9f);
    self->unk15C.word = 0;
}

void bsbeemain_updateDeath(PlayerState* self) {

    _bsbee_end(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    player_tiltToFullFloorSlope(self, 0);
    switch (self->unk15C.word) {
        case 0:
            if (player_isStable(self)) {
                baanim_setEnd(self, 0.7453f);
                basfx_playWithVolume(self, 0x417, 0.8f, 0x4650);
                basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
                baphysics_set_vertical_velocity(self, 400.0f);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            if (player_isStable(self)) {
                baanim_setEnd(self, 1.0f);
                basfx_playWithVolume(self, 0x417, 0.8f, 0x4650);
                basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            self->unk15C.word = 3;
            break;
        case 3:
            if (self->unk16C > 0.0f) {
                self->unk16C = ml_max_f(0.0f, self->unk16C - 10.0f);
            }
            break;
    }
    if (_batimer_decrement(self, 0)) {
        if (self->unk160.word) {
            event_sendToActorsOfType(0x2C4, 0x71, self->unk184);
        } else {
            _basudie_updateControlMode(self);
        }
    }
    bs_setState(self, BS_STATE_0_INVALID);
}

void bsbeemain_exitFall(PlayerState* self) {
    baphysics_reset_gravity(self);
    bacamctrl_clearOverrideState(self);
    baeyes_open(self);
    _bsbee_exit(self);
}

void bsbeemain_handleInterrupt(PlayerState* self) {
    if (bs_getInterruptType(self) == 0x83) {
        player_setDamageTimer(self, bainterrupt_getFloatValue(self));
        player_setModelDrawEnabled(self, 1);
        bs_setState(self, 0x85);
        bs_setInterruptResponse(self, 2);
        return;
    }
    _basudie_respondToInterrupt(self);
}

s32 bsbeemain_state8A_getScript(s32 arg0) {
    return D_808012C0_bsbeemain[arg0];
}

void bsbeemain_enterRest(PlayerState* self)
{
    _bsbee_enter(self);
    _bsrest_startDefault(self);
}

void bsbeemain_updateRest(PlayerState* self) {
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    _bsbee_end(self);
    if (_bsrest_isReleasedDefault(self) != 0) {
        sp1C = _bsrest_getNextState(self);
    }
    bs_setState(self, sp1C);
}

void bsbeemain_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    _bsbee_exit(self);
}

s32 bsbeemain_state6B_getScript(s32 arg0) {
    return D_808012D0_bsbeemain[arg0];
}

void bsbeemain_enterDrone(PlayerState* self) {
    _bsbee_enter(self);
    _bsdrone_initMode(self);
    if (_badrone_getState(self) == 2) {
        _bafpctrl_entrypoint_10(self, 1);
        player_setFlag(self, 2, 1);
    }
}

void bsbeemain_updateDroneMode(PlayerState* self) {
    _bsbee_end(self);
    _bsdrone_updateMode(self);
    if ((_badrone_getState(self) == 2) && bakey_held(self, BUTTON_Z)) {
        _babee_fireStinger(self);
    }
}

void bsbeemain_exitDrone(PlayerState* self) {
    if (_badrone_getState(self) == 2) {
        player_setFlag(self, 2, 0);
    }
    _bsdrone_endMode(self);
    _bsbee_exit(self);
}

s32 bsbeemain_state9D_getScript(s32 arg0) {
    return D_808012E0_bsbeemain[arg0];
}
