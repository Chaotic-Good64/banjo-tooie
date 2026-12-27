#include "bs/climb.h"


typedef struct UNKD_808008C0_2 {
	s32 unk0;
	f32 unk4;
}UNKD_808008C0_2_bsclimb;
typedef struct UNKD_808008C0 {
	UNKD_808008C0_2_bsclimb unk0[2];
	s16 unk10;
	s16 unk12;
}UNKD_808008C0_bsclimb;
extern UNKD_808008C0_bsclimb D_808008C0_bsclimb[];
extern s32 D_808008FC_bsclimb[];
extern s32 D_8080090C_bsclimb[];
extern s32 D_8080091C_bsclimb[];

void bsclimb_playStepSound(PlayerState* arg0, s32 arg1) {
	s32 temp = func_80098634() - 1;
	UNKD_808008C0_bsclimb* temp_v1;
	temp_v1 = &D_808008C0_bsclimb[temp];
	basfx_playSecondWithVolume(arg0, (s16)temp_v1->unk0[0].unk0, temp_v1->unk0[arg1].unk4, temp_v1->unk0[arg1 + 1].unk0);
}

void bsclimb_setVerticalSpeed(PlayerState* self)
{
	f32 sp2C[3];
	f32 sp28;
	f32 temp;
	sp28 = bastick_getY(self);

	temp = mlAbsF(sp28) < 0.03f ? 0.0f : ml_mapRangeAbs_f(sp28, 0.03f, 1.0f, 100.0f, 300.0f);
	sp2C[0] = 0.0f;
	sp2C[1] = temp;
	sp2C[2] = 0.0f;
	baphysics_set_target_velocity(self, sp2C);
}

void bsclimb_setControls(PlayerState* self)
{
	//Ladder
	if (player_getClimbType(self) == 2)
	{
		yaw_setStickMode(self, 3);
	}
	else//Pole
	{
		yaw_setStickMode(self, 6);
	}
	yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
	yaw_setVelocityBounded(self, 500.0f, 15.0f);
	bastick_setZoneMax(self, 0, 0.03f);
	bastick_setZoneMax(self, 1, 1.0f);
	baphysics_set_type(self, BA_PHYSICS_A_CLIMB);
	baphysics_set_velocity_ease_rate(self, 10.0f);
	player_setCollisionMode(self, 5);
	player_setBodySize(self, 80.0f, 10.0f);
	bacamctrl_setOverrideState(self, 0xC);
	if (player_isSplitWithoutPack(self) != 0)
	{
		_bapackctrl_setMode(self, 4);
	}
}

void bsclimb_exit(PlayerState* self)
{
	if (bs_matchesNextStateType(self, BS_STATETYPE_A_CLIMB) == 0) {
		bacamctrl_clearOverrideState(self);
		bastick_resetZones(self);
		baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
		baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
		player_setCollisionMode(self, 1);
		player_resetBodySize(self);
		if (player_isSplitWithoutPack(self) != 0) {
			_bapackctrl_setMode(self, 3);
		}
	}
}

void bsclimb_setRandomDelay(PlayerState* self, f32 arg1, f32 arg2) {
	self->unk16C = (rand_f() * arg2) + arg1;
}

int bsclimb_isMoving(PlayerState* self)
{
	return mlAbsF(baphysics_get_target_vertical_velocity(self)) > 0.0f || (yaw_get(self) != yaw_getIdeal(self));
}

void bsclimb_enter(PlayerState* self) {
	f32 sp3C;
	f32 sp30[3];
	f32 sp24[3];

	activePlayer_getCoords(sp30);
	player_getClimbBase_pos(self, sp24);
	if (bs_matchesPreviousStateType(self, BS_STATETYPE_A_CLIMB) == 0) {
		ml_getYawBetweenIfDistinct(sp30, sp24, &sp3C);
		yaw_setIdeal(self, sp3C);
		yaw_applyIdeal(self);
	}
	ability_markFirstUse(0x40);
	baanim_playForDuration_loopSmooth(self, 0xB2, 2.64f);
	baanim_setUpdateType(self, BAANIM_UPDATE_1_NORMAL);
	bsclimb_setControls(self);
	self->unk160.word = 1;
	bsclimb_setRandomDelay(self, 1.0f, 0.5f);
	self->unk15C.word = 0;
}

void bsclimb_update(PlayerState* self) {
	BanjoStateId nextState;
	AnimCtrl* sp20;

	nextState = BS_STATE_0_INVALID;
	sp20 = baanim_getAnimCtrlPtr(self);
	player_setFallPosition(self);
	switch (self->unk15C.word)
	{
	case 0:
		self->unk16C -= time_getDelta();
		if (self->unk16C <= 0.0f) {
			baanim_playForDuration_onceSmooth(self, 0xB1, 2.96f);
			self->unk15C.word = 1;
		}
		break;
	case 1:
		if (anctrl_isStopped(sp20) != 0) {
			baanim_playForDuration_loopSmooth(self, 0xB2, 2.64f);
			bsclimb_setRandomDelay(self, 3.0f, 4.0f);
			self->unk15C.word = 0;
		}
		break;
	}
	bsclimb_setVerticalSpeed(self);
	if (bsclimb_isMoving(self) != 0) {
		nextState = 0x50;
	}
	if (bakey_pressed(self, BUTTON_A) != 0) {
		nextState = BS_STATE_5_JUMP;
	}
	if (self->unk160.word == 0) {
		nextState = BS_STATE_1_IDLE;
	}
	self->unk160.word = 0;
	bs_setState(self, nextState);
}

void bsclimb_state4F_end(PlayerState* self)
{
    bsclimb_exit(self);
}

s32 bsclimb_state4F_getScript(s32 arg0) {
	return D_808008FC_bsclimb[arg0];
}

void bsclimb_enterWalk(PlayerState* self) {
	baanim_playForDuration_loopSmooth(self, 0xA, 0.9f);
	baanim_setUpdateType(self, BAANIM_UPDATE_3_SCALE_VERT);
	baanim_setDurationRange(self, 0.3f, 1.5f);
	baanim_setSpeedDurationRange(self, 100.0f, 300.0f, 0.6f, 0.4f);
	bsclimb_setControls(self);
}

void bsclimb_updateWalk(PlayerState* arg0)
{
	BanjoStateId nextState;
	f32 sp30[3];
	f32 sp24[3];

	nextState = BS_STATE_0_INVALID;
	player_setFallPosition(arg0);
	bsclimb_setVerticalSpeed(arg0);
	if (baanim_isAt(arg0, 0.25f) != 0)
	{
		bsclimb_playStepSound(arg0, 0);
	}
	if (baanim_isAt(arg0, 0.75f) != 0)
	{
		bsclimb_playStepSound(arg0, 1);
	}
	if ((bsclimb_isMoving(arg0) == 0) && (baphysics_get_vertical_velocity(arg0) < 30.0f)) {
		nextState = 0x4F;
	}
	player_getCoords(arg0, sp30);
	if ((baphysics_get_target_vertical_velocity(arg0) < 0.0f) && (player_getClimbBase_height(arg0) == sp30[1]))
	{
		nextState = BS_STATE_1_IDLE;
	}
	if ((func_80098640(arg0) == 2) && (baphysics_get_target_vertical_velocity(arg0) > 0.0f) && (player_getClimbTop_height(arg0) == sp30[1]))
	{
		if (bs_findClimbSurface(arg0, sp24) != 0)
		{
			nextState = _badrone_entrypoint_23(arg0, sp24);
		}
		else
		{
			nextState = 0x51;
		}
	}
	if (bakey_pressed(arg0, BUTTON_A) != 0)
	{
		nextState = 5;
	}
	if (arg0->unk160.word == 0) {
		nextState = BS_STATE_1_IDLE;
	}
	arg0->unk160.word = 0;
	bs_setState(arg0, nextState);
}

void bsclimb_state50_end(PlayerState* self)
{
    bsclimb_exit(self);
}

s32 bsclimb_state50_getScript(s32 arg0) {
	return D_8080090C_bsclimb[arg0];
}

void bsclimb_enterFreeze(PlayerState* arg0) {
	baanim_playForDuration_loopSmooth(arg0, 0xB2, 2.64f);
	baanim_setUpdateType(arg0, BAANIM_UPDATE_1_NORMAL);
	bsclimb_setControls(arg0);
	baphysics_set_type(arg0, BA_PHYSICS_7_FREEZE);
}

void bsclimb_updateControlState(PlayerState* arg0) {
	BanjoStateId nextState;

	nextState = BS_STATE_0_INVALID;
	if (bs_getControlState(arg0) == 0)
	{
		nextState = 0x4F;
	}
	bs_setState(arg0, nextState);
}

void bsclimb_state9E_end(PlayerState* self)
{
    bsclimb_exit(self);
}

s32 bsclimb_state9E_getScript(s32 arg0) {
	return D_8080091C_bsclimb[arg0];
}

void bsclimb_handleInterrupt(PlayerState* arg0)
{
	if (bs_getInterruptType(arg0) == 0xC)
	{
		arg0->unk160.word = 1;
	}
	else
	{
		bainterrupt_applyDefaultReaction(arg0);
		return;
	}
	bs_setInterruptResponse(arg0, 1);
	bs_setState(arg0, BS_STATE_0_INVALID);
}