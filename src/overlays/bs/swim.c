#include "bs/swim.h"

extern s16 D_80800B90_bsswim[];
extern s32 D_80800BA4_bsswim[];
extern s32 D_80800BB4_bsswim[];
extern s32 D_80800BC4_bsswim[];
extern s32 D_80800BD4_bsswim[];

BanjoStateId bsswim_getDiveState(PlayerState* self) {
	BanjoStateId var_v1;

	if (player_isSplitUp(self) != 0) {
		var_v1 = 0x6D;
	}
	else {
		var_v1 = BS_STATE_30_DIVE;
	}
	return var_v1;
}

void bsswim_spawnBubbles(PlayerState* self) {
	f32 sp2C[3];
	s32 sp28;

	if (player_isOverWater(self) != 0)
	{
		if (rand_f() > 0.5f)
		{
			func_80092C00(self, sp2C);
		}
		else
		{
			func_80092C24(self, sp2C);
		}
		sp28 = player_spawnWaterBubbles(self, sp2C, 0.0f);
		particleEmitter_setVelocityRange((unkStruct800BA198*)sp28, -0x3C, -0x64, -0x3C, 0x3C, 0, 0x3C);
		particleEmitter_emitN(sp28, 1);
	}
}

void bsswim_advanceAnimation(PlayerState* self, AnimCtrl* arg1) {
	AssetId sp24;

	sp24 = (AssetId)D_80800B90_bsswim[self->unk15C.word];
	if (anctrl_getIndex(arg1) != sp24)
	{
		anctrl_setStart(arg1, anctrl_getAnimTimer(arg1));
		anctrl_setIndex(arg1, sp24);
		anctrl_start(arg1);
	}
	self->unk15C.word++;
	if (self->unk15C.word >= 0xAU)
	{
		self->unk15C.word = 0;
	}
}

void bsswim_setSpeedFromStick(PlayerState* self)
{
	f32 sp1C;

	sp1C = bastick_getZonePosition(self);
	if (bastick_getZone(self) == BS_STICK_ZONE_ID_0)
	{
		baphysics_set_target_horizontal_velocity(self, 0.0f);
		return;
	}
	baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 300.0f));
}

void bsswim_enter(PlayerState* self)
{
	if (bs_hasPreviousStateFlags(self, 1) == 0)
	{
		baphysics_set_gravity(self, 100.0f);
		baphysics_set_terminal_velocity(self, 133.33f);
		bastick_setZoneMax(self, 0, 0.03f);
		bastick_setZoneMax(self, 1, 1.0f);
		player_setCollisionMode(self, 3);
		if (player_isSplitWithoutPack(self) != 0)
		{
			_bapackctrl_setMode(self, 4);
		}
	}
}

void bsswim_exit(PlayerState* self)
{
	if (bs_hasNextStateFlags(self, 1) == 0)
	{
		baphysics_reset_terminal_velocity(self);
		baphysics_reset_gravity(self);
		bastick_resetZones(self);
		player_setCollisionMode(self, 1);
		if (player_isSplitWithoutPack(self) != 0)
		{
			_bapackctrl_setMode(self, 3);
		}
	}
}

void bsswim_enterIdle(PlayerState* self)
{
	s32 pad;
	BanjoStateId sp30;
	f32 sp2C;
	AnimCtrl* temp_s0;

	temp_s0 = baanim_getAnimCtrlPtr(self);
	bsswim_enter(self);
	sp30 = bs_getPreviousState(self);
	if (sp30 == BS_STATE_4C_LANDING_IN_WATER)
	{
		sp2C = 0.8f;
	}
	else
	{
		sp2C = 0.5f;
	}
	if (bs_hasStateFlags(self, sp30, 2) != 0)
	{
		if (sp30 == 0x54)
		{
			basfx_playWithVolume(self, 0x461, 1.0f, 0x7530);
		}
		else if (sp30 != BS_STATE_4C_LANDING_IN_WATER)
		{
			basfx_playWithVolume(self, 0x461, 1.0f, (s32)ml_map_f(meter_getAirFraction(), 1.0f, 0.0f, 8000.0f, 30000.0f));
		}
		bainput_setDiveCooldown(self, 4, 0.7f);
	}
	if ((anctrl_getIndex(temp_s0) == 0x57) && (sp30 != BS_STATE_4C_LANDING_IN_WATER))
	{
		anctrl_setDuration(temp_s0, 1.2f);
	}
	else
	{
		anctrl_reset(temp_s0);
		anctrl_setTransitionDuration(temp_s0, sp2C);
		anctrl_setIndex(temp_s0, 0x57);
		anctrl_setPlaybackType(temp_s0, 2);
		anctrl_setStart(temp_s0, 0.3f);
		anctrl_setDuration(temp_s0, 1.2f);
		anctrl_start(temp_s0);
	}
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
	yaw_setVelocityBounded(self, 500.0f, 5.0f);
	baphysics_set_target_horizontal_velocity(self, 0.0f);
	self->unk15C.word = 0;
	bacamctrl_setOverrideState(self, 8);
}

void bsswim_updateIdle(PlayerState* self)
{
	BanjoStateId nextState;
	AnimCtrl* sp28;

	nextState = BS_STATE_0_INVALID;
	sp28 = baanim_getAnimCtrlPtr(self);
	if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f))
	{
		player_spawnWaterRipple(self, 1);
	}
	if ((main_getFrameCountBits(7) == 0) && (rand_f() < 0.5f))
	{
		bsswim_spawnBubbles(self);
	}
	if (anctrl_isAt(sp28, 0.01f) != 0)
	{
		basfx_playRandomPitchAndVolume(self, 0x46F, 0.85f, 1.15f, 0x3E80, 0x3E80);
	}
	if (anctrl_isAt(sp28, 0.4348f) != 0)
	{
		bsswim_advanceAnimation(self, sp28);
	}
	if (bastick_getZone(self) == BS_STICK_ZONE_ID_1)
	{
		nextState = BS_STATE_2E_SWIM_PADDLE;
	}
	if (player_inWater(self) == 0) {
		nextState = BS_STATE_1_IDLE;
	}
	if (bainput_should_enter_first_person(self) != 0)
	{
		nextState = _badrone_entrypoint_24(self);
	}
	if (bainput_should_dive(self) != 0) {
		nextState = bsswim_getDiveState(self);
	}
	if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0))
	{
		nextState = BS_STATE_5_JUMP;
	}
	if ((baflag_isTrue(self, BA_FLAG_6) != 0) || (baflag_isTrue(self, BA_FLAG_14_LOSE_BOGGY_RACE) != 0))
	{
		nextState = 0xD;
	}
	bs_setState(self, nextState);
}

void bsswim_exitCameraOverride(PlayerState* self)
{
    bsswim_exit(self);
    bacamctrl_clearOverrideState(self);
}

s32 bsswim_swimIdle_getScript(s32 arg0) {
	return D_80800BA4_bsswim[arg0];
}

void bsswim_enterPaddle(PlayerState* self)
{
	AnimCtrl* temp_s0;
	f32 sp28;

	temp_s0 = baanim_getAnimCtrlPtr(self);
	bsswim_enter(self);
	if (bs_getPreviousState(self) == BS_STATE_4C_LANDING_IN_WATER)
	{
		sp28 = 0.8f;
	}
	else
	{
		sp28 = 0.4f;
	}
	if (anctrl_getIndex(temp_s0) != 0x39)
	{
		anctrl_reset(temp_s0);
		anctrl_setIndex(temp_s0, 0x39);
		anctrl_setTransitionDuration(temp_s0, sp28);
		anctrl_setStart(temp_s0, 0.8f);
		anctrl_setPlaybackType(temp_s0, 2);
		anctrl_start(temp_s0);
	}
	baanim_setUpdateType(self, BAANIM_UPDATE_2_SCALE_HORZ);
	baanim_setDurationRange(self, 0.3f, 1.5f);
	baanim_setSpeedDurationRange(self, 30.0f, 300.0f, 1.2f, 0.7f);
	yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
	yaw_setVelocityBounded(self, 500.0f, 5.0f);
	yaw_setStickMode(self, 1);
	baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
}

void bsswim_updatePaddle(PlayerState* self) {
	BanjoStateId nextState;
	AnimCtrl* sp30;
	f32 sp24[3];
	f32 sp20;

	nextState = BS_STATE_0_INVALID;
	sp30 = baanim_getAnimCtrlPtr(self);
	if (anctrl_isAt(sp30, 0.38f) != 0) {
		player_spawnSplash(self, 1);
	}
	if (anctrl_isAt(sp30, 0.88f) != 0) {
		player_spawnSplash(self, 0);
	}
	if (anctrl_isAt(sp30, 0.2f) != 0) {
		basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
	}
	if (anctrl_isAt(sp30, 0.7f) != 0) {
		basfx_playRandom(self, 0x40C, 0.9f, 1.1f);
	}
	bsswim_setSpeedFromStick(self);
	if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
		nextState = BS_STATE_2D_SWIM_IDLE;
	}
	if (player_inWater(self) == 0) {
		nextState = BS_STATE_1_IDLE;
	}
	if ((player_touchingWall(self) != 0) && (player_canDive(self) != 0)) {
		player_getWallTouchNormal(self, sp24);
		if (sp24[1] < -0.7f) {
			sp20 = player_getWaterHeight(self);
			if ((sp20 - player_getCoordVertical(self)) > 90.0f) {
				nextState = bsswim_getDiveState(self);
			}
		}
	}
	if (bainput_should_dive(self) != 0) {
		nextState = bsswim_getDiveState(self);
	}
	if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
		nextState = BS_STATE_5_JUMP;
	}
	if ((baflag_isTrue(self, BA_FLAG_6) != 0) || (baflag_isTrue(self, BA_FLAG_14_LOSE_BOGGY_RACE) != 0)) {
		nextState = 0xD;
	}
	bs_setState(self, nextState);
}

void bsswim_swimPaddle_end(PlayerState* self)
{
    bsswim_exit(self);
}

s32 bsswim_swimPaddle_getScript(s32 arg0) {
	return D_80800BB4_bsswim[arg0];
}

void bsswim_exitRest(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsswim_exit(self);
}

void bsswim_startRest(PlayerState* self)
{
    bsswim_enter(self);
    _bsrest_startDefault(self);
}

void bsswim_updateRest(PlayerState* self)
{
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (_bsrest_isReleasedDefault(self) != 0) {
		nextState = _bsrest_getNextState(self);
	}
	bs_setState(self, nextState);
}

s32 bsswim_state77_getScript(s32 arg0) {
	return D_80800BC4_bsswim[arg0];
}

void bsswim_startDrone(PlayerState* self)
{
    bsswim_enter(self);
    _bsdrone_initMode(self);
}

void bsswim_updateDrone(PlayerState* self) {
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (_badrone_isDryMode(self) != 0) {
		nextState = BS_STATE_1_IDLE;
	}
	_bsdrone_updateMode(self);
	bs_setState(self, nextState);
}

void bsswim_exitDrone(PlayerState* self)
{
    _bsdrone_endMode(self);
    bsswim_exit(self);
}

s32 bsswim_entrypoint_3(s32 arg0) {
	return D_80800BD4_bsswim[arg0];
}