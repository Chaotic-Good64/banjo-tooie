#include "su/baddieskeleton.h"

UNKfunc_800DBEB0_ARG0* subaddieskeleton_getReferenceBuffer(Actor*);


typedef struct { u8 pad[0x7C]; u32 hi : 19; u32 b : 1; u32 lo : 12; } BF_w7C_12;


s32 subaddieskeleton_getBonePosition(Actor* arg0, s32 arg1, f32 arg2[3])
{
	f32 sp34[3];
	s32 sp30;

	sp30 = actor_getAnimMtxList(arg0);
	if (animMtxList_getSize(sp30) != 0)
	{
		if (animMtxList_getBonePosition(sp30, modelbin_getSkeleton(marker_loadModel(arg0->marker)), arg1, sp34) != 0)
		{
			ml_vec3f_apply_scale(sp34, arg0->scale);
			ml_rotateOffsetByRotation(sp34, arg0->rotation, sp34[0], sp34[1], sp34[2]);
			ml_vec3f_sum(arg2, sp34, arg0->position);
			return 1;
		}
	}
	else if (_dbskeleton_getBonePosition(modelbin_getSkeleton(marker_loadModel(arg0->marker)), arg1, sp34) != 0)
	{
		ml_vec3f_apply_scale(sp34, arg0->scale);
		ml_rotateOffsetByRotation(sp34, arg0->rotation, sp34[0], sp34[1], sp34[2]);
		ml_vec3f_sum(arg2, sp34, arg0->position);
		return 1;
	}
	return 0;
}

void subaddieskeleton_getReferencePosition(Actor* arg0, s32 arg1, f32 arg2[3]) {
	refPoints_getPosition(arg0->marker->unk4, arg1, arg2);
}
s32 subaddieskeleton_tryGetReferencePosition(ActorMarker* arg0, s32 arg1, f32 arg2[3])
{
	Actor* temp_v0;
	UNKfunc_800DBEB0_ARG0* temp_v0_2;

	temp_v0 = actorList_getFromMarker(arg0);
	if (temp_v0->unk7C_12)
	{
		temp_v0_2 = subaddieskeleton_getReferenceBuffer(temp_v0);
		if (temp_v0_2 != NULL)
		{
			refPoints_getPosition(temp_v0_2, arg1, arg2);
			return 1;
		}
	}
	return 0;
}

s32 subaddieskeleton_getReferenceOrActorPosition(ActorMarker* arg0, s32 arg1, f32 arg2[3])
{
	Actor* sp1C;
	UNKfunc_800DBEB0_ARG0* temp_v0_2;

	sp1C = actorList_getFromMarker(arg0);
	if (sp1C->unk7C_12)
	{
		temp_v0_2 = subaddieskeleton_getReferenceBuffer(sp1C);
		if (temp_v0_2 != NULL)
		{
			refPoints_getPosition(temp_v0_2, arg1, arg2);
			return 1;
		}
	}
	ml_vec3f_copy(arg2, sp1C->position);
	return 0;
}

UNKfunc_800DBEB0_ARG0* subaddieskeleton_getReferenceBuffer(Actor* arg0)
{
	if (arg0->marker->unk4 != NULL)
	{
		return arg0->marker->unk4;
	}
	else
	{
		return actor_hasDataFlags(arg0, 2) ? refPoints_getBuffer() : NULL;
	}
}