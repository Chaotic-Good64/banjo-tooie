#include "common.h"

#include "bs/kaz/stilt.h"

extern s32 D_80801200_bskazstilt[];
extern s32 D_80801210_bskazstilt[];
extern s32 D_80801220_bskazstilt[];
extern s32 D_80801230_bskazstilt[];
extern s32 D_80801240_bskazstilt[];
extern s32 D_80801250_bskazstilt[];
extern s32 D_80801260_bskazstilt[];
extern s32 D_80801270_bskazstilt[];

s32 bskazstilt_isInWater(PlayerState *self) {
    return player_inWater(self);
}

void bskazstilt_playStepSound(PlayerState *self, s32 arg1) {
    if (arg1 != 0)
    {
        basfx_play(self, 0x4433, 0.88);
        return;
    }
    basfx_play(self, 0x4433, 0.96);
}

void bskazstilt_setSpeedFromStick(PlayerState *self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0)
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 80.0f, 500.0f));
}

void bskazstilt_updateAlarm(PlayerState *self) {
    s32 pad0;
    f32 sp20;

    sp20 = bastatetimer_getPrevious(self, BA_STATE_TIMER_ID_2_LONGLEG);
    _baalarm_update(self, sp20, bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG));
    if (bastatetimer_isAt(self, BA_STATE_TIMER_ID_2_LONGLEG, 0.01f) != 0)
    {
        basfx_play(self, 0x3EB, 1);
    }
}

void bskazstilt_enterStilt(PlayerState *self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_8_STILT) == 0)
    {
        _bskaz_init(self);
        baflag_clear(self, BA_FLAG_E_TOUCHING_WADING_BOOTS);
        player_saveHitSpheres(self);
        player_setHitSphereModelPoint(self, 1, 1);
        player_setHitSphereRadius(self, 1, 40);
        player_setHitSphereHeightOffset(self, 1, -50);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800A0CF4(self, 1);
        func_800A0CE8(self, 1);
        func_800A0DD0(self, 1);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        _baalarm_new(self);
    }
}

void bskazstilt_exitStilt(PlayerState *self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_8_STILT) == 0)
    {
        _baalarm_free(self);
        player_restoreHitSpheres(self);
        bastick_popZone(self);
        func_800A0CF4(self, 0);
        func_800A0CE8(self, 0);
        func_800A0DD0(self, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bastatetimer_clear(self, BA_STATE_TIMER_ID_2_LONGLEG);
        comusic_setMode(1);
        _batimer_incrementBy(self, 4, 0.5);
        bskazstilt_updateAlarm(self);
        _bskaz_end(self);
    }
}

void bskazstilt_enterExtend(PlayerState *self) {
    bskazstilt_enterStilt(self);
    baanim_playForDuration_once(self, ASSET_27F_ANIM_BSKAZSTILT_UNKNOWN, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bastatetimer_set(self, BA_STATE_TIMER_ID_2_LONGLEG, player_getLongLegDuration(self));
    comusic_setMode(2);
    self->unk160.bytes[0] = sfxsource_new();
    sfxsource_setSfxId(self->unk160.bytes[0], 0x41D);
    sfxSource_setunk43_7ByIndex(self->unk160.bytes[0], 3);
    sfxsource_setPitchSlide(self->unk160.bytes[0], 0.8, 1.9, 1.2);
    sfxsource_play(self->unk160.bytes[0]);
}

void bskazstilt_updateExtend(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bskazstilt_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_48;
    }
    bs_setState(self, next_state);
}

void bskazstilt_exitAndFreeSound(PlayerState *self) {
    bskazstilt_exitStilt(self);
    sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
}

s32 bskazstilt_kazWadingBootsStart_getScript(s32 idx) {
    return D_80801200_bskazstilt[idx];
}

void bskazstilt_enterWalk(PlayerState *self) {
    baanim_playForDuration_loopSmooth(self, ASSET_149_ABIM_BSKAZSTILT_UNKNOWN, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bskazstilt_enterStilt(self);
}

void bskazstilt_updateWalk(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bskazstilt_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    if (bainput_should_enter_first_person(self) != 0)
    {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0)
    {
        bastatetimer_clear(self, BA_STATE_TIMER_ID_2_LONGLEG);
    }
    if (bastick_getZone(self) > BS_STICK_ZONE_ID_0)
    {
        next_state = BS_STATE_49;
    }
    if (bs_trotSlideTimerActive(self))
    {
        next_state = BS_STATE_4D;
    }
    if ((bakey_pressed(self, BUTTON_A) != 0) && (player_isStable(self) != 0))
    {
        next_state = BS_STATE_4A;
    }
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0)
    {
        next_state = BS_STATE_4B;
    }
    if (bskazstilt_isInWater(self) != 0)
    {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazstilt_state48_end(PlayerState *self) {
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state48_getScript(s32 idx) {
    return D_80801210_bskazstilt[idx];
}

void bskazstilt_enterRun(PlayerState *self) {
    baanim_playForDuration_loopSmooth(self, 0x280, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(self, 80.0f, 500.0f, 1.0f, 0.8f);
}

void bskazstilt_updateRun(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    bskazstilt_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    if (anctrl_isAt(animCtrl, 0.7781f) != 0)
    {
        bskazstilt_playStepSound(self, 0);
    }
    if (anctrl_isAt(animCtrl, 0.2781f) != 0)
    {
        bskazstilt_playStepSound(self, 1);
    }
    bskazstilt_setSpeedFromStick(self);
    if ((bakey_pressed(self, BUTTON_B) != 0) && (baphysics_get_target_horizontal_velocity(self) == 0.0f))
    {
        bastatetimer_clear(self, BA_STATE_TIMER_ID_2_LONGLEG);
    }
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 1.0f) != 0))
    {
        next_state = BS_STATE_48;
    }
    if (bs_trotSlideTimerActive(self))
    {
        next_state = BS_STATE_4D;
    }
    if ((bakey_pressed(self, BUTTON_A) != 0) && (player_isStable(self) != 0))
    {
        next_state = BS_STATE_4A;
    }
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0)
    {
        next_state = BS_STATE_4B;
    }
    if (bskazstilt_isInWater(self) != 0)
    {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazstilt_state49_end(PlayerState *self) {
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state49_getScript(s32 idx) {
    return D_80801220_bskazstilt[idx];
}

void bskazstilt_startRetract(PlayerState *self) {
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(animCtrl);
    anctrl_setSmoothTransition(animCtrl, 0);
    anctrl_setDirection(animCtrl, 0);
    anctrl_setIndex(animCtrl, 0x27F);
    anctrl_setDuration(animCtrl, 0.4f);
    anctrl_setPlaybackType(animCtrl, 1);
    anctrl_start(animCtrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    self->unk160.bytes[0] = sfxsource_new();
    sfxsource_setSfxId(self->unk160.bytes[0], 0x41D);
    sfxSource_setunk43_7ByIndex(self->unk160.bytes[0], 3);
    sfxsource_setPitchSlide(self->unk160.bytes[0], 1.4, 0.4, -1.2);
}

void bskazstilt_updateRetract(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 1);
    if (anctrl_isAt(animCtrl, 0.68f) != 0)
    {
        sfxsource_play(self->unk160.bytes[0]);
    }
    if (anctrl_isStopped(animCtrl) != 0)
    {
        next_state = BS_STATE_BB;
    }
    if (bskazstilt_isInWater(self) != 0)
    {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazstilt_state4B_end(PlayerState *self) {
    sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state4B_getScript(s32 idx) {
    return D_80801230_bskazstilt[idx];
}

void bskazstilt_enterJump(PlayerState *self) {
    f32 sp2C[3];
    AnimCtrl *animCtrl1;
    AnimCtrl *animCtrl2;
    AnimCtrl *animCtrl3;

    animCtrl3 = baanim_getAnimCtrlPtr(self);
    animCtrl2 = animCtrl3;
    animCtrl1 = animCtrl3;
    self->unk16C = 0.14f;
    anctrl_reset(animCtrl1);
    anctrl_setIndex(animCtrl2, ASSET_14A_ANIM_BSKAZSTILT_UNKNOWN);
    anctrl_setTransitionDuration(animCtrl2, 0.134f);
    anctrl_setDuration(animCtrl2, 1.0f);
    anctrl_setStart(animCtrl2, self->unk16C);
    anctrl_setSubrange(animCtrl2, 0.0f, 0.42f);
    anctrl_setPlaybackType(animCtrl2, 1);
    anctrl_start(animCtrl2);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f)
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bskazstilt_setSpeedFromStick(self);
    sp2C[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C[0], baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 400.0f);
    baphysics_set_gravity(self, -800.0f);
    basfx_play(self, 0x4432, 0.9f);
    self->unk15C.word = 0;
}

void bskazstilt_state4A_update(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *sp48;
    s32 pad0;
    f32 sp40;
    f32 sp3C;
    f32 temp_f2;

    next_state = BS_STATE_0_INVALID;
    sp48 = baanim_getAnimCtrlPtr(self);
    bskazstilt_updateAlarm(self);
    bskazstilt_setSpeedFromStick(self);
    baphysics_get_velocity_vec3f(self, &sp3C);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp40 > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    temp_f2 = player_getCoordVertical(self) - player_getGroundHeight(self);
    switch (self->unk15C.word) {
        case 0:
            if ((sp40 < 100.0f) || (temp_f2 < 10.0f))
            {
                anctrl_setDuration(sp48, 0.4f);
            }
            if (anctrl_isStopped(sp48) != 0)
            {
                anctrl_setSubrange(sp48, 0.0f, 0.5282f);
                anctrl_setDuration(sp48, 4.5f);
                anctrl_setPlaybackType(sp48, 1);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            if ((anctrl_getAnimTimer(sp48) > 0.4f) && (temp_f2 < 70.0f))
            {
                self->unk16C = anctrl_getAnimTimer(sp48);
                self->unk170 = temp_f2;
                anctrl_setPlaybackType(sp48, 3);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            anctrl_setAnimTimer(sp48, ml_map_f(temp_f2, self->unk170, 1, self->unk16C, 0.6703f));
            player_tiltToFloorSlope(self, 1, 0.5f);
            if (player_isStable(self) != 0)
            {
                player_updateStepEffects(self);
                anctrl_setSubrange(sp48, 0.0f, 1.0f);
                anctrl_setDuration(sp48, 1.3f);
                anctrl_setPlaybackType(sp48, 1);
                self->unk15C.word = 3;
            }
            break;
        case 3:
            player_tiltToFloorSlope(self, 1, 0.5f);
            if (anctrl_isStopped(sp48) != 0)
            {
                next_state = BS_STATE_48;
            }
            if (bakey_pressed(self, BUTTON_A) != 0)
            {
                next_state = BS_STATE_4A;
            }
            if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0)
            {
                next_state = BS_STATE_4B;
            }
            break;
    }
    if (bskazstilt_isInWater(self) != 0)
    {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazstilt_exitJump(PlayerState *self) {
    baphysics_reset_gravity(self);
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state4A_getScript(s32 idx) {
    return D_80801240_bskazstilt[idx];
}

void bskazstilt_enterSlide(PlayerState *self) {
    f32 sp2C[3];
    AnimCtrl *temp_s1;

    temp_s1 = baanim_getAnimCtrlPtr(self);
    bskazstilt_enterStilt(self);
    anctrl_reset(temp_s1);
    anctrl_setIndex(temp_s1, 0x14A);
    anctrl_setPlaybackType(temp_s1, 3);
    anctrl_setStart(temp_s1, 0.0865f);
    anctrl_start(temp_s1);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    sp2C[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C[0], baphysics_get_target_horizontal_velocity(self));
    func_800A0CF4(self, 1);
    func_800A0CE8(self, 1);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    basfx_updateSlideSound(self);
    _batimer_set(self, 0, 1.0f);
}

void bskazstilt_updateSlide(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp38[3];
    f32 sp34;

    next_state = BS_STATE_0_INVALID;
    bskazstilt_updateAlarm(self);
    basfx_updateSlideSound(self);
    _batimer_decrement(self, 0);
    if (bs_trotSlideTimerActive(self))
    {
        player_getFloorNormal(self, sp38);
        ml_getYawFromVector(&sp38, &sp34);
        player_tiltToFloorSlope(self, 1, 0.5f);
        baphysics_set_target_horizontal_velocity(self, ml_map_f(bapitch_getIdeal(self), 20.0f, 60, 550, 700.0f));
        baphysics_set_target_yaw(self, sp34);
        _badust_updateRunningDust(self);
    }
    else
    {
        next_state = BS_STATE_48;
    }
    if ((_batimer_isZero(self, 0) != 0) && (bakey_pressed(self, BUTTON_A) != 0))
    {
        next_state = BS_STATE_4A;
    }
    if (bskazstilt_isInWater(self) != 0)
    {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

void bskazstilt_state4D_end(PlayerState *self) {
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state4D_getScript(s32 idx) {
    return D_80801250_bskazstilt[idx];
}

void bskazstilt_exitRest(PlayerState *self) {
    _bsrest_resetOrientation(self);
    bskazstilt_exitStilt(self);
}

void bskazstilt_state4E_init(PlayerState *self) {
    bskazstilt_enterStilt(self);
    _bsrest_startDefault(self);
}

void bskazstilt_updateRest(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bskazstilt_updateAlarm(self);
    player_tiltToFullFloorSlope(self, 1);
    if (_bsrest_isReleasedDefault(self) != 0)
    {
        next_state = _bsrest_getNextState(self);
    }
    bs_setState(self, next_state);
}

s32 bskazstilt_state4E_getScript(s32 idx) {
    return D_80801260_bskazstilt[idx];
}

void bskazstilt_startDrone(PlayerState *self) {
    bskazstilt_enterStilt(self);
    _bsdrone_initMode(self);
}

void bskazstilt_updateDrone(PlayerState *self) {
    bskazstilt_updateAlarm(self);
    _bsdrone_updateMode(self);
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0)
    {
        bs_setState(self, BS_STATE_4B);
    }
}

void bskazstilt_exitDrone(PlayerState *self) {
    _bsdrone_endMode(self);
    bskazstilt_exitStilt(self);
}

s32 bskazstilt_state5C_getScript(s32 idx) {
    return D_80801270_bskazstilt[idx];
}
