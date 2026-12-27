#include "bs/ban/sack.h"
extern s32 D_80801E10_bsbansack[];
extern s32 D_80801E20_bsbansack[];
extern s32 D_80801E30_bsbansack[];
extern s32 D_80801E40_bsbansack[];
extern s32 D_80801E50_bsbansack[];
extern s32 D_80801E60_bsbansack[];
extern s32 D_80801E70_bsbansack[];
extern s32 D_80801E80_bsbansack[];
extern s32 D_80801E90_bsbansack[];
extern s32 D_80801EA0_bsbansack[];

s32 bsbansack_getNextState(PlayerState* self, BanjoStateId arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        if (bakey_pressed(self, BUTTON_A) != 0)
        {
            arg1 = BS_STATE_169_SACK_JUMP;
        }
    }
    if (bs_slideTimerActive(self))
    {
        arg1 = BS_STATE_1_IDLE;
    }
    if (self->unk15C.bytes[3] == 0)
    {
        if (bakey_released(self, BUTTON_Z) != 0)
        {
            arg1 = BS_STATE_164_SACK_EXIT;
        }
    }
    return arg1;
}

BanjoStateId bsbansack_getStateFromInput(PlayerState* self, BanjoStateId arg1)
{
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = BS_STATE_169_SACK_JUMP;
    }
    if (bs_slideTimerActive(self))
    {
        arg1 = BS_STATE_1_IDLE;
    }
    if (self->unk15C.bytes[3] == 0)
    {
        arg1 = arg1;
        arg1 = arg1;
        if (bakey_released(self, BUTTON_Z) != 0)
        {
            arg1 = BS_STATE_164_SACK_EXIT;
        }
    }
    return arg1;
}

void bsbansack_handleInterrupt(PlayerState* self, void (*arg1)(PlayerState*))
{
    switch (bs_getInterruptType(self))
    {
    case 0x7F:
        self->unk15C.bytes[3] = 1;
        return;
    case 0x80:
        self->unk15C.bytes[3] = 0;
        return;
    default:
        arg1(self);
    case 0xC:
        return;
    }
}

void bsbansack_applyDefaultInterrupt(PlayerState* self)
{
    bsbansack_handleInterrupt(self, bainterrupt_applyDefaultReaction);
}

void bsbansack_handleDroneInterrupt(PlayerState* arg0)
{
    bsbansack_handleInterrupt(arg0, _bsdrone_updateOptional);
}

void bsbansack_handleQueuedInterrupt(PlayerState* self, void)
{
    bsbansack_handleInterrupt(self, bainterrupt_handleInterrupt);
}

void bsbansack_updateSpeed(PlayerState* arg0)
{
    f32 sp1C;

    sp1C = bastick_getZonePosition(arg0);
    if (bastick_getZone(arg0) == BS_STICK_ZONE_ID_0)
    {
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(arg0, ml_mapNormal_f(sp1C, 100.0f, 500.0f));
}

void bsbansack_updateBackpack(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_12_BANSACK) != 0)
    {
        if (_babackpack_get_state(self) != 4)
        {
            func_800A0CD0(self, 0);
            _babackpack_set_state(self, 4);
        }
    }
    else
    {
        if (_babackpack_get_state(self) != 1)
        {
            _babackpack_set_state(self, 1);
        }
        func_800A0CD0(self, 1);
        bastick_popZone(self);
        player_restoreSwimDepth(self);
    }
}

void bsbansack_enter(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_12_BANSACK) == 0)
    {
        func_800A0CD0(self, 0);
        _babackpack_set_state(self, 4);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        player_overrideSwimDepth(self, -10.0f, 10.0f);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        self->unk15C.bytes[3] = 0;
    }
}

void bsbansack_updateTilt(PlayerState* self)
{
    if (player_isAboutToLand(self, 0x1E) != 0)
    {
        player_tiltToFloorSlope(self, 0, 0.5f);
        return;
    }
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
}

void bsbansack_setFloatPhysics(PlayerState* self)
{
    baphysics_set_gravity(self, 100.0f);
    baphysics_set_terminal_velocity(self, 133.33f);
    player_setCollisionMode(self, 3);
}

void bsbansack_resetPhysics(PlayerState* self)
{
    baphysics_reset_terminal_velocity(self);
    baphysics_reset_gravity(self);
    player_setCollisionMode(self, 1);
}

void bsbansack_exit(PlayerState* self)
{
    bsbansack_resetPhysics(self);
    bsbansack_updateBackpack(self);
}

void bsbansack_startIdle(PlayerState* self)
{
    bsbansack_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x28B, 1.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    bsbansack_setFloatPhysics(self);
}

void bsbansack_updateIdle(PlayerState* self)
{
    BanjoStateId sp1C;

    sp1C = BS_STATE_0_INVALID;
    if (bastick_getZone(self) > 0)
    {
        sp1C = BS_STATE_166_SACK_WALK;
    }
    bs_setState(self, bsbansack_getStateFromInput(self, sp1C));
}

s32 bsbansack_sackFloat_getScript(s32 arg0)
{
    return D_80801E10_bsbansack[arg0];
}

void bsbansack_update(PlayerState* self)
{
    if (self->unk15C.bytes[2] == 0)
    {
        bsbansack_enter(self);
    }
    bsbansack_updateBackpack(self);
}

void bsbansack_startEnterFirstPerson(PlayerState* self)
{
    self->unk15C.bytes[2] = 0;
    baanim_playForDuration_onceSmooth(self, 0x143, 2.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    basfx_play(self, 0x583, 1.0f);
    bainput_enable(self, BA_INPUT_2_ENTER_FIRST_PERSON, 0);
}

void bsbansack_updateEnterFirstPerson(PlayerState* self)
{
    AnimCtrl* sp24;
    BanjoStateId nextState;

    sp24 = baanim_getAnimCtrlPtr(self);
    nextState = BS_STATE_0_INVALID;
    bainput_enable(self, BA_INPUT_2_ENTER_FIRST_PERSON, 1);
    if (anctrl_isAt(sp24, 0.19f) != 0)
    {
        basfx_play(self, 0x57C, 1.0f);
    }
    if (anctrl_isAt(sp24, 0.2f) != 0)
    {
        basfx_playWorldSoundDefaultVolume(self, 0x3FF, 0.9f);
    }
    if (anctrl_isAt(sp24, 0.48f) != 0)
    {
        player_updateStepEffects(self);
    }
    if (anctrl_isAt(sp24, 0.52f) != 0)
    {
        basfx_play(self, 0x584, 1.0f);
    }
    if (anctrl_isAt(sp24, 0.123f) != 0)
    {
        func_800A0CD0(self, 0);
        _babackpack_set_state(self, 2);
    }
    if (anctrl_isAt(sp24, 0.5145f) != 0)
    {
        self->unk15C.bytes[2] = 1;
        bsbansack_enter(self);
    }
    if (baanim_isStopped(self) != 0)
    {
        nextState = BS_STATE_165_SACK_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbansack_sackEnter_getScript(s32 arg0) {
    return D_80801E20_bsbansack[arg0];
}

void func_80800710_bsbansack(PlayerState* self)
{
    if (bs_getInterruptType(self) == 0xC)
    {
        if (anctrl_getAnimTimer(baanim_getAnimCtrlPtr(self)) > 0.42f)
        {
            bainterrupt_applyDefaultReaction(self);
        }
    }
    else
    {
        bsbansack_applyDefaultInterrupt(self);
    }
}

void bsbansack_resetGravity(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbansack_updateBackpack(self);
}
void bsbansack_startJump(PlayerState* self)
{
    bsbansack_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x28A, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    baphysics_set_gravity(self, -800.0f);
    baphysics_set_vertical_velocity(self, 300.0f);
}
void bsbansack_updateJump(PlayerState* self)
{
    AnimCtrl* temp_v0;
    BanjoStateId nextState;
    s32 temp;


    temp_v0 = baanim_getAnimCtrlPtr(self);
    nextState = BS_STATE_0_INVALID;
    if (anctrl_isAt(temp_v0, 0.2f) != 0)
    {
        basfx_play(self, 0x583, 1.1f);
    }
    if (anctrl_isAt(temp_v0, 0.2f) != 0)
    {
        basfx_playWorldSoundDefaultVolume(self, 0x3FF, 0.9f);
    }
    if (anctrl_isAt(temp_v0, 0.73f) != 0)
    {
        player_updateStepEffects(self);
    }
    if (anctrl_isAt(temp_v0, 0.77f) != 0)
    {
        basfx_play(self, 0x584, 1.1f);
    }
    if (anctrl_getAnimTimer(temp_v0) < 0.515f)
    {
        bsbansack_updateSpeed(self);
    }
    else
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
    if (anctrl_isAt(temp_v0, 0.7307f) != 0)
    {
        _babackpack_set_state(self, 1);
        func_800A0CD0(self, 1);
    }
    if (baanim_isStopped(self) != 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    if ((anctrl_getAnimTimer(temp_v0) > 0.8f) && (bastick_getZone(self) > 0))
    {
        nextState = BS_STATE_4_RUN;
    }
    if ((anctrl_getAnimTimer(temp_v0) > 0.95f) && (player_inWater(self) != 0))
    {
        if ((player_getWaterHeight(self) - player_getGroundHeight(self)) > 80.0f)
        {
            nextState = BS_STATE_4C_LANDING_IN_WATER;
        }
    }
    bs_setState(self, nextState);
}

s32 bsbansack_sackExit_getScript(s32 arg0) {
    return D_80801E30_bsbansack[arg0];
}

void bsbansack_startFloat(PlayerState* self)
{
    if (self->unk15C.bytes[1] == 0)
    {
        self->unk15C.bytes[1] = 1;
        if (baphysics_get_vertical_velocity(self) < 0.0f)
        {
            baphysics_set_vertical_velocity(self, 0.0f);
        }
        bsbansack_setFloatPhysics(self);
    }
}

void bsbansack_endFloat(PlayerState* self)
{
    if (self->unk15C.bytes[1] != 0)
    {
        self->unk15C.bytes[1] = 0;
        bsbansack_resetPhysics(self);
    }
}

int bsbansack_isFallingIntoWater(PlayerState* self)
{
    return player_inWater(self) && baphysics_get_vertical_velocity(self) < 0.0f;
}

void bsbansack_setJumpPhase(PlayerState* self, s32 arg1)
{
    AnimCtrl* sp2C;
    f32 temp_f0;

    self->unk15C.bytes[0] = arg1;
    switch (arg1)
    {
    case 1:
        sp2C = baanim_getAnimCtrlPtr(self);
        bsbansack_endFloat(self);
        basfx_playWorldSound(self, 0x3F0, rand_fBounded(0.96f, 1.04f), 0x2710);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
        baphysics_set_gravity(self, -1350.0f);
        if (bastick_distance(self) != 0.0f)
        {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        temp_f0 = baphysics_get_horizontal_velocity(self);
        baphysics_set_target_horizontal_velocity(self, temp_f0);
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), temp_f0);
        anctrl_reset(sp2C);
        anctrl_setIndex(sp2C, 0x144);
        anctrl_setSubrange(sp2C, 0.0f, 0.35f);
        anctrl_setDuration(sp2C, 0.7f);
        anctrl_setPlaybackType(sp2C, 1);
        anctrl_start(sp2C);
        baphysics_set_vertical_velocity(self, 710.0f);
        return;
    case 2:
        baanim_setEndAndDuration(self, 0.65f, 3.0f);
        return;
    case 3:
        if (player_inWater(self) != 0)
        {
            bsbansack_startFloat(self);
        }
        baanim_setEndAndDuration(self, 0.98f, 0.7f);
        return;
    case 4:
        if (player_inWater(self) != 0)
        {
            bsbansack_startFloat(self);
        }
        yaw_setStickMode(self, 3);
        player_setStepFxType(self, 0);
        baanim_setEndAndDuration(self, 0.98f, 0.7f);
        return;
    case 0:
        bsbansack_endFloat(self);
        baphysics_reset_gravity(self);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
    default:
        return;
    }
}

void bsbansack_endIdle(PlayerState* self)
{
    bsbansack_setJumpPhase(self,0);
    bsbansack_updateBackpack(self);
}

void bsbansack_sackJump_init(PlayerState* self)
{
    bsbansack_enter(self);
    self->unk15C.bytes[1] = 0;
    self->unk15C.bytes[0] = 0;
    bsbansack_setJumpPhase(self, 1U);
}

void bsbansack_sackJump_update(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp20;

    nextState = BS_STATE_0_INVALID;
    sp20 = baanim_getAnimCtrlPtr(self);
    if ((bakey_released(self, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(self) > 0.0f))
    {
        baphysics_reset_gravity(self);
    }
    bsbansack_updateSpeed(self);
    switch (self->unk15C.bytes[0])
    {
    case 1:
        if (baanim_isAt(self, 0.1f) != 0)
        {
            basfx_playNextSound(self, 0.95f, 1.05f);
        }
        if ((player_isAboutToLand(self, 0x82) != 0) || (bsbansack_isFallingIntoWater(self) != 0))
        {
            bsbansack_setJumpPhase(self, 3U);
        }
        else if (anctrl_isStopped(sp20) != 0)
        {
            bsbansack_setJumpPhase(self, 2U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 0);
        break;
    case 2:
        if ((player_isAboutToLand(self, 0x5A) != 0) || (bsbansack_isFallingIntoWater(self) != 0))
        {
            bsbansack_setJumpPhase(self, 3U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 0);
        break;
    case 3:
        bsbansack_updateTilt(self);
        if ((player_isStable(self) != 0) || (player_inWater(self) != 0))
        {
            bsbansack_setJumpPhase(self, 4U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 0);
        break;
    case 4:
        bsbansack_updateTilt(self);
        if (anctrl_isStopped(sp20) != 0) {
            if (baphysics_get_target_horizontal_velocity(self) > 0.0f)
            {
                nextState = BS_STATE_166_SACK_WALK;
            }
            else if (player_inWater(self) != 0)
            {
                nextState = BS_STATE_167_SACK_FLOAT;
            }
            else
            {
                nextState = BS_STATE_165_SACK_IDLE;
            }
        }
        else
        {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
        }
        nextState = bsbansack_getStateFromInput(self, nextState);
        break;
    }
    if (func_8008E260(self) != 0)
    {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    bs_setState(self, nextState);
}

s32 bsbansack_sackJump_getScript(s32 arg0) {
    return D_80801E40_bsbansack[arg0];
}

void bsbansack_setTurnPhase(PlayerState* self, s32 arg1)
{
    f32 temp_f0;
    f32 var_f2;

    switch (arg1)
    {
        case 0:
            yaw_setIdeal(self, self->unk174);
            yaw_applyIdeal(self);
            player_setModelMode(self, 1);
            break;
        case 1:
            temp_f0 = yaw_get(self);
            self->unk174 = temp_f0;
            player_setModelYaw(self, temp_f0);
            player_setModelMode(self, 3);
            _batimer_set(self, 0, 1.2f);
            break;
        case 2:
            temp_f0 = player_getModelYaw(self);
            self->unk170 = temp_f0;
            temp_f0 = ml_balancedNormalizeAngle_diff_f(self->unk174, temp_f0);
            var_f2 = temp_f0;
            if (temp_f0 < 0.0f)
            {
                var_f2 = 360.0f + temp_f0;
            }
            if (var_f2 < 180.0f)
            {
                var_f2 += 360.0f;
            }
            self->unk174 = self->unk170 + var_f2;
            _batimer_set(self, 0, 0.5f);
            break;
    }
    self->unk15C.bytes[0] = arg1;
}

void bsbansack_startTurn(PlayerState* self)
{
    bsbansack_setTurnPhase(self,0);
}

void bsbansack_resetTurnPhase(PlayerState* self)
{
    self->unk15C.bytes[0] = 0;
    bsbansack_setTurnPhase(self, 1);
}

s32 bsbansack_updateTurn(PlayerState* self)
{
	f32 sp3C;
	s32 temp;
	f32 sp34;
	f32 gameSpeed;
	f32 sp2C;
	f32 temp_f12;

	sp2C = player_getModelYaw(self);
	gameSpeed = time_getDelta();
	_batimer_decrement(self, 0);
	switch (self->unk15C.bytes[0])
	{
	case 1:
		sp34 = ml_map_f(_batimer_get(self, 0.0f), 0.0f, 1.2f, 700.0f, 1400.0f);
		sp2C += (sp34 * gameSpeed);
		player_setModelYaw(self, sp2C);
		if (player_isAboutToLand(self, 1) != 0)
		{
			self->unk16C = sp34;
			bsbansack_setTurnPhase(self, 2);
		}
		return 0;
	case 2:
		temp_f12 = ml_map_f(_batimer_get(self, 0), 0.0f, 0.5f, 1.0f, 0.0f) * 90.0f;
		sp3C = self->unk174 - self->unk170;
		sp2C = (func_80013970(temp_f12) * (sp3C)) + self->unk170;
		player_setModelYaw(self, sp2C);
		if (_batimer_get(self, 0) != 0.0f)
		{
			return 0;
		}
		return 1;
	default:
		return 0;
	}
}

void bsbansack_startBounce(PlayerState* self)
{
    bsbansack_startTurn(self);
    _babounce_restorePhysics(self);
    bsbansack_updateBackpack(self);
}

void bsbansack_enterBounce(PlayerState* self)
{
    bsbansack_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x28C, 1.2f);
    _babounce_start(self, 1);
    bsbansack_resetTurnPhase(self);
}

void bsbansack_updateBounce(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(self) != 0)
    {
        bsbansack_updateSpeed(self);
    }
    _babounce_hasLanded(self);
    if (bsbansack_updateTurn(self) != 0)
    {
        nextState = BS_STATE_165_SACK_IDLE;
    }
    if (player_isAboutToLand(self, 1) != 0)
    {
        if (bastick_getZone(self) > 0) {
            nextState = BS_STATE_166_SACK_WALK;
        }
        nextState = bsbansack_getStateFromInput(self, nextState);
    }
    bs_setState(self, nextState);
}

s32 bsbansack_state7D_getScript(s32 arg0) {
    return D_80801E50_bsbansack[arg0];
}

void bsbansack_exitBounce(PlayerState* self)
{
    bsbansack_startTurn(self);
    _babounce_restorePhysics(self);
    bsbansack_updateBackpack(self);
}

void bsbansack_state7E_init(PlayerState* self) {
    bsbansack_enter(self);
    baanim_playForDuration_onceSmooth(self, 0x28C, 1.2f);
    _babounce_start(self, 2);
    bsbansack_resetTurnPhase(self);
}

void bsbansack_state7E_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_babounce_isReaction(self) != 0)
    {
        bsbansack_updateSpeed(self);
    }
    _babounce_hasLanded(self);
    if (bsbansack_updateTurn(self) != 0)
    {
        nextState = BS_STATE_165_SACK_IDLE;
    }
    if (player_isAboutToLand(self, 1) != 0)
    {
        if (bastick_getZone(self) > 0)
        {
            nextState = BS_STATE_166_SACK_WALK;
        }
        nextState = bsbansack_getStateFromInput(self, nextState);
    }
    bs_setState(self, nextState);
}

s32 bsbansack_state7E_getScript(s32 arg0) {
    return D_80801E60_bsbansack[arg0];
}

void bsbansack_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsbansack_updateBackpack(self);
}
void bsbansack_enterDrone(PlayerState* self)
{
    bsbansack_enter(self);
    _bsdrone_initMode(self);
}
void bsbansack_updateDrone(PlayerState* self)
{
    _bsdrone_updateMode(self);
}

s32 bsbansack_state6E_getScript(s32 arg0) {
    return D_80801E70_bsbansack[arg0];
}

void bsbansack_endRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbansack_updateBackpack(self);
}
void bsbansack_startRest(PlayerState* self)
{
    bsbansack_enter(self);
    _bsrest_startDefault(self);
}
void bsbansack_updateRest(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0)
    {
        nextState = BS_STATE_165_SACK_IDLE;
    }
    bs_setState(self, nextState);
}

s32 bsbansack_state80_getScript(s32 arg0) {
    return D_80801E80_bsbansack[arg0];
}

void bsbansack_setWalkPhase(PlayerState* self, s32 arg1)
{
    AnimCtrl* sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    s32 inWater;
    s32 var_a2;
    f32 sp34;


    self->unk15C.bytes[0] = arg1;
    switch (arg1)
    {
    case 1:
        sp4C = baanim_getAnimCtrlPtr(self);
        inWater = player_inWater(self);
        var_a2 = player_isStable(self) != 0 || inWater;
        bsbansack_endFloat(self);
        basfx_playWorldSound(self, 0x3F0, rand_fBounded(0.96f, 1.04f), 0x2710);
        player_playFootstep(self, 4);
        player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
        if (bastick_distance(self) != 0.0f)
        {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        bsbansack_updateSpeed(self);
        sp48 = baphysics_get_target_horizontal_velocity(self);
        if (inWater != 0)
        {
            sp44 = ml_map_f(sp48, 100.0f, 500.0f, 0.35f, 0.42000002f);
            sp40 = ml_map_f(sp48, 100.0f, 500.0f, 346.75f, 416.1f);
        }
        else
        {
            sp44 = ml_map_f(sp48, 100.0f, 500.0f, 0.35f, 0.7f);
            sp40 = ml_map_f(sp48, 100.0f, 500.0f, 346.75f, 693.5f);
        }
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), sp48);
        anctrl_reset(sp4C);
        anctrl_setIndex(sp4C, 0x144);
        anctrl_setSubrange(sp4C, 0.0f, 0.6466f);
        anctrl_setDuration(sp4C, sp44);
        anctrl_setPlaybackType(sp4C, 1);
        anctrl_start(sp4C);
        if (var_a2)
        {
            baphysics_set_vertical_velocity(self, sp40);
            return;
        }
    default:
        return;
    case 2:
        baanim_setEndAndDuration(self, 0.7965f, 3.0f);
        return;
    case 3:
        if (player_inWater(self) != 0)
        {
            bsbansack_startFloat(self);
        }
        baanim_setEndAndDuration(self, 0.98f, 0.7f);
        return;
    case 4:
        sp34 = 1.0f;
        self->unk16C = baphysics_get_horizontal_velocity(self) * 0.25f;
        yaw_setStickMode(self, 3);
        baphysics_set_target_horizontal_velocity(self, self->unk16C);
        player_setStepFxType(self, 0);
        if (player_inWater(self) != 0)
        {
            bsbansack_startFloat(self);
            sp34 = 0.4f;
        }
        baanim_setEndAndDuration(self, 0.98f, 0.7f * sp34);
        return;
    case 0:
        bsbansack_endFloat(self);
        bapitch_setIdeal(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        break;
    }
}

void bsbansack_endWalk(PlayerState* self)
{
    bsbansack_setWalkPhase(self,0);
    bsbansack_updateBackpack(self);
}

void bsbansack_startWalk(PlayerState* self)
{
    bsbansack_enter(self);
    self->unk15C.bytes[1] = 0;
    self->unk15C.bytes[0] = 0;
    bsbansack_setWalkPhase(self, 1U);
}

void bsbansack_updateWalk(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp28;

    nextState = BS_STATE_0_INVALID;
    sp28 = baanim_getAnimCtrlPtr(self);
    bsbansack_updateSpeed(self);
    switch (self->unk15C.bytes[0])
    {
    case 1:
        if (baanim_isAt(self, 0.05f) != 0)
        {
            basfx_playRandomPitchAndVolume(self, 0x58A, 0.95f, 1.05f, 0x2328, 0x2AF8);
        }
        if ((player_isAboutToLand(self, 0x82) != 0) || (bsbansack_isFallingIntoWater(self) != 0))
        {
            bsbansack_setWalkPhase(self, 3U);
        }
        else if (anctrl_isStopped(sp28) != 0)
        {
            bsbansack_setWalkPhase(self, 2U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 1);
        break;
    case 2:
        if ((player_isAboutToLand(self, 0x82) != 0) || (bsbansack_isFallingIntoWater(self) != 0))
        {
            bsbansack_setWalkPhase(self, 3U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 1);
        break;
    case 3:
        bsbansack_updateTilt(self);
        if ((player_isStable(self) != 0) || (player_inWater(self) != 0))
        {
            bsbansack_setWalkPhase(self, 4U);
        }
        nextState = bsbansack_getNextState(self, BS_STATE_0_INVALID, 1);
        break;
    case 4:
        bsbansack_updateTilt(self);
        if (anctrl_isStopped(sp28) != 0) {
            if (baphysics_get_target_horizontal_velocity(self) > 0.0f)
            {
                bsbansack_setWalkPhase(self, 1U);
            }
            else if (player_inWater(self) != 0)
            {
                nextState = BS_STATE_167_SACK_FLOAT;
            }
            else
            {
                nextState = BS_STATE_165_SACK_IDLE;
            }
        }
        else
        {
            baphysics_set_target_horizontal_velocity(self, self->unk16C);
        }
        nextState = bsbansack_getStateFromInput(self, nextState);
        break;
    }
    if (func_8008E260(self) != 0)
    {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    bs_setState(self, nextState);
}

s32 bsbansack_sackWalk_getScript(s32 arg0) {
    return D_80801E90_bsbansack[arg0];
}

void bsbansack_sackIdle_end(PlayerState* self)
{
    bsbansack_updateBackpack(self);
}

void bsbansack_sackIdle_init(PlayerState* self) {
    bsbansack_enter(self);
    baanim_playForDuration_loopSmooth(self, 0x289, 1.0f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
}

void bsbansack_updateFloat(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (bastick_getZone(self) > 0)
    {
        nextState = BS_STATE_166_SACK_WALK;
    }
    if (player_inWater(self) != 0)
    {
        nextState = BS_STATE_167_SACK_FLOAT;
    }
    nextState = bsbansack_getStateFromInput(self, nextState);
    if (func_8008E260(self) != 0)
    {
        nextState = BS_STATE_3D_FALL_TUMBLING;
    }
    bs_setState(self, nextState);
}

s32 bsbansack_sackIdle_getScript(s32 arg0) {
    return D_80801EA0_bsbansack[arg0];
}