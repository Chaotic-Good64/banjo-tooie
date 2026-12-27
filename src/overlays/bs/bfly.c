#include "bs/bfly.h"

extern s32 D_80801D20_bsbfly;
extern s32 D_80801D48_bsbfly[];
extern s32 D_80801D58_bsbfly[];
extern s32 D_80801D68_bsbfly[];
extern s32 D_80801D78_bsbfly[];
extern s32 D_80801D88_bsbfly[];
extern s32 D_80801D98_bsbfly[];
extern s32 D_80801DA8_bsbfly[];
extern s32 D_80801DB8_bsbfly[];
extern s32 D_80801DC8_bsbfly[];
extern s32 D_80801DD8_bsbfly[];

/* .code */
void bsbfly_spawnFeathers(PlayerState* self)
{
    f32 sp24[3];

    player_getCoords(self, sp24);
    sp24[0] += rand_fBounded(-30.0f, 30.0f);
    sp24[1] += 50.0f + rand_fBounded(0, 30.0f);
    sp24[2] += rand_fBounded(-30.0f, 30.0f);
    particleEmitter_spawnFromCommands(&sp24, 0, 1.0f, 1, &D_80801D20_bsbfly);
}

void bsbfly_setFlightControls(PlayerState* self)
{
    player_setModelOffsetY(self, 60.0f); // baModel_setYDisplacement
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 500.0f, 2.0f);
    baroll_setAngularVelocity(self, 500.0f, 2.0f);
    _bafly_updateTurnSpeed(self);
    player_setBodySize(self, 65.0f, 50.0f);
    player_setCollisionMode(self, 4);
}

void bsbfly_enter(PlayerState* self)
{
    if (!bs_matchesPreviousStateType(self, BS_STATETYPE_9_FLYING))
    {
        _bastatemem_alloc(self, 0x20);
        _bafly_init(self);
        bsbfly_setFlightControls(self);
        _baboost_reset(self);
        _baboost_setEnabled(self, 1);
    }
}

void bsbfly_exit(PlayerState* self)
{
    if (!bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING))
    {
        _bafly_freeSound(self);
        _bastatemem_free(self);
        baphysics_reset_gravity(self);
        baphysics_reset_terminal_velocity(self);
        func_800A0CF4(self, 0);
        player_setModelOffsetY(self, 0.0f);
        player_resetPitchAndRoll(self);
        yaw_setUpdateType(self, YAW_TYPE_1_DEFAULT);
        bacamctrl_clearOverrideState(self);
        player_resetBodySize(self);
        player_setCollisionMode(self, 1);
        _baboost_setEnabled(self, 0);
        baflag_clear(self, 0x2F);
        baflag_clear(self, 0x30);
    }
}

void bsbfly_enterLaunch(PlayerState* self)
{
    baanim_playForDuration_once(self, 0x45, 1.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f)
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    baphysics_set_velocity(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    baphysics_set_gravity(self, -1200.0f);
    func_800A0CF4(self, 1);
    func_8009D874(self);
    self->unk160.word = 0;
    self->unk15C.word = 0;
}

void bsbfly_updateLaunch(PlayerState* self) 
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;

    next_state = 0;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (self->unk160.word == 0) 
    {
        if (anctrl_isAt(anim_ctrl, 0.2416f) != 0) 
        {
            anctrl_setDuration(anim_ctrl, 2.4f);
            baphysics_set_vertical_velocity(self, 1600.0f);
            basfx_play(self, 0x406, 0.7f); // sfx
            self->unk160.word = 1;
        }
    } 
    else 
    {
        bsbfly_spawnFeathers(self);
        if (baphysics_get_vertical_velocity(self) < 0.0f) 
        {
            next_state = BS_STATE_24_FLYING;
        }
    }
    bs_setState(self, next_state);
}

void bsbfly_exitLaunch(PlayerState* self)
{
    ability_markFirstUse(0x44);
    func_800A0CF4(self, 0);
    bacamctrl_clearOverrideState(self);
}

s32 bsbfly_flightLaunch_getScript(s32 arg0)
{
    return D_80801D48_bsbfly[arg0];
}

void func_8080042C_bsbfly(PlayerState* self)
{
    bs_getInterruptType(self);
    bsbfly_handleInterrupt(self);
}

void bsbfly_exitAiming(PlayerState* self)
{
    BanjoStateId next_state;

    baflag_clear(self, 0x2F);
    baflag_clear(self, 0x30);
    next_state = bs_getNextState(self);
    if (((next_state == 0x18) || (next_state == 0x2A) || (next_state == 0x91))
        && (_bafpctrl_getState(self) == 3))
    {
        baflag_set(self, 0x2F);
        if (_bafpctrl_isEggAiming(self) != 0) {
            baflag_set(self, 0x30);
        }
    }
    _bafpctrl_resetEggAimState(self);
    _bafly_setSoundPitchOffset(self, 0.0f);
    _bafly_setSoundMode(self, 0);
    bsbfly_exit(self);
}

void bsbfly_enterFly(PlayerState* self)
{

    baanim_playForDuration_loopSmooth(self, 0x38, 0.62f);
    player_setUpdateTypes(self, 1, 1, 3, 3);
    if (baflag_isTrue(self, 9)) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, 600.0f);
    }
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_800A0CF4(self, 1);
    baphysics_set_gravity(self, -300.0f);
    baphysics_set_terminal_velocity(self, -99.9f);
    bacamctrl_setOverrideState(self, 3);
    bsbfly_enter(self);
    self->kazfly->unk0 = 1.0f;
    self->unk160.word = 0;
    self->kazfly->unk1C = 0;
    _bafly_setFlightView(self);
}

void bsbfly_updateFlight(PlayerState* self)
{
	BanjoStateId next_state;
    AnimCtrl *anim_ctrl;
    f32 temp_f0;
    s32 sp38;
    s32 var_v1;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    _bafly_updateTurnSpeed(self);
    _bafly_updateYawRoll(self);
    _bafly_updatePitchFromStick(self, 300.0f, 80.0f);
    _bafly_updateSound(self);
    var_v1 = 0;
    if (bakey_pressed(self, BUTTON_A) != 0) 
    {
        self->kazfly->unk1C = 1;
    }
    if ((self->kazfly->unk1C != 0) && ((func_8001211C() % 3) == 0)) 
    {
        self->kazfly->unk1C = 0;
        var_v1 = _bafly_hasFlightAbility(self);
    }
    if ((var_v1 != 0) || (self->unk15C.word != 0)) 
    {
        if (var_v1 != 0) 
        {
            anctrl_setDuration(anim_ctrl, 0.3f);
            _chusefeather_queueSpawn(self->unk184, 0);
        }
        if (self->unk15C.word != 0) 
        {
            self->unk15C.word = 0;
            _baboost_addBoost(self, 0.35f);
        } 
        else 
        {
            _baboost_addBoost(self, 1.0f);
        }
    }
    sp38 = _baboost_countActiveBoosts(self);
    _bafly_setSoundMode(self, 0);
    switch (self->unk160.word)
    {
        case 0:
            if (sp38 != 0) 
            {
                self->unk160.word = 1;
            }
            break;
        case 1:
            _bafly_setSoundMode(self, 1);
            temp_f0 = ml_normalizeAngle_f(bapitch_getIdeal(self) - 30.0f);
            if ((temp_f0 > 80.0f) && (temp_f0 < 300.0f)) 
            {
                temp_f0 = 300.0f;
            }
            bapitch_setIdeal(self, temp_f0);
            _bafly_updateFastTurnSpeed(self);
            if (sp38 != 0)
            {
                baphysics_set_vertical_velocity(self, sp38 * 400.0f);
            }
            if (sp38 == 0) 
            {
                anctrl_setDuration(anim_ctrl, 0.62f);
                _bafly_updateTurnSpeed(self);
                self->unk160.word = 0;
            }
            break;
    }
    if (anctrl_isAt(anim_ctrl, 0.1358f) != 0)
    {
        basfx_playSecondRandomPitchAndVolume(self, 0x3FF, 0.6f, 0.7f, 0x2710, 0x2EE0);
    }
    _bafly_updatePhysics(self, 300.0f, 80.0f, 600.0f, -300.0f, -99.9f, -700.0f, -1000.0f);
    if ((_bafpctrl_getState(self) != 3)
        && (bainput_should_beak_bust(self) != 0))
    {
        next_state = BS_STATE_F_BBUSTER;
    }
    self->kazfly->unk0 = ml_max_f(self->kazfly->unk0 - time_getDelta(), 0);
    if ((self->kazfly->unk0 == 0.0f)
        && bakey_pressed(self, BUTTON_B)
        && player_canBeakBomb(self)
        && _bafly_hasFlightAbility(self))
    {
        next_state = 0x2A;
    }
    if (player_inWater(self) != 0)
    {
        next_state = BS_STATE_2D_SWIM_IDLE;
    }
    if (_bafly_canStart(self) != 0) 
    {
        next_state = BS_STATE_1_IDLE;
    }
    _baboost_updateTimers(self);
    bs_setState(self, next_state);
}

s32 bsbfly_flying_getScript(s32 arg0)
{
    return D_80801D58_bsbfly[arg0];
}

void bsbfly_setTargetPosition(PlayerState* self)
{
    f32 sp1C[3];

    player_getCoords(self, &sp1C);
    ml_vec3f_add(sp1C, self->kazfly->unk10);
    func_800A34AC(self, sp1C);
    basfx_playSecond(self, 0x40D, 1.0f);
}

void bsbfly_setDivePhase(PlayerState* self, s32 arg1) 
{
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    AnimCtrl *animCtrl;

    animCtrl = baanim_getAnimCtrlPtr(self);
    switch (arg1) 
    {
        case 3:
            break;
        case 0:
            basfx_stopLoopingSound(self);
            baflag_clear(self, 0x1C);
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, 0x43, 1);
            player_setUpdateTypes(self, 1, 1, 3, 7);
            _bafly_getAimRay(self, self->kazfly->unk10, &sp34, 4200);
            yaw_setIdeal(self, sp38 + 180.0f);
            bapitch_setIdeal(self, sp34);
            baroll_setIdeal(self, 0);
            baphysics_set_velocity(self, self->kazfly->unk10);
            func_800A0CF4(self, 1);
            bacamctrl_setOverrideState(self, 4);
            _ncbadive_entrypoint_4(bacamctrl_getPlayerCamera(self), self->kazfly->unk10);
            _ncbafly_entrypoint_5(bacamctrl_getPlayerCamera(self), 1);
            basfx_playSecondWithVolume(self, 0x439, 1, 28000);
            baflag_clear(self, 0x1C);
            player_getCoords(self, self->kazfly->unk4);
            _chusefeather_queueSpawn(self->unk184, 0);
            break;
        case 2:
            baphysics_set_type(self, 8);
            bacamctrl_setOverrideState(self, 4);
            _ncbadive_entrypoint_4(bacamctrl_getPlayerCamera(self), self->kazfly->unk10);
            anctrl_setDuration(animCtrl, 0.05);
            basfx_playSecondWithVolume(self, 0x4437, 1.3, 0x7FFF);
            baflag_set(self, 0x1C);
            _batimer_set(self, 1, 0.0001);
            break;
    }
    self->unk160.word = arg1;
}

void bsbfly_updateVelocityFromStick(PlayerState* self)
{
    f32 unk0[3];
    f32 unk1[3];
    s32 pad2;
    f32 unk2;
    f32 unk3;

    ml_vec3f_copy(unk1, self->kazfly->unk10);
    camera_getTargetRotation(camera_getPlayerPosition(self), &unk3);
    ml_vec3f_assign_value(unk0, bastick_getX(self) * 1000.0f, 0.0f, 0.0f);
    ml_vec3f_rotate_pitch(unk0, unk0, unk3);
    ml_vec3f_rotate_yaw(unk0, unk0, unk2);
    ml_vec3f_add(unk1, unk0);
    ml_vec3f_assign_value(unk0, 0.0f, -bastick_getY(self) * 1000.0f, 0.0f);
    ml_vec3f_rotate_pitch(unk0, unk0, unk3);
    ml_vec3f_rotate_yaw(unk0, unk0, unk2);
    ml_vec3f_add(unk1, unk0);
    baphysics_set_velocity(self, unk1);
}

void bsbfly_enterDive(PlayerState* self)
{
    bsbfly_enter(self);
    self->unk160.word = 0;
    bsbfly_setDivePhase(self, 1);
}

s32 bsbfly_getCollisionState(PlayerState* self, s32 arg1)
{
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];
    s32 var_v0;
    int isStable;

    if (player_inWater(self) != 0) 
    {
        arg1 = 0x4C;
    }
    isStable = player_isStable(self);
    if((player_touchingWall(self) == 0) && (isStable == 0)) 
    {
        return arg1;
    }
    else
    {
        switch (isStable) 
        {
            default:
                player_getFloorNormal(self, &sp38);
                var_v0 = player_getFloorProperties(self);
                break;
            case 0:
                player_getWallTouchNormal(self, &sp38);
                var_v0 = player_getWallFlags(self);
                break;
        } 
        ml_vec3f_copy(sp2C, self->kazfly->unk10);
        ml_vec3f_normalizeMagnitude(sp2C);
        sp44 = mlAbsF(ml_vec3f_dot_product(&sp38, sp2C));
        if ((baflag_isTrue(self, BA_FLAG_8) != 0) || (var_v0 & 0x80)) 
        {
            bsbfly_setTargetPosition(self);
            arg1 = 0x18;
        } 
        else if (sp44 > 0.4f) 
        {
            if (sp38[1] < 0.65f) 
            {
                bsbfly_setTargetPosition(self);
                player_affectCurrentHealth(self, -1);
                if (player_getCurrentHealth(self) != 0)
                {
                    arg1 = 0x59;
                } 
                else 
                {
                    arg1 = 0x41;
                }
            } 
            else 
            {
                arg1 = 0x58;
            }
        } 
        else if (isStable != 0) 
        {
            arg1 = 0x58;
        }
    }
    return arg1;
}

void bsbfly_updateDive(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 unk0[3];
    s32 pad0;

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    _bafly_updateSound(self);
    basfx_updateSourcePosition(self);
    switch (self->unk160.word) {                              
        case 1:
            if (anctrl_isAt(animCtrl, 0.6905) != 0) {
                bsbfly_setDivePhase(self, 2);
            }
            break;
        case 2:
            bsbfly_updateVelocityFromStick(self);
            if (anctrl_isStopped(animCtrl) != 0) {
                anctrl_setIndex(animCtrl, 0x47);
                anctrl_setDuration(animCtrl, 0.3);
                anctrl_setPlaybackType(animCtrl, 2);
                anctrl_start(animCtrl);
            }
            player_getCoords(self, unk0);
            ml_vec3f_subtract(unk0, self->kazfly->unk4);
            _bafly_setSoundPitchOffset(self, ml_map_f(ml_vec3f_magnitude_sq(unk0), 0, 16000000, 0.2, 0.7f));
            if (ml_vec3f_magnitude_sq(unk0) > 1.6e7f) {
                if (bakey_held(self, BUTTON_B) != 0) {
                    bsbfly_setDivePhase(self, 3);
                } else {
                    next_state = 0x57;
                }
            }
            bsbfly_spawnFeathers(self);
            next_state = bsbfly_getCollisionState(self, next_state);
            break;
        case 3:
            bsbfly_updateVelocityFromStick(self);
            if (bakey_released(self, 9) != 0) {
                next_state = 0x57;
            } else if (_batimer_decrement(self, 1) != 0) {
                if (_bafly_hasFlightAbility(self) != 0) {
                    _chusefeather_queueSpawn(self->unk184, 0);
                    _batimer_set(self, 1, 1);
                } else {
                    next_state = 0x57;
                }
            }
            bsbfly_spawnFeathers(self);
            next_state = bsbfly_getCollisionState(self, next_state);
    }

    bs_setState(self, next_state);
}

void bsbfly_exitDive(PlayerState* self)
{
    bsbfly_setDivePhase(self, 0);
    bsbfly_exit(self);
}

s32 bsbfly_state2A_getScript(s32 arg0)
{
    return D_80801D68_bsbfly[arg0];
}

void bsbfly_updateStateExit(PlayerState* self)
{
    s32 temp_v0;

    basfx_stopLoopingSound(self);
    basfx_stopFlightSound(self);
    if (bs_matchesNextStateType(self, BS_STATETYPE_9_FLYING) != 0) {
        bsbfly_setFlightControls(self);
    }
    temp_v0 = bs_getNextState(self);
    if ((temp_v0 == 0x20) || (temp_v0 == 0x24) || (temp_v0 == BS_STATE_2D_SWIM_IDLE)) {
        basfx_playWorldSoundDefaultVolume(self, 0x3EA, 1.0f);
    }
    bsbfly_exit(self);
    func_800A0CF4(self, 0);
}

void bsbfly_enterFall(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim_ctrl);
    anctrl_setTransitionDuration(anim_ctrl, 0.3f);
    anctrl_setIndex(anim_ctrl, 0xCC);
    anctrl_setDuration(anim_ctrl, 0.38f);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    func_800A0CF4(self, 1);
    bsbfly_enter(self);
    player_resetBodySize(self);
    player_setCollisionMode(self, 1);
    baroll_setIdeal(self, 0.0f);
    bapitch_setIdeal(self, 0.0f);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    player_setModelOffsetY(self, 0.0f);
    basfx_playSecondWithVolume(self, 0x420, 1.0f, 0x7FFF);
    basfx_playWorldSound(self, 0x444, 1.0f, 0x7FFF);
    self->kazfly->unk0 = 0.35f;
    self->unk160.word = 0;
}

void bsbfly_updateFall(PlayerState* self)
{
    BanjoStateId sp34;
    f32 sp28[3];

    sp34 = BS_STATE_0_INVALID;
    baphysics_get_velocity_vec3f(self, &sp28);
    switch (self->unk160.word) {
        case 1:
            break;
        case 0:
            if (player_isAboutToLand(self, 0x5A) != 0) {
                baanim_playForDuration_onceSmoothStartingAt(self, 8, 2.0f, 0.6667f);
                self->unk160.word = 1;
            }
            break;
    }
    self->kazfly->unk0 -= time_getDelta();
    if (self->kazfly->unk0 < 0.0f) {
        self->unk15C.word = 1;
        sp34 = BS_STATE_24_FLYING;
    }
    if (bainput_should_beak_bust(self) != 0) {
        sp34 = BS_STATE_F_BBUSTER;
    }
    if (player_isStable(self) != 0) {
        player_updateStepEffects(self);
        sp34 = BS_STATE_20_LANDING;
    }
    if (player_inWater(self) != 0) {
        sp34 = BS_STATE_2D_SWIM_IDLE;
    }
    bs_setState(self, sp34);
}

s32 bsbfly_state57_getScript(s32 arg0)
{
    return D_80801D78_bsbfly[arg0];
}

void bsbfly_spawnDustRing(PlayerState* self)
{
    f32 var_f20;

    for(var_f20 = 0.0f; var_f20 < 360.0f; var_f20 += 45.0f)
    {
        _badust_emitDeathDust(self, var_f20, 230.0f);
    }
}

void bsbfly_enterHit(PlayerState* self)
{
    baanim_playForDuration_onceSmooth(self, 0x3E, 1.4f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    func_800A0CF4(self, 1);
    basfx_playWithVolume(self, 0x417, 0.8f, 0x7FFF);
    basfx_playRandomSound(self, 1.8f);
    _bamotor_play(self, 1.0f, 0.5f, 0.5f);
    player_affectCurrentHealth(self, -1);
    if (player_getCurrentHealth(self) == 0) {
        _basudie_startGlobalDeath(self);
    }
    bsbfly_spawnDustRing(self);
    player_disableCollision(self);
    self->unk160.word = 0;
}

void bsbfly_updateHitEffects(PlayerState* self)
{
    AnimCtrl* sp24;
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    sp24 = anim_ctrl;
    if (anctrl_isAt(anim_ctrl, 0.3659f) != 0) {
        basfx_playWithVolume(self, 0x417, 1.0f, 0x36B0);
        basfx_playWithVolume(self, 0x4454, 1.0f, 0x6D60);
    }
    if (anctrl_isAt(sp24, 0.6862f) != 0) {
        basfx_playWithVolume(self, 0x417, 0.8f, 0x4650);
        basfx_playWithVolume(self, 0x427, 1.0f, 0x55F0);
    }
    if (anctrl_isAt(sp24, 0.92f) != 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
    if (anctrl_getAnimTimer(sp24) < 0.8f) {
        _badust_emitDirectionalDust(self);
    }
}

void bsbfly_updateHit(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;
    s32 temp_v0;

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    player_tiltToFullFloorSlope(self, 0);
    switch (self->unk160.word) {
        case 0:
            bsbfly_updateHitEffects(self);
            if (anctrl_isAt(anim_ctrl, 0.2f) != 0) {
                if (character_isSplitActive() != 0) {
                    player_startDeathMusic(self);
                    bacamctrl_setForcedState(self, 0xA);
                    _ncbadie_setHeightOffset(bacamctrl_getPlayerCamera(self), 30.0f);
                    _basudie_startGlobalDeath(self);
                    _batimer_set(self, 0, 3.2f);
                    self->unk160.word = 2;
                }
            } else if (anctrl_isAt(anim_ctrl, 0.92f) != 0) {
                baanim_playForDuration_onceSmooth(self, 0xD2, 2.25f);
                self->unk160.word = 1;
            }
            break;
        case 1:
            if (anctrl_isAt(anim_ctrl, 0.63f) != 0) {
                next_state = BS_STATE_20_LANDING;
            }
            if (anctrl_isStopped(anim_ctrl) != 0) {
                next_state = BS_STATE_1_IDLE;
            }
            if (player_shouldFall(self) != 0) {
                next_state = BS_STATE_2F_FALL;
            }
            break;
        case 2:
            bsbfly_updateHitEffects(self);
            if (_batimer_decrement(self, 0) != 0) {
                _basudie_updateControlMode(self);
            }
            break;
    }
    bs_setState(self, next_state);
}

void bsbfly_exitFall(PlayerState* self)
{
    bacamctrl_clearOverrideState(self);
    player_resetPitchAndRoll(self);
    func_800A0CF4(self, 0);
    player_enableCollision(self);
}

s32 bsbfly_state58_getScript(s32 arg0)
{
    return D_80801D88_bsbfly[arg0];
}

void bsbfly_enterFlightAction(PlayerState* self)
{
    bsbfly_enter(self);
    _bafly_startDive(self, 0, 0xD3, 1.2f);
    func_800A0CF4(self, 1);
}

void bsbfly_state59_update(PlayerState* self)
{
    _bafly_selectLandingState(self, 0x24, 2);
}

void bsbfly_exitFlight(PlayerState* self)
{
    func_800A0CF4(self, 0);
    _bafly_resetFlight(self);
    bsbfly_exit(self);
}

s32 bsbfly_state59_getScript(s32 arg0)
{
    return D_80801D98_bsbfly[arg0];
}

void bsbfly_startDive(PlayerState* self)
{
    bsbfly_enter(self);
    _bafly_startDive(self, 1, 0xD3, 1.2f);
    func_800A0CF4(self, 1);
}

void bsbfly_state91_update(PlayerState* self)
{
    _bafly_selectLandingState(self, 0x24, 2);
}

void bsbfly_state91_end(PlayerState* self)
{
    func_800A0CF4(self, 0);
    _bafly_resetFlight(self);
    bsbfly_exit(self);
}

s32 bsbfly_state91_getScript(s32 arg0)
{
    return D_80801DA8_bsbfly[arg0];
}

void bsbfly_startFlight(PlayerState* self)
{
    bsbfly_enter(self);
    _bafly_startFlight(self, 0x10D, 1.0f);
}

void bsbfly_selectFlightEndState(PlayerState* self)
{
    _bafly_selectFlightEndState(self, 0x24, 0x20, self->unk15C.bytes);
}

void bsbfly_exitGravity(PlayerState* self)
{
    _bafly_resetGravity(self);
    bsbfly_exit(self);
}

s32 bsbfly_state18_getScript(s32 arg0)
{
    return D_80801DB8_bsbfly[arg0];
}

void bsbfly_enterAim(PlayerState* self)
{
    bsbfly_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x38, 0.62f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    func_800A0CF4(self, 1);
    player_updateAimAtTarget(self);
}

void bsbfly_updateAim(PlayerState* self)
{
    BanjoStateId sp2C;

    sp2C = BS_STATE_0_INVALID;
    if (anctrl_isAt(baanim_getAnimCtrlPtr(self), 0.1358f) != 0) {
        basfx_playRandomPitchAndVolume(self, 0x3FF, 0.6f, 0.7f, 0x2710, 0x2EE0);
    }
    if (bs_getControlState(self) == 0) {
        sp2C = BS_STATE_24_FLYING;
    }
    player_updateAimAtTarget(self);
    bs_setState(self, sp2C);
}

void bsbfly_state76_end(PlayerState* self)
{
    bsbfly_exit(self);
}

s32 bsbfly_state76_getScript(s32 arg0)
{
    return D_80801DC8_bsbfly[arg0];
}

void bsbfly_handleInterrupt(PlayerState* self)
{

    switch (bs_getInterruptType(self)) {
        case 9:
            bs_setInterruptResponse(self, 2);
            baflag_set(self, BA_FLAG_7);
            player_exitJiggyDance(self);
            return;
        case 24:
            if (bs_getCurrentState(self) == 0x24) {
                _baboost_addBoost(self, 6.0f);
                bs_setInterruptResponse(self, 2);
                return;
            }
            return;
        default:
            bainterrupt_applyDefaultReaction(self);
            break;
    }
}

void bsbfly_enterDrone(PlayerState* self)
{
    bsbfly_enter(self);
    _bsdrone_initMode(self);
    if (_badrone_getState(self) == 0xE) {
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
    }
}

void bsbfly_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
}

void bsbfly_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbfly_exit(self);
}

s32 bsbfly_entrypoint_9(s32 arg0)
{
    return D_80801DD8_bsbfly[arg0];
}
