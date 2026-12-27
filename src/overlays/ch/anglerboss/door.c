#include "ch/anglerboss/door.h"

extern ActorData D_80800110_changlerbossdoor;
ActorData* changlerbossdoor_getActorData()
{
    return &D_80800110_changlerbossdoor;
}
void changlerbossdoor_init(Actor* arg0)
{
	f32 sp3C[3];
	f32 sp30[3];
	s32 var_v1;

	var_v1 = flag_getValue(FLAG_1AF_RETRY_BOSS_LORD_WOO_FAK_FAK) != 0;
	if (var_v1 == 0)
	{
		var_v1 = _glcutDll_isSpecialCutsceneActive() != 0;
	}
	if (var_v1 != 0)
	{
		func_80101FDC(arg0, 1U);
	}
	actor_setScale(arg0, arg0->scale * 1.75f);
	arg0->unk70_0 = 1;
	ml_rotateOffsetRollPitchYaw(sp30, arg0->rotation, 0.0f, 500.0f, 0.0f);
	ml_getPitchYawFromVector(sp30, sp3C);
	if (_chdoormake_openToOffset(arg0, sp3C[1], sp3C[0], 500.0f, 0x802, -1) != 0)
	{
		_chdoormake_setMotionSpeed(arg0, 3.0f);
		_chdoormake_entrypoint_6(arg0, 0.8f);
		_chdoormake_setPreset(arg0, 5U);
	}
}