#include "bs/ban/swim.h"

extern s32 D_80800A30_bsbanswim[];
extern s32 D_80800A40_bsbanswim[];
extern s32 D_80800A50_bsbanswim[];
extern s32 D_80800A60_bsbanswim[];

void bsbanswim_setMovementTypes(PlayerState* self)
{
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_9_NO_GRAVITY);
}

void bsbanswim_enter(PlayerState* self)
{
    //If we were not swimming during the previous state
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

void bsbanswim_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_B_SWIM) == 0) {
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        baphysics_reset_terminal_and_grav(self);
        func_800A0CF4(self, 0);
        player_setCollisionMode(self, 1);
        player_setModelOffsetY(self, 0.0f);
        _baswim_setAimEnabled(self, 0);
        if (bs_getCurrentState(self) != BS_STATE_4C_LANDING_IN_WATER) {
            _baairbar_updateDrain(self, 1);
        }
        _baswim_resetStickZones(self);
    }
}
void bsbanswim_state6D_end(PlayerState* self)
{
    bsbanswim_exit(self);
}

void bsbanswim_enterStroke(PlayerState* self) {
    ability_markFirstUse(0x3F);
    baanim_playForDuration_onceSmoothStartingAt(self, 0x27D, 1.7f, 0.1f);
    bsbanswim_setMovementTypes(self);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    bsbanswim_enter(self);
    _baswim_raiseMinimumSpeed(self, 0.0f);
    _baswim_setDeceleration(self, 600.0f);
    bapitch_setAngularVelocity(self, 200.0f, 2.5f);
    self->unk164.bytes[0] = 0;
}

void bsbanswim_updateEntry(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp20;
    u8 temp_v1;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    temp_v1 = self->unk164.bytes[0];
    switch (temp_v1) 
    {
    case 0:
        bapitch_setIdeal(self, 50.0f);
        if (anctrl_isAt(sp20, 0.37f) != 0) {
            if (_baswim_isNearWaterSurface(self) != 0) {
                player_spawnWaterEntrySplash(self);
            }
            _baswim_raiseMinimumSpeed(self, 300.0f);
            _baswim_setDeceleration(self, 200.0f);
            self->unk164.bytes[0] = 1;
        }
        break;
    case 1:
        _baswim_updateYaw(self);
        _baswim_updateVelocity(self);
        if (anctrl_isAt(sp20, 0.76f) != 0) {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    }
    if (anctrl_isAt(sp20, 0.6f) != 0) {
        basfx_play(self, 0x3FD, 1.0f);
    }
    if (player_inWater(self) == 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanswim_state6D_getScript(s32 arg0) {
    return D_80800A30_bsbanswim[arg0];
}

s32 bsbanswim_isSwimState(BanjoStateId arg0)
{
    if ((arg0 == 0x81) || (arg0 == 0x82) || (arg0 == 0x90))
    {
        return 1;
    }
    return 0;
}

void bsbanswim_exitIfNotSwimming(PlayerState* self)
{
    if (bsbanswim_isSwimState(bs_getNextState(self)) == 0)
    {
        if (player_isSplitWithoutPack(self) != 0) {
            _bapackctrl_setMode(self, 3);
        }
        bsbanswim_exit(self);
    }
}

void bsbanswim_enterLoop(PlayerState* self)
{
    if (bsbanswim_isSwimState(bs_getPreviousState(self)) == 0)
    {
        baanim_playForDuration_loopSmooth(self, 0x27E, 0.75f);
        bsbanswim_setMovementTypes(self);
        bsbanswim_enter(self);
        _baswim_raiseMinimumSpeed(self, 0.0f);
        _baswim_setDeceleration(self, 600.0f);
        baphysics_set_velocity_ease_rate(self, 2.0f);
        if (player_isSplitWithoutPack(self) != 0)
        {
            _bapackctrl_setMode(self, 4);
        }
    }
}

void bsbanswim_state81_end(PlayerState* self)
{
    bsbanswim_exitIfNotSwimming(self);
}

void bsbanswim_setLoopDuration(PlayerState* self) {
    AnimCtrl* sp1C;

    sp1C = baanim_getAnimCtrlPtr(self);
    bsbanswim_enterLoop(self);
    anctrl_setDuration(sp1C, 1.0f);
}

void bsbanswim_updateStroke(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp20;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (anctrl_isAt(sp20, 0.512f) != 0) {
        _baswim_raiseMinimumSpeed(self, 320.0f);
    }
    else {
        _baswim_raiseMinimumSpeed(self, 250.0f);
    }
    if (anctrl_isAt(sp20, 0.17f) != 0) {
        basfx_playWithVolume(self, 0x3FD, 1.9f, 0x2710);
    }
    if (anctrl_isAt(sp20, 0.67f) != 0) {
        basfx_playWithVolume(self, 0x3FD, 1.7f, 0x2710);
    }
    switch (_baswim_getInput(self)) {
    case 1:
        break;
    case 0:
        if (anctrl_isAt(sp20, 0.99f) != 0) {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 2:
        nextState = 0x82;
        break;
    case 3:
        nextState = 0x90;
        break;
    }
    if (_baswim_isAboveWater(self) != 0) {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanswim_state81_getScript(s32 arg0) {
    return D_80800A40_bsbanswim[arg0];
}

void bsbanswim_state82_end(PlayerState* self)
{
    bsbanswim_exitIfNotSwimming(self);
}

void bsbanswim_state82_init(PlayerState* self) {
    AnimCtrl* sp1C;

    sp1C = baanim_getAnimCtrlPtr(self);
    bsbanswim_enterLoop(self);
    anctrl_setDuration(sp1C, 0.8f);
}

void bsbanswim_state82_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp20;
    s32 temp_v0;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (anctrl_isAt(sp20, 0.512f) != 0) {
        _baswim_raiseMinimumSpeed(self, 450.0f);
    }
    else {
        _baswim_raiseMinimumSpeed(self, 300.0f);
    }
    if (anctrl_isAt(sp20, 0.17f) != 0) {
        basfx_playWithVolume(self, 0x3FD, 1.9f, 0x2710);
    }
    if (anctrl_isAt(sp20, 0.67f) != 0) {
        basfx_playWithVolume(self, 0x3FD, 1.7f, 0x2710);
    }
    temp_v0 = _baswim_getInput(self);
    switch (temp_v0) {                              /* irregular */
    case 2:
        break;
    case 0:
        if (anctrl_isAt(sp20, 0.99f) != 0) {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 1:
        nextState = 0x81;
        break;
    case 3:
        nextState = 0x90;
        break;
    }
    if (_baswim_isAboveWater(self) != 0) {
        nextState = BS_STATE_2D_SWIM_IDLE;
    }
    if (player_inWater(self) == 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanswim_state82_getScript(s32 arg0) {
    return D_80800A50_bsbanswim[arg0];
}
void bsbanswim_state90_end(PlayerState* self)
{
    bsbanswim_exitIfNotSwimming(self);
}

void bsbanswim_state90_init(PlayerState* self) 
{
    AnimCtrl* sp1C;

    sp1C = baanim_getAnimCtrlPtr(self);
    bsbanswim_enterLoop(self);
    anctrl_setDuration(sp1C, 0.7f);
}

void bsbanswim_state90_update(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp20;
    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    _baswim_updateYaw(self);
    _baswim_updatePitch(self);
    _baswim_updateVelocity(self);
    if (anctrl_isAt(sp20, 0.512f) != 0)
    {
        _baswim_raiseMinimumSpeed(self, 600.0f);
    }
    else
    {
        _baswim_raiseMinimumSpeed(self, 400.0f);
    }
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
    case 3:
        break;
    case 0:
        if (anctrl_isAt(sp20, 0.99f) != 0)
        {
            nextState = BS_STATE_2B_SWIM_UNDERWATER_KICK;
        }
        break;
    case 1:
        nextState = 0x81;
        break;
    case 2:
        nextState = 0x82;
        break;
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

s32 bsbanswim_state90_getScript(s32 arg0) {
    return D_80800A60_bsbanswim[arg0];
}