#include "bs/trexlarge.h"

void bstrexlarge_exit(PlayerState*);
void bstrexlarge_enter(PlayerState*);
void bstrexlarge_entrypoint_3(PlayerState*);

extern s32 D_80801990_bstrexlarge[];
extern s32 D_808019A0_bstrexlarge[];
extern s32 D_808019B0_bstrexlarge[];
extern s32 D_808019C0_bstrexlarge[];
extern s32 D_808019D0_bstrexlarge[];
extern s32 D_808019E0_bstrexlarge[];
extern s32 D_808019F0_bstrexlarge[];
extern s32 D_80801A00_bstrexlarge[];
extern s32 D_80801A10_bstrexlarge[];
extern s32 D_80801A20_bstrexlarge[];
extern s32 D_80801A30_bstrexlarge[];
extern s32 D_80801A40_bstrexlarge[];

void bstrexlarge_startFallDelay(PlayerState* self) {
    self->unk168.word = 5;
}

void bstrexlarge_updateFallDelay(PlayerState* self)
{
    if (self->unk168.word > 0)
    {
        self->unk168.word--;
    }
}

s32 bstrexlarge_isFallDelayFinished(PlayerState* self)
{
    return self->unk168.word == 0;
}

s32 bstrexlarge_hasRepeatedWallHit(PlayerState* self)
{
    return self->unk164.word >= 4;
}

void bstrexlarge_updateWallHits(PlayerState* self)
{
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    f32 sp30[3];
    s32 sp2C;
    s32 pad[2];
    player_getCoords(self, sp3C);
    player_getMovementDelta(self, sp30);
    sp4C = player_getHeightAboveFloor(self);
    sp2C = player_isTouchingFloor(self) == 0;
    sp48 = baphysics_get_vertical_velocity(self);
    if ((player_touchingWall(self) != 0) && (sp2C != 0) && (sp4C < 70.0f) && (sp30[1] < 5.0f) && (sp48 < -100.0f))
    {
        self->unk164.word = (s32)ml_min_f((f32)(self->unk164.word + 1), 100.0f);
        return;
    }
    self->unk164.word = 0;
}

int bstrexlarge_isAttackPressed(PlayerState* self)
{
    return bakey_pressed(self,BUTTON_B);
}

int bstrexlarge_isJumpPressed(PlayerState* self)
{
    return bakey_pressed(self,BUTTON_A);
}

void bstrexlarge_handleInterrupt(PlayerState* self, s32(*arg1)(PlayerState*))
{
    switch (bs_getInterruptType(self))
    {
    case 0x20:
    case 0x21:
    case 0x2E:
    case 0x4E:
    case 0x51:
    case 0x52:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x91:
        bs_setInterruptResponse(self, 1);
        return;
    case 0x7E:
        self->unk15C.bytes[1] = 2;
        return;
    case 0x4F:
    case 0x50:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:

        break;
    }
    arg1(self);
}

void bstrexlarge_applyDefaultInterrupt(PlayerState* self) {
    bstrexlarge_handleInterrupt(self, bainterrupt_applyDefaultReaction);
}

void bstrexlarge_handleDroneInterrupt(PlayerState* self) {
    bstrexlarge_handleInterrupt(self, _bsdrone_updateOptional);
}

void bstrexlarge_updateInterrupt(PlayerState* self) {
    s16 temp_v0;

    temp_v0 = bs_getInterruptType(self);
    if ((temp_v0 != 0x1C) && (temp_v0 != 0x1D) && (temp_v0 != 0x1E) && (temp_v0 != 0x25)) {
        bstrexlarge_applyDefaultInterrupt(self);
    }
}

BanjoStateId bstrexlarge_getNextState(PlayerState* self, BanjoStateId arg1, s32 arg2) {
    BanjoStateId sp1C;
    s32 sp18;

    if (arg2 != 0)
    {
        sp18 = bstrexlarge_isFallDelayFinished(self);
    }
    else
    {
        sp18 = 1;
    }
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        sp1C = 0x151;
        break;
    case BS_STICK_ZONE_ID_1:
        sp1C = 0x152;
        break;
    case BS_STICK_ZONE_ID_2:
        sp1C = 0x150;
        break;
    }
    if (bs_getCurrentState(self) != sp1C)
    {
        arg1 = sp1C;
    }
    if (bstrexlarge_isAttackPressed(self) != 0)
    {
        arg1 = 0x14F;
    }
    if ((sp18 != 0) && (player_shouldFall(self) != 0))
    {
        arg1 = 0x14A;
    }
    if (bstrexlarge_isJumpPressed(self) != 0)
    {
        arg1 = 0x14B;
    }
    return arg1;
}

BanjoStateId bstrexlarge_getMovementInputState(PlayerState* self, BanjoStateId arg1, s32 arg2)
{
    s32 sp1C;
    if (arg2 != 0)
    {
        sp1C = bstrexlarge_isFallDelayFinished(self);
    }
    else
    {
        sp1C = 1;
    }
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        break;
    case BS_STICK_ZONE_ID_1:
        arg1 = 0x152;
        break;
    case BS_STICK_ZONE_ID_2:
        arg1 = 0x150;
        break;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bstrexlarge_isAttackPressed(self) != 0) {
        arg1 = 0x14F;
    }
    if (sp1C != 0) {
        if (player_shouldFall(self) != 0) {
            arg1 = 0x14A;
        }
    }
    if (bstrexlarge_isJumpPressed(self) != 0) {
        arg1 = 0x14B;
    }
    return arg1;
}

void bstrexlarge_updateSpeed(PlayerState* self) {
    f32 sp24;

    sp24 = bastick_getZonePosition(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    case BS_STICK_ZONE_ID_1:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 100.0f, 400.0f));
        return;
    case BS_STICK_ZONE_ID_2:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 400.0f, 1000.0f));
        return;
    }
}

void bstrexlarge_state147_end(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_startMove(PlayerState* self) {
    bstrexlarge_enter(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    bstrexlarge_startFallDelay(self);
}

void bstrexlarge_updateMove(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bstrexlarge_updateFallDelay(self);
    bstrexlarge_entrypoint_3(self);
    if (baanim_isStopped(self) != 0) {
        sp24 = 0x151;
    }
    bs_setState(self, bstrexlarge_getMovementInputState(self, sp24, 1));
}

s32 bstrexlarge_state147_getScript(s32 arg0) {
    return D_80801990_bstrexlarge[arg0];
}

void bstrexlarge_exit(PlayerState* self) {
    if (bs_matchesNextStateType(self, BS_STATETYPE_11_LARGETREX) == 0) {
        bastick_popZone(self);
        bacamctrl_setZoomScale(self, 1.0f, 1.0f);
        func_80092864(self, 1.0f);
        player_restoreHitSpheres(self);
        player_resetBodySize(self);
        player_setGroundProbeHeight(self, 0.0f);
        baphysics_reset_gravity(self);
        player_setGoliathCollisionMask(self, 0);
        player_setFlag(self, 1, 0);
    }
}

void bstrexlarge_enter(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_11_LARGETREX) == 0)
    {
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 0.6f);
        bastick_setZoneMax(self, 2, 1.0f);
        bacamctrl_setZoomScale(self, 1.75f, 0.75f);
        func_80092864(self, 6.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 180.0f);
        player_setHitSphereHeightOffset(self, 0, 0.0f);
        player_setHitSphereRadius(self, 1, 240.0f);
        player_setHitSphereHeightOffset(self, 1, 0.0f);
        player_setBodySize(self, 400.0f, 270.0f);
        player_setGroundProbeHeight(self, 400.0f);
        baphysics_set_gravity(self, -3000.0f);
        player_setGoliathCollisionMask(self, 1);
        player_setFlag(self, 1, 1);
        self->unk15C.bytes[1] = 0;
        self->unk15C.bytes[2] = 0;
        self->unk164.word = 0;
    }
}

void bstrexlarge_entrypoint_3(PlayerState* self) {
    u8 temp_v0;

    temp_v0 = self->unk15C.bytes[1];
    if (temp_v0 != 0) {
        self->unk15C.bytes[1] = temp_v0 - 1;
    }
}

void bstrexlarge_exitState(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_enterState(PlayerState* self)
{
    bstrexlarge_enter(self);
}

void bstrexlarge_state148_update(PlayerState* self)
{
    bstrexlarge_entrypoint_3(self);
}

s32 bstrexlarge_state148_getScript(s32 arg0) {
    return D_808019A0_bstrexlarge[arg0];
}
void bstrexlarge_exitDrone(PlayerState* self)
{
    bstrexlarge_exit(self);
    _bsdrone_endMode(self);
}
void bstrexlarge_enterDrone(PlayerState* self)
{
    bstrexlarge_enter(self);
    _bsdrone_initMode(self);
}
void bstrexlarge_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bstrexlarge_entrypoint_3(self);
}
s32 bstrexlarge_state149_getScript(s32 arg0) {
    return D_808019B0_bstrexlarge[arg0];
}

void bstrexlarge_setJumpPhase(PlayerState* self, s32 arg1) {
    AnimCtrl* temp_s0;

    temp_s0 = baanim_getAnimCtrlPtr(self);
    switch (arg1) {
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
        baanim_setEndAndDuration(self, 1, 0.8f);
        break;
    }
    self->unk15C.bytes[0] = (u8)arg1;
}


void bstrexlarge_exitJump(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_startJump(PlayerState* self) {
    bstrexlarge_enter(self);
    self->unk15C.bytes[0] = 0;
    bstrexlarge_setJumpPhase(self, 1);
}

void bstrexlarge_updateJump(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexlarge_entrypoint_3(self);
    bstrexlarge_updateSpeed(self);
    switch (self->unk15C.bytes[0])
    {
    case 1:
        if (player_isAboutToLand(self, 0x82) != 0) {
            bstrexlarge_setJumpPhase(self, 2);
        }
        break;
    case 2:
        bstrexlarge_updateWallHits(self);
        if ((player_isStable(self) != 0) || (bstrexlarge_hasRepeatedWallHit(self) != 0))
        {
            player_resetStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            nextState = 0x147;
        }
        break;
    }
    bs_setState(self, nextState);
}

s32 bstrexlarge_state14A_getScript(s32 arg0) {
    return D_808019C0_bstrexlarge[arg0];
}

s32 bstrexlarge_isNearTarget(PlayerState* self, f32* arg1)
{
    f32 temp_f0;
    f32 sp18[3];

    player_getCoords(self, sp18);
    temp_f0 = ml_get_dist_sq_horiz_vec3f(sp18, arg1);
    if (temp_f0 < 160000.0f)
    {
        return 1;
    }
    if (temp_f0 > 2250000.0f)
    {
        return 0;
    }
    if (player_isFacingPosition(self, arg1, 90.0f) == 0)
    {
        return 0;
    }
    return 1;
}

void func_80800BC4_bstrexlarge(PlayerState* self, s32 arg1)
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
        if (bastick_distance(self) != 0.0f)
        {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        sp28 = yaw_getIdeal(self);
        baphysics_set_horizontal_velocity(self, sp28, baphysics_get_target_horizontal_velocity(self));
        baphysics_set_vertical_velocity(self, 900.0f);
        baphysics_set_gravity(self, -1350.0f);
        if (rand_f() > 0.5f)
        {
            basfx_playWorldSoundRandom(self, 0x4D8, 0.5, 0.55f, 0x61A8);
            return;
        }
        basfx_playWorldSoundRandom(self, 0x4D9, 0.5, 0.55f, 0x61A8);
        return;
    case 2:
        baanim_setEndAndDuration(self, 1, 0.8f);
        return;
    case 0:
        baphysics_set_gravity(self, -3000.0f);
        return;
    }
}

void bstrexlarge_endJump(PlayerState* self)
{
    func_80800BC4_bstrexlarge(self,0);
    bstrexlarge_exit(self);
}

void bstrexlarge_state14B_init(PlayerState* self)
{
    bstrexlarge_enter(self);
    self->unk15C.bytes[0] = 0;
    func_80800BC4_bstrexlarge(self, 1);
}

void bstrexlarge_state14B_update(PlayerState* self)
{
    BanjoStateId nextState;
    f32 sp28[3];

    nextState = BS_STATE_0_INVALID;
    bstrexlarge_entrypoint_3(self);
    baphysics_get_velocity_vec3f(self, sp28);
    if ((bakey_released(self, BUTTON_A) != 0) && (sp28[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.bytes[0])
    {
    case 1:
        bstrexlarge_updateSpeed(self);
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            func_80800BC4_bstrexlarge(self, 2);
        }
        break;
    case 2:
        bstrexlarge_updateSpeed(self);
        bstrexlarge_updateWallHits(self);
        if ((player_isStable(self) != 0) || (bstrexlarge_hasRepeatedWallHit(self) != 0))
        {
            player_resetStepFx(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            nextState = 0x147;
        }
        break;
    }
    bs_setState(self, nextState);
}

s32 bstrexlarge_state14B_getScript(s32 arg0) {
    return D_808019D0_bstrexlarge[arg0];
}

void bstrexlarge_endImpactWalk(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_enterFall(PlayerState* self)
{
    bstrexlarge_enter(self);
}

void bstrexlarge_state14C_update(PlayerState* self)
{
    bstrexlarge_entrypoint_3(self);
}

s32 bstrexlarge_state14C_getScript(s32 arg0) {
    return D_808019E0_bstrexlarge[arg0];
}

void bstrexlarge_endBounce(PlayerState* self)
{
    _babounce_restorePhysics(self);
    bstrexlarge_exit(self);
}
void bstrexlarge_startBounce(PlayerState* self) {
    bstrexlarge_enter(self);
    _babounce_start(self, 2);
    _babounce_startAnimation(self, 0x147, 0.69f);
}

void bstrexlarge_updateBounce(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bstrexlarge_entrypoint_3(self);
    if (_babounce_updateAnimation(self) != 0) {
        nextState = 0x151;
    }
    bs_setState(self, nextState);
}

s32 bstrexlarge_state14D_getScript(s32 arg0) {
    return D_808019F0_bstrexlarge[arg0];
}

void bstrexlarge_endRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bstrexlarge_exit(self);
}
void bstrexlarge_startRest(PlayerState* self)
{
    bstrexlarge_enter(self);
    _bsrest_startDefault(self);
}
void bstrexlarge_updateRest(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0) {
        nextState = _bsrest_getNextState(self);
    }
    bstrexlarge_entrypoint_3(self);
    bs_setState(self, nextState);
}

s32 bstrexlarge_state14E_getScript(s32 arg0) {
    return D_80801A00_bstrexlarge[arg0];
}

void bstrexlarge_startImpact(PlayerState* self) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    self->unk160.word = func_800E1610(0, 30.0f, 1.0f, sp24);
    basfx_playWithVolume(self, 0x56C, 1.0f, 0x7FFF);
    player_setHitSphereModelPoint(self, 2, 1);
    player_setHitSphereRadius(self, 2, 600.0f);
    _bamotor_play(self, 1.0f, 1.0f, 5.0f);
}

void bstrexlarge_endImpact(PlayerState* self) {
    s32 temp_a2;

    temp_a2 = self->unk160.word;
    if (temp_a2 != -1) {
        camShake_setDecay(temp_a2, 0.86f);
    }
    player_setHitSphereRadius(self, 2, 0.0f);
    _bamotor_playForced(self, 1.0f, 0.1f, 0.5f);
}

void bstrexlarge_resetImpactWalk(PlayerState* self) {
    bstrexlarge_endImpact(self);
    self->unk15C.bytes[2] = 0;
}

void func_80801230_bstrexlarge(PlayerState* self) {
    self->unk160.word = -1;
    self->unk15C.bytes[2] = self->unk15C.bytes[1];
}

void bstrexlarge_startImpactWalk(PlayerState* self)
{
    bstrexlarge_exit(self);
    bstrexlarge_resetImpactWalk(self);
}
void bstrexlarge_state14F_init(PlayerState* self) {
    bstrexlarge_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x1D0, 3.1f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 8, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 55.0f, 0.8f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_80801230_bstrexlarge(self);
}

void bstrexlarge_updateRun(PlayerState* self)
{
    AnimCtrl* temp_v0;
    BanjoStateId nextState;
    f32 sp3C;
    Unkfunc_800E0960_1* sp38;
    f32 sp34;
    f32 sp28[3];
    temp_v0 = baanim_getAnimCtrlPtr(self);
    nextState = BS_STATE_0_INVALID;
    sp3C = anctrl_getAnimTimer(temp_v0);
    bstrexlarge_entrypoint_3(self);
    if (self->unk15C.bytes[2] != 0)
    {
        sp38 = player_getBoneOverrides(self);
        boneList_setBlend(sp38, 1.0f);
        sp34 = ml_map_f(sp3C, 0.75f, 1.0f, -25.0f, 0.0f);
        boneList_addRotation(sp38, 1U, 1.0f, sp34, 0.0f, 0.0f);
        boneList_addRotation(sp38, 0x12U, 1.0f, sp34, 0.0f, 0.0f);
    }
    if ((func_800DB9B0() != 0) && (yaw_getStickMode(self) == 8))
    {
        yaw_setStickMode(self, 2);
    }
    if ((sp3C >= 0.3f) && (sp3C <= 0.7f))
    {
        player_getCoords(self, sp28);
        event_sendToNearbyCubes(sp28, 0x1B, self->unk184);
    }
    if (baanim_isAt(self, 0.13f) != 0)
    {
        bstrexlarge_startImpact(self);
    }
    if (baanim_isAt(self, 0.9f) != 0)
    {
        bstrexlarge_endImpact(self);
    }
    if (baanim_isStopped(self) != 0)
    {
        nextState = 0x151;
    }
    bs_setState(self, nextState);
}

s32 bstrexlarge_state14F_getScript(s32 arg0) {
    return D_80801A10_bstrexlarge[arg0];
}

void bstrexlarge_endRun(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_startRun(PlayerState* self) {
    bstrexlarge_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x1CF, 0.7f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baanim_setDurationRange(self, 0.1f, 10.0f);
    baanim_setSpeedDurationRange(self, 400.0f, 1000.0f, 1.0f, 0.6f);
    baanim_setDurationScale(self, 1.0f);
    bstrexlarge_startFallDelay(self);
}

void bstrexlarge_state150_update(PlayerState* self) {
    bstrexlarge_updateFallDelay(self);
    bstrexlarge_entrypoint_3(self);
    bstrexlarge_updateSpeed(self);
    player_setStepFxTypeAtTime(self, 0.5702f, 3);
    player_setStepFxTypeAtTime(self, 0.0702f, 4);
    bs_setState(self, bstrexlarge_getNextState(self, BS_STATE_0_INVALID, 1));
}

s32 bstrexlarge_state150_getScript(s32 arg0) {
    return D_80801A20_bstrexlarge[arg0];
}

void bstrexlarge_endBlink(PlayerState* self)
{
    bablink_stop(self);
    baeyes_open(self);
    bstrexlarge_exit(self);
}

void bstrexlarge_startBlink(PlayerState* self) {
    bstrexlarge_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x1D2, 8.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 2, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
    bstrexlarge_startFallDelay(self);
}

void bstrexlarge_updateBlink(PlayerState* self) {
    bstrexlarge_updateFallDelay(self);
    bstrexlarge_entrypoint_3(self);
    if (baanim_isAt(self, 0.095f) != 0) {
        basfx_playWithVolume(self, 0x570, 0.9f, 0x4650);
    }
    if (baanim_isAt(self, 0.545f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x56F, 0.9f, 1.1f, 0x4E20, 0x55F0);
    }
    if (baanim_isAt(self, 0.82f) != 0) {
        basfx_playWithVolume(self, 0x570, 0.9f, 0x4E20);
    }
    if (baanim_isAt(self, 0.92f) != 0) {
        basfx_playWithVolume(self, 0x570, 1.0f, 0x32C8);
    }
    bstrexlarge_updateSpeed(self);
    bs_setState(self, bstrexlarge_getMovementInputState(self, BS_STATE_0_INVALID, 1));
}

s32 bstrexlarge_state151_getScript(s32 arg0) {
    return D_80801A30_bstrexlarge[arg0];
}

void bstrexlarge_exitMove(PlayerState* self)
{
    bstrexlarge_exit(self);
}
void bstrexlarge_startWalk(PlayerState* self) {
    bstrexlarge_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x1CE, 1.2f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baanim_setDurationRange(self, 0.1f, 10.0f);
    baanim_setSpeedDurationRange(self, 100.0f, 400.0f, 1.5f, 1.0f);
    baanim_setDurationScale(self, 1.0f);
    bstrexlarge_startFallDelay(self);
}

void bstrexlarge_updateWalk(PlayerState* self) {
    bstrexlarge_updateFallDelay(self);
    bstrexlarge_entrypoint_3(self);
    bstrexlarge_updateSpeed(self);
    player_setStepFxTypeAtTime(self, 0.8977f, 3);
    player_setStepFxTypeAtTime(self, 0.3977f, 4);
    bs_setState(self, bstrexlarge_getNextState(self, BS_STATE_0_INVALID, 1));
}

s32 bstrexlarge_state152_getScript(s32 arg0) {
    return D_80801A40_bstrexlarge[arg0];
}
