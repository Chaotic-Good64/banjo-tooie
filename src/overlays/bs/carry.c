#include "bs/carry.h"

extern s32 D_808007B0_bscarry[];
extern s32 D_808007C0_bscarry[];
extern s32 D_808007D0_bscarry[];
extern s32 D_808007E0_bscarry[];
extern s32 D_808007F0_bscarry[];

void bscarry_handleInterrupt(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
    case 8:
        bs_setInterruptResponse(self, 2);
        bs_setState(self, 0x3C);
        return;
    case 18:
        player_throwHeldActor(self, player_getHeldProp(self));
        return;
    case 22:
        if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_1_THROW) != 0)
        {
            bs_setState(self, 0x5B);
            bs_setInterruptResponse(self, 2);
            return;
        }
        bs_setInterruptResponse(self, 1);
        return;
    default:
        bainterrupt_applyDefaultReaction(self);
        return;
    }
}

void bscarry_updateDroneMode(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
    case 8:
    case 0x12:
    case 0x16:
        bscarry_handleInterrupt(self);
        return;
    }
    _bsdrone_updateOptional(self);
}

void bscarry_setSpeedFromStick(PlayerState* self) {
    f32 sp24;
    sp24 = bastick_getZonePosition(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    case BS_STICK_ZONE_ID_1:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 30.0f, 60.0f));
        return;
    case BS_STICK_ZONE_ID_2:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 60.0f, 300.0f));
        return;
    }
}

void bscarry_exitCarry(PlayerState* self)
{
    if (bs_hasNextStateFlags(self, 0x400) == 0)
    {
        bastick_popZone(self);
    }
}

void bscarry_enterCarry(PlayerState* self)
{
    if (bs_hasPreviousStateFlags(self, 0x400) == 0)
    {
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 0.2f);
        bastick_setZoneMax(self, 2, 1.0f);
    }
}

void bscarry_state9F_end(PlayerState* self)
{
    bscarry_exitCarry(self);
}

void bscarry_enterWalk(PlayerState* self)
{
    bscarry_enterCarry(self);
    baanim_playForDuration_loopSmooth(self, 0x28, 0.8f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(self, 30.0f, 60.0f, 1.8f, 1.2f);
}

void bscarry_updateWalk(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bscarry_setSpeedFromStick(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        if (baphysics_is_horizontal_speed_within(self, 1.0f) != 0) {
            nextState = 0x3A;
        }
        break;
    case BS_STICK_ZONE_ID_2:
        nextState = 0x3B;
        break;
    }
    if (_bahold_getMarker(self) == 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bscarry_state9F_getScript(s32 arg0) {
    return D_808007B0_bscarry[arg0];
}

void bscarry_state3A_end(PlayerState* self)
{
    bscarry_exitCarry(self);
}

void bscarry_enterRun(PlayerState* self) {
    bscarry_enterCarry(self);
    baanim_playForDuration_loopSmooth(self, 0x72, 1.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void bscarry_updateRun(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_1:
        nextState = 0x9F;
        break;
    case BS_STICK_ZONE_ID_2:
        nextState = 0x3B;
        break;
    }
    if (_bahold_getMarker(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bscarry_state3A_getScript(s32 arg0) {
    return D_808007C0_bscarry[arg0];
}

void bscarry_state3B_end(PlayerState* self)
{
    bscarry_exitCarry(self);
}

void bscarry_enterFastWalk(PlayerState* self)
{
    bscarry_enterCarry(self);
    baanim_playForDuration_loopSmooth(self, 0x73, 0.8f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(self, 60.0f, 300.0f, 0.84f, 0.4f);
}

void bscarry_updateFastWalk(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_playStepAtAnimTime(self, 0.4f, 4);
    player_playStepAtAnimTime(self, 0.9f, 3);
    bscarry_setSpeedFromStick(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        if (baphysics_is_horizontal_speed_within(self, 1.0f) != 0) {
            nextState = 0x3A;
        }
        break;
    case BS_STICK_ZONE_ID_1:
        nextState = 0x9F;
        break;
    }
    if (_bahold_getMarker(self) == 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bscarry_state3B_getScript(s32 arg0) {
    return D_808007D0_bscarry[arg0];
}

void bscarry_endDroneMode(PlayerState* self)
{
    _bsdrone_endMode(self);
    bscarry_exitCarry(self);
}

void bscarry_startDroneMode(PlayerState* self)
{
    bscarry_enterCarry(self);
    _bsdrone_initMode(self);
}

void bscarry_state40_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
}

s32 bscarry_state40_getScript(s32 arg0) {
    return D_808007E0_bscarry[arg0];
}

void bscarry_stateA0_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bscarry_exitCarry(self);
}

void bscarry_stateA0_init(PlayerState* self)
{
    bscarry_enterCarry(self);
    _bsrest_startDefault(self);
}

void bscarry_stateA0_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0)
    {
        nextState = 0x3A;
    }
    if (_bahold_getMarker(self) == 0)
    {
        nextState = 0x73;
    }
    bs_setState(self, nextState);
}

s32 bscarry_stateA0_getScript(s32 arg0)
{
    return D_808007F0_bscarry[arg0];
}
