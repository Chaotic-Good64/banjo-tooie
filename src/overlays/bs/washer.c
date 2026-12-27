#include "bs/washer.h"

void bswasher_state43_end(PlayerState* self);
void bswasher_state43_init(PlayerState* self);
void bswasher_state43_update(PlayerState* self);
void bswasher_state5D_end(PlayerState* self);
void bswasher_state5D_init(PlayerState* self);
void bswasher_state5D_update(PlayerState* self);
void bswasher_state36_end(PlayerState* self);
void bswasher_state36_init(PlayerState* self);
void bswasher_state36_update(PlayerState* self);
void bswasher_handleInterrupt(PlayerState* self);
void bswasher_state35_end(PlayerState* self);
void bswasher_state35_init(PlayerState* self);
void bswasher_state35_update(PlayerState* self);
void bswasher_state33_end(PlayerState* self);
void bswasher_state33_init(PlayerState* self);
void bswasher_state33_update(PlayerState* self);
void bswasher_state3E_end(PlayerState* self);
void bswasher_state3E_init(PlayerState* self);
void bswasher_state3E_update(PlayerState* self);
void bswasher_state8E_end(PlayerState* self);
void bswasher_state8E_init(PlayerState* self);
void bswasher_state8E_update(PlayerState* self);
void bswasher_state92_end(PlayerState* self);
void bswasher_state92_init(PlayerState* self);
void bswasher_state92_update(PlayerState* self);
void bswasher_state32_end(PlayerState* self);
void bswasher_state32_init(PlayerState* self);
void bswasher_state32_update(PlayerState* self);
void bswasher_state37_end(PlayerState* self);
void bswasher_state37_init(PlayerState* self);
void bswasher_state37_update(PlayerState *self);
void bswasher_state38_end(PlayerState* self);
void bswasher_state38_init(PlayerState* self);
void bswasher_state38_update(PlayerState* self);

s32 D_80801D60_bswasher[44] = {
    0x001D09DC, 0x002CFFD8, 0x0032FFD8, 0x00280064, 0x00280015, 0x00140066, 0x0020F0F0, 0xF0500022,
    0x01800199, 0x02000280, 0x00161000, 0x00180000, 0x00030000, 0x0000002B, 0x01800199, 0x00210000,
    0x00000000, 0x000AFFB0, 0x003C0000, 0xFFB0003C, 0x0000011A, 0x002B0199, 0x01B30021, 0x00000000,
    0x005A000A, 0x0050003C, 0x00000050, 0x003C0000, 0x011A002B, 0x01B301CC, 0x00210000, 0x000000B4,
    0x000A0000, 0x003CFFB0, 0x0000003C, 0xFFB0011A, 0x002B01CC, 0x01E60021, 0x00000000, 0x010E000A,
    0x0000003C, 0x00500000, 0x003C0050, 0x011A0000,
};

BsScript D_80801E10_bswasher[4] = { bswasher_state43_end, bswasher_state43_init, bswasher_state43_update, _basudie_respondToInterrupt };
BsScript D_80801E20_bswasher[4] = { bswasher_state5D_end, bswasher_state5D_init, bswasher_state5D_update, _bsdrone_updateOptional };
BsScript D_80801E30_bswasher[4] = { bswasher_state36_end, bswasher_state36_init, bswasher_state36_update, bswasher_handleInterrupt };
BsScript D_80801E40_bswasher[4] = { bswasher_state35_end, bswasher_state35_init, bswasher_state35_update, bswasher_handleInterrupt };
s32 D_80801E50_bswasher[4] = { 0x03060016, 0x2EE00013, 0x05E80011, 0x00000000 };
BsScript D_80801E60_bswasher[4] = { bswasher_state33_end, bswasher_state33_init, bswasher_state33_update, bswasher_handleInterrupt };
BsScript D_80801E70_bswasher[4] = { bswasher_state3E_end, bswasher_state3E_init, bswasher_state3E_update, bainterrupt_handleInterrupt };
BsScript D_80801E80_bswasher[4] = { bswasher_state8E_end, bswasher_state8E_init, bswasher_state8E_update, bswasher_handleInterrupt };
BsScript D_80801E90_bswasher[4] = { bswasher_state92_end, bswasher_state92_init, bswasher_state92_update, bswasher_handleInterrupt };
BsScript D_80801EA0_bswasher[4] = { bswasher_state32_end, bswasher_state32_init, bswasher_state32_update, bswasher_handleInterrupt };
s32 D_80801EB0_bswasher[5] = { 0x03060016, 0x6D60000A, 0x00CC0013, 0x05E60011, 0x00000000 };
BsScript D_80801EC4_bswasher[4] = { bswasher_state37_end, bswasher_state37_init, bswasher_state37_update, bswasher_handleInterrupt };
BsScript D_80801ED4_bswasher[4] = { bswasher_state38_end, bswasher_state38_init, bswasher_state38_update, bswasher_handleInterrupt };

void bswasher_updateTargetVelocity(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 900.0f));
}

BanjoStateId bswasher_selectNextState(PlayerState* self, BanjoStateId arg1)
{

    if (bainput_should_enter_first_person(self))
    {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_A))
    {
        arg1 = 0x35;
    }
    return arg1;
}

void bswasher_setYawControl(PlayerState* self) {
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 300.0f, 6.0f);
}

void bswasher_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_15_WASHER) == 0) {
        player_setFlag(self, 1, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_popZone(self);
        player_resetBodySize(self);
        player_setGoliathCollisionMask(self, 0);
        player_restoreHitSpheres(self);
        baflag_clear(self, BA_FLAG_3);
        baflag_clear(self, BA_FLAG_4);
        _bawasher_entrypoint_1(self);
        func_80092864(self, 1.0f);
    }
}

void bswasher_enter(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_15_WASHER) == 0) {
        _bawasher_entrypoint_2(self);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setBodySize(self, 100.0f, 52.0f);
        player_setGoliathCollisionMask(self, 1);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 70.0f);
        player_setHitSphereRadius(self, 1, 78.0f);
        baflag_set(self, BA_FLAG_3);
        baflag_set(self, BA_FLAG_4);
        player_setFlag(self, 1, 1);
        func_80092864(self, 1.7999878f);
    }
}

void bswasher_playLandingEffect(PlayerState* self) {
    f32 sp24[3];
    s32 sp20;

    sp20 = graphics_getWeatherEmitter(8);
    player_getCoords(self, &sp24);
    func_800BABB8(sp20, &sp24, NULL, 1.0f, D_80801D60_bswasher);
}

void bswasher_updateModel(PlayerState* self) {
    f32 sp3C;
    s32 pad[3];
    f32 sp2C;
    f32 temp_f0;

    sp2C = yaw_getIdeal(self);
    _bawasher_setModelTurnAngle(self, ml_balancedNormalizeAngle_diff_f(sp2C, yaw_get(self)));
    temp_f0 = baphysics_get_horizontal_velocity(self);
    if (temp_f0 > 1.0f)
    {
        temp_f0 = ml_map_f(temp_f0, 30.0f, 900.0f, 45.0f, 1350.0f);
    }
    else
    {
        temp_f0 = 0.0f;
    }
    _bawasher_setModelSpinSpeed(self, temp_f0);
    temp_f0 = baphysics_get_horizontal_velocity(self);
    if (temp_f0 > 0.0f)
    {
        sp3C = ml_map_f(temp_f0, 30.0f, 900.0f, 0.8f, 1.25f);
    }
    else
    {
        sp3C = 0.8f;
    }
    if (player_isStable(self) == 0) {
        ml_min_f(1.9f, sp3C + 0.3f);
    }
    _bawasher_updateModel(self);
}

void bswasher_setAnimationState(PlayerState* self, s32 arg1) {
    AnimCtrl* sp24;

    switch (arg1)
    {
    case 4:
        break;
    case 1:
        sp24 = baanim_getAnimCtrlPtr(self);
        anctrl_reset(sp24);
        anctrl_setSmoothTransition(sp24, 0);
        anctrl_setIndex(sp24, 0x32);
        anctrl_setSubrange(sp24, 0.0f, 0.2541f);
        anctrl_setDuration(sp24, 2.5f);
        anctrl_setPlaybackType(sp24, 1);
        anctrl_start(sp24);
        basfx_playRandomSound(self, 1.8f);
        break;
    case 2:
        baanim_setEnd(self, 0.5741f);
        basfx_playSecondWithVolume(self, 0x417, 0.8f, 0x4650);
        basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
        baphysics_set_vertical_velocity(self, 400.0f);
        break;
    case 3:
        baanim_setEnd(self, 1.0f);
        basfx_playSecondWithVolume(self, 0x417, 0.8f, 0x4650);
        basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
        break;
    }
    self->unk15C.word = arg1;
}

void bswasher_state43_end(PlayerState* self)
{
    _basudie_endDeath(self);
    bswasher_exit(self);
}

void bswasher_state43_init(PlayerState* self) {
    bswasher_enter(self);
    _basudie_startFall(self, self->unk16C, 420.0f, -1200.0f);
    self->unk15C.word = 0;
    self->unk16C = 250.0f;
    bswasher_setAnimationState(self, 1);
}

void bswasher_state43_update(PlayerState* self)
{
    f32 temp_f0;
    s32 temp_v0;

    _basudie_updateDeath(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.word)
    {
    case 1:
        if (player_isStable(self) != 0)
        {
            bswasher_setAnimationState(self, 2);
        }
        break;
    case 2:
        if (player_isStable(self) != 0)
        {
            bswasher_setAnimationState(self, 3);
        }
        break;
    case 3:
        bswasher_setAnimationState(self, 4);
        break;
    case 4:
        temp_f0 = self->unk16C;
        if (temp_f0 > 0.0f) {
            self->unk16C = ml_max_f(0.0f, temp_f0 - 10.0f);
        }
        break;
    }
    bswasher_updateModel(self);
    bs_setState(self, BS_STATE_0_INVALID);
}

s32 bswasher_state43_getScript(s32 arg0) {
    return D_80801E10_bswasher[arg0];
}

void bswasher_state5D_end(PlayerState* self) {
    if (_badrone_getState(self) == 2) {
        _bafpctrl_entrypoint_10(self, 0);
        player_setFlag(self, 2, 0);
    }
    bswasher_exit(self);
    _bsdrone_endMode(self);
}

void bswasher_state5D_init(PlayerState* self) {
    bswasher_enter(self);
    _bsdrone_initMode(self);
    _batimer_set(self, 2, 0.0f);
    if (_badrone_getState(self) == 2) {
        player_setFlag(self, 2, 1);
        _bafpctrl_entrypoint_10(self, 1);
    }
}

void bswasher_state5D_update(PlayerState* self) {
    _bsdrone_updateMode(self);
    bswasher_updateModel(self);
    if (_badrone_getState(self) == 2) {
        _batimer_decrement(self, 2);
        if ((bakey_pressed(self, BUTTON_Z) != 0) && (_batimer_isZero(self, 2) != 0)) {
            basfx_playWorldSoundRandom(self, 0x573, 1.05f, 1.15f, 0x4E20);
            basfx_playWorldSoundRandom(self, 0x406, 0.85f, 0.95f, 0x4E20);
            _bawasher_fire(self);
            _batimer_set(self, 2, 0.5f);
        }
    }
}

s32 bswasher_state5D_getScript(s32 arg0)
{
    return D_80801E20_bswasher[arg0];
}

void bswasher_state36_end(PlayerState* self)
{
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bswasher_exit(self);
}

void bswasher_state36_init(PlayerState* self)
{
    AnimCtrl* temp_v0;

    bswasher_enter(self);
    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x355);
    anctrl_setStart(temp_v0, 0.5036f);
    anctrl_setDuration(temp_v0, 0.7f);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_start(temp_v0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
    bswasher_setYawControl(self);
    self->unk15C.word = 0;
}

void bswasher_state36_update(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 0);
    bswasher_updateTargetVelocity(self);
    baphysics_get_velocity_vec3f(self, sp24);
    switch (self->unk15C.word)
    {
    case 2:
        break;
    case 0:
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            baanim_setEnd(self, 0.706f);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        if (player_isStable(self) != 0)
        {
            player_resetStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0);
            baanim_setEndAndDuration(self, 1, 1.0f);
            self->unk15C.word = 2;
        }
        break;
    }
    if ((player_isStable(self) != 0) && ((bastick_getZone(self) > 0) || ((self->unk15C.word == 2) && (anctrl_isStopped(sp30) != 0))))
    {
        if (baflag_isTrue(self, BA_FLAG_19) != 0)
        {
            nextState = _badrone_entrypoint_28(self);
        }
        else
        {
            nextState = 0x32;
        }
    }
    bswasher_updateModel(self);
    bs_setState(self, nextState);
}

s32 bswasher_state36_getScript(s32 arg0) {
    return D_80801E30_bswasher[arg0];
}

void bswasher_state35_init(PlayerState* self) {
    s32 pad[2];
    f32 sp2C;
    AnimCtrl* temp_v0;

    bswasher_enter(self);
    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setIndex(temp_v0, 0x355);
    anctrl_setSubrange(temp_v0, 0.0f, 0.5f);
    anctrl_setDuration(temp_v0, 1.0f);
    anctrl_setStart(temp_v0, 0.15f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_6_AIRBORNE);
    bswasher_setYawControl(self);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bswasher_updateTargetVelocity(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -2400.0f);
    basfx_playNextSound(self, 1.35f, 1.45f);
    self->unk15C.word = 0;
}

void bswasher_state35_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bswasher_updateTargetVelocity(self);
    baphysics_get_velocity_vec3f(self, sp24);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word)
    {
    case 0:
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            baanim_setEndAndDuration(self, 1, 0.7f);
            self->unk15C.word = 2;
        }
        else if (anctrl_isStopped(sp30) != 0) {
            baanim_setEndAndDuration(self, 0.706f, 3.0f);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        if (player_isAboutToLand(self, 0x82) != 0) {
            baanim_setEndAndDuration(self, 1, 1.0f);
            self->unk15C.word = 2;
        }
        break;
    case 2:
        player_tiltToFullFloorSlope(self, 0);
        if (player_isStable(self) != 0) {
            player_resetStepFx(self);
            baanim_setEndAndDuration(self, 1, 1.0f);
            self->unk15C.word = 3;
        }
        break;
    case 3:
        yaw_setStickMode(self, 3);
        player_tiltToFullFloorSlope(self, 0);
        if (baphysics_get_horizontal_velocity(self) > 0.0f) {
            nextState = 0x33;
        }
        else if (anctrl_isStopped(sp30) != 0) {
            nextState = 0x32;
        }
        if (bakey_pressed(self, BUTTON_A) != 0) {
            nextState = 0x35;
        }
        break;
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        nextState = 0x38;
    }
    bswasher_updateModel(self);
    bs_setState(self, nextState);
}

void bswasher_state35_end(PlayerState* self) {
    baphysics_reset_gravity(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bswasher_exit(self);
}

s32 bswasher_state35_getScript(s32 self) {
    return D_80801E40_bswasher[self];
}

void bswasher_handleInterrupt(PlayerState* self) {
    if (bs_getInterruptType(self) == 0x65) {
        self->unk160.object = bainterrupt_getMarker(self);
        bs_setState(self, 0x37);
    }
    bainterrupt_applyDefaultReaction(self);
}

void bswasher_freeSound(PlayerState* self) {

    if (self->unk164.bytes[1] != 0) {
        sfxsource_freeSfxsourceByIndex(self->unk164.bytes[1]);
        self->unk164.bytes[1] = 0U;
    }
}

void bswasher_startSound(PlayerState* self) {
    self->unk164.bytes[1] = basfx_playSoundListAtPlayer(self, 0, D_80801E50_bswasher);
}

void bswasher_updateSound(PlayerState* self)
{
    s32 pad;
    f32 sp38;
    f32 sp2C[3];

    if (self->unk164.bytes[1] != 0)
    {
        sp38 = baphysics_get_horizontal_velocity(self);
        player_getCoords(self, sp2C);
        sfxsource_setPosition(self->unk164.bytes[1], sp2C);
        sfxsource_setPitch(self->unk164.bytes[1], ml_map_f(sp38, 0.0f, 900.0f, 0.9f, 1.2f));
    }
}

void bswasher_state33_end(PlayerState* self)
{
    bswasher_freeSound(self);
    bswasher_exit(self);
}

void bswasher_state33_init(PlayerState* self) {
    bswasher_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x359, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 30.0f, 900.0f, 0.7f, 0.3f);
    baanim_setDurationScale(self, 1.0f);
    bswasher_setYawControl(self);
    bswasher_startSound(self);
}

void bswasher_state33_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bswasher_updateSound(self);
    player_tiltToFullFloorSlope(self, 0);
    bswasher_updateTargetVelocity(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        nextState = 0x32;
    }
    if (player_shouldFall(self) != 0) {
        nextState = 0x36;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        nextState = 0x35;
    }
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        nextState = 0x38;
    }
    if (bs_slideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    bswasher_updateModel(self);
    bs_setState(self, nextState);
}

s32 bswasher_state33_getScript(s32 arg0) {
    return D_80801E60_bswasher[arg0];
}

void bswasher_state3E_end(PlayerState* self)
{
    _baspin_end(self);
    bswasher_exit(self);
}

void bswasher_state3E_init(PlayerState* self) {
    bswasher_enter(self);
    _baspin_start(self, 0x358, 1.8f, 2, 0);
}

void bswasher_state3E_update(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bswasher_updateModel(self);
    if (func_8009640C(self) != 0) {
        player_resetStepFx(self);
    }
    if (_baspin_update(self) == 2) {
        sp24 = 0x32;
    }
    bs_setState(self, sp24);
}

s32 bswasher_state3E_getScript(s32 arg0) {
    return D_80801E70_bswasher[arg0];
}

void bswasher_state8E_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bswasher_exit(self);
}

void bswasher_state8E_init(PlayerState* self) {
    bswasher_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x358, 0.5128f);
    anctrl_setAnimTimer(baanim_getAnimCtrlPtr(self), 0.1026f);
}

void bswasher_state8E_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(self) != 0) {
        bswasher_updateTargetVelocity(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x32;
    }
    bs_setState(self, nextState);
}

s32 bswasher_state8E_getScript(s32 arg0) {
    return D_80801E80_bswasher[arg0];
}

void bswasher_state92_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bswasher_exit(self);
}

void bswasher_state92_init(PlayerState* self)
{
    bswasher_enter(self);
    _bsrest_startDefault(self);
}

void bswasher_state92_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bswasher_updateModel(self);
    bs_setState(self, nextState);
}

s32 bswasher_state92_getScript(s32 arg0) {
    return D_80801E90_bswasher[arg0];
}

void bswasher_state32_end(PlayerState* self)
{
    bswasher_exit(self);
    bablink_stop(self);
}

void bswasher_state32_init(PlayerState* self) {
    bswasher_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x356, 3.9f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    bswasher_setYawControl(self);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bswasher_state32_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    if ((baanim_isAt(self, 0.1487f) != 0) || (baanim_isAt(self, 0.2737f) != 0)) {
        basfx_playRandomPitchAndVolume(self, 0x4A1, 0.9f, 1.1f, 0xBB8, 0xFA0);
    }
    if (bs_slideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_shouldFall(self) != 0) {
        nextState = 0x36;
    }
    if (bastick_getZone(self) != BS_STICK_ZONE_ID_0) {
        nextState = 0x33;
    }
    nextState = bs_getStateFromPendingFlags(self, bswasher_selectNextState(self, nextState));
    if (bakey_pressed(self, BUTTON_Z) != 0) {
        nextState = 0x38;
    }
    bswasher_updateModel(self);
    bs_setState(self, nextState);
}

s32 bswasher_state32_getScript(s32 arg0) {
    return D_80801EA0_bswasher[arg0];
}

void bswasher_setState(PlayerState* self, u32 arg1)
{
    switch (self->unk15C.word)
    {
    case 3:
        if (self->unk164.bytes[0] != 0)
        {
            sfxsource_freeSfxsourceByIndex(self->unk164.bytes[0]);
            self->unk164.bytes[0] = 0;
        }
        break;
    }
    self->unk15C.word = arg1;
    switch (arg1)
    {
    case 0:
        break;
    case 1:
        baanim_playForDuration_onceSmooth(self, 0x354, 6.7f);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 2, BA_PHYSICS_2_NORMAL);
        bswasher_setYawControl(self);
        yaw_setIdeal(self, yaw_get(self));
        self->unk164.bytes[0] = 0;
        break;
    case 2:
        _chfactoryworkerdirty_setWorkerState(self->unk160.word, 1);
        break;
    case 3:
        _chfactoryworkerdirty_setWorkerState(self->unk160.word, 2);
        break;
    case 4:
        basfx_playWorldSoundRandom(self, 0x573, 1.05f, 1.15f, 0x4E20);
        basfx_playWorldSoundRandom(self, 0x406, 0.85f, 0.95f, 0x4E20);
        _chfactoryworkerdirty_setWorkerState(self->unk160.word, 3);
        break;
    case 5:
        _chfactoryworkerdirty_setWorkerState(self->unk160.word, 4);
    }
    return;
}

void bswasher_state37_end(PlayerState* self)
{
    bswasher_setState(self,0);
    bswasher_exit(self);
}

void bswasher_state37_init(PlayerState* self) {
    bswasher_enter(self);
    self->unk15C.word = 0;
    bswasher_setState(self, 1U);
}

void bswasher_state37_update(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;
    f32 timer;
    f32 sp3C[3];
    f32 sp38;
    s32 pad;

    if (baanim_isAt(self, 0.0001f)) {
        basfx_playWorldSound(self, 0x5E7, 1.1f, 0x4E20);
    }
    if (baanim_isAt(self, 0.1052f)) {
        basfx_playWorldSound(self, 0x519, 1.1f, 0x4E20);
    }
    if (baanim_isAt(self, 0.275f)) {
        basfx_playWorldSound(self, 0x5E7, 0.9f, 0x4E20);
    }
    if (baanim_isAt(self, 0.8572f)) {
        basfx_playWorldSound(self, 0x5E7, 1.1f, 0x4E20);
    }
    if (baanim_isAt(self, 0.93f)) {
        basfx_playWorldSound(self, 0x5E7, 0.85f, 0x4E20);
    }
    switch (self->unk15C.word) {
    case 1:
        if (baanim_isAt(self, 0.07f)) {
            bswasher_setState(self, 2U);
        }
        break;
    case 2:
        _bawasher_getPosition(self, sp3C);
        _chfactoryworkerdirty_sendWorkerVector((s32) self->unk160.object, sp3C, ml_map_f(baanim_getTimer(self), 0.07f, 0.12f, 0.0f, 1.0f));
        if (baanim_isAt(self, 0.12f)) {
            bswasher_setState(self, 3U);
        }
        break;
    case 3:
        if (baanim_isAt(self, 0.2949f)) {
            self->unk164.bytes[0] = basfx_playSoundListAtPlayer(self, 0, D_80801EB0_bswasher);
        }
        timer = baanim_getTimer(self);
        if (timer < 0.77f) {
            sp38 = ml_map_f(timer, 0.2949f, 0.77f, 0.0f, 1400.0f);
        } else {
            sp38 = ml_map_f(timer, 0.84f, 0.77f, 0.0f, 1400.0f);
        }
        _chfactoryworkerdirty_sendWorkerValue((s32) self->unk160.object, sp38);
        if (self->unk164.bytes[0]) {
            sfxsource_setPitch(self->unk164.bytes[0], ml_map_f(sp38, 0.0f, 800.0f, 0.8f, 1.9f));
        }
        if (baanim_isAt(self, 0.89f)) {
            bswasher_setState(self, 4U);
        }
        break;
    case 4:
        _bawasher_getPosition(self, sp3C);
        _chfactoryworkerdirty_sendWorkerVector((s32) self->unk160.object, sp3C, ml_map_f(baanim_getTimer(self), 0.89f, 0.94f, 1.0f, 0.0f));
        if (baanim_isAt(self, 0.94f)) {
            bswasher_setState(self, 5U);
        }
        break;
    case 5:
        if (baanim_isStopped(self)) {
            next_state = 0x32;
        }
        break;
    }
    bs_setState(self, next_state);
}
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */

s32 bswasher_state37_getScript(s32 arg0) {
    return D_80801EC4_bswasher[arg0];
}
void bswasher_state38_end(PlayerState* self)
{
    bswasher_exit(self);
}

void bswasher_state38_init(PlayerState* self) {
    bswasher_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x357, 0.8f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 2, BA_PHYSICS_2_NORMAL);
    bswasher_setYawControl(self);
    yaw_setIdeal(self, yaw_get(self));
}

void bswasher_state38_update(PlayerState* self) {
    BanjoStateId nextState;
    s32 pad2[1];
    f32 sp2C;

    nextState = BS_STATE_0_INVALID;
    sp2C = baphysics_get_target_horizontal_velocity(self);
    baphysics_set_target_horizontal_velocity(self, (0.028f / time_getDelta()) * sp2C);
    if (baanim_isAt(self, 0.1309f) != 0) {
        basfx_playWorldSoundRandom(self, 0x573, 1.05f, 1.15f, 0x4E20);
        basfx_playWorldSoundRandom(self, 0x406, 0.85f, 0.95f, 0x4E20);
        _bawasher_fire(self);
        yaw_setStickMode(self, 1);
    }
    if (baanim_isStopped(self) != 0) {
        nextState = 0x32;
    }
    if (baanim_getTimer(self) > 0.8f) {
        if (bastick_getZone(self) != BS_STICK_ZONE_ID_0) {
            nextState = 0x33;
        }
        if (bakey_pressed(self, BUTTON_Z) != 0) {
            nextState = 0x38;
        }
    }
    bs_setState(self, nextState);
}

s32 bswasher_state38_getScript(s32 arg0) {
    return D_80801ED4_bswasher[arg0];
}
