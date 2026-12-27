#include "ba/shoes.h"

extern s32 D_80800AD0_bashoes;
extern s32 D_80800B4C_bashoes;
extern s32 D_80800B90_bashoes;
extern s32 D_80800BD4_bashoes;

void bashoes_setState(PlayerState*, s32);


s32 map_hasSectionFlag(s32);
void soundEffect_play(s32);
void comusic_setMode(s32);

s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);


s32 bashoes_getStructSize() 
{
    return sizeof(ba_shoes_s);
}

ShoeType bashoes_getType(PlayerState* self)
{
    return self->shoes->unk4;
}

s32 bashoes_entrypoint_2(PlayerState* self) {
	return self->shoes->unk10;
}

void bashoes_startTimer(PlayerState* self)
{
	bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, self->shoes->unk0);
	if (map_hasSectionFlag(0x800) != 0)
	{
		if (self->shoes->unk4 == 3)
		{
			soundEffect_play(0x2B);
		}
	}
	else
	{
		switch (self->shoes->unk4)
		{
		case 3:
			comusic_setMode(3);
			return;
		case 4:
			comusic_setMode(6);
			return;
		case 5:
			comusic_setMode(5);
			return;
		}
	}
}

void bashoes_stopTimer(PlayerState* self, s32 arg1) {
	_baalarm_free(self);
	func_800A0DB8(self, 1);
	if (arg1 != 0) {
		comusic_setMode(1);
		bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, 0.0f);
	}
}

void bashoes_startEffect(PlayerState* self, s32 arg1, s32 arg2, s32 arg3) {
	_baalarm_new(self);
	baflag_clear(self, arg1);
	func_800A0DB8(self, arg2);
	if (arg3 != 0) {
		bashoes_startTimer(self);
	}
}


void bashoes_updateTimer(PlayerState* self, s32 arg1)
{
	f32 sp24;
	f32 sp20;
	s32 var_a1;

	sp24 = bastatetimer_getPrevious(self, BA_STATE_TIMER_ID_3_TURBO_TALON);
	sp20 = bastatetimer_get(self, BA_STATE_TIMER_ID_3_TURBO_TALON);
	if (self->shoes->unk5 == 0) {
		_baalarm_update(self, sp24, sp20);
		if ((sp20 == 0.0f) && (sp24 != sp20) && (baflag_isFalse(self, BA_FLAG_14_LOSE_BOGGY_RACE) != 0))
		{
			if (player_getTransformation(self) == TRANSFORM_B_KAZOOIE)
			{
				var_a1 = 0x459D;
			}
			else
			{
				var_a1 = 0x3EB;
			}
			basfx_play(self, var_a1, 1.0f);
		}
	}
	if (baflag_isTrue(self, arg1) != 0)
	{
		baflag_clear(self, arg1);
		bashoes_startTimer(self);
		bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, self->shoes->unk0);
	}
	if ((bastatetimer_isDone(self, BA_STATE_TIMER_ID_3_TURBO_TALON) != 0) && (self->shoes->unk5 == 0)) {
		bashoes_setState(self, 2U);
	}
}

void bashoes_reset(PlayerState* self)
{
    bashoes_setState(self,0);
}
void bashoes_init(PlayerState* self) {
	s32 temp_v0;

	self->shoes->unk10 = 0;
	self->shoes->unk14 = 0.0f;
	self->shoes->unk5 = 0;
	self->shoes->unk8 = 0;
	self->shoes->unk4 = 0;
	if ((player_isSelected(self) != 0) && (func_8009EA4C() == 2))
	{
		temp_v0 = bs_getShoeType();
		if (temp_v0 != 0)
		{
			bashoes_setState(self, temp_v0);
			return;
		}
		bashoes_setState(self, 1U);
		return;
	}
	bashoes_setState(self, 1U);
}

void bashoes_setExpirySuppressed(PlayerState* self, s32 arg1)
{
	self->shoes->unk5 = arg1;
}

void bashoes_setState(PlayerState* self, s32 arg1)
{
	s32 prev_unk4 = self->shoes->unk4;
	switch (prev_unk4)
	{
	default:
		break;
	case 3:
		bashoes_stopTimer(self, arg1);
		break;
	case 4:
		bashoes_stopTimer(self, arg1);
		break;
	case 5:
		bashoes_stopTimer(self, arg1);
		break;

	}
	self->shoes->unk4 = arg1;
	switch (arg1)
	{
	default:
		break;
	case 1:
		func_8009ADF0(self, 0xD, 0);
		break;
	case 2:
		func_8009ADF0(self, 0xD, 1);
		break;
	case 3:
		func_8009ADF0(self, 0xD, 1);
		bashoes_startEffect(self, 0x10, 2, prev_unk4);
		break;
	case 4:
		func_8009ADF0(self, 0xD, 1);
		bashoes_startEffect(self, 0x37, 3, prev_unk4);
		break;
	case 5:
		func_8009ADF0(self, 0xD, 1);
		bashoes_startEffect(self, 0x38, 4, prev_unk4);
		break;

	}
	if (self->shoes->unk8 != NULL)
	{
		self->shoes->unk8(self, prev_unk4, arg1);
	}
}

void bashoes_setEffectCallback(PlayerState* self, s32 arg1) {
	self->shoes->unk8 = arg1;
}

void bashoes_setEffectUpdater(PlayerState* self, s32 arg1) {
	self->shoes->unkC = arg1;
}

s32 bashoes_isSplineTimerActive(PlayerState* self) {
	return self->shoes->unk14 > 0.0f ? 1 : 0;
}

void bashoes_setSplineTimer(PlayerState* self, f32 arg1) {
	self->shoes->unk14 = arg1;
}

void bashoes_entrypoint_11(PlayerState* self, s32 arg1) {
	self->shoes->unk10 = arg1;
}

void bashoes_setTargetYaw(PlayerState* self, f32 arg1) {
	self->shoes->unk0 = arg1;
}

void bashoes_updateState(PlayerState* self) {

	if (self->shoes->unkC != NULL)
	{
		self->shoes->unkC(self, self->shoes->unk4);
	}
	switch (self->shoes->unk4)
	{
	case 1:
		return;
	case 2:
		if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) != 0)
		{
			bashoes_setState(self, 3);
			return;
		}
		if (baflag_isTrue(self, 0x37) != 0)
		{
			bashoes_setState(self, 4);
			return;
		}
		if (baflag_isTrue(self, 0x38) != 0)
		{
			bashoes_setState(self, 5);
			return;
		}
		break;
	case 3:
		bashoes_updateTimer(self, 0x10);
		if (baflag_isTrue(self, 0x37) != 0)
		{
			bashoes_setState(self, 4);
			return;
		}
		if (baflag_isTrue(self, 0x38) != 0)
		{
			bashoes_setState(self, 5);
			return;
		}
		break;
	case 4:
		timer_reachedZero(&self->shoes->unk14);
		bashoes_updateTimer(self, 0x37);
		if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) != 0)
		{
			bashoes_setState(self, 3);
			return;
		}
		if (baflag_isTrue(self, 0x38) != 0)
		{
			bashoes_setState(self, 5);
			return;
		}
		break;
	case 5:
		bashoes_updateTimer(self, 0x38);
		if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) != 0)
		{
			bashoes_setState(self, 3);
			return;
		}
		if (baflag_isTrue(self, 0x37) != 0)
		{
			bashoes_setState(self, 4);
		}
		break;
	}
}

void bashoes_resetOutsideShoeState(PlayerState* self)
{
	s32 sp1C;
	s32 temp_v0;

	sp1C = bs_hasNextStateFlags(self, 0x80);
	temp_v0 = character_isDestroyingClockwork();
	if ((sp1C == 0) && (temp_v0 == 0))
	{
		bashoes_setState(self, 1);
	}
}

void bashoes_initActiveState(PlayerState* self)
{
	if (bs_hasPreviousStateFlags(self, 0x80) != 0)
		return;
	self->shoes->unk8 = NULL;
	self->shoes->unkC = 0;
	if (bashoes_getType(self) == 1)
	{
		if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS) != 0)
		{
			bashoes_setState(self, 3);
			return;
		}
		if (baflag_isTrue(self, 0x37) != 0)
		{
			bashoes_setState(self, 4);
			return;
		}
		if (baflag_isTrue(self, 0x38) != 0)
		{
			bashoes_setState(self, 5);
			return;
		}
		bashoes_setState(self, 2);
	}
}

void bashoes_spawnShoeEffect(PlayerState* self)
{
	f32 sp24[3];
	s32 sp20;

	sp20 = func_800B53A4(6);
	player_getCoords(self, sp24);
	func_800BABB8(sp20, sp24, sp24, 1.0f, &D_80800AD0_bashoes);
}

void bashoes_spawnJumpEffect(PlayerState* self)
{
	f32 sp24[3];
	s32 sp20;

	sp20 = func_800B53A4(0x1E);
	player_getCoords(self, sp24);
	func_800BABB8(sp20, sp24, sp24, 1.0f, &D_80800B4C_bashoes);
}

void bashoes_entrypoint_18(PlayerState* self)
{
	f32 sp24[3];
	s32 sp20;

	sp20 = func_800B53A4(0xA);
	func_80092E08(self, sp24);
	sp24[1] -= 30.0f;
	func_800BABB8(sp20, sp24, sp24, 1.0f, &D_80800B90_bashoes);
}

void bashoes_entrypoint_19(PlayerState* self)
{
	f32 sp24[3];
	s32 sp20;

	sp20 = func_800B53A4(0xA);
	func_80092E2C(self, sp24);
	sp24[1] -= 30.0f;
	func_800BABB8(sp20, sp24, sp24, 1.0f, &D_80800B90_bashoes);
}

void bashoes_spawnShoeDust(PlayerState* self)
{
	f32 sp3C[3];
	f32 sp30[3];
	f32 temp;
	f32 sp28;

	player_getCoords(self, sp30);

	sp28 = ml_map_f(baphysics_get_horizontal_velocity(self), 0.0f, 1000.0f, 10.0f, 50.0f);
	temp = activePlayer_getYaw();
	ml_getHorizontalOffsetByYaw(sp3C, temp, sp28);
	sp3C[1] = 0.0f;
	sp30[0] += sp3C[0];
	sp30[2] += sp3C[2];
	sp30[1] += sp3C[1];
	sp30[1] += 6.0f;
	particleEmitter_spawnFromCommands(sp30, NULL, 1.0f, 1, &D_80800BD4_bashoes);
}