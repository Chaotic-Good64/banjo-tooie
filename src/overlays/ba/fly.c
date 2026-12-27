#include "ba/fly.h"

/* .code */
s32 bafly_getStructSize(void)
{
    return 0x10;
}

void bafly_getAimRay(PlayerState* self, f32* arg1, s32* arg2, f32 arg3) {
    f32 sp24[3];

    if (baflag_isTrue(self, BA_FLAG_30))
    {
        _baeggfire_getAimRay(self, &sp24, arg1);
        ml_vec3f_apply_scale(arg1, arg3);
        camera_getTargetRotation(camera_getPlayerPosition(self), arg2);
        return;
    }
    camera_getRotation(camera_getPlayerPosition(self), arg1);
    ml_vec3f_apply_scale(arg1, arg3);
    camera_getTargetRotation(camera_getPlayerPosition(self), arg2);
}

s32 bafly_canStart(PlayerState *self)
{
    if (!player_isStable(self)) {
        return 0;
    }
    if (player_getFloorProperties(self) & 0x100000) {
        return 0;
    }
    return 1;
}

u8 bafly_entrypoint_3(PlayerState* self)
{
    return self->unk8C->unk8;
}

void bafly_freeSound(PlayerState* self)
{
    if (self->unk8C->unk9 != 0) {
        sfxsource_freeSfxsourceByIndex(self->unk8C->unk9);
        self->unk8C->unk9 = 0;
    }
}

void bafly_init(PlayerState* self) {
    s32 temp_v0;

    if (_gcstatusDll_getPlayerCount() >= 2) {
        self->unk8C->unk9 = 0U;
    } else {
        self->unk8C->unk9 = sfxsource_new();
        sfxsource_setDistanceMode(self->unk8C->unk9, 0);
    }
    self->unk8C->unk4 = 1.0f;
    self->unk8C->unk0 = 0.0f;
    self->unk8C->unk8 = 0;
    temp_v0 = map_getCurrent();
    if ((temp_v0 != 0xE4) && (temp_v0 != 0x17B)) {
        self->unk8C->unkE = 0;
        return;
    }
    self->unk8C->unkE = 1;
}

void bafly_setSoundPitchOffset(PlayerState* self, f32 arg1) {
    self->unk8C->unk0 = arg1;
}

void bafly_setSoundMode(PlayerState* self, s32 arg1)
{
    self->unk8C->unk8 = (u8) arg1;
}

void bafly_updatePhysics(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp44[3];
    f32 temp_f20;
    f32 sp3C;

    temp_f20 = bapitch_get(self);
    baphysics_set_gravity(self, arg4);
    bafly_setSoundPitchOffset(self, 0.0f);
    if (baflag_isTrue(self, BA_FLAG_9) != 0) {
        baphysics_set_terminal_velocity(self, 0.0f);
        baphysics_set_velocity(self, NULL);
        sp3C = 0.0f;
    } else if (temp_f20 <= arg2) {
        baphysics_set_terminal_velocity(self, ml_map_f(temp_f20, arg2 - 20.0f, arg2, arg5, arg7));
        baphysics_set_gravity(self, ml_map_f(temp_f20, arg2 - 20.0f, arg2, arg4, arg6));
        sp3C = ml_map_f(temp_f20, arg2 - 20.0f, arg2, arg3, arg3 / 10.0f);
        bafly_setSoundPitchOffset(self, ml_map_f(temp_f20, arg2 - 20.0f, arg2, 0.0f, 0.35f));
    } else {
        baphysics_set_terminal_velocity(self, ml_map_f(temp_f20, arg1, arg1 + 10.0f, -399.99f, arg5));
        sp3C = ml_map_f(temp_f20, arg1, arg1 + 40.0f, 0.0f, arg3);
        bafly_setSoundPitchOffset(self, ml_map_f(temp_f20, arg1, arg1 + 40.0f, -0.25f, 0.0f));
    }
    player_getMovementDelta(self, sp44);
    if ((player_touchingWall(self)) && (sp44[1] > -1.0f)) {
        sp3C = 0.0f;
    }
    baphysics_set_target_yaw(self, yaw_get(self));
    baphysics_set_target_horizontal_velocity(self, sp3C);
}

void bafly_updateYawRoll(PlayerState* self) {
    f32 sp34;
    f32 sp30;
    f32 var_f0;
    f32 sp28;

    sp28 = bastick_getX(self);
    if (bakey_held(self, BUTTON_R) != 0) {
        yaw_setVelocityBounded(self, 500.0f, 30.0f);
        sp30 = 6.0f;
        var_f0 = 85.0f;
    } else {
        yaw_setVelocityBounded(self, 500.0f, 2.0f);
        sp30 = 3.0f;
        var_f0 = 75.0f;
    }
    baroll_setIdeal(self, ml_map_f(sp28, -1.0f, 1.0f, -var_f0, var_f0));
    sp34 = ml_map_f(sp28, -1.0f, 1.0f, sp30, -sp30);
    sp34 *= _bafpctrl_getZoomTurnScale(self);
    yaw_setIdeal(self, yaw_getIdeal(self) + sp34);
}

void bafly_updatePitchFromStick(PlayerState* self, f32 arg1, f32 arg2) {
    f32 temp_f0;

    temp_f0 = bastick_getY(self);
    if (temp_f0 < 0.0f) {
        bapitch_setIdeal(self, ml_map_f(temp_f0, -1.0f, 0.0f, arg1, 360.0f));
    } else {
        bapitch_setIdeal(self, ml_map_f(temp_f0, 0.0f, 1.0f, 0.0f, arg2));
    }
}

void bafly_updateSound(PlayerState* self) {
    u8 temp_s0;
    f32 sp48;
    f32 sp44;
    Vec3f sp38;
    f32 temp_f0;

    sp44 = 1.2f;
    if (self->unk8C->unk8 != 0) {
        sp44 += 0.4f;
    }
    bacamera_getRotation(bacamctrl_getPlayerCamera(self), &sp38);
    temp_f0 = ml_balancedNormalizeAngle_diff_f(sp38.pos.y + 180.0f, yaw_get(self));
    temp_f0 = mlAbsF(temp_f0);
    sp44 -= ml_map_f(temp_f0, 0.0f, 50.0f, 0.0f, 0.4f);
    sp44 += self->unk8C->unk0;
    sp48 = sp44 - self->unk8C->unk4;
    if (mlAbsF(sp48) > 0.01f) {
        if (sp48 > 0.0f) {
            sp48 = 0.01f;
        } else {
            sp48 = -0.01f;
        }
    }
    self->unk8C->unk4 += sp48;
    temp_s0 = self->unk8C->unk9;
    if (temp_s0 != 0) {
        sfxsource_setPitch(temp_s0, self->unk8C->unk4); // huh? This should load a f32
        sfxsource_setPitch(temp_s0, self->unk8C->unk4);
        sfxsource_setVolume(temp_s0, 0x1770);
        if (sfxsource_isPlaying(temp_s0) == 0) {
            sfxsource_setSfxId(temp_s0, 0x4A3);
            sfxSource_setunk43_7ByIndex(temp_s0, 3);
            sfxsource_play(temp_s0);
        }
    }
}

s32 bafly_hasFlightAbility(PlayerState* self) 
{
    s32 sp24;

    if (self->unk8C->unkE != 0) {
        return 1;
    }
    _suinv_consumeItem(&sp24, 0, 1, 0x46, 1);
    return sp24;
}

void bafly_startDive(PlayerState* self, s32 arg1, enum asset_e arg2, f32 arg3) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp40;
    s32 pad;
    f32 sp38;
    s32 pad2;

    if (arg1 == 0) {
        sp44 = -2200.0f;
        sp38 = 800.0f;
    } else {
        sp44 = -1200.0f;
        sp38 = 400.0f;
    }
    player_getCoords(self, &sp54);
    func_800E1610(2, 100.0f, 0.85f, &sp54);
    baanim_playForDuration_once(self, arg2, arg3);
    basfx_playStateSoundSequence(self);
    _bamotor_play(self, 1.0f, 0.5f, 0.5f);
    func_800A32C4(self, &sp48);
    ml_getYawBetweenIfDistinct(&sp48, &sp54, &sp40);
    yaw_setIdeal(self, ml_normalizeAngle_f(sp40 + 180.0f));
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, sp38);
    baphysics_set_target_yaw(self, sp40);
    baphysics_set_horizontal_velocity(self, sp40, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_vertical_velocity(self, 800.0f);
    baphysics_set_gravity(self, sp44);
    baphysics_set_terminal_velocity(self, -4000.0f);
    bacamctrl_setOverrideState(self, 3);
    _ncbafly_entrypoint_4(bacamctrl_getPlayerCamera(self), 12.0f, 10000.0f, 800.0f);
    player_disableCollision(self);
}

void bafly_selectLandingState(PlayerState* self, BanjoStateId arg1, BanjoStateId arg2) 
{
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    if (anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0) {
        sp1C = arg1;
    }
    if (player_isStable(self) != 0) {
        sp1C = arg2;
    }
    bs_setState(self, sp1C);
}

void bafly_resetFlight(PlayerState* self) {
    baphysics_reset_terminal_and_grav(self);
    player_enableCollision(self);
    player_startDamageTimer(self);
    bacamctrl_clearOverrideState(self);
}

void bafly_startFlight(PlayerState* self, enum asset_e arg1, f32 arg2) {
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];

    player_getCoords(self, &sp40);
    func_800E1610(2, 100.0f, 0.85f, &sp40);
    baanim_playForDuration_once(self, arg1, arg2);
    basfx_playReactionSound(self);
    func_800A32C4(self, &sp34);
    ml_getYawBetweenIfDistinct(&sp34, &sp40, &sp4C);
    yaw_setIdeal(self, ml_normalizeAngle_f(sp4C + 180.0f));
    yaw_applyIdeal(self);
    baphysics_set_target_horizontal_velocity(self, 1300.0f);
    baphysics_set_target_yaw(self, sp4C);
    baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_vertical_velocity(self, 400.0f);
    baphysics_set_gravity(self, -1800.0f);
    player_disableCollision(self);
    bacamctrl_setOverrideState(self, 3);
    _ncbafly_entrypoint_4(bacamctrl_getPlayerCamera(self), 12.0f, 10000.0f, 800.0f);
}

void bafly_selectFlightEndState(PlayerState* self, BanjoStateId arg1, BanjoStateId arg2, s32* arg3) {
    BanjoStateId sp24;
    AnimCtrl* sp20;

    sp24 = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    if (player_isStable(self) != 0) {
        sp24 = arg2;
    }
    if ((anctrl_isStopped(sp20) != 0) && ((player_shouldFall(self) != 0) || (player_touchingWall(self) != 0))) {
        *arg3 = 1;
        sp24 = arg1;
    }
    bs_setState(self, sp24);
}

void bafly_resetGravity(PlayerState* self)
{
    baphysics_reset_gravity(self);
    player_enableCollision(self);
}

void bafly_setFlightView(PlayerState* arg0) {
    if (_bafpctrl_getState(arg0) != 3) {
        if (baflag_isTrue(arg0, BA_FLAG_2F) != 0) {
            _bafpctrl_setState(arg0, 3);
        } else {
            _bafpctrl_setState(arg0, 2);
        }
        _bafpctrl_setFollowPlayerRotation(arg0, 1);
        if (ability_getValue(0x1B) == 0) {
            _bafpctrl_setFlags(arg0, 4, 1);
        }
    }
}

void bafly_updateTurnSpeed(PlayerState* self) 
{
    f32 temp_f0;

    temp_f0 = _bafpctrl_getZoomTurnScale(self);
    temp_f0 = ml_map_f(temp_f0, 0.1f, 1.0f, temp_f0 * temp_f0, 1.0f);
    bapitch_setAngularVelocity(self, 500.0f * temp_f0, 1.2f);
}

void bafly_updateFastTurnSpeed(PlayerState* self) 
{
    f32 temp_f0;

    temp_f0 = _bafpctrl_getZoomTurnScale(self);
    temp_f0 = ml_map_f(temp_f0, 0.1f, 1.0f, temp_f0 * temp_f0, 1.0f);
    bapitch_setAngularVelocity(self, 1000.0f*temp_f0, 2.2f);
}
