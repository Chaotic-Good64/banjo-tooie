#include "su/expression.h"

typedef struct SUEXPRESSION_STRUCT{
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
}SUEXPRESSION_STRUCT;

void suexpression_updateGaze(SUEXPRESSION_STRUCT_2*, ActorMarker*, f32*);
void suexpression_decayGazeOffset(SUEXPRESSION_STRUCT_2*, ActorMarker*);

extern SUEXPRESSION_STRUCT D_80800D60_suexpression[];
SUEXPRESSION_STRUCT* suexpression_getById(s32);


typedef struct { u8 pad0[0x94]; u32 pad_hi : 12; u32 unk94_19 : 2; u32 pad_lo : 18; } Struct_se20;


f32 suexpression_getTargetHeight(u8 arg0)
{
	SUEXPRESSION_STRUCT* temp_v0;
	if (arg0) {}
	temp_v0 = suexpression_getById(arg0);

	if (temp_v0 == NULL)
	{
		return 0.0f;
	}
	return temp_v0->unk0;
}
s32 suexpression_getBoneOverrideCapacity(u8 arg0)
{
	SUEXPRESSION_STRUCT* temp_v0;
	if (arg0) {}
	temp_v0 = suexpression_getById(arg0);
	if (temp_v0 == NULL)
	{
		return 0U;
	}
	return temp_v0->unk4;
}

void suexpression_getTargetPosition(u8 arg0, ActorMarker* arg1, f32 arg2[3])
{
	Actor* temp_v0;
	SUEXPRESSION_STRUCT* sp18;
	if (arg0) {}
	sp18 = suexpression_getById(arg0);
	temp_v0 = actorList_getFromMarker(arg1);
	if (sp18 == NULL)
	{
		actor_getCenterPosition(temp_v0, arg2);
		return;
	}
	if (sp18->unk2 != 0)
	{
		if (temp_v0->unk7C_12)
		{
			refPoints_getPosition((UNKfunc_800DBEB0_ARG0*)arg1->unk4, sp18->unk2, arg2);
			return;
		}
		arg2[0] = temp_v0->position[0];
		arg2[1] = temp_v0->position[1] + ((f32)sp18->unk0 * temp_v0->scale);
		arg2[2] = temp_v0->position[2];
		return;
	}
	arg2[0] = temp_v0->position[0];
	arg2[1] = temp_v0->position[1] + ((f32)sp18->unk0 * temp_v0->scale);
	arg2[2] = temp_v0->position[2];
}

void suexpression_getBufferSizes(s16 arg0, s32* arg1, s32* arg2, s32* arg3) {
	*arg3 = 0x14;
	*arg1 = _suexpressmorph_getDataSize(arg0);
	*arg2 = _suexpressjoint_getDataSize(arg0);
	*arg3 = (*arg3 + 3) & 0x7FFFFFFC;
	*arg1 = (*arg1 + 3) & 0x7FFFFFFC;
	*arg2 = (*arg2 + 3) & 0x7FFFFFFC;
}

void suexpression_updateAnimation(SUEXPRESSION_STRUCT_2* arg0, s16 arg1)
{
	s32 temp_v0;

	temp_v0 = arg0->unk2;
	if (temp_v0 != 0)
	{
		_suexpressmorph_setId((u8*)arg0 + temp_v0, arg1);
	}
	temp_v0 = arg0->unk0;
	if (temp_v0 != 0)
	{
		_suexpressjoint_setId((u8*)arg0 + temp_v0, arg1);
	}
}

void suexpression_resetMorph(SUEXPRESSION_STRUCT_2* arg0)
{
	s16 temp_v0;

	temp_v0 = arg0->unk2;
	if (temp_v0 != 0)
	{
		_suexpressmorph_entrypoint_4((u8*)arg0 + temp_v0);
	}
}

void suexpression_init(SUEXPRESSION_STRUCT_2* arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4)
{
	s16 temp_v0;
	s16 temp_v0_2;

	if (arg3 == 0)
	{
		arg0->unk2 = 0;
	}
	else
	{
		arg0->unk2 = arg2;
	}
	if (arg4 == 0)
	{
		arg0->unk0 = 0;
	}
	else
	{
		arg0->unk0 = (s16)(arg2 + arg3);
	}
	temp_v0 = arg0->unk2;
	if (temp_v0 != 0)
	{
		_suexpressmorph_init((u8*)arg0 + temp_v0, arg1);
	}
	temp_v0_2 = arg0->unk0;
	if (temp_v0_2 != 0)
	{
		_suexpressjoint_resetWeights((u8*)arg0 + temp_v0_2, arg1);
	}
	arg0->unk6 = 0;
	arg0->unk4 = 0;
	arg0->unkA = 0;
	arg0->unk8 = 0;
	arg0->unk10 = 0x4B;
	arg0->unk11 = 0x4B;
	arg0->unk12 = 1;
	arg0->unkE = 0;
	arg0->unk13 = 0;
	arg0->unkC = arg1;
}

SUEXPRESSION_STRUCT_2* suexpression_initActorData(Actor* arg0, s32 arg1, s16 arg2)
{
	SUEXPRESSION_STRUCT_2* sp2C;
	s32 sp28;
	s32 sp24;
	s32 sp20;

	suexpression_getBufferSizes(arg2, &sp28, &sp24, &sp20);
	sp2C = actor_resizeAdditionalMem(arg0, arg1, sp24 + sp28 + sp20);
	suexpression_init(sp2C, arg2, sp20, sp28, sp24);
	arg0->unk94_18 = arg1 + 1;
	return sp2C;
}

void suexpression_free(Actor* arg0, u32 arg1)
{
	if (actor_getAdditionalMem(arg0, arg1) != NULL)
	{
		actor_resizeAdditionalMem(arg0, arg1, 0U);
	}
	arg0->unk94_18 = 0;
}

void suexpression_reset(SUEXPRESSION_STRUCT_2* arg0) 
{
	arg0->unk12 = 0;
}

void suexpression_update(SUEXPRESSION_STRUCT_2* arg0, ActorMarker* arg1, f32* arg2)
{
	f32 sp2C[3];
	Actor* sp28;
	s16 temp_v0;

	temp_v0 = arg0->unk0;
	if (temp_v0 != 0)
	{
		_suexpressjoint_updateWeights(arg1, (u8*)arg0 + temp_v0, arg0->unk12);
	}
	temp_v0 = arg0->unk2;
	if (temp_v0 != 0)
	{
		_suexpressmorph_update((u8*)arg0 + temp_v0);
	}
	if ((arg0->unk4 != 0) || (arg0->unk6 != 0) || (arg0->unk8 != 0) || (arg0->unkA != 0))
	{
		if (arg2 != NULL)
		{
			suexpression_updateGaze(arg0, arg1, arg2);
		}
		else if (player_hasTarget() != 0 && arg0->unk13 == 0)
		{
			sp28 = actorList_getFromMarker(arg1);
			activePlayer_getBodyPointPosition(5, sp2C);
			if ((arg0->unkE == 0) || (ml_vec3f_distance_sq(sp28->position, sp2C) < SQ(arg0->unkE)))
			{
				suexpression_updateGaze(arg0, arg1, sp2C);
			}
			else
			{
				suexpression_decayGazeOffset(arg0, arg1);
			}
		}
		else
		{
			suexpression_decayGazeOffset(arg0, arg1);
		}
		if (arg0->unk13 == 1)
		{
			arg0->unk13 = 0U;
		}
	}
	arg0->unk12 = 1U;
}

void suexpression_drawMorph(SUEXPRESSION_STRUCT_2* arg0) {
	s16 temp_v0;

	temp_v0 = arg0->unk2;
	if (temp_v0 != 0) {
		_suexpressmorph_applyMorph((u8*)arg0 + temp_v0);
	}
}

void suexpression_setGazeAngleLimits(SUEXPRESSION_STRUCT_2* arg0, f32 arg1, f32 arg2) {
	arg0->unk6 = arg1;
	arg0->unkA = arg2;
}

void suexpression_getGazeAngles(SUEXPRESSION_STRUCT_2* arg0, f32* arg1, f32* arg2) {
	*arg1 = arg0->unk4;
	*arg2 = arg0->unk8;
}

void suexpression_setGazeJointWeights(SUEXPRESSION_STRUCT_2* arg0, f32 arg1, f32 arg2) {
	arg0->unk10 = 100.0f * arg1;
	arg0->unk11 = 100.0f * arg2;
}

void suexpression_updateGaze(SUEXPRESSION_STRUCT_2* arg0, ActorMarker* arg1, f32 arg2[3])
{
	f32 sp54;
	f32 sp50;
	f32 temp_f0;
	f32 var_f20;
	f32 sp3C[3];
	f32 var_f22;

	var_f22 = arg1->unk28_23;
	var_f20 = arg1->unk24_7;

	suexpression_getTargetPosition(arg0->unkC, arg1, sp3C);
	ml_getYawBetweenIfDistinct(sp3C, arg2, &sp54);
	var_f22 = ml_balancedNormalizeAngle_f(var_f22);
	sp54 = ml_wrapAngleNear_f(sp54, var_f22);
	if ((sp54 < (arg0->unk6 + var_f22)) && ((var_f22 - arg0->unk6) < sp54) && (arg0->unk6 != 0))
	{
		if (((arg0->unk4 + var_f22) < sp54) && (arg0->unk4 < arg0->unk6))
		{
			arg0->unk4 += (sp54 - (arg0->unk4 + var_f22)) * 0.1f;
		}
		if ((sp54 < (arg0->unk4 + var_f22)) && (-arg0->unk6 < arg0->unk4))
		{
			arg0->unk4 -= ((arg0->unk4 + var_f22) - sp54) * 0.1f;
		}
		sp50 = ml_getPitchBetween(sp3C, arg2);
		var_f20 = ml_balancedNormalizeAngle_f(var_f20);
		temp_f0 = ml_wrapAngleNear_f(sp50, var_f20);
		if ((temp_f0 < (arg0->unkA + var_f20)) && ((var_f20 - arg0->unkA) < temp_f0) && (arg0->unkA != 0))
		{
			if (((arg0->unk8 + var_f20) < temp_f0) && (arg0->unk8 < arg0->unkA))
			{
				arg0->unk8 += (temp_f0 - (arg0->unk8 + var_f20)) * 0.1f;
			}
			if ((temp_f0 < (arg0->unk8 + var_f20)) && (-arg0->unkA < arg0->unk8))
			{
				arg0->unk8 -= ((arg0->unk8 + var_f20) - temp_f0) * 0.1f;
			}
		}
		if ((((arg0->unkA * 1.5f) + var_f20) <= temp_f0) || (temp_f0 <= (var_f20 - (arg0->unkA * 1.5f))))
		{
			arg0->unk8 = (arg0->unk8 * 0.97f);
		}
	}
	temp_f0 = arg0->unk6 * 1.5f;
	if (((temp_f0 + var_f22) <= sp54) || (sp54 <= (var_f22 - temp_f0)))
	{
		arg0->unk4 *= 0.97f;
		arg0->unk8 *= 0.97f;
	}
}

void suexpression_decayGazeOffset(SUEXPRESSION_STRUCT_2* arg0, ActorMarker* arg1)
{
	arg0->unk4 *= 0.97f;
	arg0->unk8 *= 0.97f;
}

void suexpression_setGazeRange(SUEXPRESSION_STRUCT_2* arg0, s32 arg1) {
	arg0->unkE = arg1;
}

void suexpression_setPlayerGazeSuppression(SUEXPRESSION_STRUCT_2* arg0, s32 arg1) {
	arg0->unk13 = arg1;
}

void suexpression_applyJointRotation(SUEXPRESSION_STRUCT_2* arg0, Actor* arg1)
{
	s32 sp2C;
	s16 temp_v0_2;
	s16 temp_v0_3;

	sp2C = actor_getBoneOverrides(arg1->marker, suexpression_getBoneOverrideCapacity((u8)arg0->unkC));
	if (sp2C != 0)
	{
		temp_v0_2 = arg0->unk0;
		if (temp_v0_2 != 0)
		{
			_suexpressjoint_applyPose((u8*)arg0 + temp_v0_2, arg1);
		}
		temp_v0_3 = arg0->unk4;
		if ((temp_v0_3 != 0) || (arg0->unk6 != 0) || (arg0->unk8 != 0) || (arg0->unkA != 0))
		{
			boneList_addRotation((Unkfunc_800E0960_1*)sp2C, 0x12U, 1.0f, (-arg0->unk8 * arg0->unk11) * 0.01f, (temp_v0_3 * arg0->unk10) * 0.01f, 0.0f);
			boneList_addRotation((Unkfunc_800E0960_1*)sp2C, 1U, 1.0f, (-arg0->unk8 * (0x64 - arg0->unk11)) * 0.01f, (arg0->unk4 * (0x64 - arg0->unk10)) * 0.01f, 0.0f);
		}
	}
}

SUEXPRESSION_STRUCT_2* suexpression_get(Actor* arg0)
{
	SUEXPRESSION_STRUCT_2* var_v0;

	if (arg0->unk94_18 != 0)
	{
		return actor_getAdditionalMem(arg0, arg0->unk94_18 - 1);
	}
	else
		return NULL;
}

SUEXPRESSION_STRUCT* suexpression_getById(s32 arg0)
{
    u32 temp_v1;
    temp_v1 = arg0 - 0xC;
    if (temp_v1 >= 0xC6U)
    {
        return NULL;
    }
    return &D_80800D60_suexpression[temp_v1];
}