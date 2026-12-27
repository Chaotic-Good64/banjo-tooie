#include "bs/bswim.h"

extern s32 D_80801E60_bsbswim[];
extern s32 D_80801E70_bsbswim[];
extern s32 D_80801E80_bsbswim[];
extern s32 D_80801E90_bsbswim[];
extern s32 D_80801EA0_bsbswim[];
extern s32 D_80801EB0_bsbswim[];
extern s32 D_80801EC0_bsbswim[];
extern s32 D_80801ED0_bsbswim[];
extern s32 D_80801EE0_bsbswim[];
extern s32 D_80801EF0_bsbswim[];
extern s32 D_80801F00_bsbswim[];
extern s32 D_80801F10_bsbswim[];
extern s32 D_80801F20_bsbswim;
extern s32 D_80801F78_bsbswim[];
extern s32 D_80801F88_bsbswim[];
extern s32 D_80801F98_bsbswim[];

void bsbswim_setMovementTypes(PlayerState* self)
{
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_9_NO_GRAVITY);
}

void bsbswim_enter(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_B_SWIM) == 0)
    {
        _baswim_initControls(self);
        baroll_setAngularVelocity(self, 130.0f, 0.9f);
        baphysics_set_gravity(self, 0.0f);
        baphysics_set_terminal_velocity(self, -399.99f);
        if (bs_getSplitStatus() != SPLIT_STATE_TALON_TORPEDO)
        {
            func_800A0CF4(self, 1);
        }
        player_setCollisionMode(self, 3);
        player_setModelOffsetY(self, 60.0f);
        baphysics_set_velocity_ease_rate(self, 2.0f);
        _baswim_setAimEnabled(self, 1);
        if (bs_getCurrentState(self) != BS_STATE_4C_LANDING_IN_WATER)
        {
            _baairbar_updateDrain(self, 2);
        }
    }
}

void bsbswim_exit(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_B_SWIM) == 0)
    {
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        baphysics_reset_terminal_and_grav(self);
        func_800A0CF4(self, 0);
        player_setCollisionMode(self, 1);
        player_setModelOffsetY(self, 0.0f);
        _baswim_setAimEnabled(self, 0);
        if (bs_getCurrentState(self) != BS_STATE_4C_LANDING_IN_WATER)
        {
            _baairbar_updateDrain(self, 1);
        }
        _baswim_resetStickZones(self);
    }
}

void bsbswim_swimUnderwaterKick_end(PlayerState* self)
{
    bsbswim_exit(self);
}

void bsbswim_enterIdle(PlayerState* self) {
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x70);
    anctrl_setDuration(temp_v0, 2.0f);
    anctrl_setTransitionDuration(temp_v0, 0.5f);
    anctrl_setPlaybackType(temp_v0, 2);
    anctrl_start(temp_v0);
    bsbswim_setMovementTypes(self);
    baphysics_set_target_velocity(self, NULL);
    bsbswim_enter(self);
    baphysics_set_velocity_ease_rate(self, 0.4f);
    _baswim_setDeceleration(self, 300.0f);
    if (player_isSplitUp(self) != 0) {
        func_800A0CF4(self, 0);
    }
}

void bsbswim_updateIdle(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (player_isSplitUp(self) != 0) 
    {
        if ((bakey_held(self, BUTTON_A) != 0) || (bakey_held(self, BUTTON_B) != 0)) 
        {
            nextState = 0x81;
        }
    }
    else 
    {
        switch (_baswim_getInput(self))
        {
        case 0:
            break;
        case 1:
            nextState = 0x39;
            break;
        case 2:
            nextState = BS_STATE_2C_SWIM_UNDERWATER_KAZ_PUSH;
            break;
        case 3:
            nextState = BS_STATE_19_SWIM_UNDERWATER_KICK_PUSH;
            break;
        }
        if (bainput_func_8009803C(self) != 0)
        {
            nextState = BS_STATE_157_START_TALON_TORPEDO;
        }
    }
    if (_baswim_isAboveWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbswim_swimUnderwaterKick_getScript(s32 arg0)
{
    return D_80801E60_bsbswim[arg0];
}

void bsbswim_enterSwim(PlayerState* self) 
{
    AnimCtrl* sp24;
    f32 var_f2;

    sp24 = baanim_getAnimCtrlPtr(self);
    if (bs_getPreviousState(self) == 0x19) 
    {
        var_f2 = anctrl_getAnimTimer(sp24);
    }
    else {
        var_f2 = 0.5f;
    }
    baanim_playForDuration_loopStartingAt(self, 0x3F, 1.0f, var_f2);
    bsbswim_setMovementTypes(self);
    bsbswim_enter(self);
    _baswim_setDeceleration(self, 300.0f);
    baphysics_set_velocity_ease_rate(self, 1.0f);
    player_setWaterBubbleState(self, 2);
}

void bsbswim_updateSwim(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp18;

    nextState = BS_STATE_0_INVALID;
    sp18 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (anctrl_isAt(sp18, 0.1f) != 0) 
    {
        basfx_playRandom(self, 0x3FD, 1.2f, 1.4f);
        _baswim_raiseMinimumSpeed(self, 600.0f);
    }
    if (anctrl_isAt(sp18, 0.4626f) != 0) {
        anctrl_setDuration(sp18, 1.0f);
    }
    if (anctrl_isAt(sp18, 0.2766f) != 0) {
        anctrl_setDuration(sp18, 3.0f);
    }
    switch (_baswim_getInput(self)) 
    {
    case 2:
        break;
    case 0:
        if (anctrl_isAt(sp18, 0.4625f) != 0) {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 1:
        nextState = 0x39;
        break;
    case 3:
        nextState = BS_STATE_19_SWIM_UNDERWATER_KICK_PUSH;
        break;
    }
    if ((anctrl_isAt(sp18, 0.4625f) != 0) && (bakey_held(self, BUTTON_B) == 0)) {
        if (bakey_held(self, BUTTON_A) != 0) {
            nextState = 0x39;
        }
        else {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
    }
    if (bainput_func_8009803C(self) != 0) {
        nextState = BS_STATE_157_START_TALON_TORPEDO;
    }
    if (_baswim_isAboveWater(self) != 0) {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbswim_swimUnderwaterKazPush_end(PlayerState* self)
{
    player_setWaterBubbleState(self,0x1);
    bsbswim_exit(self);
}

s32 bsbswim_swimUnderwaterKazPush_getScript(s32 arg0)
{
    return D_80801E70_bsbswim[arg0];
}


void bsbswim_enterUnderwaterPush(PlayerState* self) {
    AnimCtrl* sp24;
    f32 var_f2;

    sp24 = baanim_getAnimCtrlPtr(self);
    if (bs_getPreviousState(self) == BS_STATE_2C_SWIM_UNDERWATER_KAZ_PUSH) {
        var_f2 = anctrl_getAnimTimer(sp24);
    }
    else {
        var_f2 = 0.5f;
    }
    baanim_playForDuration_loopStartingAt(self, 0xEB, 1.0f, var_f2);
    bsbswim_setMovementTypes(self);
    bsbswim_enter(self);
    _baswim_setDeceleration(self, 600.0f);
    baphysics_set_velocity_ease_rate(self, 1.0f);
    player_setWaterBubbleState(self, 2);
    self->unk164.bytes[2] = 0;
}

void bsbswim_updateUnderwaterPush(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp48;
    s32 sp44;
    f32 sp38[3];

    nextState = BS_STATE_0_INVALID;
    sp48 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (anctrl_isAt(sp48, 0.3f) != 0)
    {
        self->unk164.bytes[2] = 1;
    }
    if (main_getFrameCountBits(1) == 0)
    {
        player_getCoords(self, sp38);
        sp38[1] += 60.0f;
        sp44 = player_spawnWaterBubbles(self, sp38, 40.0f);
        particleEmitter_setVelocityRange((unkStruct800BA198*)sp44, -0x3C, -0x32, -0x3C, 0x3C, 0x64, 0x3C);
        particleEmitter_emitN(sp44, 1);
    }
    if (anctrl_isAt(sp48, 0.08f) != 0)
    {
        basfx_playRandom(self, 0x3FD, 1.2f, 1.4f);
        _baswim_raiseMinimumSpeed(self, 900.0f);
    }
    else
    {
        _baswim_raiseMinimumSpeed(self, 500.0f);
    }
    switch (_baswim_getInput(self))
    {
    case 3:
        break;
    case 0:
        if (anctrl_isAt(sp48, 0.4791f) != 0)
        {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 1:
        if (self->unk164.bytes[2] != 0)
        {
            nextState = 0x39;
        }
        break;
    case 2:
        if (self->unk164.bytes[2] != 0)
        {
            nextState = BS_STATE_2C_SWIM_UNDERWATER_KAZ_PUSH;
        }
        break;
    }
    if (bainput_func_8009803C(self) != 0)
    {
        nextState = BS_STATE_157_START_TALON_TORPEDO;
    }
    if (_baswim_isAboveWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbswim_swimUnderwaterKickPush_end(PlayerState* self)
{
    player_setWaterBubbleState(self,0x1);
    bsbswim_exit(self);
}

s32 bsbswim_swimUnderwaterKickPush_getScript(s32 arg0)
{
    return D_80801E80_bsbswim[arg0];
}

void bsbswim_enterUnderwaterSwim(PlayerState* self)
{
    baanim_playForDuration_loopSmooth(self, 0x71, 0.75f);
    bsbswim_setMovementTypes(self);
    bsbswim_enter(self);
    _baswim_raiseMinimumSpeed(self, 250.0f);
    _baswim_setDeceleration(self, 600.0f);
    baphysics_set_velocity_ease_rate(self, 2.0f);
    player_setWaterBubbleState(self, 2);
}

void bsbswim_updateUnderwaterSwim(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp20;
    s32 temp_v0;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    _baswim_raiseMinimumSpeed(self, 250.0f);
    if (anctrl_isAt(sp20, 0.17f) != 0)
    {
        basfx_playWithVolume(self, 0x3FD, 1.9f, 0x2710);
    }
    if (anctrl_isAt(sp20, 0.67f) != 0)
    {
        basfx_playWithVolume(self, 0x3FD, 1.7f, 0x2710);
    }
    switch (_baswim_getInput(self))
    {
    case 1:
        break;
    case 0:
        if (anctrl_isAt(sp20, 0.4791f) != 0)
        {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 2:
        nextState = BS_STATE_2C_SWIM_UNDERWATER_KAZ_PUSH;
        break;
    case 3:
        nextState = BS_STATE_19_SWIM_UNDERWATER_KICK_PUSH;
        break;
    }
    if (bainput_func_8009803C(self) != 0)
    {
        nextState = BS_STATE_157_START_TALON_TORPEDO;
    }
    if (_baswim_isAboveWater(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbswim_state39_end(PlayerState* self)
{
    player_setWaterBubbleState(self,0x1);
    bsbswim_exit(self);
}

s32 bsbswim_state39_getScript(s32 arg0)
{
    return D_80801E90_bsbswim[arg0];
}

void bsbswim_startHurtReaction(PlayerState* self)
{
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    _bareact_selectReaction(self, bainterrupt_getValue(self));
    baanim_playForDuration_once(self, 0x14, 1.4f);
    basfx_playNextHurtSound(self, 1.0f);
    player_getCoords(self, sp40);
    func_800A32C4(self, sp34);
    ml_getYawBetweenIfDistinct(sp34, sp40, &sp4C);
    yaw_setIdeal(self, sp4C);
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, _bareact_getHorizontalVelocity(self));
    baphysics_set_target_yaw(self, sp4C);
    baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    player_disableCollision(self);
    baeyes_close(self);
    bsbswim_enter(self);
}

void bsbswim_updateBubbleKick(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp38[3];
    s32 sp34;

    nextState = BS_STATE_0_INVALID;
    player_getCoords(self, sp38);
    sp38[1] += 60.0f;
    sp34 = player_spawnWaterBubbles(self, sp38, 25.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198*)sp34, -0x3C, -0x32, -0x3C, 0x3C, 0x64, 0x3C);
    particleEmitter_emitN(sp34, 1);
    if (baanim_isAt(self, 0.3f) != 0)
    {
        baeyes_open(self);
    }
    if (anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0)
    {
        nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
    }
    bs_setState(self, nextState);
}

void bsbswim_endHurtReaction(PlayerState* self)
{
    player_startDamageTimer(self);
    player_enableCollision(self);
    baeyes_open(self);
    bsbswim_exit(self);
}

s32 bsbswim_state7F_getScript(s32 arg0)
{
    return D_80801EA0_bsbswim[arg0];
}

void bsbswim_endSpin(PlayerState* self)
{
    _baspin_end(self);
    bsbswim_exit(self);
}

void bsbswim_startSpin(PlayerState* self) 
{
    bsbswim_enter(self);
    _baspin_start(self, 0xB9, 0.7f, 3, 1);
}

void bsbswim_updateSpin(PlayerState* self) 
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_spawnSwimBubbles(self, 40.0f, 0.0f);
    if (_baspin_update(self) == 2) 
    {
        nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
    }
    bs_setState(self, nextState);
}

s32 bsbswim_stateBF_getScript(s32 arg0) 
{
    return D_80801EB0_bsbswim[arg0];
}

void bsbswim_restoreBouncePhysics(PlayerState* self) 
{
    _babounce_restorePhysics(self);
    player_setCollisionMode(self, 3);
    bsbswim_exit(self);
}

void bsbswim_startBounce(PlayerState* self) 
{
    bsbswim_enter(self);
    player_setCollisionMode(self, 1);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0xF, 0.5823f);
}

void bsbswim_updateBounce(PlayerState* self) 
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_updateAnimation(self) != 0)
    {
        nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
    }
    bs_setState(self, nextState);
}

s32 bsbswim_stateA2_getScript(s32 arg0) 
{
    return D_80801EC0_bsbswim[arg0];
}

void bsbswim_dive_init(PlayerState* self) {
    ability_markFirstUse(0x3F);
    baanim_playForDuration_onceSmooth(self, 0x3C, 1.5f);
    bsbswim_setMovementTypes(self);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    baphysics_set_target_velocity(self, NULL);
    bsbswim_enter(self);
    _baswim_raiseMinimumSpeed(self, 0.0f);
    _baswim_setDeceleration(self, 600.0f);
    bapitch_setAngularVelocity(self, 200.0f, 2.5f);
    func_8009D874(self);
    self->unk164.bytes[0] = 0;
}

void bsbswim_updateDive(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp20;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    switch (self->unk164.bytes[0])
    {
    case 0:
        bapitch_setIdeal(self, 50.0f);
        if (anctrl_isAt(sp20, 0.2916f) != 0)
        {
            if (_baswim_isNearWaterSurface(self) != 0)
            {
                player_spawnWaterEntrySplash(self);
            }
            _baswim_raiseMinimumSpeed(self, 400.0f);
            _baswim_setDeceleration(self, 300.0f);
            self->unk164.bytes[0] = 1;
        }
        break;
    case 1:
        _baswim_updateYaw(self);
        _baswim_updateVelocity(self);
        if (anctrl_isAt(sp20, 0.58f) != 0)
        {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    }
    if (anctrl_isAt(sp20, 0.6f) != 0)
    {
        basfx_play(self, 0x3FD, 1.0f);
    }
    if (player_inWater(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbswim_dive_end(PlayerState* self)
{
    bsbswim_exit(self);
}

s32 bsbswim_dive_getScript(s32 arg0)
{
    return D_80801ED0_bsbswim[arg0];
}

void bsbswim_startSinking(PlayerState* self)
{
    s32 var_a1;

    var_a1 = bs_hasPreviousStateFlags(self, 4) != 0;
    if (var_a1 == 0)
    {
        var_a1 = character_isSplitActive() != 0;
    }
    self->unk15C.word = var_a1;
    _basudie_startGlobalDeath(self);
    baanim_playForDuration_loopSmooth(self, 0xB9, 0.7f);
    bsbswim_setMovementTypes(self);
    bsbswim_enter(self);
    baphysics_set_velocity_ease_rate(self, 1.0f);
    baphysics_set_target_velocity(self, NULL);
    baphysics_set_velocity(self, NULL);
    bapitch_setIdeal(self, 275.0f);
    baroll_setIdeal(self, 0.0f);
    player_disableCollision(self);
    _batimer_set(self, 0, 0.0f);
    _batimer_set(self, 1, 0.0f);
    player_setWaterBubbleState(self, 3);
    basfx_playWithVolume(self, 0x467, 1.0f, 0x5DC0);
    _baswim_setAimEnabled(self, 0);
}

void bsbswim_updateSinking(PlayerState* self)
{
    s32 pad;
    f32 sp48[3];
    s32 sp44;
    f32 sp38[3];
    ml_rotateOffsetPitchYaw(sp48, -90.0f, 0.0f, 0.0f, 0.0f, 100.0f);
    baphysics_set_target_velocity(self, sp48);
    baphysics_set_velocity(self, sp48);
    _batimer_increment(self, 1);
    if ((_batimer_isAt_rising(self, 1, 0.2f) != 0) || (_batimer_isAt_rising(self, 1, 0.8f) != 0) || (_batimer_isAt_rising(self, 1, 1.4f) != 0))
    {
        basfx_playWithVolume(self, 0x468, 1.0f, 0x5DC0);
    }
    if (main_getFrameCountBits(1) == 0)
    {
        player_getCoords(self, sp38);
        sp38[1] += 60.0f;
        sp44 = player_spawnWaterBubbles(self, sp38, 25.0f);
        particleEmitter_setVelocityRange((unkStruct800BA198*)sp44, -0x3C, -0x32, -0x3C, 0x3C, 0x64, 0x3C);
        particleEmitter_emitN(sp44, 1);
    }
    if (_batimer_isGreaterThan(self, 1, 1.55f) != 0)
    {
        baphysics_set_vertical_velocity(self, -50.0f);
    }
    if (_batimer_isAt_rising(self, 1, 1.9f) != 0)
    {
        bacamctrl_setOverrideState(self, 0xA);
        _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 80.0f);
        if (self->unk15C.word != 0) {
            _batimer_set(self, 0, 0.5f);
        }
        else {
            player_startDeathMusic(self);
            _batimer_set(self, 0, 3.5f);
        }
    }
    if (_batimer_decrement(self, 0) != 0) {
        _basudie_updateControlMode(self);
    }
    bs_setState(self, BS_STATE_0_INVALID);
}

void bsbswim_endSinking(PlayerState* self) {
    _baswim_setAimEnabled(self, 1);
    player_setWaterBubbleState(self, 1);
    bacamctrl_clearOverrideState(self);
    player_enableCollision(self);
    bsbswim_exit(self);
}

s32 bsbswim_state54_getScript(s32 arg0) {
    return D_80801EE0_bsbswim[arg0];
}

void bsbswim_state78_init(PlayerState* self) {
    baanim_playForDuration_loopSmooth(self, 0x70, 2.0f);
    bsbswim_setMovementTypes(self);
    baphysics_set_target_velocity(self, NULL);
    _baswim_setSpeed(self, 0.0f);
    baphysics_set_velocity(self, NULL);
    bsbswim_enter(self);
    player_updateAimAtTarget(self);
    _baswim_setAimEnabled(self, 0);
}

void bsbswim_state78_update(PlayerState* self) {
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    player_updateAimAtTarget(self);
    if (player_inWater(self) == 0) {
        sp1C = 0x74;
    }
    if (bs_getControlState(self) == 0) {
        sp1C = BS_STATE_2B_SWIM_UNDERWATER_KICK;
    }
    bs_setState(self, sp1C);
}

void bsbswim_exitWithAim(PlayerState* self)
{
    _baswim_setAimEnabled(self,0x1);
    bsbswim_exit(self);
}

s32 bsbswim_getWaterFallState(s32 arg0) {
    return D_80801EF0_bsbswim[arg0];
}

void bsbswim_updateWaterFall(PlayerState* self)
{
    AnimCtrl* temp_s0;
    f32 sp28;
    f32 temp_f0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    bsbswim_enter(self);
    player_exitJiggyDance(self);
    sp28 = player_getPeakHeightAboveWater(self);
    if (bs_getPreviousState(self) == BS_STATE_F_BBUSTER)
    {
        sp28 = ml_max_f(sp28, 600.0f);
    }
    if (sp28 > 80.0f)
    {
        anctrl_reset(temp_s0);
        anctrl_setIndex(temp_s0, 0xEA);
        anctrl_setPlaybackType(temp_s0, 3);
        anctrl_setDuration(temp_s0, 1.2f);
        anctrl_setStart(temp_s0, 0.8204f);
        anctrl_start(temp_s0);
    }
    else
    {
        anctrl_reset(temp_s0);
        anctrl_setIndex(temp_s0, 0x57);
        anctrl_setPlaybackType(temp_s0, 2);
        anctrl_setDuration(temp_s0, 1.2f);
        anctrl_setStart(temp_s0, 0.6412f);
        anctrl_start(temp_s0);
    }
    temp_f0 = ml_map_f(sp28, 40.0f, 1000.0f, -300.0f, -1200.0f);
    self->unk178 = temp_f0;
    baphysics_set_vertical_velocity(self, temp_f0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_9_NO_GRAVITY);
    baphysics_set_type(self, BA_PHYSICS_6_AIRBORNE);
}

void bsbswim_state4C_update(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp40[3];
    s32 sp3C;

    nextState = BS_STATE_0_INVALID;
    player_getCoords(self, &sp40);
    sp40[1] += 60.0f;
    sp3C = player_spawnWaterBubbles(self, &sp40, 20.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198*)sp3C, -0x1E, -0x1E, -0x1E, 0x1E, 0x1E, 0x1E);
    particleEmitter_emitN(sp3C, 1);
    if (self->unk178 < 0.0f)
    {
        self->unk178 += ml_max_f(mlAbsF(self->unk178) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(self, self->unk178);
    }
    if (player_isStable(self) != 0)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    if (baphysics_get_vertical_velocity(self) >= 0.0f)
    {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, nextState);
}

void bsbswim_state4C_end(PlayerState* self)
{
    bsbswim_exit(self);
}

s32 bsbswim_state4C_getScript(s32 arg0)
{
    return D_80801F00_bsbswim[arg0];
}

void bsbswim_startDroneMode(PlayerState* self)
{
    bsbswim_enter(self);
    _bsdrone_initMode(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
}

void bsbswim_updateDroneMode(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_badrone_isDryMode(self) != 0)
    {
        nextState = BS_STATE_BB;
    }
    _bsdrone_updateMode(self);
    bs_setState(self, nextState);
}

void bsbswim_endDroneMode(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbswim_exit(self);
}

s32 bsbswim_state97_getScript(s32 arg0)
{
    return D_80801F10_bsbswim[arg0];
}

void bsbswim_updateTorpedo(PlayerState* self)
{
    if (bs_getInterruptType(self) == 0x11)
    {
        bainterrupt_applyDefaultReaction(self);
        return;
    }
    bainterrupt_handleInterrupt(self);
}

void bsbswim_enterTorpedo(PlayerState* self)
{
    if (self->unk164.bytes[1] != 0) {
        _baduo_setState(self, 3);
    }
    bsbswim_exit(self);
}

void bsbswim_talonTorpedoReturn_init(PlayerState* self)
{
    bsbswim_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x131, 1.5f);
    bsbswim_setMovementTypes(self);
    baphysics_set_target_velocity(self, NULL);
    baphysics_set_velocity(self, NULL);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    self->unk164.bytes[1] = 0;
}

void bsbswim_startTalonTorpedo(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp30[3];
    s32 temp;
    nextState = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.21f) != 0)
    {
        func_800A0CF4(self, 0);
        _baduo_startTalonTorpedo(self);
        player_setTransformation(self, TRANSFORM_A_BANJO);
        self->unk164.bytes[1] = 1;
        player_getCoords(self, sp30);
        sp30[1] += 60.0f;
        temp = player_spawnWaterBubbles(self, sp30, 70.0f);
        func_800BABB8(temp, sp30, sp30, 1.0f, &D_80801F20_bsbswim);
        basfx_playWithVolume(self, 0x4592, 1.0f, 0x55F0);
        nextState = 0xED;
    }
    bs_setState(self, nextState);
}

s32 bsbswim_getInterruptState(s32 arg0)
{
    return D_80801F78_bsbswim[arg0];
}

void bsbswim_handleTorpedoInterrupt(PlayerState* self)
{

    switch (bs_getInterruptType(self))
    {
    case 0x71:
        self->unk164.bytes[3] = 1;
        bs_setInterruptResponse(self, 2);
        return;
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x31:
    case 0x33:
    case 0x4E:
    case 0x51:
    case 0x52:
    case 0x68:
    case 0x6F:
        if (self->unk164.bytes[3] == 0) {
            character_stopTalonTorpedo();
            bainterrupt_applyDefaultReaction(self);
            return;
        }
        return;
    default:
        bainterrupt_applyDefaultReaction(self);
        break;
    }
}

void bsbswim_enterTorpedoSwim(PlayerState* self)
{
    self->unk164.bytes[3] = 0;
    baanim_playForDuration_loopSmooth(self, 0x70, 2.0f);
    bsbswim_setMovementTypes(self);
    baphysics_set_target_velocity(self, NULL);
    _baswim_setSpeed(self, 0);
    baphysics_set_velocity(self, NULL);
    bsbswim_enter(self);
    _baswim_setAimEnabled(self, 0);
    func_80091104(self, 0);
}

void bsbswim_stateED_update(PlayerState* self) {}

void func_80801C0C_bsbswim(PlayerState* self) {
    func_80091104(self, 1);
    _baswim_setFollowRotation(self, 1, 1);
    player_resetGroundStateFlag(self);
    bsbswim_exit(self);
}

s32 bsbswim_stateED_getScript(s32 arg0) {
    return D_80801F88_bsbswim[arg0];
}

void bsbswim_enterUnderwaterKick(PlayerState* self) {
    bsbswim_enter(self);
    baanim_playForDuration_once(self, 0x136, 0.6f);
    bsbswim_setMovementTypes(self);
    baphysics_set_target_velocity(self, NULL);
    baphysics_set_velocity(self, NULL);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    func_800A0CF4(self, 1);
}

void bsbswim_updateUnderwaterKick(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if ((baanim_isStopped(self) != 0) || (_baswim_getInput(self) != 0)) {
        nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
    }
    bs_setState(self, nextState);
}

void func_80801D30_bsbswim(PlayerState* self)
{
    bsbswim_exit(self);
}

s32 bsbswim_entrypoint_14(s32 arg0)
{
    return D_80801F98_bsbswim[arg0];
}