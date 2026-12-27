#include "bs/blongleg.h"

extern s32 D_80801470_bsblongleg[];
extern s32 D_80801480_bsblongleg[];
extern s32 D_80801490_bsblongleg[];
extern s32 D_808014A0_bsblongleg[];
extern s32 D_808014B0_bsblongleg[];
extern s32 D_808014C0_bsblongleg[];
extern s32 D_808014D0_bsblongleg[];
extern s32 D_808014E0_bsblongleg[];

/* .code */
s32 bsblongleg_isInWater(PlayerState* self)
{
    return player_inWater(self);
}

void bsblongleg_playStepSound(PlayerState* self, s32 arg1)
{
    if (arg1 != 0) {
        basfx_play(self, 0x4433, 0.88f);
        return;
    }
    basfx_play(self, 0x4433, 0.96f);
}

void bsblongleg_setSpeedFromStick(PlayerState* self)
{
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 80.0f, 500.0f));
}

void bsblongleg_updateAlarm(PlayerState* self)
{
    _baalarm_update(self, bastatetimer_getPrevious(self, 2), bastatetimer_get(self, 2));
    if (bastatetimer_isAt(self, 2, 0.01) != 0) {
        basfx_play(self, 0x3EB, 1.0f);
    }
}

void bsblongleg_enterStilt(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_8_STILT) == 0) {
        player_setHitSphereHeightOffset(self, 1, -50.0f);
        bastick_setZoneMax(self, 0, 0.03f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800A0CF4(self, 1);
        func_800A0CE8(self, 1);
        func_800A0DD0(self, 1);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        baflag_set(self, BA_FLAG_3);
        player_setModelMode(self, 2);
        _baalarm_new(self);
    }
}

void bsblongleg_exitStilt(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_8_STILT) == 0) {
        _baalarm_free(self);
        player_setHitSphereHeightOffset(self, 1, 0.0f);
        bastick_resetZones(self);
        func_800A0CF4(self, 0);
        func_800A0CE8(self, 0);
        func_800A0DD0(self, 0);
        player_setModelMode(self, 1);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bastatetimer_clear(self, 2);
        comusic_setMode(1);
        baflag_clear(self, BA_FLAG_3);
        _batimer_incrementBy(self, 4, 0.5f);
        bsblongleg_updateAlarm(self);
    }
}

void bsblongleg_startExtension(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim_ctrl);
    anctrl_setSmoothTransition(anim_ctrl, 0);
    anctrl_setIndex(anim_ctrl, 0x40);
    anctrl_setDuration(anim_ctrl, 1.0f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    bastatetimer_set(self, BA_STATE_TIMER_ID_2_LONGLEG, player_getLongLegDuration(self));
    comusic_setMode(2);
    sfxsource_play(self->unk160.bytes[0]);
    self->unk15C.word = 1;
}

void bsblongleg_startRetraction(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim_ctrl);
    anctrl_setSmoothTransition(anim_ctrl, 0);
    anctrl_setIndex(anim_ctrl, 0x16);
    anctrl_setDuration(anim_ctrl, 0.5f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    self->unk15C.word = 0;
}

void bsblongleg_initStilt(PlayerState* self)
{
    u8 temp_v0;

    temp_v0 = sfxsource_new();
    self->unk160.bytes[0] = temp_v0;
    sfxsource_setSfxId(temp_v0, 0x41D);
    sfxSource_setunk43_7ByIndex(self->unk160.bytes[0], 3);
    sfxsource_setPitchSlide(self->unk160.bytes[0], 0.8f, 1.9f, 1.2f);
    baflag_clear(self, BA_FLAG_E_TOUCHING_WADING_BOOTS);
    if (bs_hasStateFlags(self, bs_getPreviousState(self), 0x40)) {
        bsblongleg_startExtension(self);
    } else {
        bsblongleg_startRetraction(self);
    }
    player_setUpdateTypes(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bsblongleg_enterStilt(self);
    func_8009D874(self);
}

void bsblongleg_updateExtension(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsblongleg_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    switch (self->unk15C.word)
    {
        case 0:
            if (anctrl_isStopped(anim_ctrl))
            {
                bsblongleg_startExtension(self);
            }
            break;
        case 1:
            if (anctrl_isStopped(anim_ctrl))
            {
                next_state = 0x26;
            }
            break;
    }
    bs_setState(self, next_state);
}

void bsblongleg_freeStilt(PlayerState* self)
{
    bsblongleg_exitStilt(self);
    sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
}

s32 bsblongleg_wadingBootsStart_getScript(s32 arg0)
{
    return D_80801470_bsblongleg[arg0];
}

void bsblongleg_enterWalk(PlayerState* self)
{
    baanim_playForDuration_loopSmooth(self, 0x41, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    player_setModelMode(self, 2);
    bsblongleg_enterStilt(self);
}

void bsblongleg_updateWalk(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsblongleg_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    if (bainput_should_enter_first_person(self) != 0)
    {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0)
    {
        bastatetimer_clear(self, BA_STATE_TIMER_ID_2_LONGLEG);
    }
    if (bastick_getZone(self) > 0)
    {
        next_state = 0x27;
    }
    if (bs_trotSlideTimerActive(self))
    {
        next_state = 0x55;
    }
    if (bakey_pressed(self, BUTTON_A) && player_isStable(self))
    {
        next_state = 0x28;
    }
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG))
    {
        next_state = 0x29;
    }
    if (bsblongleg_isInWater(self))
    {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, next_state);
}

void bsblongleg_state26_end(PlayerState* self)
{
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state26_getScript(s32 arg0)
{
    return D_80801480_bsblongleg[arg0];
}

void bsblongleg_enterRun(PlayerState* self)
{
    AnimCtrl* sp24;
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    sp24 = temp_v0;
    anctrl_reset(temp_v0);
    anctrl_setIndex(sp24, 0x42);
    anctrl_setPlaybackType(sp24, 2);
    anctrl_start(sp24);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setSpeedDurationRange(self, 80.0f, 500.0f, 1.0f, 0.8f);
}

void bsblongleg_updateRun(PlayerState* self) {
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsblongleg_updateAlarm(self);
    player_tiltToFloorSlope(self, 1, 0.5f);
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    if (anctrl_isAt(anim_ctrl, 0.7781f))
    {
        bsblongleg_playStepSound(self, 0);
    }
    if (anctrl_isAt(anim_ctrl, 0.2781f))
    {
        bsblongleg_playStepSound(self, 1);
    }
    bsblongleg_setSpeedFromStick(self);
    if (bakey_pressed(self, BUTTON_B) && (baphysics_get_target_horizontal_velocity(self) == 0.0f))
    {
        bastatetimer_clear(self, BA_STATE_TIMER_ID_2_LONGLEG);
    }
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && baphysics_is_horizontal_speed_within(self, 1.0f)) {
        next_state = 0x26;
    }
    if (bs_trotSlideTimerActive(self)) {
        next_state = 0x55;
    }
    if (bakey_pressed(self, BUTTON_A) && player_isStable(self))
    {
        next_state = 0x28;
    }
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG))
    {
        next_state = 0x29;
    }
    if (bsblongleg_isInWater(self)) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, next_state);
}

void bsblongleg_state27_end(PlayerState* self)
{
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state27_getScript(s32 arg0)
{
    return D_80801490_bsblongleg[arg0];
}

void bsblongleg_startRetractionAnim(PlayerState* self)
{
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setDirection(temp_v0, 0);
    anctrl_setIndex(temp_v0, 0x40);
    anctrl_setDuration(temp_v0, 0.4f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    self->unk15C.word = 0;
}

void bsblongleg_startRetractionLandingAnim(PlayerState* self)
{
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setIndex(temp_v0, 7);
    anctrl_setDuration(temp_v0, 0.3f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    self->unk15C.word = 1;
}

void bsblongleg_initRetraction(PlayerState* self)
{
    u8 temp_v0;

    bsblongleg_startRetractionAnim(self);
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    yaw_setStickMode(self, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    temp_v0 = sfxsource_new();
    self->unk160.bytes[0] = temp_v0;
    sfxsource_setSfxId(temp_v0, 0x41D);
    sfxSource_setunk43_7ByIndex(self->unk160.bytes[0], 3);
    sfxsource_setPitchSlide(self->unk160.bytes[0], 1.4f, 0.4f, -1.2f);
}

void bsblongleg_updateRetraction(PlayerState* self) {
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 1);
    switch (self->unk15C.word)
    {
        case 0:
            if (anctrl_isAt(anim_ctrl, 0.68f) != 0) {
                sfxsource_play(self->unk160.bytes[0]);
            }
            if (anctrl_isStopped(anim_ctrl) != 0) {
                bsblongleg_startRetractionLandingAnim(self);
            }
            break;
        case 1:
            if (anctrl_isStopped(anim_ctrl) != 0) {
                next_state = BS_STATE_1_IDLE;
            }
            break;
    }
    if (bsblongleg_isInWater(self) != 0) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, next_state);
}

void bsblongleg_state29_end(PlayerState* self) {
    sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state29_getScript(s32 arg0) {
    return D_808014A0_bsblongleg[arg0];
}

void bsblongleg_enterJump(PlayerState* self)
{
    f32 rotation[3];
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    self->unk16C = 0.14f;
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, 0x3D);
    anctrl_setTransitionDuration(anim_ctrl, 0.134f);
    anctrl_setDuration(anim_ctrl, 1.0f);
    anctrl_setStart(anim_ctrl, self->unk16C);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.42f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsblongleg_setSpeedFromStick(self);
    rotation[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, rotation[0], baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 400.0f);
    baphysics_set_gravity(self, -800.0f);
    basfx_play(self, 0x4432, 0.9f);
    self->unk15C.word = 0;
}

void bsblongleg_updateJump(PlayerState* self) {
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;
    f32 sp34[3];
    f32 temp_f2;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsblongleg_updateAlarm(self);
    bsblongleg_setSpeedFromStick(self);
    baphysics_get_velocity_vec3f(self, sp34);
    if ((bakey_released(self, 8) != 0) && (sp34[1] > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    temp_f2 = player_getCoordVertical(self) - player_getGroundHeight(self);
    switch (self->unk15C.word)
    {
        case 0:
            if ((sp34[1] < 100.0f) || (temp_f2 < 10.0f)) {
                anctrl_setDuration(anim_ctrl, 0.4f);
            }
            if (anctrl_isStopped(anim_ctrl) != 0) {
                anctrl_setSubrange(anim_ctrl, 0.0f, 0.5282f);
                anctrl_setDuration(anim_ctrl, 4.5f);
                anctrl_setPlaybackType(anim_ctrl, 1);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            if ((anctrl_getAnimTimer(anim_ctrl) > 0.4f) && (temp_f2 < 70.0f)) {
                self->unk16C = anctrl_getAnimTimer(anim_ctrl);
                self->unk170 = temp_f2;
                anctrl_setPlaybackType(anim_ctrl, 3);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            anctrl_setAnimTimer(anim_ctrl, ml_map_f(temp_f2, self->unk170, 1.0f, self->unk16C, 0.6703f));
            player_tiltToFloorSlope(self, 1, 0.5f);
            if (player_isStable(self) != 0) {
                player_updateStepEffects(self);
                anctrl_setSubrange(anim_ctrl, 0.0f, 1.0f);
                anctrl_setDuration(anim_ctrl, 1.3f);
                anctrl_setPlaybackType(anim_ctrl, 1);
                self->unk15C.word = 3;
            }
            break;
        case 3:
            player_tiltToFloorSlope(self, 1, 0.5f);
            if (anctrl_isStopped(anim_ctrl) != 0) {
                next_state = 0x26;
            }
            if (bakey_pressed(self, BUTTON_A) != 0) {
                next_state = 0x28;
            }
            if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG) != 0) {
                next_state = 0x29;
            }
            break;
    }
    if (bsblongleg_isInWater(self) != 0) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, next_state);
}

void bsblongleg_exitJump(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state28_getScript(s32 arg0) {
    return D_808014B0_bsblongleg[arg0];
}

void bsblongleg_enterSlide(PlayerState* self)
{
    AnimCtrl* anim_ctrl;
    f32 rotation[2];

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, 0x3D);
    anctrl_setPlaybackType(anim_ctrl, 3);
    anctrl_setStart(anim_ctrl, 0.0865f);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    rotation[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, rotation[0], baphysics_get_target_horizontal_velocity(self));
    func_800A0CF4(self, 1);
    func_800A0CE8(self, 1);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    basfx_updateSlideSound(self);
    _batimer_set(self, 0, 1.0f);
    bsblongleg_enterStilt(self);
}

void bsblongleg_updateSlide(PlayerState* self)
{
    BanjoStateId next_state;
    f32 sp34[3];
    f32 sp44;

    next_state = BS_STATE_0_INVALID;
    bsblongleg_updateAlarm(self);
    basfx_updateSlideSound(self);
    _batimer_decrement(self, 0);
    if (bs_slideTimerActive(self)) {
        player_getFloorNormal(self, sp34);
        ml_getYawFromVector(sp34, &sp44);
        player_tiltToFloorSlope(self, 1, 0.5f);
        baphysics_set_target_horizontal_velocity(self, ml_map_f(bapitch_getIdeal(self), 20.0f, 60.0f, 550.0f, 700.0f));
        baphysics_set_target_yaw(self, sp44);
        _badust_updateRunningDust(self);
    } else {
        next_state = 0x26;
    }
    if (_batimer_isZero(self, 0) && bakey_pressed(self, BUTTON_A))
    {
        next_state = 0x28;
    }
    if (bsblongleg_isInWater(self) != 0)
    {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, next_state);
}

void bsblongleg_state55_end(PlayerState* self)
{
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state55_getScript(s32 arg0)
{
    return D_808014C0_bsblongleg[arg0];
}

void bsblongleg_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsblongleg_exitStilt(self);
}

void bsblongleg_startRest(PlayerState* self)
{
    bsblongleg_enterStilt(self);
    _bsrest_startDefault(self);
}

void bsblongleg_updateRest(PlayerState* self)
{
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bsblongleg_updateAlarm(self);
    player_tiltToFullFloorSlope(self, 1);
    if (_bsrest_isReleasedDefault(self) != 0) {
        sp24 = _bsrest_getNextState(self);
    }
    bs_setState(self, sp24);
}

s32 bsblongleg_state62_getScript(s32 arg0)
{
    return D_808014D0_bsblongleg[arg0];
}

void bsblongleg_startDrone(PlayerState* self)
{
    bsblongleg_enterStilt(self);
    _bsdrone_initMode(self);
}

void bsblongleg_updateDrone(PlayerState* self)
{
    bsblongleg_updateAlarm(self);
    _bsdrone_updateMode(self);
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_2_LONGLEG)) {
        bs_setState(self, 0x29);
    }
}

void bsblongleg_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsblongleg_exitStilt(self);
}

s32 bsblongleg_state9B_getScript(s32 arg0)
{
    return D_808014E0_bsblongleg[arg0];
}
