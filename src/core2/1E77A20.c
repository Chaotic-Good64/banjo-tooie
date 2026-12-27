#include "core2/1E77A20.h"

s32 func_8009E130() 
{
    return 0xF4;
}

f32 player_getHitSphereRadius(PlayerState* self, s32 arg1) {
    return self->unk114->unk0[arg1].unk0;
}

void player_getHitSpherePosition(PlayerState* arg0, s32 arg1, f32* arg2)
{
	f32 sp7C[3];
	f32 sp70[3];
	f32 sp64[3];
	f32 sp58[3];
	f32 sp4C[3];
	f32 sp40[3];

	if (arg0->unk114->unk0[arg1].unk8 != 0)
	{
		((void (*)(PlayerState*, f32*, s32)) arg0->unk114->unk0[arg1].unk8)(arg0, sp7C, arg0->unk114->unk0[arg1].unk4);
	}
	else
	{
		player_getValidReferencePointPosition(arg0, sp7C, arg0->unk114->unk0[arg1].unk4);
		player_getCoords(arg0, sp64);
		player_getModelOffset(arg0, sp4C);
		ml_vec3f_add(sp64, sp4C);
		if (ml_vec3f_is_zero(sp7C) != 0)
		{
			ml_vec3f_copy(sp58, arg0->unk114->unk0[arg1].unkC);
			ml_vec3f_rotate_pitch(sp58, sp58, bapitch_get(arg0));
			ml_vec3f_rotate_yaw(sp58, sp58, yaw_get(arg0));
			ml_vec3f_sum(sp7C, sp64, sp58);
		}
		else
		{
			ml_getdiff_vec3f(sp58, sp7C, sp64);
			ml_vec3f_rotate_yaw(sp58, sp58, -yaw_get(arg0));
			ml_vec3f_rotate_pitch(sp58, sp58, -bapitch_get(arg0));
			ml_vec3f_copy(arg0->unk114->unk0[arg1].unkC, sp58);
		}
	}
	sp7C[1] += arg0->unk114->unk0[arg1].unk18;
	if (arg0->unk114->unk0[arg1].unk1C != 0.0f) {
		ml_rotateOffsetPitchYaw(sp70, arg0->unk114->unk0[arg1].unk20, ml_normalizeAngle_f(yaw_get(arg0) + arg0->unk114->unk0[arg1].unk24), 0.0f, 0.0f, arg0->unk114->unk0[arg1].unk1C);
		ml_vec3f_add(sp7C, sp70);
	}
	player_getMovementDelta(arg0, sp40);
	ml_vec3f_add(sp7C, sp40);
	ml_vec3f_copy(arg2, sp7C);
}

void func_8009E388(s32 arg0) 
{
}

void player_initHitSpheres(PlayerState* arg0) {
	s32 var_s0;
	BaUnknown114_2* temp;
	arg0->unk114->unkF0 = 0;
	for (var_s0 = 0; var_s0 < 3; var_s0++)
	{
		temp = &arg0->unk114->unk0[var_s0];
		temp->unk0 = 0.0f;
		temp->unk4 = 0;
		temp->unk8 = 0;
		temp->unk20 = 0.0f;
		temp->unk24 = 0.0f;
		temp->unk1C = 0.0f;
		temp->unk18 = 0.0f;
		ml_vec3f_clear(temp->unkC);
	}
	player_setHitSphereModelPoint(arg0, 0, 1);
	player_setHitSphereModelPoint(arg0, 1, 2);
	player_setHitSphereModelPoint(arg0, 2, 3);
	player_setHitSphereRadius(arg0, 0, 32.0f);
	player_setHitSphereRadius(arg0, 1, 28.0f);
	player_setHitSphereRadius(arg0, 2, 0);
}

void player_restoreHitSpheres(PlayerState* arg0)
{
	rare_memcpy(arg0->unk114, &arg0->unk114->unk0[3], 0x78);
	arg0->unk114->unkF0 = 0;
}

void player_saveHitSpheres(PlayerState* arg0)
{
	arg0->unk114->unkF0 = 1;
	rare_memcpy(&arg0->unk114->unk0[3], arg0->unk114, 0x78);
}

void player_setHitSpherePositionCallback(PlayerState* self, s32 arg1, void (*arg2)(PlayerState*, s32, s32)) {
    self->unk114->unk0[arg1].unk8 = arg2;
}

void player_setHitSphereAngledOffset(PlayerState* arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
	arg0->unk114->unk0[arg1].unk20 = arg2;
	arg0->unk114->unk0[arg1].unk24 = arg3;
	arg0->unk114->unk0[arg1].unk1C = arg4;
}

void player_setHitSphereHeightOffset(PlayerState* arg0, s32 arg1, f32 arg2) {
	arg0->unk114->unk0[arg1].unk18 = arg2;
}

void player_setHitSphereRadius(PlayerState* arg0, s32 arg1, f32 arg2) {
	arg0->unk114->unk0[arg1].unk0 = arg2;
	if (arg2 == 0.0f) {
		player_setHitSpherePositionCallback(arg0, arg1, NULL);
	}
}

void player_setHitSphereModelPoint(PlayerState* self, s32 arg1, s32 arg2) {
    self->unk114->unk0[arg1].unk4 = arg2;
}

s32 bs_getStructSize(void) 
{
    return sizeof(BanjoState);
}


void bs_setState(PlayerState *self, BanjoStateId nextState) {
    if (nextState != BS_STATE_0_INVALID) {
        self->state->next = nextState;
        if (bs_getStateEndFunc(self, self->state->current) != NULL) {
            bs_getStateEndFunc(self, self->state->current)(self);
        }
        self->state->previous = self->state->current;
        self->state->current = self->state->next;
        self->state->next = NULL;
        if (bs_getStateInitFunc(self, self->state->current) != NULL) {
            bs_getStateInitFunc(self, self->state->current)(self);
        }
    }
}

s32 bs_hasCurrentStateFlags(PlayerState* arg0, s32 arg1) {
	return bs_hasStateFlags(arg0, arg0->state->current, arg1);
}

s32 bs_hasNextStateFlags(PlayerState* arg0, s32 arg1) {
	return bs_hasStateFlags(arg0, arg0->state->next, arg1);
}

s32 bs_hasPreviousStateFlags(PlayerState* arg0, s32 arg1) {
	return bs_hasStateFlags(arg0, arg0->state->previous, arg1);
}

s16 bs_getInterruptType(PlayerState *self) {
    return self->state->unkC;
}

BanjoStateId bs_getCurrentState(PlayerState *self) {
    return self->state->current;
}

BanjoStateId bs_getNextState(PlayerState *self) {
    return self->state->next;
}

BanjoStateId bs_getPreviousState(PlayerState *self) {
    return self->state->previous;
}

s32 bs_matchesCurrentStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->current) == arg1;
}

s32 bs_matchesNextStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->next) == arg1;
}

s32 bs_matchesPreviousStateType(PlayerState* arg0, BanjoStateType arg1) {
	return bs_getStateType(arg0, arg0->state->previous) == arg1;
}

void bs_resetStates(PlayerState* self) {
    self->state->previous = BS_STATE_0_INVALID;
    self->state->current = BS_STATE_0_INVALID;
    self->state->next = BS_STATE_0_INVALID;
}

s32 bs_checkInterrupt(PlayerState* arg0, s32 arg1) {
	arg0->state->unkC = (s16)arg1;
	arg0->state->unkE = 1;
	if (func_8009CB44(arg0, arg0->state->current) != NULL)
	{
		func_8009CB44(arg0, arg0->state->current)(arg0);
	}
	return arg0->state->unkE;
}

void bs_setInterruptResponse(PlayerState* self, s32 arg1) {
    self->state->unkE = arg1;
}

void bs_stateUpdate(PlayerState* self)
{
	void (*updateFunc)(PlayerState*);

	updateFunc = bs_getStateUpdateFunc(self, self->state->current);
	if (updateFunc != NULL)
	{
		updateFunc(self);
	}
}