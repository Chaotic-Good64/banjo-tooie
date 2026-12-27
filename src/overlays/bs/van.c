#include "bs/van.h"

extern s32 D_80801B90_bsvan;
extern s32 D_80801C40_bsvan;
extern s32 D_80801C8C_bsvan[];
extern s32 D_80801C9C_bsvan[];
extern s32 D_80801CAC_bsvan[];
extern s32 D_80801CBC_bsvan[];
extern s32 D_80801CCC_bsvan[];
extern s32 D_80801CDC_bsvan[];
extern s32 D_80801CEC_bsvan[];
extern s32 D_80801CFC_bsvan[];
extern s32 D_80801D0C_bsvan[];
extern s32 D_80801D70_bsvan[];
extern s32 D_80801D80_bsvan[];

extern s32 _bsvan_spawnCoin;

void bsvan_updateSpeed(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 900.0f));
}

BanjoStateId bsvan_getNextState(PlayerState* self, BanjoStateId arg1)
{
    if (bainput_should_enter_first_person(self) != 0)
    {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = 0x115;
    }
    return arg1;
}

void bsvan_updateInput(PlayerState* self) {
    if (bakey_pressed(self, BUTTON_B) != 0) {
        _bavan_update(self);
    }
}

void bsvan_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_D_VAN) == 0) {
        _bastatemem_free(self);
        func_80092864(self, 1.0f);
        player_setFlag(self, 1, 0);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bapitch_resetAngularVelocity(self);
        baroll_resetAngularVelocity(self);
        bastick_popZone(self);
        player_resetBodySize(self);
        player_restoreHitSpheres(self);
        baflag_clear(self, BA_FLAG_3);
        baflag_clear(self, BA_FLAG_4);
        _bavan_freeSound(self);
    }
}

void bsvan_enter(PlayerState* self) {
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_D_VAN) == 0) {
        _bastatemem_alloc(self, 0x14);
        _bavan_initSound(self);
        //I think this is an error
        self->bsvan->unk0 = 0;
        self->unk174 = 1.0f;
        _batimer_set(self, 2, 0.0f);
        func_80092864(self, 2.2999878f);
        bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
        baroll_setAngularVelocity(self, 1000.0f, 12.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_setBodySize(self, 110.0f, 65.0f);
        player_setGroundProbeHeight(self, 110.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 70.0f);
        player_setHitSphereRadius(self, 1, 78.0f);
        baflag_set(self, BA_FLAG_3);
        baflag_set(self, BA_FLAG_4);
        player_setFlag(self, 1, 1);
    }
}

void bsvan_spawnParticles(PlayerState* self) {
    f32 sp24[3];
    s32 sp20;

    sp20 = graphics_getWeatherEmitter(8);
    player_getCoords(self, sp24);
    func_800BABB8(sp20, sp24, NULL, 1.0f, &D_80801B90_bsvan);
}

void bsvan_spawnWheelParticles(PlayerState* self) {
    f32 sp2C[3];
    s32 sp28;

    player_getRefPointPosition(self, sp2C, 4);
    sp28 = graphics_getWeatherEmitter(8);
    func_800BABB8(sp28, sp2C, NULL, 1.0f, &D_80801C40_bsvan);
    particleEmitter_setRotation(sp28, 0, 0, (s16)(s32)rand_fBounded(0.0f, 359.0f));
    particleEmitter_emitN(sp28, 1);
}

void bsvan_updateMovement(PlayerState* self)
{
    f32 sp3C;
    s32 pad;
    f32 var_f12;
    f32 temp_f0;
    f32 sp2C;


    sp2C = yaw_getIdeal(self);
    _bavan_setTurnAngle(self, ml_balancedNormalizeAngle_diff_f(sp2C, yaw_get(self)));
    var_f12 = baphysics_get_horizontal_velocity(self);
    var_f12 = var_f12 > 1.0f ? ml_map_f(var_f12, 30.0f, 900.0f, 45.0f, 1350.0f) : 0.0f;
    _bavan_setModelSpinSpeed(self, var_f12);
    temp_f0 = baphysics_get_horizontal_velocity(self);
    if (temp_f0 > 0.0f)
    {
        sp3C = ml_map_f(temp_f0, 30.0f, 900.0f, 0.8f, 1.25f);
    }
    else
    {
        sp3C = 0.8f;
    }
    if (!player_isStable(self))
    {
        sp3C = ml_min_f(1.9f, sp3C + 0.3f);
    }
    _bavan_setTurnSpeed(self, sp3C);
    _bavan_updateMovementEffects(self);
}

void bsvan_endDeath(PlayerState* self)
{
    _basudie_endDeath(self);
    bsvan_exit(self);
}

void bsvan_startDeath(PlayerState* self) {
    AnimCtrl* temp_s0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    bsvan_enter(self);
    self->unk16C = 250.0f;
    _basudie_startFall(self, 250.0f, 420.0f, -1200.0f);
    anctrl_reset(temp_s0);
    anctrl_setSmoothTransition(temp_s0, 0);
    anctrl_setIndex(temp_s0, 0xD7);
    anctrl_setSubrange(temp_s0, 0.0f, 0.3966f);
    anctrl_setDuration(temp_s0, 1.7f);
    anctrl_setPlaybackType(temp_s0, 1);
    anctrl_start(temp_s0);
    basfx_playRandomSound(self, 1.8f);
    self->unk15C.word = 0;
}

void bsvan_updateDeath(PlayerState* self) {
    f32 temp_f0;
    s32 temp_v0;

    _basudie_updateDeath(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.word)
    {
    case 0:
        if (player_isStable(self) != 0)
        {
            baanim_setEnd(self, 0.7453f);
            basfx_playWithVolume(self, 0x417, 0.8f, 0x4650);
            basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
            baphysics_set_vertical_velocity(self, 400.0f);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        if (player_isStable(self) != 0) {
            baanim_setEnd(self, 1.0f);
            basfx_playWithVolume(self, 0x417, 0.8f, 0x4650);
            basfx_playWithVolume(self, 0x428, 1.8f, 0x4650);
            self->unk15C.word = 2;
        }
        break;
    case 2:
        self->unk15C.word = 3;
        break;
    case 3:
        temp_f0 = self->unk16C;
        if (temp_f0 > 0.0f)
        {
            self->unk16C = ml_max_f(0.0f, temp_f0 - 10.0f);
        }
        break;
    }
    bsvan_updateMovement(self);
    bs_setState(self, BS_STATE_0_INVALID);
}

s32 bsvan_state112_getScript(s32 arg0) {
    return D_80801C8C_bsvan[arg0];
}

void bsvan_endDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsvan_exit(self);
}

void bsvan_startDrone(PlayerState* self)
{
    bsvan_enter(self);
    _bsdrone_initMode(self);
}

void bsvan_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bsvan_updateMovement(self);
}

s32 bsvan_state113_getScript(s32 arg0) {
    return D_80801C9C_bsvan[arg0];
}

void bsvan_exitAirState(PlayerState* self) {
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsvan_exit(self);
}

void bsvan_startJump(PlayerState* self) {
    AnimCtrl* temp_v0;

    bsvan_enter(self);
    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0xED);
    anctrl_setStart(temp_v0, 0.359f);
    anctrl_setDuration(temp_v0, 0.7f);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_start(temp_v0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    self->unk15C.word = 0;
}

void bsvan_updateJump(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 0);
    bsvan_updateSpeed(self);
    baphysics_get_velocity_vec3f(self, sp24);
    switch (self->unk15C.word)
    {
    case 2:
        break;
    case 0:
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            baanim_setEnd(self, 0.6939f);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        if (player_isStable(self) != 0)
        {
            player_resetStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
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
            nextState = 0x11A;
        }
    }
    if (player_inWater(self))
    {
        nextState = 0x11D;
    }
    bsvan_updateInput(self);
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

s32 bsvan_state114_getScript(s32 arg0) {
    return D_80801CAC_bsvan[arg0];
}

void bsvan_state115_init(PlayerState* self)
{
    s32 pad[2];
    f32 sp2C;
    AnimCtrl* temp_v0;

    bsvan_enter(self);
    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setIndex(temp_v0, 0xED);
    anctrl_setSubrange(temp_v0, 0.0f, 0.359f);
    anctrl_setDuration(temp_v0, 1.0f);
    anctrl_setStart(temp_v0, 0.15f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_6_AIRBORNE);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsvan_updateSpeed(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -1200.0f);
    basfx_playNextSound(self, 1.35f, 1.45f);
    _bavan_setModelSpinAngle(self, 0.0f);
    self->unk15C.word = 0;
}

void bsvan_update(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsvan_spawnWheelParticles(self);
    bsvan_updateSpeed(self);
    baphysics_get_velocity_vec3f(self, sp24);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word)
    {
    case 0:
        if (player_isAboutToLand(self, 0x82) != 0) {
            baanim_setEndAndDuration(self, 1.0f, 0.7f);
            self->unk15C.word = 2;
        }
        else if (anctrl_isStopped(sp30) != 0) {
            baanim_setEndAndDuration(self, 0.69f, 3.0f);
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
            nextState = 0x116;
        }
        else if (anctrl_isStopped(sp30) != 0) {
            nextState = 0x11A;
        }
        if (bakey_pressed(self, BUTTON_A) != 0) {
            nextState = 0x115;
        }
        break;
    }
    if ((baphysics_get_vertical_velocity(self) < 0.0f) && (player_inWater(self) != 0)) {
        nextState = 0x11D;
    }
    bsvan_updateInput(self);
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

void bsvan_state115_end(PlayerState* self) {
    baphysics_reset_gravity(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsvan_exit(self);
}

s32 bsvan_state115_getScript(s32 arg0) {
    return D_80801CBC_bsvan[arg0];
}

void bsvan_updateCoinBoxInterrupt(PlayerState* self, s32(*arg1)(PlayerState*))
{
    s32 temp;
    switch (bs_getInterruptType(self))
    {
    case 0x46:
        self->bsvan->unk0 = bainterrupt_getMarker(self);
        self->bsvan->unk10 = _chfaircoinbox_getPosition(self->bsvan->unk0, self->bsvan->unk4);
        bs_setInterruptResponse(self, 2);
        bs_setState(self, 0x121);
        return;
    default:
        arg1(self);
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x2E:
    case 0x4E:
    case 0x51:
    case 0x52:
        return;
    }
    return;
}

void bsvan_handleInterrupt(PlayerState* self)
{
    bsvan_updateCoinBoxInterrupt(self, bainterrupt_applyDefaultReaction);
}

void bsvan_handleDroneInterrupt(PlayerState* self) {
    bsvan_updateCoinBoxInterrupt(self, _bsdrone_updateOptional);
}

void bsvan_endRun(PlayerState* self)
{
    bsvan_exit(self);
}

void bsvan_startTurn(PlayerState* self) {
    bsvan_enter(self);
    baanim_playForDuration_loopSmooth(self, 0xEC, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 30.0f, 900.0f, 1.0f, 0.4f);
    baanim_setDurationScale(self, 1.0f);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void bsvan_updateMove(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    bsvan_updateSpeed(self);
    bsvan_spawnWheelParticles(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        nextState = 0x11A;
    }
    if (bs_slideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_shouldFall(self) != 0) {
        nextState = 0x114;
    }
    bsvan_updateInput(self);
    if (bakey_pressed(self, BUTTON_A) != 0) {
        nextState = 0x115;
    }
    if (player_inWater(self) != 0) {
        nextState = 0x11B;
    }
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

s32 bsvan_state116_getScript(s32 arg0) {
    return D_80801CCC_bsvan[arg0];
}

void bsvan_endBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bsvan_exit(self);
}

void bsvan_startBounce(PlayerState* self) {
    bsvan_enter(self);
    _babounce_start(self, 1);
    _babounce_startAnimation(self, 0xEF, 0.5128f);
    anctrl_setAnimTimer(baanim_getAnimCtrlPtr(self), 0.1026f);
}

void bsvan_updateBounce(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.5f) != 0) {
        baeyes_open(self);
    }
    if (_babounce_isReaction(self) != 0) {
        bsvan_updateSpeed(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x11A;
    }
    bs_setState(self, nextState);
}

s32 bsvan_state117_getScript(s32 self) {
    return D_80801CDC_bsvan[self];
}

void bsvan_exitBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bsvan_exit(self);
}

void bsvan_state118_init(PlayerState* self) {
    bsvan_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0xEF, 0.5128f);
    anctrl_setAnimTimer(baanim_getAnimCtrlPtr(self), 0.1026f);
}

void bsvan_state118_update(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(self) != 0) {
        bsvan_updateSpeed(self);
    }
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x11A;
    }
    bs_setState(self, nextState);
}

s32 bsvan_state118_getScript(s32 arg0)
{
    return D_80801CEC_bsvan[arg0];
}

void bsvan_endRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsvan_exit(self);
}

void bsvan_startRest(PlayerState* self)
{
    bsvan_enter(self);
    _bsrest_startDefault(self);
}

void bsvan_updateRest(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

s32 bsvan_state119_getScript(s32 arg0) {
    return D_80801CFC_bsvan[arg0];
}

void bsvan_endBlink(PlayerState* self)
{
    bsvan_exit(self);
    bablink_stop(self);
}

void bsvan_startBlink(PlayerState* self) {
    bsvan_enter(self);
    baanim_playForDuration_loopSmooth(self, 0xEE, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bsvan_updateLanding(PlayerState* self) {
    BanjoStateId nextState;
    f32 sp64[2];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    s32 sp3C;

    nextState = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    if ((baanim_isAt(self, 0.0122f) != 0) || (baanim_isAt(self, 0.5122f) != 0))
    {
        sp3C = graphics_getWeatherEmitter(8);
        player_getCoords(self, sp58);
        player_getRefPointPosition(self, sp40, 4);
        ml_getdiff_vec3f(sp4C, sp40, sp58);
        ml_getPitchYawFromVector(sp4C, sp64);
        sp64[0] = -sp64[0] - 10/*.0f*/;

        particleEmitter_setSphericalVelocityRange((unkStruct800BA198*)sp3C, sp64[0], (sp64[1] - 10.0f), 0x96, sp64[0], (sp64[1] + 10.0f), 0xC8);
        particleEmitter_setRotation(sp3C, 0, 0, rand_fBounded(0.0f, 359.0f));
        func_800BABB8(sp3C, sp40, NULL, 1.0f, &D_80801D0C_bsvan);
    }
    bsvan_updateInput(self);
    if (bastick_getZone(self) > 0)
    {
        nextState = 0x116;
    }
    if (bs_slideTimerActive(self))
    {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0)
    {
        nextState = 0x11D;
    }
    nextState = bs_getStateFromPendingFlags(self, bsvan_getNextState(self, nextState));
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

s32 bsvan_state11A_getScript(s32 arg0) {
    return D_80801D70_bsvan[arg0];
}

void bsvan_setCoinPhase(PlayerState* self, s32 arg1) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    switch (arg1)
    {
    case 1:
        yaw_setIdeal(self, ml_getYawBetween(sp24, self->bsvan->unk4) + 180.0f);
        break;
    case 2:
        baanim_playForDuration_onceSmooth(self, 0xF1, 1.2f);
        break;
    case 3:
        if (self->unk15C.word == 2)
        {
            _batimer_set(self, 3, 0.001f);
        }
        else
        {
            _batimer_set(self, 3, 0.5f);
        }
        break;
    case 4:
        baanim_playForDuration_onceSmooth(self, 0xF2, 1.3f);
        break;
    case 5:
        yaw_setIdeal(self, ml_getYawBetween(sp24, self->bsvan->unk4));
        break;
    }
    self->unk15C.word = arg1;
}

void bsvan_openCoinBox(PlayerState* self) {
    _chfaircoinbox_startRewardDialogue(self->bsvan->unk0);
    bsvan_exit(self);
}

void bsvan_startCoinSearch(PlayerState* self) {
    bsvan_enter(self);
    baanim_playForDuration_loopSmooth(self, 0xEE, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    self->unk15C.word = 0;
    bsvan_setCoinPhase(self, 1);
}

void bsvan_spawnCoin(s32 self)
{
    PlayerState* sp34;
    f32 sp28[3];
    f32 sp1C[3];

    sp34 = character_getPlayerState(self);
    player_getCoords(sp34, sp28);
    ml_vec3f_copy(sp1C, sp34->bsvan->unk4);
    sp28[1] += 20.0f;
    sp1C[1] += 40.0f;
    _chfaircoin_spawn(sp28, sp1C, 0.5f);
}

void bsvan_updateCoinSearch(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp20;

    nextState = BS_STATE_0_INVALID;
    player_tiltToFullFloorSlope(self, 0);
    switch (self->unk15C.word)
    {
    case 1:
        sp20 = yaw_get(self);
        if (yaw_getIdeal(self) == sp20)
        {
            bsvan_setCoinPhase(self, 2);
        }
        break;
    case 2:
        if (baanim_isAt(self, 0.08f) != 0)
        {
            basfx_playWithVolume(self, 0x56D, 1.0f, 0x55F0);
        }
        if (baanim_isAt(self, 0.5049f) != 0)
        {
            bsvan_setCoinPhase(self, 3);
        }
        break;
    case 3:
        if (_batimer_decrement(self, 3) != 0)
        {
            _chbaddiesetup_addCallbackWithArg(&_bsvan_spawnCoin,self->unk184);
            self->bsvan->unk10--;
            if (self->bsvan->unk10 != 0)
            {
                bsvan_setCoinPhase(self, 3);
            }
            else
            {
                bsvan_setCoinPhase(self, 4);
            }
        }
        break;
    case 4:
        if (baanim_isStopped(self) != 0)
        {
            bsvan_setCoinPhase(self, 5);
        }
        break;
    case 5:
        sp20 = yaw_get(self);
        if (yaw_getIdeal(self) == sp20)
        {
            if (bs_isUncontrolled(self) != 0)
            {
                nextState = 0x119;
            }
            else
            {
                nextState = 0x11A;
            }
        }
        break;
    }
    bsvan_updateMovement(self);
    bs_setState(self, nextState);
}

s32 bsvan_state121_getScript(s32 arg0) {
    return D_80801D80_bsvan[arg0];
}
