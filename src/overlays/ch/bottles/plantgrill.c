#include "ch/bottles/plantgrill.h"

extern ActorData D_808000F0_chbottlesplantgrill;

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);
void actor_setDrawListBit(Actor*, s32);
s32 _glcutDll_isCutsceneActive(u32);
void actor_mark_delete(Actor*);

ActorData* chbottlesplantgrill_getActorData()
{
    return &D_808000F0_chbottlesplantgrill;
}
void chbottlesplantgrill_initDoor(Actor* arg0)
{
	if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, arg0->scale * 250.0f, 0, -1) != 0)
	{
		_chdoormake_entrypoint_6(arg0, 1.0f);
		_chdoormake_setMotionSpeed(arg0, 3.0f);
		_chdoormake_setPreset(arg0, 5U);
		_chdoormake_entrypoint_12(arg0, 0, 0x65);
		_chdoormake_entrypoint_9(arg0, 0, 3, 0x2900);
	}
	actor_setDrawListBit(arg0, 0);
	if ((_glcutDll_isCutsceneActive(0x65U) == 0) && ((flag_getValue(FLAG_1A5_UNK) != 0) || (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) != 0)))
	{
		actor_mark_delete(arg0);
	}
}
