#include "bs/statue.h"

void bsstatue_initMeter(PlayerState*, f32);
s32 bsstatue_isFrameMarked(PlayerState*);
void bsstatue_exitGoliath(PlayerState*);
void bsstatue_setSpeedFromStick(PlayerState* arg0);
void bsstatue_playFootsteps(PlayerState* arg0);
extern s32 D_808015A0_bsstatue[];
extern s32 D_808015B0_bsstatue[];
extern s32 D_808015C0_bsstatue[];
extern s32 D_808015D0_bsstatue[];
extern s32 D_808015E0_bsstatue[];
extern s32 D_808015F0_bsstatue[];
extern s32 D_80801600_bsstatue[];
extern s32 D_80801610_bsstatue[];


f32 bastick_getZonePosition();
f32 ml_mapNormal_f(f32, f32, f32);


void bsstatue_setMeterActive(PlayerState* self, s32 arg1) {
    s32 temp_v0;

    temp_v0 = meter_isActive(2);
    if (((temp_v0 != 0) && (arg1 == 0)) || ((temp_v0 == 0) && (arg1 != 0))) {
        func_800CE88C(2, arg1);
    }
}

f32 bsstatue_getMeterCount(PlayerState* self) {
    return (f32)meter_getCount(2);
}

s32 bsstatue_isMeterEmpty(PlayerState* arg0)
{
    return meter_isEmpty(0x2);
}

s32 bsstatue_isMeterActive(PlayerState* arg0)
{
    return meter_isActive(0x2);
}

void bsstatue_initMeter(PlayerState* self, f32 arg1) {
    func_800CE8D8(2, arg1, arg1);
    func_800CE88C(2, 1);
}

s32 bsstatue_isFrameMarked(PlayerState* self)
{
    return func_8001211C() == self->unk168.word;
}

void bsstatue_exitGoliath(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_7_GOLIATH) == 0)
    {
        player_setFlag(self, 1, 0);
        player_restoreHitSpheres(self);
        bastick_popZone(self);
        player_resetBodySize(self);
        player_setGroundProbeHeight(self, 0.0f);
        bacamctrl_setZoomScale(self, 1.0f, 1.0f);
        func_80092864(self, 1.0f);
        player_setGoliathCollisionMask(self, 0);
        player_setLightsEnabled(self, 1);
        player_setTintMode(self, -1);
        bs_setStoredMeterCount(bsstatue_getMeterCount(self));
        bsstatue_setMeterActive(self, 0);
    }
}

void bsstatue_enterGoliath(PlayerState* arg0) {
    if (bs_matchesPreviousStateType(arg0, BS_STATETYPE_7_GOLIATH) == 0) {
        baflag_clear(arg0, 0x40);
        player_saveHitSpheres(arg0);
        player_setHitSphereRadius(arg0, 0, 150.0f);
        player_setHitSphereHeightOffset(arg0, 0, 80.0f);
        player_setHitSphereRadius(arg0, 1, 160.0f);
        player_setHitSphereHeightOffset(arg0, 1, -90.0f);
        bacamctrl_setZoomScale(arg0, 1.5f, 1.0f);
        bastick_pushZone(arg0);
        bastick_setZoneMax(arg0, 0, 0.12f);
        bastick_setZoneMax(arg0, 1, 1.0f);
        player_setBodySize(arg0, 200.0f, 110.0f);
        player_setGroundProbeHeight(arg0, 200.0f);
        func_80092864(arg0, 3.5999908f);
        if (bsstatue_isMeterActive(arg0) == 0)
        {
            bsstatue_initMeter(arg0, bs_getStoredMeterCount());
        }
        player_setGoliathCollisionMask(arg0, 1);
        player_setLightsEnabled(arg0, 0);
        player_setTintMode(arg0, 0);
        player_setFlag(arg0, 1, 1);
        arg0->unk168.word = func_8001211C() - 1;
    }
}

void bsstatue_updateLowMeterFlag(PlayerState* arg0) {
    if (bsstatue_getMeterCount(arg0) <= 1.0f) {
        baflag_set(arg0, 0x3F);
    }
}

void bsstatue_initGoliathMeter(PlayerState* arg0) {
    bsstatue_initMeter(arg0, 75.0f);
}

void bsstatue_handleInterrupt(PlayerState* arg0) {

    switch (bs_getInterruptType(arg0))
    {
    case 0x20:
    case 0x21:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x51:
    case 0x52:
        bs_setInterruptResponse(arg0, 1);
        return;
    case 0x82:
        arg0->unk168.word = func_8001211C();
        bs_setInterruptResponse(arg0, 2);
        return;
    default:
        bainterrupt_applyDefaultReaction(arg0);
        return;
    }
}

void bsstatue_exitDrone(PlayerState* arg0)
{
    if (_badrone_isGoingToPosition(arg0) != 0) {
        bsstatue_setMeterActive(arg0, 1);
    }
    _bsdrone_endMode(arg0);
    bsstatue_exitGoliath(arg0);
}

void bsstatue_enterDrone(PlayerState* arg0)
{
    bsstatue_enterGoliath(arg0);
    _bsdrone_initMode(arg0);
    if (_badrone_isGoingToPosition(arg0) != 0)
    {
        bsstatue_setMeterActive(arg0, 0);
    }
}

void bsstatue_updateDrone(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    _bsdrone_updateMode(arg0);
    if (bsstatue_isMeterEmpty(arg0) != 0)
    {
        nextState = 0xFD;
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_stateFE_getScript(s32 arg0) {
    return D_808015A0_bsstatue[arg0];
}

void bsstatue_setJumpPhase(PlayerState* arg0, u32 arg1) {
    AnimCtrl* sp34;
    s32 pad;
    f32 sp2C;

    sp34 = baanim_getAnimCtrlPtr(arg0);
    arg0->unk15C.bytes[0] = (u8)arg1;
    switch (arg1) {
    case 1:
        anctrl_reset(sp34);
        anctrl_setIndex(sp34, 0x1EF);
        anctrl_setDuration(sp34, 1.2f);
        anctrl_setSubrange(sp34, 0.0f, 0.2833f);
        anctrl_setPlaybackType(sp34, 1);
        anctrl_start(sp34);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        if (bastick_distance(arg0) != 0.0f) {
            yaw_setIdeal(arg0, bastick_getAngleRelativeToBanjo(arg0));
            return;
        }
    default:
        return;
    case 2:
        baanim_setEndAndDuration(arg0, 0.4656f, 0.8f);
        baphysics_set_target_yaw(arg0, yaw_getIdeal(arg0));
        bsstatue_setSpeedFromStick(arg0);
        sp2C = yaw_getIdeal(arg0);
        baphysics_set_horizontal_velocity(arg0, sp2C, baphysics_get_target_horizontal_velocity(arg0));
        baphysics_set_vertical_velocity(arg0, 710.0f);
        baphysics_set_gravity(arg0, -2400.0f);
        return;
    case 3:
        baanim_setEndAndDuration(arg0, 0.5456f, 8.0f);
        return;
    case 4:
        player_setHitSphereRadius(arg0, 2, 250.0f);
        player_setHitSphereHeightOffset(arg0, 2, -180.0f);
        player_setHitSphereModelPoint(arg0, 2, 2);
        baflag_set(arg0, 0x2D);
        baanim_setEndAndDuration(arg0, 1.0f, 1.2f);
        return;
    case 5:
        player_resetStepFx(arg0);
        baflag_clear(arg0, 0x2D);
        player_setHitSphereRadius(arg0, 2, 0.0f);
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        return;
    case 0:
        baphysics_reset_gravity(arg0);
        baflag_clear(arg0, 0x2D);
        break;
    }
}

void bsstatue_updateJumpSpeed(PlayerState* arg0) {
    if (baflag_isTrue(arg0, BA_FLAG_F) != 0) {
        baphysics_reset_horizontal_velocity(arg0);
        return;
    }
    bsstatue_setSpeedFromStick(arg0);
}

void bsstatue_exitJump(PlayerState* arg0) {
    bsstatue_exitGoliath(arg0);
    bsstatue_setJumpPhase(arg0, 0U);
    if (bs_getNextState(arg0) == 0xF9) {
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    }
}

void bsstatue_startJump(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    arg0->unk15C.bytes[0] = 0;
    bsstatue_setJumpPhase(arg0, 1U);
}

void bsstatue_updateJump(PlayerState* arg0) {
    BanjoStateId nextState;
    f32 sp20[3];

    nextState = BS_STATE_0_INVALID;
    bsstatue_updateLowMeterFlag(arg0);
    baphysics_get_velocity_vec3f(arg0, sp20);
    if (((bakey_released(arg0, BUTTON_A) != 0) && (sp20[1] > 0.0f)) || (player_canFullJump(arg0) == 0))
    {
        baphysics_reset_gravity(arg0);
    }
    switch (arg0->unk15C.bytes[0])
    {
    case 1:
        if (baanim_isStopped(arg0) != 0)
        {
            bsstatue_setJumpPhase(arg0, 2U);
        }
        break;
    case 2:
        bsstatue_updateJumpSpeed(arg0);
        if (baanim_isStopped(arg0) != 0)
        {
            bsstatue_setJumpPhase(arg0, 3U);
        }
        break;
    case 3:
        bsstatue_updateJumpSpeed(arg0);
        if (player_isAboutToLand(arg0, 0x5A) != 0) {
            bsstatue_setJumpPhase(arg0, 4U);
        }
        break;
    case 4:
        bsstatue_updateJumpSpeed(arg0);
        if (player_isStable(arg0) != 0) {
            bsstatue_setJumpPhase(arg0, 5U);
        }
        break;
    case 5:
        if (baanim_isStopped(arg0) != 0) {
            nextState = 0xF9;
        }
        break;
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_stateFB_getScript(s32 arg0) {
    return D_808015B0_bsstatue[arg0];
}

void bsstatue_exitAttack(PlayerState* arg0) {
    player_setHitSphereHeightOffset(arg0, 2, 0.0f);
    player_setHitSphereModelPoint(arg0, 2, 3);
    player_setHitSphereRadius(arg0, 2, 0.0f);
    baflag_clear(arg0, 0x2B);
    bsstatue_exitGoliath(arg0);
}

void bsstatue_startAttack(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    player_setHitSphereRadius(arg0, 2, 110.0f);
    player_setHitSphereModelPoint(arg0, 2, 3);
    baanim_playForDuration_onceSmooth(arg0, 0x1F0, 1.3f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
}

void bsstatue_updateAttack(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsstatue_updateLowMeterFlag(arg0);
    if (baanim_isAt(arg0, 0.05f) != 0) {
        basfx_playWorldSoundRandom(arg0, 0x4A1, 0.88f, 0.92f, 0x1B58);
    }
    if (baanim_isAt(arg0, 0.4f) != 0) {
        basfx_playWorldSoundRandom(arg0, 0x632, 0.6f, 0.65f, 0x2EE0);
    }
    if (baanim_isAt(arg0, 0.85f) != 0) {
        basfx_playWorldSoundRandom(arg0, 0x4A1, 0.94f, 0.98f, 0x1770);
    }
    if (baanim_isAt(arg0, 0.5f) != 0) {
        baflag_clear(arg0, 0x2B);
    }
    if (baanim_isAt(arg0, 0.3597f) != 0) {
        baflag_set(arg0, 0x2B);
    }
    if (baanim_isStopped(arg0) != 0) {
        nextState = 0xF9;
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_stateFC_getScript(s32 arg0) {
    return D_808015C0_bsstatue[arg0];
}

void bsstatue_setSpeedFromStick(PlayerState* arg0) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(arg0);
    switch (bastick_getZone(arg0))
    {
    case BS_STICK_ZONE_ID_0:
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        return;
    case BS_STICK_ZONE_ID_1:
        baphysics_set_target_horizontal_velocity(arg0, ml_mapNormal_f(sp1C, 100.0f, 650.0f));
        return;
    }
}

void bsstatue_exitRest(PlayerState* arg0) {
    bsstatue_setMeterActive(arg0, 1);
    _bsrest_resetOrientation(arg0);
    bsstatue_exitGoliath(arg0);
}

void bsstatue_startRest(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    _bsrest_startDefault(arg0);
    bsstatue_setMeterActive(arg0, 0);
}

void bsstatue_updateRest(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(arg0) != 0)
    {
        nextState = _bsrest_getNextState(arg0);
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_state70_getScript(s32 arg0) {
    return D_808015D0_bsstatue[arg0];
}

void bsstatue_updateInterrupt(PlayerState* arg0) {
    if (bs_getInterruptType(arg0) == 0x81)
    {
        if (bainterrupt_getValue(arg0) == 0x11E8)
        {
            arg0->unk164.word += 1;
        }
        bs_setInterruptResponse(arg0, 2);
        return;
    }
    bsstatue_handleInterrupt(arg0);
}

void bsstatue_startKnockback(PlayerState* arg0) {
    player_restoreLastLocation(arg0);
    bs_removeReturnLocation();
    baflag_set(arg0, 0x40);
}

void bsstatue_setDialogPhase(PlayerState* arg0, s32 arg1) {
    arg0->unk15C.bytes[0] = arg1;
    switch (arg1)
    {
    case 1:
        baanim_playForDuration_loopSmooth(arg0, 0x1EE, 6.5f);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        baphysics_set_velocity(arg0, NULL);
        arg0->unk164.object = NULL;
        return;
    case 2:
        baanim_playForDuration_onceSmooth(arg0, 0x1F1, 2.0f);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        baphysics_set_velocity(arg0, NULL);
        soundEffect_play(0x17);
        return;
    case 3:
        bsstatue_startKnockback(arg0);
        return;
    }
}

void bsstatue_exitCollision(s32 arg0)
{
    player_enableCollision(arg0);
    bsstatue_exitGoliath(arg0);
}

void bsstatue_startDialog(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    player_disableCollision(arg0);
    if (_badialog_startOnce(arg0, 0x11E8U, 4U, FLAG_051_UNK) != 0) {
        bsstatue_setDialogPhase(arg0, 1U);
        return;
    }
    bsstatue_setDialogPhase(arg0, 2U);
}

void bsstatue_updateDialog(PlayerState* arg0) {

    bsstatue_playFootsteps(arg0);
    switch (arg0->unk15C.bytes[0])
    {
    case 1:
        if (arg0->unk164.object != NULL) {
            bsstatue_setDialogPhase(arg0, 2U);
            return;
        }
        return;
    case 2:
        if (baanim_isAt(arg0, 0.9f) != 0) {
            bsstatue_setDialogPhase(arg0, 3U);
        }
        break;
    }
}

s32 bsstatue_stateFD_getScript(s32 arg0) {
    return D_808015E0_bsstatue[arg0];
}

void bsstatue_stateF8_end(PlayerState* arg0)
{
    bsstatue_exitGoliath(arg0);
}
void bsstatue_startAttackImpact(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    baanim_playForDuration_onceSmooth(arg0, 0x1F1, 2.0f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    baphysics_set_velocity(arg0, NULL);
    soundEffect_play(0x17);
}

void bsstatue_updateImpact(PlayerState* arg0) {
    bsstatue_playFootsteps(arg0);
    if (baanim_isAt(arg0, 0.9f) != 0) {
        bsstatue_startKnockback(arg0);
    }
}

s32 bsstatue_stateF8_getScript(s32 arg0) {
    return D_808015F0_bsstatue[arg0];
}

void bsstatue_stateF9_end(PlayerState* arg0)
{
    bsstatue_exitGoliath(arg0);
}

void bsstatue_startWalk(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x1EE, 6.5f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(arg0, 300.0f, 3.5f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
}

void bsstatue_updateWalkInput(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsstatue_updateLowMeterFlag(arg0);
    if (bainput_should_enter_first_person(arg0) != 0)
    {
        nextState = _badrone_entrypoint_24(arg0);
    }
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_1)
    {
        nextState = 0xFA;
    }
    if (bakey_pressed(arg0, BUTTON_B) != 0)
    {

        if (bsstatue_isFrameMarked(arg0) != 0)
        {
            nextState = 0xF8;
        }
        else
        {
            nextState = 0xFC;
        }
    }
    if (bakey_pressed(arg0, BUTTON_A) != 0)
    {
        nextState = 0xFB;
    }

    if (bsstatue_isMeterEmpty(arg0) != 0)
    {
        nextState = 0xFD;
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_stateF9_getScript(s32 arg0) {
    return D_80801600_bsstatue[arg0];
}

void bsstatue_stateFA_end(PlayerState* arg0)
{
    bsstatue_exitGoliath(arg0);
}

void bsstatue_enterWalk(PlayerState* arg0) {
    bsstatue_enterGoliath(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x1E5, 1.38f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(arg0, 300.0f, 3.5f);
    baanim_setDurationRange(arg0, 0.3f, 4.0f);
    baanim_setSpeedDurationRange(arg0, 100.0f, 650.0f, 2.0f, 0.9f);
    baanim_setDurationScale(arg0, 1.0f);
    arg0->unk160.object = NULL;
}

void bsstatue_updateWalk(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsstatue_updateLowMeterFlag(arg0);
    player_setStepFxTypeAtTime(arg0, 0.4917f, 3);
    player_setStepFxTypeAtTime(arg0, 0.9917f, 4);
    if ((baanim_isAt(arg0, 0.4917f) != 0) || (baanim_isAt(arg0, 0.9917f) != 0)) {
        if ((arg0->unk160.word == NULL) && (rand_f() < 0.55f)) {
            arg0->unk160.word = 1;
            basfx_playWorldSound(arg0, 0x4A1, rand_fBounded(0.88f, 0.96f), 0x1388);
        }
        else {
            arg0->unk160.word = NULL;
        }
    }
    bsstatue_setSpeedFromStick(arg0);
    if ((bastick_getZone(arg0) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(arg0, 3.0f) != 0)) {
        nextState = 0xF9;
    }
    if (bakey_pressed(arg0, BUTTON_B) != 0) {
        if (bsstatue_isFrameMarked(arg0) != 0) {
            nextState = 0xF8;
        }
        else {
            nextState = 0xFC;
        }
    }
    if (bakey_pressed(arg0, BUTTON_A) != 0) {
        nextState = 0xFB;
    }
    if (bsstatue_isMeterEmpty(arg0) != 0) {
        nextState = 0xFD;
    }
    bs_setState(arg0, nextState);
}

s32 bsstatue_stateFA_getScript(s32 arg0) {
    return D_80801610_bsstatue[arg0];
}

void bsstatue_playFootsteps(PlayerState* arg0) {
    if (baanim_isAt(arg0, 0.16f) != 0) {
        basfx_playWorldSound(arg0, 0x632, 0.8f, 0x2EE0);
    }
    if (baanim_isAt(arg0, 0.39f) != 0) {
        basfx_playWorldSound(arg0, 0x632, 0.7f, 0x3E80);
    }
    if (baanim_isAt(arg0, 0.74f) != 0) {
        basfx_playWorldSound(arg0, 0x632, 0.6f, 0x4E20);
    }
}

