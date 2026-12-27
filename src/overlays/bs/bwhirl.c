#include "bs/bwhirl.h"

extern u32 D_80800F50_bsbwhirl;
extern s32 D_80800F5C_bsbwhirl;
extern s32 D_80800F98_bsbwhirl[];
extern s32 D_80800FA8_bsbwhirl[];
extern s32 D_80800FB8_bsbwhirl[];
extern s32 D_80800FC8_bsbwhirl[];
extern s32 D_80800FD8_bsbwhirl[];
extern s32 D_80800FE8_bsbwhirl[];
extern s32 D_80800FF8_bsbwhirl[];

void bsbwhirl_resetLightReference(PlayerState* self) {
    self->unk160.word = 0;
}

void bsbwhirl_updateLight(PlayerState* self) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;

    if (mapModel_getLightingType() > 0) {
        if (self->unk160.word == 0)
        {
            self->unk160.word = light_createNew();
            light_setNearFar(self->unk160.word, 80.0f, 350.0f);
            light_setFlags(self->unk160.word, 0xB);
            light_setColors(self->unk160.word, &D_80800F50_bsbwhirl);
        }
        sp24 = player_getBoundingSphere(self, sp28);
        player_getCoords(self, sp34);
        ml_vec3f_add(&sp34, sp28);
        ml_translateAngleDist(&sp34, player_getModelYaw(self), sp24);
        sp34[1] += sp24;
        light_setPosition(self->unk160.word, &sp34);
    }
}

void bsbwhirl_fadeLight(PlayerState* self)
{
    if (self->unk160.word != 0)
    {
        self->unk160.word = _chlightfader_updateLight(self->unk160.word, 0.25f, 2);
    }
}

void bsbwhirl_setSpeedFromStick(PlayerState* self) 
{
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) 
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 80.0f, 425.0f));
}

void bsbwhirl_exit(PlayerState* self)
{
    switch (bs_getNextState(self))
    {
        case BS_STATE_1B_WONDERWING_IDLE:
        case BS_STATE_1C_WONDERWING_WALK:
        case BS_STATE_1D_WONDERWING_JUMP:
        case BS_STATE_1E_WONDERWING_EXIT:
        case 0xA4:
        case 0xA5:
            break;
        default:
            bastick_resetZones(self);
            func_800A0CF4(self, 0);
            comusic_stopTrack(0xDU);
            bsbwhirl_fadeLight(self);
            break;
    }
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
}

void bsbwhirl_updateMovementEffects(PlayerState* self)
{
    f32 temp;
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    s32 sp38;
    player_getCoords(self, sp3C);
    ml_getHorizontalOffsetByYaw(sp60, yaw_get(self), 48.0f);
    sp60[1] = 0.0f;
    ml_vec3f_add(sp3C, sp60);
    sp38 = graphics_getWeatherEmitter(0xE);
    func_800BABB8(sp38, sp3C, NULL, 1.0f, &D_80800F5C_bsbwhirl);
    baphysics_get_velocity_vec3f(self, sp60);
    ml_getHorizontalOffsetByYaw(sp54, self->unk170, 250.0f);
    ml_getHorizontalOffsetByYaw(sp48, self->unk170 + 45.0f, 250.0f);
    sp54[1] = 0.0f;
    sp48[1] = 0.0f;
    ml_vec3f_add(sp54, sp60);
    ml_vec3f_add(sp48, sp60);
    if (sp48[0] < sp54[0])
    {
        temp = sp48[0];
        sp48[0] = sp54[0];
        sp54[0] = temp;
    }
    if (sp48[2] < sp54[2])
    {
        temp = sp48[2];
        sp48[2] = sp54[2];
        sp54[2] = temp;
    }
    self->unk170 = ml_normalizeAngle_f(self->unk170 + 45.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198*)sp38, sp54[0], 0xFA, sp54[2], sp48[0], 0xFA, sp48[2]);
    particleEmitter_emitN(sp38, 2);
}

s32 bsbwhirl_getNextState(PlayerState* self, s32 arg1) 
{
    s32 var_s1;

    var_s1 = arg1;
    if (bastick_getZone(self) > 0) 
    {
        var_s1 = 0x1C;
    }
    if (bakey_released(self, BUTTON_Z) != 0) 
    {
        var_s1 = 0x1E;
    }
    if ((bakey_pressed(self, BUTTON_A) != 0) && (player_isStable(self) != 0))
    {
        var_s1 = 0x1D;
    }
    if (player_inWater(self) != 0) 
    {
        var_s1 = 0x2D;
    }
    return var_s1;
}

void bsbwhirl_useFeather(PlayerState* self, BanjoStateId* arg1)
{
    self->unk16C += time_getDelta();
    if (self->unk16C > 2.0f) 
    {
        self->unk16C = 0.0f;
        _suinv_consumeItem(arg1, 0x1E, -1, 0x47, 1);
        if (*arg1 != 0x1E) 
        {
            basfx_playWithVolume(self, 0x3E9, 0.8f, 0x6D60);
            _chusefeather_queueSpawn(self->unk184, 1);
        }
    }
}

void bsbwhirl_enter(PlayerState* self)
{
    baanim_playForDuration_once(self, 0x22, 0.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bastick_setZoneMax(self, 0, 0.03f);
    bastick_setZoneMax(self, 1, 1.0f);
    func_800A0CF4(self, 1);
    self->unk170 = 0.0f;
    self->unk16C = 0.0f;
    soundEffect_play(0xD);
    bsbwhirl_resetLightReference(self);
    func_8009D874(self);
    bainput_enable(self, BA_INPUT_1_ROTATE_CAMERA_RIGHT, 0);
}

void bsbwhirl_updateEntry(PlayerState* self)
{
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    bainput_enable(self, BA_INPUT_1_ROTATE_CAMERA_RIGHT, 1);
    if (anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0)
    {
        sp1C = BS_STATE_1B_WONDERWING_IDLE;
    }
    bsbwhirl_updateLight(self);
    bs_setState(self, sp1C);
}

void bsbwhirl_exitAndEnableCamera(PlayerState* self)
{
    bainput_enable(self, BA_INPUT_1_ROTATE_CAMERA_RIGHT, 1);
    bsbwhirl_exit(self);
}

s32 bsbwhirl_wonderwingStart_getScript(s32 arg0)
{
    return D_80800F98_bsbwhirl[arg0];
}

void bsbwhirl_enterIdle(PlayerState* self) {
    baanim_playForDuration_loopSmooth(self, 0x23, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbwhirl_updateIdle(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsbwhirl_updateMovementEffects(self);
    nextState = bsbwhirl_getNextState(self, nextState);
    bsbwhirl_useFeather(self, &nextState);
    bsbwhirl_updateLight(self);
    if (bs_slideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    if (player_inWater(self) != 0) {
        nextState = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, nextState);
}

void bsbwhirl_wonderwingIdle_end(PlayerState* self)
{
    bsbwhirl_exit(self);
}

s32 bsbwhirl_wonderwingIdle_getScript(s32 arg0) {
    return D_80800FA8_bsbwhirl[arg0];
}

void bsbwhirl_enterWalk(PlayerState* self) {
    baanim_playForDuration_loopSmooth(self, 0x11, 0.53f);
    baanim_setSpeedDurationRange(self, 80.0f, 425.0f, 0.56f, 0.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
}

void bsbwhirl_updateWalk(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    bsbwhirl_updateMovementEffects(self);
    player_playStepAtAnimTime(self, 0.47f, 4);
    player_playStepAtAnimTime(self, 0.97f, 3);
    bsbwhirl_setSpeedFromStick(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 1.0f) != 0)) {
        nextState = BS_STATE_1B_WONDERWING_IDLE;
    }
    if (bakey_released(self, BUTTON_Z) != 0) {
        nextState = BS_STATE_1E_WONDERWING_EXIT;
    }
    if ((bakey_pressed(self, BUTTON_A) != 0) && (player_isStable(self) != 0)) {
        nextState = BS_STATE_1D_WONDERWING_JUMP;
    }
    if (player_inWater(self) != 0) {
        nextState = BS_STATE_4C_LANDING_IN_WATER;
    }
    bsbwhirl_useFeather(self, &nextState);
    bsbwhirl_updateLight(self);
    if (bs_slideTimerActive(self)) {
        nextState = _badrone_entrypoint_25(self);
    }
    bs_setState(self, nextState);
}

void bsbwhirl_wonderwingWalk_end(PlayerState* self)
{
    bsbwhirl_exit(self);
}

s32 bsbwhirl_wonderwingWalk_getScript(s32 arg0) {
    return D_80800FB8_bsbwhirl[arg0];
}

void bsbwhirl_enterJump(PlayerState* self) {
    s32 pad[2];
    f32 sp2C;
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setIndex(temp_v0, 0x1B);
    anctrl_setDuration(temp_v0, 0.8f);
    anctrl_setTransitionDuration(temp_v0, 0.134f);
    anctrl_setStart(temp_v0, 0.14f);
    anctrl_setSubrange(temp_v0, 0.0f, 0.4495f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsbwhirl_setSpeedFromStick(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 693.5f);
    baphysics_set_gravity(self, -1200.0f);
    basfx_playNextSound(self, 0.91f, 1.09f);
    self->unk15C.word = 0;
}

void bsbwhirl_updateJump(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 BanjoStateId[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsbwhirl_updateMovementEffects(self);
    bsbwhirl_setSpeedFromStick(self);
    baphysics_get_velocity_vec3f(self, BanjoStateId);
    if ((bakey_released(self, BUTTON_A) != 0) && (BanjoStateId[1] > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word)
    {
    case 0:
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            anctrl_setSubrange(sp30, 0.0f, 1.0f);
            anctrl_setDuration(sp30, 0.8f);
            anctrl_setPlaybackType(sp30, 1);
            self->unk15C.word = 1;
        }
        break;
    case 1:
        if (player_inWater(self) != 0)
        {
            nextState = BS_STATE_2D_SWIM_IDLE;
        }
        if (player_isStable(self) != 0)
        {
            self->unk15C.word = 2;
            player_updateStepEffects(self);
        }
        break;
    case 2:
        if (anctrl_isStopped(sp30) != 0)
        {
            nextState = BS_STATE_1B_WONDERWING_IDLE;
        }
        nextState = bsbwhirl_getNextState(self, nextState);
        break;
    }
    bsbwhirl_useFeather(self, &nextState);
    bsbwhirl_updateLight(self);
    if (player_canGripGrab(self) != 0)
    {
        nextState = BS_STATE_A8_GRIP_GRAB_START;
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_4C_LANDING_IN_WATER;
    }
    bs_setState(self, nextState);
}

void bsbwhirl_exitJump(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbwhirl_exit(self);
}

s32 bsbwhirl_wonderwingJump_getScript(s32 arg0) {
    return D_80800FC8_bsbwhirl[arg0];
}

void bsbwhirl_startExit(PlayerState* self) {
    AnimCtrl* temp_v0;

    temp_v0 = baanim_getAnimCtrlPtr(self);
    anctrl_reset(temp_v0);
    anctrl_setSmoothTransition(temp_v0, 0);
    anctrl_setDirection(temp_v0, 0);
    anctrl_setIndex(temp_v0, 0x22);
    anctrl_setDuration(temp_v0, 0.5f);
    anctrl_setPlaybackType(temp_v0, 1);
    anctrl_start(temp_v0);
    baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
    yaw_setStickMode(self, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    comusic_fadeTrack(0xDU, 0U, 0xFA0U);
}

void bsbwhirl_updateExit(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (anctrl_isStopped(baanim_getAnimCtrlPtr(self)) != 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bsbwhirl_updateLight(self);
    bs_setState(self, nextState);
}

void bsbwhirl_wonderwingExit_end(PlayerState* self)
{
    bsbwhirl_exit(self);
}

s32 bsbwhirl_wonderwingExit_getScript(s32 arg0) {
    return D_80800FD8_bsbwhirl[arg0];
}

void bsbwhirl_startDrone(PlayerState* self)
{
    _bsdrone_initMode(self);
}

void bsbwhirl_updateDrone(PlayerState* self)
{
    bsbwhirl_updateMovementEffects(self);
    bsbwhirl_updateLight(self);
    _bsdrone_updateMode(self);
}

void bsbwhirl_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbwhirl_exit(self);
}

s32 bsbwhirl_stateA4_getScript(s32 arg0) {
    return D_80800FE8_bsbwhirl[arg0];
}

void bsbwhirl_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbwhirl_exit(self);
}

void bsbwhirl_startRest(PlayerState* self)
{
    _bsrest_startDefault(self);
}

void bsbwhirl_updateRest(PlayerState* self) {
    BanjoStateId BanjoStateId;

    BanjoStateId = 0;
    bsbwhirl_updateMovementEffects(self);
    bsbwhirl_updateLight(self);
    if (_bsrest_isReleasedDefault(self) != 0) {
        BanjoStateId = _bsrest_getNextState(self);
    }
    bs_setState(self, BanjoStateId);
}

s32 bsbwhirl_entrypoint_27(s32 arg0) {
    return D_80800FF8_bsbwhirl[arg0];
}

void bsbwhirl_handleInterrupt(PlayerState* self, s32(*arg1)(PlayerState*))
{
    s16 temp_v0;

    switch (bs_getInterruptType(self))
    {
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x4E:
    case 0x51:
    case 0x52:
        bs_setInterruptResponse(self, 1);
        return;
    }
    arg1(self);
}

void bsbwhirl_applyDefaultInterrupt(PlayerState* self)
{
    bsbwhirl_handleInterrupt(self, bainterrupt_applyDefaultReaction);
}