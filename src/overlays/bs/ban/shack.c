#include "bs/ban/shack.h"

extern s32 D_80800CB0_bsbanshack[];
extern s32 D_80800CC0_bsbanshack[];
extern s32 D_80800CD0_bsbanshack[];
extern s32 D_80800CE0_bsbanshack[];
extern s32 D_80800CF0_bsbanshack[];
extern s32 D_80800D00_bsbanshack[];
extern s32 D_80800D10_bsbanshack[];

BanjoStateId bsbanshack_getNextState(PlayerState* self, BanjoStateId arg1)
{
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = BS_STATE_16E_SHACK_PACK_JUMP;
    }
    if (bs_slideTimerActive(self))
    {
        arg1 = BS_STATE_1_IDLE;
    }
    if (func_8008E260(self) != 0)
    {
        arg1 = BS_STATE_3D_FALL_TUMBLING;
    }
    if (bakey_released(self, BUTTON_Z) != 0)
    {
        arg1 = BS_STATE_16B_SHACK_PACK_EXIT;
    }
    return arg1;
}

BanjoStateId bsbanshack_getMoveState(PlayerState* self, BanjoStateId arg1)
{
    arg1 = arg1;
    if (bastick_getZone(self) > 0)
    {
        arg1 = BS_STATE_16D_SHACK_PACK_WALK;
    }
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = BS_STATE_16E_SHACK_PACK_JUMP;
    }
    if (bs_slideTimerActive(self))
    {
        arg1 = BS_STATE_1_IDLE;
    }
    if (func_8008E260(self) != 0)
    {
        arg1 = BS_STATE_3D_FALL_TUMBLING;
    }
    if (bakey_released(self, BUTTON_Z) != 0)
    {
        arg1 = BS_STATE_16B_SHACK_PACK_EXIT;
    }
    return arg1;
}

void bsbanshack_setSpeedFromStick(PlayerState* self)
{
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0)
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 300.0f));
}

void bsbanshack_updatePackState(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_13_BANSHACK) != 0)
    {
        if (_babackpack_get_state(self) != 5)
        {
            _babackpack_set_state(self, 5);
        }
    }
    else
    {
        if (_babackpack_get_state(self) != 1)
        {
            _babackpack_set_state(self, 1);
        }
        func_800A0CD0(self, 1);
        if (bs_getCurrentState(self) != 0x16B)
        {
            baanim_playForDuration_once(self, 0x6F, 5.5f);
            baanim_updateAnimation(self);
        }
        player_resetBodySize(self);
        bastick_popZone(self);
    }
}

void bsbanshack_enter(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_13_BANSHACK) == 0) {
        _babackpack_set_state(self, 5);
        func_800A0CD0(self, 0);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setBodySize(self, 53.0f, 25.0f);
        player_setGroundProbeHeight(self, 53.0f);
    }
}

void bsbanshack_shackPackEnter_end(PlayerState* self) {
    if (self->unk15C.bytes[1] != 0) {
        bsbanshack_updatePackState(self);
        return;
    }
    if (_babackpack_get_state(self) != 1) {
        func_800A0CD0(self, 1);
        _babackpack_set_state(self, 1);
    }
}

void bsbanshack_startIdle(PlayerState* self) {
    self->unk15C.bytes[1] = 0;
    baanim_playForDuration_onceSmooth(self, 0x145, 1.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bainput_enable(self, BA_INPUT_5_EXIT_FIRST_PERSON, 0);
}

void bsbanshack_updateEntry(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bainput_enable(self, BA_INPUT_5_EXIT_FIRST_PERSON, 1);
    if (baanim_isAt(self, 0.31f) != 0) {
        basfx_playWorldSoundDefaultVolume(self, 0x3FF, 0.9f);
    }
    if (baanim_isAt(self, 0.1976f) != 0) {
        self->unk15C.bytes[1] = 1;
        bsbanshack_enter(self);
    }
    if (baanim_isStopped(self) != 0) {
        nextState = BS_STATE_16C_SHACK_PACK_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanshack_shackPackEnter_getScript(s32 arg0) {
    return D_80800CB0_bsbanshack[arg0];
}

void bsbanshack_exit(PlayerState* self)
{
    bsbanshack_updatePackState(self);
}

void bsbanshack_enterJump(PlayerState* self) {
    bsbanshack_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x295, 1.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbanshack_updateJumpStart(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp28;

    nextState = BS_STATE_0_INVALID;
    sp28 = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(sp28, 0.29f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x583, 0.95f, 1.05f, 0x55F0, 0x55F0);
    }
    if (anctrl_isAt(sp28, 0.74f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x584, 0.95f, 1.05f, 0x55F0, 0x55F0);
    }
    if (baanim_isAt(self, 0.1351f) != 0) {
        baphysics_set_vertical_velocity(self, 600.0f);
    }
    if (baanim_isAt(self, 0.6757f) != 0) {
        _babackpack_set_state(self, 1);
        func_800A0CD0(self, 1);
    }
    if (baanim_isStopped(self) != 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanshack_shackPackExit_getScript(s32 arg0) {
    return D_80800CC0_bsbanshack[arg0];
}

void bsbanshack_setJumpPhase(PlayerState* self, s32 arg1) 
{
    AnimCtrl* temp_s0;

    switch (arg1) 
    {
    case 0:
        baphysics_reset_gravity(self);
        break;
    case 1:
        temp_s0 = baanim_getAnimCtrlPtr(self);
        self->unk160.word = 0;
        anctrl_reset(temp_s0);
        anctrl_setIndex(temp_s0, 0x294);
        anctrl_setDuration(temp_s0, 1.0f);
        anctrl_setTransitionDuration(temp_s0, 0.134f);
        anctrl_setStart(temp_s0, 0.14f);
        anctrl_setSubrange(temp_s0, 0.0f, 0.7f);
        anctrl_setPlaybackType(temp_s0, 1);
        anctrl_start(temp_s0);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
        baphysics_set_vertical_velocity(self, 610.0f);
        baphysics_set_gravity(self, -1000.0f);
        basfx_playWithVolume(self, 0x589, 1.0f, 0x3A98);
        break;
    case 2:
        baanim_setEndAndDuration(self, 0.81f, 3.2f);
        break;
    case 3:
        baanim_setEndAndDuration(self, 1.0f, 0.8f);
        break;
    }
    self->unk15C.bytes[0] = (u8)arg1;
}

void bsbanshack_exitJump(PlayerState* self)
{
    bsbanshack_setJumpPhase(self,0);
    bsbanshack_updatePackState(self);
}

void bsbanshack_startJump(PlayerState* self) {
    bsbanshack_enter(self);
    self->unk15C.bytes[0] = 0;
    bsbanshack_setJumpPhase(self, 1);
}

void bsbanshack_updateJump(PlayerState* self)
{
    BanjoStateId nextState;
    nextState = BS_STATE_0_INVALID;
    if ((bakey_released(self, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(self) > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.bytes[0])
    {
    case 1:
        bsbanshack_setSpeedFromStick(self);
        if (baanim_isStopped(self) != 0) {
            bsbanshack_setJumpPhase(self, 2);
        }
        if (player_isAboutToLand(self, 0x5A) != 0) {
            bsbanshack_setJumpPhase(self, 3);
        }
        break;
    case 2:
        bsbanshack_setSpeedFromStick(self);
        if (player_isAboutToLand(self, 0x5A) != 0) {
            bsbanshack_setJumpPhase(self, 3);
        }
        break;
    case 3:
        if (player_isStable(self) != 0) {
            if (self->unk160.word == 0)
            {
                self->unk160.word = self->unk160.word + 1;
                player_updateStepEffects(self);
            }
            if (baanim_isStopped(self) != 0) {
                nextState = 0x16C;
            }
            nextState = bsbanshack_getMoveState(self, nextState);
            if (nextState == BS_STATE_0_INVALID)
            {
                baphysics_set_target_horizontal_velocity(self, 0.0f);
            }
        }
        break;
    }
    if (func_8008E260(self) != 0)
    {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    bs_setState(self, nextState);
}

s32 bsbanshack_shackPackJump_getScript(s32 arg0) {
    return D_80800CD0_bsbanshack[arg0];
}

void bsbanshack_shackPackWalk_end(PlayerState* self)
{
    bsbanshack_updatePackState(self);
}

void bsbanshack_enterWalk(PlayerState* self)
{
    bsbanshack_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x146, 0.7f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.1f, 5.0f);
    baanim_setSpeedDurationRange(self, 30.0f, 300.0f, 0.8f, 0.5f);
    baanim_setDurationScale(self, 1.0f);
}

void bsbanshack_updateWalk(PlayerState* self)
{
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bsbanshack_setSpeedFromStick(self);
    player_playStepAtAnimTime(self, 0.25f, 4);
    player_playStepAtAnimTime(self, 0.75f, 3);
    if (baanim_isAt(self, 0.51f) != 0)
    {
        basfx_playWithVolume(self, rand_f() < 0.5f ? 0x58A : 0x58B, 1.0f, 0x1388);
    }
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 3.0f) != 0))
    {
        sp24 = BS_STATE_16C_SHACK_PACK_IDLE;
    }
    bs_setState(self, bsbanshack_getNextState(self, sp24));
}

s32 bsbanshack_shackPackWalk_getScript(s32 arg0) {
    return D_80800CE0_bsbanshack[arg0];
}

void bsbanshack_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbanshack_updatePackState(self);
}
void bsbanshack_startDrone(PlayerState* self)
{
    bsbanshack_enter(self);
    _bsdrone_initMode(self);
}
void bsbanshack_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
}

s32 bsbanshack_state5E_getScript(s32 arg0) {
    return D_80800CF0_bsbanshack[arg0];
}

void bsbanshack_state5F_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbanshack_updatePackState(self);
}
void bsbanshack_startRest(PlayerState* self)
{
    bsbanshack_enter(self);
    _bsrest_startDefault(self);
}
void bsbanshack_updateRest(PlayerState* self)
{
    BanjoStateId nextState;
    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0)
    {
        nextState = BS_STATE_16C_SHACK_PACK_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbanshack_state5F_getScript(s32 arg0)
{
    return D_80800D00_bsbanshack[arg0];
}

void bsbanshack_shackPackIdle_end(PlayerState* self)
{
    bsbanshack_updatePackState(self);
}

void bsbanshack_enterAttack(PlayerState* self)
{
    bsbanshack_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x293, 5.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbanshack_updateAttack(PlayerState* self)
{
    bs_setState(self, bsbanshack_getMoveState(self, 0));
}

s32 bsbanshack_shackPackIdle_getScript(s32 arg0)
{
    return D_80800D10_bsbanshack[arg0];
}
