#include "ch/attract.h"


typedef struct {
	u16 unk0;
	u8 unk2;
	u8 unk3;
	f32 unk4;
	f32 unk8;
	f32 unkC;
	s16 unk10;
	s16 unk12;
	f32 unk14;
	u8 unk18;
	u8 unk19;
	u8 unk1A;
	u8 unk1B;
}D_80800468_chattractUNK;

extern D_80800468_chattractUNK D_80800468_chattract[];
extern ActorData D_808004F4_chattract;
extern s32 B_80800540_chattract;
void chattract_spawnActor(s32);
ActorData* chattract_getActorData()
{
    return &D_808004F4_chattract;
}
void chattract_init(s32 arg0) 
{
}
void chattract_update(Actor* arg0)
{
	D_80800468_chattractUNK* temp_v0;

	if (arg0->unk54 != 0.0f)
	{
		arg0->rotation[1] += arg0->unk54 * time_getDelta();
	}
	if ((arg0->unk79_4) != 0)
	{
		if (!(arg0->unk79_0) && (timer_reachedZero(&arg0->unk58) != 0))
		{
			if (D_80800468_chattract[arg0->unk74_7].unk2 != 0)
			{
				_subaddiefade_startFadeIn(arg0);
			}
			else
			{
				_subaddiefade_setAlpha(arg0, 0xFF);
			}
			arg0->unk58 = D_80800468_chattract[arg0->unk74_7].unk4;
			arg0->unk79_4 = 0;
			func_80102424(arg0, (s32)(arg0->unk70_10));
		}
	}
	else if (!(arg0->unk79_0) && (timer_reachedZero(&arg0->unk58) != 0))
	{
		temp_v0 = &D_80800468_chattract[arg0->unk74_7];
		if (temp_v0->unk8 != 0.0f)
		{
			if (temp_v0->unk3 != 0)
			{
				_subaddiefade_startFadeOutAndHold(arg0);
			}
			else
			{
				_subaddiefade_setAlpha(arg0, 0);
			}
			arg0->unk58 = D_80800468_chattract[arg0->unk74_7].unk8;
			arg0->unk79_4 = 1;
			return;
		}
		if (temp_v0->unk3 != 0) {
			_subaddiefade_startFadeOut(arg0);
			return;
		}
		actor_mark_delete(arg0);
	}
}

void chattract_draw(Actor* arg0, GraphicsBuffers* arg1) {
	f32 sp3C[3];

	if (arg0->rotation[1] != 0.0f)
	{
		ml_vec3f_assign_value(sp3C, 0, arg0->rotation[1], 0);
		modelRender_setExtraRotation(sp3C);
	}
	modelRender_setEnvAlpha(arg0->alpha);
	modelRender_setPreDrawCallback(actor_preDraw, arg0);
	modelRender_drawOnScreen(arg1, arg0->position, 0.0f, arg0->scale, 0U, 1U, actor_setSecondaryModel(arg0->marker));
}

s32 chattract_eventHandler(Actor* arg0, s32 arg1, s32 arg2) {
	D_80800468_chattractUNK* sp24;

	switch (arg1)
        case EVENT_95_ACTOR_SPAWNED:
		{
			sp24 = &D_80800468_chattract[arg0->unk74_7];
			func_80103140(arg0, sp24->unk0, 0U);
			func_80102424(arg0, arg0->unk74_7);
			arg0->unk58 = sp24->unk4;
			arg0->scale = sp24->unkC;
			arg0->unk7A_14 = sp24->unk18;
			if (sp24->unk2 != 0)
			{
				_subaddiefade_startFadeIn(arg0);
			}
			arg0->position[0] = sp24->unk10;
			arg0->position[1] = sp24->unk12;
			arg0->unk54 = sp24->unk14;
			arg0->unk79_4 = 0;
			return 1;
		}
	return 0;
}

void chattract_queueSpawnActor(s32 arg0) {
    _chbaddiesetup_addCallbackWithArg(&_chattract_spawnActor, arg0);
}

void chattract_spawnActor(s32 arg0)
{
    Actor* temp_v0;

    temp_v0 = actor_spawnWithYaw_s32(0x4B5, &B_80800540_chattract, 0);
    if (temp_v0 != 0)
    {
        temp_v0->unk74_7 = arg0 + 1;
        temp_v0->marker->unk12_1 = 1;
        actorMarker_updateCounter();
    }
}