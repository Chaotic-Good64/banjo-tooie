#include "bs/hock.h"

extern s32 D_80800870_bsbshock[];
extern s32 D_80800880_bsbshock[];

void bsbshock_startShockFall(PlayerState* self) {
    AnimCtrl* sp34;
    s32 pad;
    f32 sp2C;
    s32 pad2;

    sp34 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(sp34);
    anctrl_setIndex(sp34, 0x48);
    anctrl_setTransitionDuration(sp34, 0.4f);
    anctrl_setDuration(sp34, 4.2f);
    anctrl_setSubrange(sp34, 0.0f, 0.1061f);
    anctrl_setPlaybackType(sp34, 1);
    anctrl_start(sp34);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f)
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    _bswalk_entrypoint_1(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    func_800A0CE8(self, 1);
    func_800A0CF4(self, 1);
    func_8009D874(self);
    self->unk164.bytes[0] = sfxsource_new();
    sfxsource_setDistanceMode(self->unk164.bytes[0], 0);
    sfxsource_reset(self->unk164.bytes[0]);
    sfxSource_setunk43_7ByIndex(self->unk164.bytes[0], 3);
    sfxsource_setSfxId(self->unk164.bytes[0], 0x41D);
    sfxsource_setPitchSlide(self->unk164.bytes[0], 1.4f, 0.4f, -1.2f);
    player_setModelYawOffset(self, -87.0f);
    player_addVertical(self, -87.0f);
    self->unk15C.word = 1;
    self->unk160.word = 0;
}

void bsbshock_updateShockFall(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    if (player_isStable(self) != 0)
    {
        if ((func_8001211C() % 2))
        {
            player_spawnJumpParticles(self);
        }
    }
    else
    {
        player_spawnJumpParticles(self);
    }
    _bswalk_entrypoint_1(self);
    baphysics_get_velocity_vec3f(self, &sp24);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk160.word)
    {
    case 0:
        if (func_8008E260(self) != 0)
        {
            nextState = BS_STATE_3D_FALL_TUMBLING;
        }
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            anctrl_setSubrange(sp30, 0.0f, 1.0f);
            anctrl_setDuration(sp30, 2.8f);
            anctrl_setPlaybackType(sp30, 1);
            self->unk160.word = 1;
        }
        break;
    case 1:
        if (anctrl_isAt(sp30, 0.11f) != 0)
        {
            sfxsource_play(self->unk164.bytes[0]);
        }
        if (anctrl_isAt(sp30, 0.4036f) != 0)
        {
            anctrl_setDuration(sp30, 1.4f);
        }
        if (anctrl_isStopped(sp30) != 0)
        {
            nextState = BS_STATE_1_IDLE;
        }
        break;
    }
    if (player_isAboutToLand(self, 0x3C) != 0)
    {
        if ((anctrl_getAnimTimer(sp30) < 0.3637f) && (bakey_released(self, BUTTON_A) != 0))
        {
            self->unk15C.word = 0;
        }
        if (player_isStable(self) != 0)
        {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
        }
    }
    else {
        if (bainput_func_80097DF4(self) != 0)
        {
            nextState = BS_STATE_10_FFLAP;
        }
        if (bainput_should_beak_bust(self) != 0)
        {
            nextState = BS_STATE_F_BBUSTER;
        }
    }
    if ((anctrl_isAt(sp30, 0.3637f) != 0) && (self->unk15C.word != 0))
    {
        nextState = 0x22;
    }
    if (anctrl_isAt(sp30, 0.4653f) != 0)
    {
        baphysics_set_vertical_velocity(self, 180.0f);
        player_setModelYawOffset(self, 0.0f);
        player_addVertical(self, 87.0f);
    }
    if ((sp24[1] < 0.0f) && (player_inWater(self) != 0))
    {
        nextState = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, nextState);
}

void bsbshock_resetShockFall(PlayerState* self)
{
    sfxsource_freeSfxsourceByIndex(self->unk164.bytes[0]);
    func_800A0CE8(self, 0);
    func_800A0CF4(self, 0);
    if (player_getModelPivotYaw(self) != 0.0f)
    {
        player_setModelYawOffset(self, 0.0f);
        player_addVertical(self, 87.0f);
    }
}

s32 bsbshock_shockSpringReady_getScript(s32 arg0)
{
    return D_80800870_bsbshock[arg0];
}

void bsbshock_startShockJump(PlayerState* self)
{
    AnimCtrl* sp34;
    s32 pad;
    f32 sp2C;

    sp34 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(sp34);
    anctrl_setSmoothTransition(sp34, 0);
    anctrl_setIndex(sp34, 0x49);
    anctrl_setDuration(sp34, 0.8f);
    anctrl_setStart(sp34, 0.6739f);
    anctrl_setSubrange(sp34, 0.0f, 1.0f);
    anctrl_setPlaybackType(sp34, 1);
    anctrl_start(sp34);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f)
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    _bswalk_entrypoint_1(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 1250.0f);
    baphysics_set_gravity(self, -1200.0f);
    basfx_playWorldSoundDefaultVolume(self, 0x408, 1.0f);
    func_800A0CE8(self, 1);
    func_800A0CF4(self, 1);
    ability_markFirstUse(0x45);
    player_setModelYawOffset(self, -87.0f);
    player_addVertical(self, -87.0f);
    basfx_playSecond(self, 0x43A, 1.0f);
    self->unk160.word = 0;
}

void bsbshock_updateShockJump(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp28[3];
    AnimCtrl* sp24;

    nextState = BS_STATE_0_INVALID;
    sp24 = baanim_getAnimCtrlPtr(self);
    _bswalk_entrypoint_1(self);
    baphysics_get_velocity_vec3f(self, &sp28);
    if (anctrl_isAt(sp24, 0.7618f) != 0)
    {
        anctrl_setDuration(sp24, 3.0f);
    }
    if ((bakey_released(self, BUTTON_A) != 0) && (sp28[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    if (self->unk160.word == 0)
    {
        player_spawnJumpParticles(self);
        if (sp28[1] < 0.0f)
        {
            nextState = BS_STATE_2F_FALL;
        }
    }
    if (player_isStable(self) == 0)
    {
        if (func_8008E260(self) != 0)
        {
            nextState = BS_STATE_3D_FALL_TUMBLING;
        }
        if (bainput_func_80097DF4(self) != 0)
        {
            nextState = BS_STATE_10_FFLAP;
        }
        if (bainput_should_beak_bust(self) != 0)
        {
            nextState = BS_STATE_F_BBUSTER;
        }
        if (player_canGripGrab(self) != 0)
        {
            nextState = BS_STATE_A8_GRIP_GRAB_START;
        }
    }
    bs_setState(self, nextState);
}

void bsbshock_resetShockJump(PlayerState* self)
{
    if (bs_getNextState(self) != BS_STATE_11_RATATAP)
    {
        baphysics_reset_gravity(self);
    }
    func_800A0CE8(self, 0);
    func_800A0CF4(self, 0);
    player_setModelYawOffset(self, 0.0f);
    player_addVertical(self, 87.0f);
}

s32 bsbshock_shockSpringJump_getScript(s32 arg0) {
    return D_80800880_bsbshock[arg0];
}
