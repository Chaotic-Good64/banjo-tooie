#include "bs/trexsmall.h"

void bstrexsmall_exitForm(PlayerState*);
void bstrexsmall_enterForm(PlayerState*);
void bstrexsmall_fadeSound(PlayerState*);

extern s32 D_80801AF0_bstrexsmall;
extern s32 D_80801B08_bstrexsmall[];
extern s32 D_80801B18_bstrexsmall[];
extern s32 D_80801B28_bstrexsmall[];
extern s32 D_80801B38_bstrexsmall[];
extern s32 D_80801B48_bstrexsmall[];
extern s32 D_80801B58_bstrexsmall[];
extern s32 D_80801B68_bstrexsmall[];
extern s32 D_80801B78_bstrexsmall[];
extern s32 D_80801B88_bstrexsmall[];
extern s32 D_80801B98_bstrexsmall[];
extern s32 D_80801BA8_bstrexsmall[];
extern s32 D_80801BB8_bstrexsmall[];

int bstrexsmall_isRoarPressed(PlayerState* self) {
    return bakey_pressed(self, BUTTON_B) && ability_getValue(ABILITY_20_TREX_ROAR);
}

int bstrexsmall_isJumpPressed(PlayerState* self)
{
    return bakey_pressed(self, BUTTON_A);
}

void bstrexsmall_handleInterrupt(PlayerState* self)
{
    bainterrupt_applyDefaultReaction(self);
}
void func_8080007C_bstrexsmall(PlayerState* self)
{
    switch (bs_getInterruptType(self))
    {
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x25:
        break;
    default:
        bainterrupt_applyDefaultReaction(self);
    }
}
void bstrexsmall_setRoarSound(PlayerState* self, s32 arg1)
{

    if (self->unk15C.bytes[2] == 0)
    {
        self->unk160.bytes[0] = 0;
    }
    self->unk15C.bytes[2] = arg1;
    switch (arg1)
    {
    case 0:
    case 1:
        if (self->unk160.bytes[0] != 0) {
            sfxsource_freeSfxsourceByIndex(self->unk160.bytes[0]);
            self->unk160.bytes[0] = 0;
            return;
        }
        return;
    case 2:
        self->unk160.bytes[0] = basfx_playSoundListAtPlayer(self, 0, &D_80801AF0_bstrexsmall);
        break;
    }
}

BanjoStateId bstrexsmall_getNextState(PlayerState* self, BanjoStateId arg1) {
    BanjoStateId sp1C;

    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        sp1C = 0x145;
        break;
    case BS_STICK_ZONE_ID_1:
        sp1C = 0x146;
        break;
    case BS_STICK_ZONE_ID_2:
        sp1C = 0x144;
        break;
    }
    if (bs_getCurrentState(self) != sp1C) {
        arg1 = sp1C;
    }
    if (bstrexsmall_isRoarPressed(self) != 0) {
        arg1 = 0x143;
    }
    if (player_shouldFall(self) != 0) {
        arg1 = 0x13E;
    }
    if (bstrexsmall_isJumpPressed(self) != 0) {
        arg1 = 0x13F;
    }
    return arg1;
}

BanjoStateId bstrexsmall_getMovementInputState(PlayerState* self, BanjoStateId arg1)
{
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        break;
    case BS_STICK_ZONE_ID_1:
        arg1 = 0x146;
        break;
    case BS_STICK_ZONE_ID_2:
        arg1 = 0x144;
        break;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bstrexsmall_isRoarPressed(self) != 0) {
        arg1 = 0x143;
    }
    if (player_shouldFall(self) != 0) {
        arg1 = 0x13E;
    }
    if (bstrexsmall_isJumpPressed(self) != 0) {
        arg1 = 0x13F;
    }
    return arg1;
}

void bstrexsmall_setSpeedFromStick(PlayerState* self) {
    f32 sp24;

    sp24 = bastick_getZonePosition(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    case BS_STICK_ZONE_ID_1:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 100.0f, 300.0f));
        return;
    case BS_STICK_ZONE_ID_2:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 300.0f, 600.0f));
        return;
    }
}

void bstrexsmall_state13B_end(PlayerState* self)
{
    bstrexsmall_exitForm(self);
}

void bstrexsmall_state13B_init(PlayerState* self) {
    bstrexsmall_enterForm(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 6.5f);
}

void bstrexsmall_updateAnimationState(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    bstrexsmall_fadeSound(self);
    if (baanim_isStopped(self) != 0) {
        sp24 = 0x145;
    }
    bs_setState(self, bstrexsmall_getMovementInputState(self, sp24));
}

s32 bstrexsmall_state13B_getScript(s32 arg0) {
    return D_80801B08_bstrexsmall[arg0];
}

void bstrexsmall_exitForm(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_10_SMALLTREX) == 0) {
        bstrexsmall_setRoarSound(self, 0U);
        bastick_popZone(self);
        func_80092864(self, 1.0f);
        player_restoreHitSpheres(self);
        player_resetBodySize(self);
        player_setGroundProbeHeight(self, 0.0f);
        baphysics_reset_gravity(self);
        player_setFlag(self, 1, 0);
    }
}

void bstrexsmall_enterForm(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_10_SMALLTREX) == 0) {
        self->unk15C.bytes[2] = 0;
        bstrexsmall_setRoarSound(self, 1U);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 0.6f);
        bastick_setZoneMax(self, 2, 1.0f);
        func_80092864(self, 1.5f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 70.0f);
        player_setHitSphereHeightOffset(self, 0, 0.0f);
        player_setHitSphereRadius(self, 1, 80.0f);
        player_setHitSphereHeightOffset(self, 1, 0.0f);
        player_setBodySize(self, 100.0f, 56.0f);
        player_setGroundProbeHeight(self, 125.0f);
        baphysics_set_gravity(self, -3000.0f);
        player_setFlag(self, 1, 1);
    }
}

void bstrexsmall_fadeSound(PlayerState* self) {
    s32 pad[2];
    s32 sp1C;
    s32 temp_v0;

    if ((self->unk160.bytes[0] != 0) && (self->unk15C.bytes[2] == 3))
    {
        sp1C = sfxsource_getVolume(self->unk160.bytes[0]);
        temp_v0 = ml_max_i(0, (s32)((f32)sp1C - (time_getDelta() * 60000.0f)));
        if (temp_v0 != 0)
        {
            sfxsource_setVolume(self->unk160.bytes[0], temp_v0);
            return;
        }
        bstrexsmall_setRoarSound(self, 1U);
    }
}

void bstrexsmall_spawnDustRing(PlayerState* self) {
    f32 var_f20;

    var_f20 = 0.0f;
    while (var_f20 < 360.0f)
    {
        _badust_emitDeathDust(self, var_f20, 230.0f);
        var_f20 += 45.0f;
    }
}

void bstrexsmall_endDeath(PlayerState* self) {
    _basudie_endDeath(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
}

void bstrexsmall_state13C_init(PlayerState* self) {
    AnimCtrl* temp_a0;
    AnimCtrl* temp_s0;
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    temp_s0 = temp_v0;
    temp_a0 = temp_v0;
    self->unk16C = 250.0f;
    anctrl_reset(temp_a0);
    anctrl_setSmoothTransition(temp_s0, 0);
    anctrl_setIndex(temp_s0, 0x148);
    anctrl_setSubrange(temp_s0, 0.0f, 0.12f);
    anctrl_setDuration(temp_s0, 4.5f);
    anctrl_setPlaybackType(temp_s0, 1);
    anctrl_start(temp_s0);
    _basudie_startCustomFall(self, self->unk16C, 800.0f, -2400.0f, 10.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    basfx_playRandomSound(self, 1.4f);
    self->unk15C.bytes[0] = 0;
}

void bstrexsmall_updateDeath(PlayerState* self) {
    AnimCtrl* sp24;
    f32 temp_f0;

    sp24 = baanim_getAnimCtrlPtr(self);
    _basudie_updateDeath(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.bytes[0])
    {
    case 3:
        break;
    case 0:
        if (player_isAboutToLand(self, 0x5A) != 0) {
            self->unk15C.bytes[0] = 1;
        }
        break;
    case 1:
        if (player_isStable(self) != 0) {
            basfx_playWithVolume(self, 0x428, 1.0f, 0x4650);
            _bamotor_play(self, 1.0f, 1.0f, 0.4f);
            bstrexsmall_spawnDustRing(self);
            basfx_playDeathSound(self);
            baanim_setEndAndDuration(self, 0.6f, 2.5f);
            self->unk15C.bytes[0] = 2;
        }
        break;
    case 2:
        temp_f0 = ml_max_f(self->unk16C - 7.0f, 0.0f);
        self->unk16C = temp_f0;
        if (temp_f0 > 140.0f) {
            _badust_emitDirectionalDust(self);
        }
        if (anctrl_isStopped(sp24) != 0) {
            baanim_setEnd(self, 1.0f);
            self->unk15C.bytes[0] = 3;
            self->unk16C = 0.0f;
        }
        break;
    }
    bs_setState(self, BS_STATE_0_INVALID);
}

s32 bstrexsmall_state13C_getScript(s32 arg0) {
    return D_80801B18_bstrexsmall[arg0];
}

void bstrexsmall_exitDrone(PlayerState* self)
{
    bstrexsmall_exitForm(self);
    _bsdrone_endMode(self);
}
void bstrexsmall_state13D_init(PlayerState* self)
{
    bstrexsmall_enterForm(self);
    _bsdrone_initMode(self);
}
void bstrexsmall_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bstrexsmall_fadeSound(self);
}
s32 bstrexsmall_state13D_getScript(s32 arg0) {
    return D_80801B28_bstrexsmall[arg0];
}

void bstrexsmall_setJumpPhase(PlayerState* self, s32 arg1) {
    AnimCtrl* temp_s0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    switch (arg1)
    {
    case 1:
        anctrl_reset(temp_s0);
        anctrl_setIndex(temp_s0, 0x1D1);
        anctrl_setDuration(temp_s0, 4.0f);
        anctrl_setSubrange(temp_s0, 0.0f, 0.715f);
        anctrl_setPlaybackType(temp_s0, 1);
        anctrl_setStart(temp_s0, 0.45f);
        anctrl_start(temp_s0);
        break;
    case 2:
        baanim_setEndAndDuration(self, 1.0f, 0.8f);
        break;
    }
    self->unk15C.bytes[0] = (u8)arg1;
}

void bstrexsmall_state13E_end(PlayerState* self)
{
    bstrexsmall_exitForm(self);
}

void bstrexsmall_startJump(PlayerState* self) {
    bstrexsmall_enterForm(self);
    self->unk15C.bytes[0] = 0;
    bstrexsmall_setJumpPhase(self, 1);
}

void bstrexsmall_updateJump(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexsmall_fadeSound(self);
    bstrexsmall_setSpeedFromStick(self);
    switch (self->unk15C.bytes[0])
    {
    case 1:
        if (player_isAboutToLand(self, 0x82) != 0) {
            bstrexsmall_setJumpPhase(self, 2);
        }
        break;
    case 2:
        player_tiltToFullFloorSlope(self, 0);
        if (player_isStable(self) != 0) {
            player_updateStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            nextState = 0x13B;
        }
        break;
    }
    bs_setState(self, nextState);
}

s32 bstrexsmall_state13E_getScript(s32 arg0) {
    return D_80801B38_bstrexsmall[arg0];
}

s32 bstrexsmall_isNearFacingPosition(PlayerState* self, f32* arg1)
{
    f32 temp_f0;
    f32 sp18[3];

    player_getCoords(self, sp18);
    temp_f0 = ml_get_dist_sq_horiz_vec3f(sp18, arg1);
    if (temp_f0 < 40000.0f)
    {
        return 1;
    }
    if (temp_f0 > 250000.0f)
    {
        return 0;
    }
    if (player_isFacingPosition(self, arg1, 90.0f) == 0)
    {
        return 0;
    }
    return 1;
}

void func_80800CA4_bstrexsmall(PlayerState* self, s32 arg1)
{
    AnimCtrl* temp_a0;
    s32 pad[2];
    f32 sp28;

    temp_a0 = baanim_getAnimCtrlPtr(self);
    self->unk15C.bytes[0] = (u8)arg1;
    switch (arg1)
    {
    case 1:
        anctrl_reset(temp_a0);
        anctrl_setIndex(temp_a0, 0x1D1);
        anctrl_setDuration(temp_a0, 2.2f);
        anctrl_setSubrange(temp_a0, 0.0f, 0.715f);
        anctrl_setPlaybackType(temp_a0, 1);
        anctrl_setStart(temp_a0, 0.194f);
        anctrl_start(temp_a0);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        if (bastick_distance(self) != 0.0f) {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        sp28 = yaw_getIdeal(self);
        baphysics_set_horizontal_velocity(self, sp28, baphysics_get_target_horizontal_velocity(self));
        baphysics_set_vertical_velocity(self, 1100.0f);
        baphysics_set_gravity(self, -1800.0f);
        if (rand_f() > 0.5f) {
            basfx_playWorldSoundRandom(self, 0x4D8, 1.3f, 1.35f, 0x55F0);
            return;
        }
        basfx_playWorldSoundRandom(self, 0x4D9, 1.3f, 1.35f, 0x55F0);
        return;
    case 2:
        baanim_setEndAndDuration(self, 1.0f, 0.8f);
        return;
    case 0:
        baphysics_set_gravity(self, -3000.0f);
        return;
    }
}

void bstrexsmall_state13F_end(PlayerState* self)
{
    func_80800CA4_bstrexsmall(self,0);
    bstrexsmall_exitForm(self);
}

void bstrexsmall_state13F_init(PlayerState* self) {
    bstrexsmall_enterForm(self);
    self->unk15C.bytes[0] = 0;
    func_80800CA4_bstrexsmall(self, 1);
}

void bstrexsmall_state13F_update(PlayerState* self) {
    BanjoStateId nextState;
    f32 sp28[3];

    nextState = BS_STATE_0_INVALID;
    bstrexsmall_fadeSound(self);
    baphysics_get_velocity_vec3f(self, sp28);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp28[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.bytes[0])
    {
    case 1:
        bstrexsmall_setSpeedFromStick(self);
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            func_80800CA4_bstrexsmall(self, 2);
        }
        break;
    case 2:
        player_tiltToFullFloorSlope(self, 0);
        bstrexsmall_setSpeedFromStick(self);
        if (player_isStable(self) != 0)
        {
            player_updateStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            nextState = 0x13B;
        }
        break;
    }
    bs_setState(self, nextState);
}

s32 bstrexsmall_state13F_getScript(s32 arg0) {
    return D_80801B48_bstrexsmall[arg0];
}

void bstrexsmall_exitBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bstrexsmall_exitForm(self);
}
void bstrexsmall_startBounce(PlayerState* self) {
    bstrexsmall_enterForm(self);
    _babounce_start(self, 1);
    _babounce_startAnimation(self, 0x147, 0.69f);
}

void bstrexsmall_updateBounce(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexsmall_fadeSound(self);
    if (baanim_isAt(self, 0.5f) != 0) {
        baeyes_open(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x145;
    }
    bs_setState(self, nextState);
}

s32 bstrexsmall_state140_getScript(s32 arg0) {
    return D_80801B58_bstrexsmall[arg0];
}

void bstrexsmall_state141_end(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bstrexsmall_exitForm(self);
}
void bstrexsmall_state141_init(PlayerState* self) {
    bstrexsmall_enterForm(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x147, 0.69f);
}

void bstrexsmall_state141_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexsmall_fadeSound(self);
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x145;
    }
    bs_setState(self, nextState);
}

s32 bstrexsmall_state141_getScript(s32 arg0) {
    return D_80801B68_bstrexsmall[arg0];
}

void bstrexsmall_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bstrexsmall_exitForm(self);
}
void bstrexsmall_startRest(PlayerState* self)
{
    bstrexsmall_enterForm(self);
    _bsrest_startDefault(self);
}
void bstrexsmall_updateRest(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bstrexsmall_fadeSound(self);
    bs_setState(self, nextState);
}

s32 bstrexsmall_state142_getScript(s32 arg0) {
    return D_80801B78_bstrexsmall[arg0];
}

void bstrexsmall_sendNearbyEvent(PlayerState* self, s32 arg1) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    event_sendToNearbyCubes(sp1C, arg1, self->unk184);
}

void bstrexsmall_setDronePhase(PlayerState* self, s32 arg1) {

    switch (self->unk15C.bytes[0])
    {
    case 2:
        bstrexsmall_sendNearbyEvent(self, 0x1D);
        break;
    case 3:
        bstrexsmall_sendNearbyEvent(self, 0x1E);
        break;
    }
    self->unk15C.bytes[0] = (u8)arg1;
    switch (arg1)
    {
    case 0:
        bstrexsmall_setRoarSound(self, 3U);
        return;
    case 1:
        bstrexsmall_enterForm(self);
        baanim_playForDuration_onceSmooth(self, 0x1D0, 3.1f);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 8, BA_PHYSICS_2_NORMAL);
        yaw_setVelocityBounded(self, 55.0f, 0.8f);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        self->unk15C.bytes[1] = 1;
        return;
    case 2:
        anctrl_setSubrange(baanim_getAnimCtrlPtr(self), 0.0f, 0.29f);
        return;
    case 3:
        anctrl_setSubrange(baanim_getAnimCtrlPtr(self), 0.0f, 0.49f);
        return;
    }
}

void bstrexsmall_state143_end(PlayerState* self) {
    bstrexsmall_exitForm(self);
    bstrexsmall_setDronePhase(self, NULL);
}

void bstrexsmall_startDrone(PlayerState* self) {
    self->unk15C.bytes[0] = 0;
    bstrexsmall_setDronePhase(self, 1);
}

void bstrexsmall_state143_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexsmall_fadeSound(self);
    if ((func_800DB9B0() != 0) && (yaw_getStickMode(self) == 8))
    {
        yaw_setStickMode(self, 2);
    }
    switch (self->unk15C.bytes[0])
    {
    case 1:
        if (baanim_isAt(self, 0.13f) != 0)
        {
            bstrexsmall_setRoarSound(self, 2U);
        }
        if (bakey_newlyReleased(self, BUTTON_B) != 0)
        {
            self->unk15C.bytes[1] = 0;
        }
        if (baanim_isAt(self, 0.2f) != 0)
        {
            if (self->unk15C.bytes[1] != 0)
            {
                bstrexsmall_setDronePhase(self, 3);
            }
            else
            {
                bstrexsmall_setDronePhase(self, 2);
            }
        }
        break;
    case 2:
        if (baanim_isAt(self, 0.25f) != 0)
        {
            bstrexsmall_setRoarSound(self, 3U);
        }
        if (baanim_isStopped(self) != 0)
        {
            nextState = 0x145;
        }
        break;
    case 3:
        if (baanim_isAt(self, 0.45f) != 0)
        {
            bstrexsmall_setRoarSound(self, 3U);
        }
        if (baanim_isStopped(self) != 0)
        {
            nextState = 0x145;
        }
        break;
    }
    bs_setState(self, nextState);
}

s32 bstrexsmall_state143_getScript(s32 arg0) {
    return D_80801B88_bstrexsmall[arg0];
}

void bstrexsmall_state144_end(PlayerState* self)
{
    bstrexsmall_exitForm(self);
}

void bstrexsmall_enterRun(PlayerState* self) {
    bstrexsmall_enterForm(self);
    baanim_playForDuration_loopSmooth(self, 0x1CF, 0.7f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 6.5f);
    baanim_setDurationRange(self, 0.1f, 10.0f);
    baanim_setSpeedDurationRange(self, 300.0f, 600.0f, 0.86f, 0.48f);
    baanim_setDurationScale(self, 1.0f);
}

void bstrexsmall_updateWalk(PlayerState* self) {
    bstrexsmall_fadeSound(self);
    bstrexsmall_setSpeedFromStick(self);
    player_tiltToFullFloorSlope(self, 0);
    player_playStepAtAnimTime(self, 0.5702f, 3);
    player_playStepAtAnimTime(self, 0.0702f, 4);
    bs_setState(self, bstrexsmall_getNextState(self, BS_STATE_0_INVALID));
}

s32 bstrexsmall_state144_getScript(s32 arg0) {
    return D_80801B98_bstrexsmall[arg0];
}

void bstrexsmall_exitBlink(PlayerState* self)
{
    bablink_stop(self);
    baeyes_open(self);
    bstrexsmall_exitForm(self);
}

void bstrexsmall_state145_init(PlayerState* self)
{
    AnimCtrl* temp_s0;
    f32 var_f0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    bstrexsmall_enterForm(self);
    if (bs_getPreviousState(self) == 0x143)
    {
        var_f0 = 0.5f;
    }
    else
    {
        var_f0 = 0.2f;
    }
    anctrl_reset(temp_s0);
    anctrl_setTransitionDuration(temp_s0, var_f0);
    anctrl_setIndex(temp_s0, 0x1D2);
    anctrl_setDuration(temp_s0, 8.5f);
    anctrl_setStart(temp_s0, 0.13f);
    anctrl_setPlaybackType(temp_s0, 2);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 2, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 6.5f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bstrexsmall_state145_update(PlayerState* self)
{
    player_tiltToFullFloorSlope(self, 0);
    bstrexsmall_fadeSound(self);
    if (baanim_isAt(self, 0.095f) != 0)
    {
        basfx_playWithVolume(self, 0x570, 1.2f, 0x4650);
    }
    if (baanim_isAt(self, 0.545f) != 0)
    {
        basfx_playRandomPitchAndVolume(self, 0x56F, 1.2f, 1.4f, 0x4E20, 0x55F0);
    }
    if (baanim_isAt(self, 0.82f) != 0)
    {
        basfx_playWithVolume(self, 0x570, 1.2f, 0x4E20);
    }
    if (baanim_isAt(self, 0.92f) != 0)
    {
        basfx_playWithVolume(self, 0x570, 1.3f, 0x32C8);
    }
    bstrexsmall_setSpeedFromStick(self);
    bs_setState(self, bstrexsmall_getMovementInputState(self, BS_STATE_0_INVALID));
}

s32 bstrexsmall_state145_getScript(s32 arg0)
{
    return D_80801BA8_bstrexsmall[arg0];
}

void func_80801970_bstrexsmall(PlayerState* self)
{
    bstrexsmall_exitForm(self);
}

void bstrexsmall_enterSlowWalk(PlayerState* self)
{
    bstrexsmall_enterForm(self);
    baanim_playForDuration_loopSmooth(self, 0x1CE, 1.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 6.5f);
    baanim_setDurationRange(self, 0.1f, 10.0f);
    baanim_setSpeedDurationRange(self, 100.0f, 300.0f, 1.15f, 0.61f);
    baanim_setDurationScale(self, 1.0f);
}

void bstrexsmall_updateSlowWalk(PlayerState* self)
{
    bstrexsmall_fadeSound(self);
    bstrexsmall_setSpeedFromStick(self);
    player_tiltToFullFloorSlope(self, 0);
    player_playStepAtAnimTime(self, 0.8977f, 3);
    player_playStepAtAnimTime(self, 0.3977f, 4);
    bs_setState(self, bstrexsmall_getNextState(self, BS_STATE_0_INVALID));
}

s32 bstrexsmall_entrypoint_15(s32 arg0)
{
    return D_80801BB8_bstrexsmall[arg0];
}
