#include "ch/bottles/family.h"

void chbottlesfamily_setRouteDirection(Actor*);
s32 chbottlesfamily_startConfiguredDialog(Actor*, s32*);
void chbottlesfamily_stopCamera(Actor*);
s32 chbottlesfamily_tryStartDialogue(Actor*);
void chbottlesfamily_updateWalkingSound(Actor*);
s32 chbottlesfamily_handleEvent(Actor*, s32, s32);
void chbottlesfamily_handleDialogueEnded(Actor*, s32, s32);
void chbottlesfamily_startCamera(Actor*, s32, s32);
s32 chbottlesfamily_getExpressionId(Actor*);
void chbottlesfamily_setDialogueCamera(Actor*);
s32 chbottlesfamily_updateDialogCamera(Actor*, s32, u32);
void chbottlesfamily_startDialogCamera(Actor*, s32, s32);
void chbottlesfamily_switchCamera(Actor*, s32, s32);

typedef struct BottlesFamilyStruct1 {
	s32 unk0;
	u16 unk4;
	u16 unk6;
	s32 unk8;
	f32 unkC;
} BottlesFamilyStruct1;

extern u32 D_80800EB8_chbottlesfamily;
extern u32 D_80800ECC_chbottlesfamily;
extern s32 D_80800EDC_chbottlesfamily;
extern s32 D_80800EF8_chbottlesfamily;
extern s32 D_80800F04_chbottlesfamily;
extern s16 D_80800F08_chbottlesfamily;
extern u32 D_80800F20_chbottlesfamily;
extern s32 D_80800F2C_chbottlesfamily;
extern s16 D_80800F48_chbottlesfamily;
extern u32 D_80800F58_chbottlesfamily;
extern f32 D_80800F68_chbottlesfamily;
extern u32 D_80800F78_chbottlesfamily;
extern f32 D_80800F88_chbottlesfamily;
extern f32 D_80800F98_chbottlesfamily;
extern f32 D_80800FA8_chbottlesfamily;

extern ActorData D_80800DE0_chbottlesfamily;



ActorData* chbottlesfamily_actor43B_getActorData()
{
    return &D_80800DE0_chbottlesfamily;
}
extern ActorData D_80800E28_chbottlesfamily;
ActorData* chbottlesfamily_actor43C_getActorData()
{
    return &D_80800E28_chbottlesfamily;
}
extern ActorData D_80800E70_chbottlesfamily;
ActorData* chbottlesfamily_actor43D_getActorData()
{
    return &D_80800E70_chbottlesfamily;
}

void chbottlesfamily_initActor(Actor* arg0)
{
	actor_setScale(arg0, arg0->scale / 3.0f);
	arg0->unk64_20 = 1;
	if (_glcutDll_isSpecialCutsceneActive(arg0) != 0)
	{
		func_80102424(arg0, 5);
	}
}


void chbottlesfamily_updateAnimationEffects(Actor* arg0)
{
	_sudeflect_updateSphereCollisions(arg0->position, 50.0f * arg0->scale, 50.0f * arg0->scale, 0xA);
	_subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_80800EB8_chbottlesfamily, &D_80800ECC_chbottlesfamily);
	_suexpression_update(_suexpression_get(arg0), arg0->marker, 0U);
	if ((arg0->unk70_10) == 1)
	{
		chbottlesfamily_startConfiguredDialog(arg0, &D_80800EDC_chbottlesfamily);
	}
}

void chbottlesfamily_initRoute(Actor* arg0)
{
	BottlesFamilyStruct1* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	_subaddierouteDll_initSearchResult(arg0, temp_v0, arg0->position);
	temp_v0->unkC = rand_fBounded(2.5f, 5.0f);
	arg0->unk58 = rand_fBounded(5.0f, 10.0f);
	if (_glcutDll_isSpecialCutsceneActive() != 0)
	{
		func_80102424(arg0, 5);
	}
}

void chbottlesfamily_updateActor(Actor* arg0)
{
	BottlesFamilyStruct1* sp3C;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	_sudeflect_updateSphereCollisions(arg0->position, arg0->scale * 50.0f, arg0->scale * 50.0f, 0xA);
	_suexpression_update(_suexpression_get(arg0), arg0->marker, 0U);
	switch (arg0->unk70_10)
	{
	case 1:
		chbottlesfamily_updateWalkingSound(arg0);
		if ((chbottlesfamily_tryStartDialogue(arg0) == 0) && (timer_reachedZero_dupe(&arg0->unk58) != 0))
		{
			chbottlesfamily_setRouteDirection(arg0);
			return;
		}
	default:
		return;
	case 2:
		arg0->unk54 = func_8010CD28(arg0);
		func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
		return;
	case 3:
		if (timer_reachedZero(&sp3C->unkC) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800EF8_chbottlesfamily);
			sp3C->unkC = rand_fBounded(2.5f, 5.0f);
		}
		actor_playFootstep(arg0, 0);
		_subaddierouteDll_findOpenRouteDirection(arg0, sp3C, arg0->rotation[1], arg0->unk54, 200.0f, 0x401);
		_subaddierouteDll_updateRandomYaw(arg0, sp3C, sp3C->unk6, 7U, 0.7f, 8, 0xC);
		_subaddierouteDll_updateIdealYaw(arg0, sp3C, sp3C->unk6, 0.1f, 4.0f, 120.0f);
		arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], 200.0f, time_getDelta() * 300.0f);
		actor_updateMovement(arg0, 0x1305);
		if ((chbottlesfamily_tryStartDialogue(arg0) == 0) && (timer_reachedZero_dupe(&arg0->unk58) != 0))
		{
			func_80102424(arg0, 1);
			arg0->unk58 = rand_fBounded(5.0f, 10.0f);
			return;
		}
		break;
	case 4:
		actor_playFootstep(arg0, 0);
		func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
		if ((chbottlesfamily_tryStartDialogue(arg0) == 0) && (actor_isNearIdealYaw(arg0, 10.0f) != 0))
		{
			func_80102424(arg0, 3);
			return;
		}
		break;
	case 5:
		chbottlesfamily_updateWalkingSound(arg0);
		break;
	}
}

s32 chbottlesfamily_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
		case EVENT_95_ACTOR_SPAWNED:
			chbottlesfamily_handleEvent(arg0, arg1, arg2);
			_subaddierouteDll_cacheRouteNodes(arg0);
			break;
		default:
			return chbottlesfamily_handleEvent(arg0, arg1, arg2);
	}
	return 1;
}

s32 chbottlesfamily_tryStartDialogue(Actor* arg0)
{
	if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) != 0)
	{
		return 0;
	}
	if (flag_getValue(FLAG_1A5_UNK) != 0)
	{
		D_80800F08_chbottlesfamily = 0x1539;
	}
	else
	{
		D_80800F08_chbottlesfamily = 0x1501;
	}
	return chbottlesfamily_startConfiguredDialog(arg0, &D_80800F04_chbottlesfamily);
}

void chbottlesfamily_setRouteDirection(Actor* arg0)
{
	void* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	arg0->unk54 = arg0->rotation[1];

	if (_subaddierouteDll_findOpenRouteDirection(arg0, temp_v0, arg0->rotation[1], arg0->rotation[1] + 180.0f, 200.0f, 0x401) == 0)
	{
		func_80102424(arg0, 3);
	}
	else
	{
		func_80102424(arg0, 4);
	}
	arg0->unk58 = rand_fBounded(5.0f, 10.0f);
	arg0->actorDataf[3] = 0;
}

void chbottlesfamily_updateWalkingSound(Actor* arg0) {
	_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80800F20_chbottlesfamily, 0.08f);
}

void chbottlesfamily_updateCutsceneState(Actor* arg0) {
	if (_glcutDll_isSpecialCutsceneActive() != 0) {
		func_80102424(arg0, 5);
	}
}

void chbottlesfamily_updateAnimationSounds(Actor* arg0)
{
	f32* temp_s1;
	u8 var_a0;

	temp_s1 = arg0->position;
	_sudeflect_updateSphereCollisions(temp_s1, arg0->scale * 50.0f, arg0->scale * 50.0f, 0xA);
	_suexpression_update(_suexpression_get(arg0), arg0->marker, 0U);
	if ((arg0->unk70_10) == 1)
	{
		chbottlesfamily_startConfiguredDialog(arg0, &D_80800F2C_chbottlesfamily);
	}
	if (actor_findReachedAnimTime(arg0, &D_80800F68_chbottlesfamily) != 0)
	{
		var_a0 = arg0->unk5F;
		if (var_a0 == 0)
		{
			arg0->unk5F = _subaddieaudioquick_newSoundSource(arg0, temp_s1);
			var_a0 = arg0->unk5F & 0xFF;
		}
		sfxsource_playSoundList(var_a0, temp_s1, &D_80800F48_chbottlesfamily);
	}
	_subaddieaudioquick_playAtAnimTimes(arg0, temp_s1, &D_80800F58_chbottlesfamily, &D_80800F78_chbottlesfamily);
}

s32 chbottlesfamily_handleEvent(Actor* arg0, s32 arg1, s32 arg2)
{
	s32 sp1C;
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chbottlesfamily_handleDialogueEnded(arg0, split[0], split[1]);
			break;
		case 0x2F:
			chbottlesfamily_startCamera(arg0, split[0], split[1]);
			break;
		case 0x52:
			chbottlesfamily_setDialogueCamera(arg0);
			break;
		case 0x57:
			return chbottlesfamily_updateDialogCamera(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
		case EVENT_95_ACTOR_SPAWNED:
			sp1C = _suexpression_initActorData(arg0, 1U, chbottlesfamily_getExpressionId(arg0));
			_suexpression_setGazeAngleLimits(sp1C, 60.0f, 20.0f);
			_suexpression_setGazeRange(sp1C, 0x3E8);
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			modelRender_setAppendageVisibility(3, arg0->unk64_20);
			actor_preDraw(arg0);
			break;
		default:
			return 0;
	}
	return 1;
}

void chbottlesfamily_resetExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
void chbottlesfamily_handleDialogueEnded(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
	case 0x1503:
		chbottlesfamily_stopCamera(arg0);
		activePlayer_learnAbility(ABILITY_2B_AMAZE_O_GAZE_GOGGLES); //Give Amaze O Gaze
		func_800FC6B0(0xEU);
		break;

	case 0x1501:
		chbottlesfamily_stopCamera(arg0);
		_glcutDll_startCutscene(MAP_142_JV_JINJO_VILLAGE, 0x66U);
		break;

	default:
		if (arg0->unk6C_0)
		{
			chbottlesfamily_stopCamera(arg0);
		}
		break;
	}
	if ((u32)(arg0->unk6C_9) == 0x43C)
	{
		if (rand_percentChance(0.5f) != 0)
		{
			chbottlesfamily_setRouteDirection(arg0);
			return;
		}
		func_80101FDC(arg0, 1U);
		arg0->unk58 = rand_fBounded(5.0f, 10.0f) * 0.5f;
		return;
	}
	func_80101FDC(arg0, 1U);
}

void chbottlesfamily_startCamera(Actor* arg0, s32 arg1, s32 arg2)
{
	if (((arg1 == 0x1501) || (arg1 == 0x1539)) && (arg2 == 1) && (func_800C07F4() == 0))
	{
		chbottlesfamily_switchCamera(arg0, 4, 0x2020);
	}
}

s32 chbottlesfamily_startConfiguredDialog(Actor* arg0, s32* arg1)
{
	s32 sp1C;

	sp1C = _subaddiedialog_tryStartConfiguredDialog(arg0, (s32)arg0->position, arg1);
	if ((sp1C != 0) && (sp1C != 0x1208))
	{
		chbottlesfamily_startDialogCamera(arg0, 3, 0);
	}
	return sp1C != 0;
}

s32 chbottlesfamily_getExpressionId(Actor* arg0)
{

	switch (arg0->unk6C_9)
	{
		case 0x43C:
			return 0xB0;
		case 0x43D:
			return 0xB1;
		default:
			return 0xAF;
	}
}

void chbottlesfamily_setDialogueCamera(Actor* arg0)
{
	f32 sp2C[3];

	switch (arg0->unk6C_9)
	{
		case 0x43D:
			_gcdialogcamera_setScaledView(&D_80800F88_chbottlesfamily, arg0->scale);
			_gcdialogcamera_setFocusRotation(arg0->rotation);
			break;
		case 0x43C:
			ml_vec3f_assign_value(&sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
			_gcdialogcamera_setScaledView(&D_80800F98_chbottlesfamily, arg0->scale);
			_gcdialogcamera_setFocusRotation(&sp2C);
			break;
		case 0x43B:
			_gcdialogcamera_setScaledView(&D_80800FA8_chbottlesfamily, arg0->scale * 3.0f);
			_gcdialogcamera_setFocusRotation(arg0->rotation);
			break;
		default:
			break;
	}
	_gcdialogcamera_setFocusPosition(arg0->position);
}

s32 chbottlesfamily_updateDialogCamera(Actor* arg0, s32 arg1, u32 arg2)
{
	if (_gcdialogcamera_isDialogStateDifferent(arg1, (s32)arg2) != 0)
	{
		if ((arg0->unk6C_0) != 2)
		{
			chbottlesfamily_startDialogCamera(arg0, 2, 1);
		}
		return 2;
	}
	return 1;
}

void chbottlesfamily_stopCamera(Actor* arg0)
{
	if (arg0->unk6C_0) {
		_capod_entrypoint_3(0U);
		arg0->unk6C_0 = 0;
	}
}

void chbottlesfamily_startDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{

	switch (arg0->unk6C_0)
	{
		case 0:
			_capod_entrypoint_2(arg0->marker, 0x18U, 0);
		case 1:
			_capod_entrypoint_8(1);
			arg0->unk6C_0 = 2;
			chbottlesfamily_setDialogueCamera(arg0);
			_gcdialogcamera_updatePlayerCamera();
		case 2:
			_capod_entrypoint_7(arg1, arg2);
			return;
	}
}

void chbottlesfamily_switchCamera(Actor* arg0, s32 arg1, s32 arg2)
{

	switch (arg0->unk6C_0)
	{
		case 0:
			_capod_entrypoint_2(arg0->marker, 0x18U, arg2);
		case 2:
			arg0->unk6C_0 = 1;
		case 1:
			_capod_entrypoint_6(arg0->marker, arg1, arg2);
			return;
	}
}