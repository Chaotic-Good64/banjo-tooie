#include "ch/weldarboss/fireball.h"

void chweldarbossfireball_spawnImpact(Actor*);
void func_80800404_chweldarbossfireball(Actor*);
extern s32 D_80800458_chweldarbossfireball;
extern u32 D_80800468_chweldarbossfireball;
extern u32 D_80800474_chweldarbossfireball;
extern s32 D_80800480_chweldarbossfireball;
extern f32 B_808004E0_chweldarbossfireball;
extern s32 D_808004C4_chweldarbossfireball;

extern ActorData D_80800410_chweldarbossfireball;


typedef struct {
    u8 pad0[0x34];
    void *tmem_raw_ptr;
} Struct_weld;

ActorData* chweldarbossfireball_getActorData()
{
    return &D_80800410_chweldarbossfireball;
}
void chweldarbossfireball_init(Actor* arg0)
{
	f32 sp30[2];

	arg0->actorData[7] = 0;
	arg0->unk50 = rand_fBounded(0.0f, 360.0f);
	_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800458_chweldarbossfireball);
	ml_getdiff_vec3f(&arg0->actorDataf[4], &arg0->actorDataf[0], arg0->position);
	ml_getAnglesBetween(arg0->position, &arg0->actorDataf[0], sp30);
	arg0->rotation[0] = -sp30[0];
	arg0->rotation[1] = sp30[1];
	ml_vec3f_set_length(&arg0->actorDataf[4], 1800.0f);
	arg0->actorData[7] = light_createNew();
	light_setNearFar(arg0->actorData[7], 500.0f, 800.0f);
}

void chweldarbossfireball_update(Actor* arg0)
{
	u32 temp_a0;
	u32* var_a1;

	arg0->unk50 += time_getDelta() * 500.0f;
	if (arg0->unk70_10 == 1)
	{
		if (actor_updateMovement(arg0, 0x400007) & 0x20)
		{
			chweldarbossfireball_spawnImpact(arg0);
		}
		func_80800404_chweldarbossfireball(arg0);
	}
	temp_a0 = arg0->actorData[7];
	if (temp_a0 != 0)
	{
		light_setPosition((s32)temp_a0, arg0->position);
		if (main_getFrameCountBits(1) != 0)
		{
			var_a1 = &D_80800474_chweldarbossfireball;
		}
		else
		{
			var_a1 = &D_80800468_chweldarbossfireball;
		}
		light_setColors((s32)arg0->actorData[7], var_a1);
	}
}
void chweldarbossfireball_freeLight(Actor* arg0)
{
	s32 temp_a1;

	temp_a1 = arg0->actorData[7];
	if (temp_a1 != 0)
	{
		light_free(temp_a1);
		arg0->actorData[7] = 0;
	}
}
void chweldarbossfireball_draw(Actor* arg0, GraphicsBuffers* arg1) {
	actor_setRenderSettings(arg0);
	func_800DF830(2);
	modelRender_drawModel(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x89D));
	actor_drawWithOnscreenEvent(arg0, arg1);
}
void chweldarbossfireball_drawBone(Actor* arg0, s32 arg1)
{
	s32 sp34;
	f32 sp28[3];
	f32 sp18[4];

	sp34 = subaddietaxi_newBoneTransform();
	actor_preDraw(arg0);
	func_800DF41C(sp34);
	ml_vec3f_assign_value(sp28, arg0->unk50, 0.0f, 0.0f);
	ml_quat_fromEulerYXZ(sp18, sp28);
	boneTransformList_setRotation(sp34, 0x2A, sp18);
}

s32 chweldarbossfireball_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
		case 0x40:
			chweldarbossfireball_spawnImpact(arg0);
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			chweldarbossfireball_drawBone(arg0, arg2);
			break;
		default:
			return 0;
	}
	if (arg2) {}
	return 1;
}

void chweldarbossfireball_spawnImpact(Actor* arg0)
{
	f32 sp54[3];
	f32 sp48[3];
	f32* var_a1;
	Actor* sp40;
	f32 sp34[3];

	sp40 = actorList_getFromMarker(arg0->unk3C);
	actor_getCenterPosition(arg0, sp54);
	ml_vec3f_copy(sp48, sp54);

	if (sp40 != NULL)
	{
		var_a1 = sp40->position;
	}
	else
	{
		var_a1 = &B_808004E0_chweldarbossfireball;
	}
	ml_translateAngleDist(sp48, ml_getYawBetween(arg0->position, var_a1), 60.0f);
	sp48[1] -= 40.0f;
	particleEmitter_spawnFromCommands(sp54, sp48, 1.0f, 0xA, &D_80800480_chweldarbossfireball);
	_subaddieaudioquick_playSound(arg0, arg0->position, &D_808004C4_chweldarbossfireball);
	if (arg0->actorData[7] != 0) {
		ml_vec3f_copy(&sp34, arg0->position);
		sp34[1] += 100.0f;
		light_setPosition((s32)arg0->actorData[7], &sp34);
		arg0->actorData[7] = _chlightfader_updateLight((s32)arg0->actorData[7], 1.4f, 1);
	}
	actor_disableCollision(arg0);
	actor_mark_delete(arg0);
}
void func_80800404_chweldarbossfireball(Actor* arg0) {

}
