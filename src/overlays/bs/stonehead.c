#include "bs/stonehead.h"

extern s32 D_80801630_bsstonehead[];
extern s32 D_80801640_bsstonehead[];
extern s32 D_80801650_bsstonehead[];
extern s32 D_80801660_bsstonehead[];
extern s32 D_80801670_bsstonehead[];
extern s32 D_80801680_bsstonehead[];
extern s32 D_80801690_bsstonehead[];
extern s32 D_808016A0_bsstonehead[];
extern s32 D_808016B0_bsstonehead[];
extern s32 D_808016C0_bsstonehead[];
extern s32 D_808016D0_bsstonehead[];

void bsstonehead_resetBodyState(PlayerState* arg0) {
    if (bs_matchesNextStateType(arg0, BS_STATETYPE_3_STONY) == 0) {
        player_setFlag(arg0, 1, 0);
        player_resetBodySize(arg0);
        func_80092864(arg0, 1.0f);
        player_setMayahemTempleCollision(arg0, 0);
    }
}

void bsstonehead_setBodyState(PlayerState* arg0) {
    if (bs_matchesPreviousStateType(arg0, BS_STATETYPE_3_STONY) == 0) {
        player_setBodySize(arg0, 65.0f, 35.0f);
        func_80092864(arg0, 0.8999939f);
        player_setFlag(arg0, 1, 1);
        player_setMayahemTempleCollision(arg0, 1);
    }
}

void bsstonehead_setSpeedFromStick(PlayerState* arg0) {
    f32 sp24;
    f32 sp20;

    sp24 = bastick_getZonePosition(arg0);
    if (_baattach_isActive(arg0) != 0) {
        sp20 = 250.0f;
    }
    else if ((player_should_wade(arg0) != 0) && (player_isStable(arg0) != 0))
    {
        sp20 = 80.0f;
    }
    else
    {
        sp20 = 400.0f;
    }
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(arg0, ml_mapNormal_f(sp24, 30.0f, sp20));
}

void bsstonehead_setPhase(PlayerState* arg0, s32 arg1) {
    AnimCtrl* sp34;
    f32 sp28[3];

    sp34 = baanim_getAnimCtrlPtr(arg0);
    if (arg0->unk15C.word == NULL) {
        bsstonehead_setBodyState(arg0);
    }
    arg0->unk15C.word = arg1;
    switch (arg1) {
    case 1:
        if ((player_should_wade(arg0) != 0) && (player_isStable(arg0) != 0)) {
            arg0->unk16C = 150.0f;
        }
        else {
            arg0->unk16C = 600.0f;
        }
        basfx_playSecondWithVolume(arg0, 0x5A7, 1.4f, 0x55F0);
        baflag_set(arg0, 0x20);
        _batimer_set(arg0, 0, 0.01f);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
        _badust_setMode(arg0, 2);
        baphysics_set_target_yaw(arg0, yaw_getIdeal(arg0));
        baphysics_set_target_horizontal_velocity(arg0, arg0->unk16C);
        sp28[0] = yaw_getIdeal(arg0);
        baphysics_set_horizontal_velocity(arg0, sp28[0], baphysics_get_target_horizontal_velocity(arg0));
        anctrl_reset(sp34);
        anctrl_setIndex(sp34, 0x64);
        anctrl_setDuration(sp34, 1.0f);
        anctrl_setSubrange(sp34, 0.0f, 0.26f);
        anctrl_setPlaybackType(sp34, 1);
        anctrl_start(sp34);
        return;
    case 2:
        anctrl_setDuration(sp34, 5.0f);
        baanim_setEnd(arg0, 0.3078f);
        return;
    case 3:
        _badust_setMode(arg0, 1);
        baflag_clear(arg0, 0x20);
        anctrl_setDuration(sp34, 1.0f);
        baanim_setEnd(arg0, 1.0f);
        return;
    case 0:
        _badust_setMode(arg0, 1);
        baflag_clear(arg0, 0x20);
        bsstonehead_resetBodyState(arg0);
        return;
    }
}

int bsstonehead_isAttackPressed(PlayerState* arg0)
{
    return bakey_pressed(arg0, BUTTON_A) != 0 && flag_getValue(FLAG2_65A_UNK) == 0;
}

BanjoStateId bsstonehead_getNextState(PlayerState* arg0, BanjoStateId arg1) {
    BanjoStateId var_v1;
    if (bainput_should_enter_first_person(arg0) != 0) {
        arg1 = _badrone_entrypoint_24(arg0);
    }
    if (bastick_getZone(arg0) > 0) {
        arg1 = BS_STATE_B2_STONY_WALK;
    }
    if (bsstonehead_isAttackPressed(arg0) != 0) {
        arg1 = BS_STATE_AE_STONY_JUMP;
    }
    return arg1;
}

void bsstonehead_stonyAttack_end(PlayerState* self)
{
    bsstonehead_setPhase(self,0);
}

void bsstonehead_stonyAttack_init(PlayerState* arg0) {
    arg0->unk15C.word = 0;
    bsstonehead_setPhase(arg0, 1);
}

void bsstonehead_updatePhase(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    switch (arg0->unk15C.word)
    {
    case 1:
        if (baanim_isStopped(arg0) != 0) {
            bsstonehead_setPhase(arg0, 2);
        }
        break;
    case 2:
        _batimer_decrement(arg0, 0);
        if (_batimer_isZero(arg0, 0) != 0) {
            arg0->unk16C -= 80.0f;
            baphysics_set_target_horizontal_velocity(arg0, arg0->unk16C);
            if (arg0->unk16C < 200.0f) {
                bsstonehead_setPhase(arg0, 3);
            }
        }
        break;
    case 3:
        ml_timer_update(&arg0->unk16C, 0.8f);
        if (baanim_isStopped(arg0) != 0) {
            nextState = BS_STATE_B3_STONY_IDLE;
        }
        if (baanim_getTimer(arg0) > 0.8f) {
            nextState = bsstonehead_getNextState(arg0, nextState);
        }
        break;
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stonyAttack_getScript(s32 arg0) {
    return D_80801630_bsstonehead[arg0];
}

void bsstonehead_setFallPhase(PlayerState* arg0, s32 arg1) {
    AnimCtrl* temp_s0;

    switch (arg1) {
    case 3:
        break;
    case 1:
        temp_s0 = baanim_getAnimCtrlPtr(arg0);
        arg0->unk16C = 250.0f;
        _basudie_startFall(arg0, 250.0f, 420.0f, -1200.0f);
        anctrl_reset(temp_s0);
        anctrl_setSmoothTransition(temp_s0, 0);
        anctrl_setIndex(temp_s0, 0x33);
        anctrl_setSubrange(temp_s0, 0.0f, 0.46f);
        anctrl_setDuration(temp_s0, 2.5f);
        anctrl_setPlaybackType(temp_s0, 1);
        anctrl_start(temp_s0);
        basfx_playRandomSound(arg0, 1.8f);
        break;
    case 2:
        baanim_setEnd(arg0, 1.0f);
        basfx_playSecondWithVolume(arg0, 0x417, 0.8f, 0x4650);
        basfx_playWithVolume(arg0, 0x428, 1.8f, 0x4650);
        break;
    }
    arg0->unk15C.word = arg1;
}

void bsstonehead_enterFall(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    arg0->unk15C.word = NULL;
    bsstonehead_setFallPhase(arg0, 1);
}

void bsstonehead_updateFall(PlayerState* arg0) {

    _basudie_updateDeath(arg0);
    baphysics_set_target_horizontal_velocity(arg0, arg0->unk16C);
    switch (arg0->unk15C.word)
    {
    case 1:
        if (player_isStable(arg0) != 0) {
            bsstonehead_setFallPhase(arg0, 2);
        }
        break;
    case 2:
        bsstonehead_setFallPhase(arg0, 3);
        break;
    case 3:
        if (arg0->unk16C > 0.0f)
        {
            arg0->unk16C = ml_max_f(0.0f, arg0->unk16C - 10.0f);
        }
        break;
    }
    bs_setState(arg0, BS_STATE_0_INVALID);
}

void bsstonehead_endDeath(PlayerState* self)
{
    _basudie_endDeath(self);
}

s32 bsstonehead_stateAB_getScript(s32 arg0) {
    return D_80801640_bsstonehead[arg0];
}
void bsstonehead_startDroneMode(PlayerState* self)
{
    bsstonehead_setBodyState(self);
    _bsdrone_initMode(self);
}
void bsstonehead_updateDroneMode(PlayerState* self)
{
    _bsdrone_updateMode(self);
}
void bsstonehead_endDroneMode(PlayerState* self)
{
    bsstonehead_resetBodyState(self);
    _bsdrone_endMode(self);
}
s32 bsstonehead_stateAC_getScript(s32 arg0) {
    return D_80801650_bsstonehead[arg0];
}

void bsstonehead_setJumpPhase(PlayerState* arg0, s32 arg1) {
    AnimCtrl* temp_v0;

    switch (arg1) {
    case 0:
        break;
    case 1:
        temp_v0 = baanim_getAnimCtrlPtr(arg0);
        anctrl_reset(temp_v0);
        anctrl_setIndex(temp_v0, 0x122);
        anctrl_setStart(temp_v0, 0.6364f);
        anctrl_setSubrange(temp_v0, 0.6364f, 0.7576f);
        anctrl_setDuration(temp_v0, 4.0f);
        anctrl_setPlaybackType(temp_v0, 1);
        anctrl_start(temp_v0);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        break;
    case 2:
        baanim_setEndAndDuration(arg0, 1.0f, 0.8f);
        break;
    case 3:
        player_updateStepFx(arg0);
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        break;
    }
    arg0->unk15C.word = arg1;
}

void bsstonehead_stateAD_end(PlayerState* self)
{
    bsstonehead_setJumpPhase(self,0);
    bsstonehead_resetBodyState(self);
}

void bsstonehead_stateAD_init(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    arg0->unk15C.word = 1;
    bsstonehead_setJumpPhase(arg0, 1);
}

void bsstonehead_updateJump(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsstonehead_setSpeedFromStick(arg0);
    player_tiltToFullFloorSlope(arg0, 0);
    switch (arg0->unk15C.word)
    {
    case 1:
        if (player_isAboutToLand(arg0, 0x82) != 0) {
            bsstonehead_setJumpPhase(arg0, 2);
        }
        break;
    case 2:
        if (player_isStable(arg0) != 0) {
            bsstonehead_setJumpPhase(arg0, 3);
        }
        break;
    case 3:
        if (baanim_isStopped(arg0) != 0) {
            nextState = BS_STATE_B3_STONY_IDLE;
        }
        break;
    }
    if (player_isStable(arg0) != 0) {
        nextState = bsstonehead_getNextState(arg0, nextState);
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stateAD_getScript(s32 arg0) {
    return D_80801660_bsstonehead[arg0];
}

void bsstonehead_setLaunchPhase(PlayerState* arg0, s32 arg1) {
    AnimCtrl* sp34;
    s32 pad;
    f32 sp2C;
    switch (arg1)
    {
    case 0:
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        baphysics_reset_gravity(arg0);
        break;
    case 1:
        sp34 = baanim_getAnimCtrlPtr(arg0);
        _baattach_sendEvent(arg0, 3, 0, 0);
        anctrl_reset(sp34);
        anctrl_setIndex(sp34, 0x122);
        anctrl_setDuration(sp34, 0.8f);
        anctrl_setSubrange(sp34, 0.0f, 0.6364f);
        anctrl_setPlaybackType(sp34, 1);
        anctrl_start(sp34);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
        }
        baphysics_set_target_yaw(arg0, yaw_getIdeal(arg0));
        bsstonehead_setSpeedFromStick(arg0);
        sp2C = yaw_getIdeal(arg0);
        baphysics_set_horizontal_velocity(arg0, sp2C, baphysics_get_target_horizontal_velocity(arg0));
        baphysics_set_vertical_velocity(arg0, 576.0f);
        baphysics_set_gravity(arg0, -1200.0f);
        basfx_playNextSound(arg0, 1.35f, 1.45f);
        break;
    case 2:
        baanim_setEndAndDuration(arg0, 0.7576f, 4.0f);
        break;
    case 3:
        baanim_setEndAndDuration(arg0, 1.0f, 0.8f);
        break;
    case 4:
        player_updateStepFx(arg0);
        break;
    }
    arg0->unk15C.word = arg1;
}

void bsstonehead_stonyJump_end(PlayerState* self)
{
    bsstonehead_setLaunchPhase(self,0);
    bsstonehead_resetBodyState(self);
}

void bsstonehead_startLaunch(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    arg0->unk15C.word = NULL;
    bsstonehead_setLaunchPhase(arg0, 1U);
}

void bsstonehead_updateLaunch(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsstonehead_setSpeedFromStick(arg0);
    if ((bakey_released(arg0, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(arg0) > 0.0f)) {
        baphysics_reset_gravity(arg0);
    }
    switch (arg0->unk15C.word)
    {
    case 1:
        if (player_isAboutToLand(arg0, 0x82) != 0)
        {
            bsstonehead_setLaunchPhase(arg0, 3U);
        }
        else if (baanim_isStopped(arg0) != 0)
        {
            bsstonehead_setLaunchPhase(arg0, 2U);
        }
        break;
    case 2:
        if (player_isAboutToLand(arg0, 0x82) != 0)
        {
            bsstonehead_setLaunchPhase(arg0, 3U);
        }
        break;
    case 3:
        player_tiltToFullFloorSlope(arg0, 0);
        if (player_isStable(arg0) != 0)
        {
            bsstonehead_setLaunchPhase(arg0, 4U);
        }
        break;
    case 4:
        player_tiltToFullFloorSlope(arg0, 0);
        if (baanim_isStopped(arg0) != 0)
        {
            nextState = BS_STATE_B3_STONY_IDLE;
        }
        break;
    }
    if (player_isStable(arg0) != 0)
    {
        nextState = bsstonehead_getNextState(arg0, nextState);
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stonyJump_getScript(s32 arg0) {
    return D_80801670_bsstonehead[arg0];
}

void bsstonehead_enterWalk(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    baanim_playForDuration_loopStartingAt(arg0, 0x62, 0.8f, 0.4f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(arg0, 30.0f, 400.0f, 1.0f, 0.45f);
    bablink_startDefaultSequence(arg0);
}

void bsstonehead_updateWalk(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(arg0, 0);
    bsstonehead_setSpeedFromStick(arg0);
    player_playStepAtAnimTime(arg0, 0.1f, 4);
    player_playStepAtAnimTime(arg0, 0.6f, 3);
    if ((bastick_getZone(arg0) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(arg0, 1.0f) != 0)) {
        nextState = BS_STATE_B3_STONY_IDLE;
    }
    if (bs_slideTimerActive(arg0) != 0) {
        nextState = _badrone_entrypoint_25(arg0);
    }
    if (player_shouldFall(arg0) != 0) {
        nextState = 0xAD;
    }
    if (bsstonehead_isAttackPressed(arg0) != 0) {
        nextState = BS_STATE_AE_STONY_JUMP;
    }
    if (bakey_pressed(arg0, BUTTON_B) != 0) {
        nextState = BS_STATE_B4_STONY_ATTACK;
    }
    if (bakey_newlyReleased(arg0, BUTTON_Z) != 0) {
        _baattach_sendEvent(arg0, 1, bakey_getStateLengthChangesAgo(arg0, BUTTON_Z, 1), 0);
    }
    bs_setState(arg0, nextState);
}

void bsstonehead_stonyWalk_end(PlayerState* self)
{
    bsstonehead_resetBodyState(self);
    bablink_stop(self);
}

s32 bsstonehead_stonyWalk_getScript(s32 arg0) {
    return D_80801680_bsstonehead[arg0];
}
void bsstonehead_stateAF_end(PlayerState* self)
{
    _baspin_end(self);
    bsstonehead_resetBodyState(self);
}
void bsstonehead_stateAF_init(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    _baattach_sendEvent(arg0, 3, 0, 0);
    _baspin_start(arg0, 0x63, 1.8f, 2, 0);
}

void bsstonehead_stateAF_update(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_baspin_update(arg0) == 2) {
        nextState = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stateAF_getScript(s32 arg0) {
    return D_80801690_bsstonehead[arg0];
}

void bsstonehead_stateB0_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bsstonehead_resetBodyState(self);
}
void bsstonehead_stateB0_init(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    _baattach_sendEvent(arg0, 3, 0, 0);
    _babounce_start(arg0, 2);
    _babounce_startAnimation(arg0, 0x122, 0.7518f);
}

void bsstonehead_stateB0_update(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(arg0) != 0) {
        bsstonehead_setSpeedFromStick(arg0);
    }
    if (_babounce_updateAnimation(arg0) != 0) {
        nextState = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stateB0_getScript(s32 arg0) {
    return D_808016A0_bsstonehead[arg0];
}

void bsstonehead_stateB1_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsstonehead_resetBodyState(self);
}
void bsstonehead_stateB1_init(PlayerState* self)
{
    bsstonehead_setBodyState(self);
    _bsrest_startDefault(self);
}
void bsstonehead_stateB1_update(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(arg0) != 0) {
        nextState = _bsrest_getNextState(arg0);
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stateB1_getScript(s32 arg0) {
    return D_808016B0_bsstonehead[arg0];
}

void bsstonehead_stateB5_end(PlayerState* self)
{
    bsstonehead_resetBodyState(self);
}

void bsstonehead_stateB5_init(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x63, 6.1f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    _batimer_set(arg0, 1, 3.0f);
}

void bsstonehead_stateB5_update(PlayerState* arg0) {
    BanjoStateId nextState;
    f32 sp30;
    f32 sp2C;

    nextState = BS_STATE_0_INVALID;
    sp2C = ml_map_f(_batimer_get(arg0, 1), 0.0f, 3.0f, 30.0f, 800.0f);
    sp30 = time_getDelta() * sp2C;
    yaw_setIdeal(arg0, yaw_getIdeal(arg0) + sp30);
    yaw_applyIdeal(arg0);
    if (_batimer_decrement(arg0, 1) != 0) {
        nextState = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(arg0, nextState);
}

s32 bsstonehead_stateB5_getScript(s32 arg0) {
    return D_808016C0_bsstonehead[arg0];
}


void bsstonehead_stonyIdle_end(PlayerState* self)
{
    bsstonehead_resetBodyState(self);
    bablink_stop(self);
}
void bsstonehead_stonyIdle_init(PlayerState* arg0) {
    bsstonehead_setBodyState(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x63, 6.1f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    bablink_startDefaultSequence(arg0);
}

void bsstonehead_stonyIdle_update(PlayerState* arg0) {
    BanjoStateId var_s1;

    var_s1 = BS_STATE_0_INVALID;
    if (player_shouldFall(arg0) != 0) {
        var_s1 = 0xAD;
    }
    var_s1 = bsstonehead_getNextState(arg0, var_s1);
    if (bs_slideTimerActive(arg0) != 0) {
        var_s1 = _badrone_entrypoint_25(arg0);
    }
    if (bakey_pressed(arg0, BUTTON_B) != 0) {
        var_s1 = BS_STATE_B4_STONY_ATTACK;
    }
    if (bakey_newlyReleased(arg0, BUTTON_Z) != 0) {
        _baattach_sendEvent(arg0, 1, bakey_getStateLengthChangesAgo(arg0, BUTTON_Z, 1), 0);
    }
    if (bainput_should_enter_first_person(arg0) != 0) {
        var_s1 = _badrone_entrypoint_24(arg0);
    }
    bs_setState(arg0, bs_getStateFromPendingFlags(arg0, var_s1));
}

s32 bsstonehead_stonyIdle_getScript(s32 arg0) {
    return D_808016D0_bsstonehead[arg0];
}