#include "ch/boggy/fatboy.h"

typedef struct boggyBoyStruct1
{
	s16 unk0[3];
	s16 unk6;
	u32 unk8_31 : 1;
	u32 unk8_0 : 31;
	s16 unkC;
	u16 unkE;
	s32 unk10;
	s16 unk14;
	union {
		struct {
			s16 unk16;
		};
		struct {
			u8 unk16_7 : 1;
			u8 unk16_6 : 1;
			u8 unk16_5 : 1;
			u8 unk16_0 : 5;
			u8 unk17;
		};
	};
	s16 unk18[3];
	s16 unk1E;
	f32 unk20;
}boggyFatBoyStruct1;

void chboggyfatboy_setDialogState(Actor*, s32, s32);
void chboggyfatboy_initSpawn(Actor*);
void chboggyfatboy_updateFedState(Actor*, s32);
void chboggyfatboy_setTaxiState(Actor*, s32);
void chboggyfatboy_initExpression(Actor*);
s32 chboggyfatboy_hasProp(PropId);

void func_80105834(Actor*);
void _sudeflect_updateSphereCollisions(f32*, f32, f32, s32);
s32 actor_isAtPathEnd(Actor*);
void actor_mark_delete(Actor*);

f32 actor_turnToPositionWithEase(Actor*, f32*, f32, f32, f32);
void func_80105BAC(Actor*);
s32 _subaddietaxi_updateTransition(Actor*, s32);
s32 _subaddietaxi_loadLocation(Actor*, s32);
s32 _subaddietaxi_updateFall(Actor*, s32);
s32 _subaddietaxi_entrypoint_12(Actor*, s32);
s32 _subaddietaxi_updateFadeOut(Actor*, s32);
void _subaddietaxi_saveLocation(Actor*, s32);
void _subaddietaxi_entrypoint_14(Actor*, s32);
void chboggyfatboy_updateEatingEffects(Actor*);
void chboggyfatboy_playAnimationSounds(Actor*);
void chboggyfatboy_updatePosition(Actor*);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboggyfatboy_Anim;

s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2);
void chboggyfatboy_queueTaxiSpawn(s32 arg0, s32* arg1, u32 arg2, ActorMarker* arg3);
void chboggyfatboy_update(Actor* arg0);
void chboggyfatboy_followPath(Actor* arg0);
void chboggyfatboy_free(Actor* arg0);
s32 chboggyfatboy_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

void *D_80801120_chboggyfatboy[2] = {
    func_80800BA0_chboggyfatboy,
    chboggyfatboy_queueTaxiSpawn,
};

subaddiedialog_UnkStruct1 D_80801128_chboggyfatboy[4] = {
    { 513, -1, 1, 0 },
    { 0x601, -2, 2, 0 },
    { 0x400, 0x1110, 1, 0 },
    { 0xFFFEDFFF, 0x1222, 3, 0 },
};

s32 D_80801148_chboggyfatboy[3] = { 0x00130524, 0x000A00CC, 0x00000000 };

Struct_chboggyfatboy_Anim D_80801154_chboggyfatboy[17] = {
    { 0.0f, 0, 0 },
    { 4.9f, 0x246, 1 },
    { 0.75f, 0x247, 1 },
    { 0.75f, 0x247, 1 },
    { 4.9f, 0x246, 1 },
    { 0.75f, 0x247, 1 },
    { 0.75f, 0x247, 1 },
    { 0.75f, 0x247, 1 },
    { 4.9f, 0x246, 1 },
    { 4.9f, 0x246, 1 },
    { 4.9f, 0x246, 1 },
    { 4.9f, 0x246, 1 },
    { 4.9f, 0x246, 1 },
    { 4.9f, 0x246, 1 },
    { 5.0f, 0x248, 2 },
    { 4.9f, 0x246, 1 },
    { 0.0f, 0, 0 },
};

ActorData D_808011DC_chboggyfatboy = {
    /*0x0*/ 0x194,
    /*0x2*/ 0x142,
    /*0x4*/ 0x75B,
    /*0x6*/ 1,
    /*0x8*/ D_80801154_chboggyfatboy,
    /*0xC*/ chboggyfatboy_update,
    /*0x10*/ chboggyfatboy_followPath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x164,
    /*0x28*/ chboggyfatboy_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x5014,
    /*0x40*/ chboggyfatboy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80801224_chboggyfatboy = { 0, 0, 400, 61, 0, 14, 70, 60, 4 };
f32 D_80801234_chboggyfatboy[4] = { 180.0f, 140.0f, 140.0f, 80.0f };
s32 D_80801244_chboggyfatboy[3] = { 0x001304A4, 0x000A0140, 0x00000000 };
u32 D_80801250_chboggyfatboy[3] = { 0x00130417, 0x000D00E6, 0x01190000 };
u32 D_8080125C_chboggyfatboy[2] = { 0x0013040E, 0x00000000 };

s32 D_80801264_chboggyfatboy[11] = {
    0x001D09E3, 0x00150019, 0x00990022, 0x00380042, 0x0023002E, 0x002B0066, 0x0080002D, 0x012C0190,
    0x000B0014, 0x001E000A, 0x00000000,
};

u32 D_80801290_chboggyfatboy[4] = { 0x3DF5C28F, 0x3E8A3D71, 0x3ECCCCCD, 0xBF800000 };
s16 D_808012A0_chboggyfatboy[6] = { 0x0540, 0x042B, 0x0558, 0x0559, 0x0557, 0x0000 };
f32 D_808012AC_chboggyfatboy[4] = { 0.6f, 0.72f, 0.86f, -1.0f };
s32 D_808012BC_chboggyfatboy[4] = { 0x0021000D, 0x00D900F3, 0x00194E20, 0x5DC00000 };
s32 D_808012CC_chboggyfatboy[7] = { 0x00130486, 0x000D00C0, 0x00D90015, 0x000C00CC, 0x00330019, 0x6D607D00, 0x00000000 };
s32 D_808012E8_chboggyfatboy[4] = { 0x001305CA, 0x000D00D9, 0x00F30018, 0x00000000 };

s32* chboggyfatboy_getSpawnData(void) {
	return D_80801120_chboggyfatboy;
}

ActorData* chboggyfatboy_getActorData()
{
    return &D_808011DC_chboggyfatboy;
}

s32 chboggyfatboy_initAvailability(Actor* arg0)
{
	if (_chboggykids_shouldAppear(arg0) == 0)
	{
		actor_mark_delete(arg0);
		return 0;
	}
	(arg0->actorDataf)[3] = 270.0f;
	if (flag_getValue(FLAG_08E_PROGRESS_WW_GROGGY_RETURNED) != 0)
	{
		return 0;
	}
	return 1;
}

void chboggyfatboy_initItem(Actor* arg0) {
	_subaddieitem_init(&((boggyFatBoyStruct1*)actor_getAdditionalMem(arg0, 0U))->unkC, 0x3CAU, 0x190, 1);
}

void chboggyfatboy_update(Actor* arg0)
{
	boggyFatBoyStruct1* mem;
	s32 deflect;
	f32 sp4C[3];
	f32 sp40[3];
	s32 pad[4];
	s32 dialog;

	mem = actor_getAdditionalMem(arg0, 0);
	deflect = TRUE;
	if (actor_getAdditionalMem(arg0, 1)) {
		_suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
	}
	switch (arg0->unk70_10) {
	case 1:
		if (flag_getValue(FLAG_0BA_FTT_WW_GROGGY)) {
			if (flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED)) {
				arg0->unk74_30 = TRUE;
			} else if (chboggyfatboy_hasProp(0x3CA) && !player_isCachedWithinRange(arg0->position, 0x320)) {
				arg0->unk74_30 = FALSE;
			}
		}
		_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80801224_chboggyfatboy, D_80801128_chboggyfatboy, 4);
		break;
	case 5:
		ml_vec3s_to_vec3f(sp4C, mem->unk0);
		if (actor_turnToPositionWithEase(arg0, sp4C, 0.2f, 30.0f, 180.0f) < 40.0f) {
			func_80102424(arg0, 6);
		}
		break;
	case 6:
		ml_vec3s_to_vec3f(sp40, mem->unk0);
		arg0->unk54 = func_80102D78(arg0, sp40);
		func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
		actor_updateMovement(arg0, 0x1005);
		if (ml_vec3f_within_horizontal_distance(arg0->position, 100.0f, sp40)) {
			actor_startPath(arg0, mem->unk6, arg0->actorDataf[3], 1);
			func_80105BAC(arg0);
			func_80102424(arg0, 7);
		}
		break;
	case 9:
		deflect = FALSE;
		break;
	case 10:
		arg0->unk54 = func_80102D78(arg0, actorList_getFromMarker(arg0->unk3C)->position);
		func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
		deflect = FALSE;
		if (_subaddietaxi_updateTransition(arg0, 1)) {
			flag_setValueTrue(FLAG_08E_PROGRESS_WW_GROGGY_RETURNED);
			func_80102424(arg0, 0xC);
		}
		break;
	case 11:
		if (_subaddietaxi_updateFall(arg0, 1) && _subaddietaxi_loadLocation(arg0, 1)) {
			_subaddietaxi_entrypoint_14(arg0, 1);
			func_80102424(arg0, 0xD);
		}
		deflect = _subaddietaxi_entrypoint_12(arg0, 1);
		break;
	case 12:
		arg0->unk54 = func_80102D78(arg0, actorList_getFromMarker(arg0->unk3C)->position);
		func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
		if (!arg0->unk64_20 && event_sendToActor(actorList_getFromMarker(arg0->unk3C), 0x31, arg0->unk6C_9) > 0) {
			arg0->unk64_20 = TRUE;
		}
		break;
	case 13:
		if (_subaddietaxi_updateFadeOut(arg0, 1)) {
			func_80102424(arg0, 1);
			actor_enableCollision(arg0);
		}
		break;
	case 14:
		chboggyfatboy_updateEatingEffects(arg0);
		if (actor_isAnimStopped(arg0)) {
			chboggyfatboy_updatePosition(arg0);
			func_80102424(arg0, 5);
			_subaddieDll_entrypoint_4(arg0, 1);
		}
		break;
	case 15:
		if (_subaddieitem_updateInteraction(arg0, NULL, &mem->unkC)) {
			dialog = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? 0x1111 : 0x1095;
			flag_setValueTrue(FLAG_0BB_PROGRESS_WW_GROGGY_FED);
			_subaddiedialog_show(arg0->marker, dialog, 0xE, arg0->position, 0x3B);
			func_80102424(arg0, 4);
		}
		break;
	}
	if (mem->unk8_31 && timer_countDownRepeating(&mem->unk20, 1.4f)) {
		_subaddieaudioquick_playSound(arg0, arg0->position, D_80801148_chboggyfatboy);
	}
	chboggyfatboy_playAnimationSounds(arg0);
	_subaddietaxi_saveLocation(arg0, 1);
	if (deflect) {
		_sudeflect_updateCylinderCollisions(arg0->position, 100.0f, 0.0f, 70.0f, 0xA);
	}
}

void chboggyfatboy_followPath(Actor* arg0) 
{
	func_80105834(arg0);
	actor_playFootstep(arg0, 0);
	_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 50.0f, 0xA);
	if (actor_isAtPathEnd(arg0) != 0) 
	{
		if (flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) != 3) 
		{
			event_sendToActorsOfType(0x13F, 0x4F, 0);
		}
		actor_mark_delete(arg0);
	}
}

s32 chboggyfatboy_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	f32* pos;
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
	case 0x3E:
		chboggyfatboy_updateFedState(arg0, arg2);
		break;
	case 0x44:
		chboggyfatboy_setTaxiState(arg0, arg2);
		break;
	case 0x52:
		_gcdialogcamera_setScaledView(D_80801234_chboggyfatboy, arg0->scale);
		break;
	case 0x29:
		chboggyfatboy_initExpression(arg0);
		break;
	case 0x95:
		chboggyfatboy_initSpawn(arg0);
		arg0->unk74_30 = flag_getValue(FLAG_0BA_FTT_WW_GROGGY);
		break;
	case 0x2E:
		chboggyfatboy_setDialogState(arg0, split[0], split[1]);
		break;
	case 0xB8:
		switch (arg2 & 0xFFFF)
		{
		case 1:
			if (flag_getValue(FLAG_0BA_FTT_WW_GROGGY) != 0)
			{
				return chboggyfatboy_hasProp(0x3CA) ? 0x1093 : 0x1092;
			}
			return character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? 0x110F : 0x1091;
		case 2:
			if (flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED) != 0)
			{
				return 0x1096;
			}
			return chboggyfatboy_hasProp(0x3CA) ? 0x1093 : 0x1092;
		}
		break;
	case 0x2D:
		pos = arg0->position;
		_subaddieaudioquick_playSound(arg0, pos, D_80801244_chboggyfatboy);
		timedFunc_playSfxAtPosition(1.0f, 0x525U, 1.05f, 0x55F0U, pos, 200.0f, 3000.0f);
		break;
	case 0x30:
		return 3 - flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);
	case 0x2A:
		chboggyfatboy_freeExpression(arg0);
		break;
	default:
		return 0;
	}

	return 1;
}

void chboggyfatboy_setDialogState(Actor* arg0, s32 arg1, s32 arg2)
{
	boggyFatBoyStruct1* sp2C;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
	case 0x1093:
		_subaddiedialog_show(arg0->marker, 0x108BU, 0x4EU, arg0->position, 0x3DU);
		return;
	case 0x1095:
	case 0x1111:
		func_80102424(arg0, 1);
		return;
	case 0x108B:
		if (arg2 > 0) {
			func_80102424(arg0, 0xF);
			_subaddieitem_lockControls(&sp2C->unkC);
			return;
		}
		_subaddiedialog_show(arg0->marker, 0x1094U, 0xEU, arg0->position, 0x3DU);
		return;
	default:
		if (_subaddiedialog_findDialogOption(arg0, arg1, D_80801128_chboggyfatboy, 4) == 1)
		{
			flag_setValueTrue(FLAG_0BA_FTT_WW_GROGGY);
			if (chboggyfatboy_hasProp(0x3CA) != 0) {
				_subaddiedialog_show(arg0->marker, 0x1093U, 0xEU, arg0->position, 0x3DU);
				return;
			}
			func_800C01A8(0x64, 0);
			func_800C0850();
			func_80102424(arg0, 1);
			return;
		}
		func_80102424(arg0, 1);
		return;
	}
}

void chboggyfatboy_free(Actor* arg0)
{
    chboggyfatboy_freeExpression(arg0);
}

void chboggyfatboy_updatePosition(Actor* arg0)
{
	boggyFatBoyStruct1* sp1C;
	Actor* temp_v0;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	temp_v0 = actorList_getFromMarker(arg0->unk3C);
	sp1C->unk6 = temp_v0->actorData[5];
	ml_vec3f_to_vec3s(sp1C, temp_v0->actorData);
}

void chboggyfatboy_initSpawn(Actor* arg0)
{
	Actor* temp_v0;

	if (chboggyfatboy_initAvailability(arg0) == 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	if (_subaddietaxi_claimRouteAndSaveDestination(arg0, 1, &_chboggyfatboy_getSpawnData, 7) != 0)
	{
		chboggyfatboy_initItem(arg0);
		actor_setScale(arg0, 1.0f);
	}
	else
	{
		if (arg0->unk7A_5)
		{
			actor_mark_delete(arg0);
			return;
		}
		chboggyfatboy_initItem(arg0);
		actor_setScale(arg0, 1.0f);
	}
	temp_v0 = _subaddiefind_findActorByPropId(0x13F, 0);
	if (temp_v0 != NULL)
	{
		arg0->unk3C = temp_v0->marker;
	}
	else
	{
		arg0->unk3C = NULL;
	}
	if ((chboggyfatboy_hasProp(0x3CA) != 0) && (flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED) == 0))
	{
		flag_setValueFalse(FLAG_0BA_FTT_WW_GROGGY);
	}
	func_801088A8(arg0, 0x10002000, 0, 0);
}

void chboggyfatboy_updateFedState(Actor* arg0, s32 arg1) {
	if ((flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED) != 0) && (_subaddietaxi_isInteractionAllowed(arg0, 1) != 0)) {
		func_80102424(arg0, 9);
	}
}
void chboggyfatboy_queueTaxiSpawn(s32 arg0, s32* arg1, u32 arg2, ActorMarker* arg3)
{
	if (flag_getValue(FLAG_08E_PROGRESS_WW_GROGGY_RETURNED) == 0) 
	{
		_chbaddiesetup_addCallbackWithSixArgs(_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
	}
}

s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2)
{
	Actor* sp2C;

	sp2C = _subaddiefind_findActorByPropId(0x13F, 0);
	if (sp2C != NULL)
	{
		if (func_800CBC3C(arg1) == sp2C->unk70_25 - 1)
		{
			ml_vec3f_copy(arg2, sp2C->position);
			ml_translateAngleDist(arg2, sp2C->rotation[1] - 45.0f, 180.0f);
			return 2;
		}
	}
	func_800C05B8(0x1097, 1, NULL, NULL, 0, 0, 0);
	return 1;
}

void chboggyfatboy_setTaxiState(Actor* arg0, s32 arg1)
{
	f32 sp2C[3];
	Actor* sp28;

	actor_setScale(arg0, 1.0f);
	switch (taxi_getState(arg1))
	{
		case 1:
			func_80102424(arg0, 1);
			actor_enableCollision(arg0);
			return;
		case 3:
			_subaddietaxi_startFall(arg0, arg1, 0xB);
			return;
		case 4:
			sp28 = _subaddiefind_findActorByPropId(0x13F, 0);
			ml_vec3f_copy(sp2C, sp28->position);
			ml_translateAngleDist(sp2C, sp28->rotation[1] - 45.0f, 180.0f);
			actor_disableCollision(arg0);
			_subaddietaxi_startTransition(arg0, arg1, sp2C, 0xA);
			return;
		case 6:
			_subaddiefind_findActorByPropId(0x13F, 0);
			func_80102424(arg0, 0xC);
			actor_disableCollision(arg0);
			arg0->unk64_20 = 1;
			return;
	}
}
void chboggyfatboy_updateEatingEffects(Actor* arg0)
{
	boggyFatBoyStruct1* sp44;
	f32 sp38[3];
	f32 sp2C[3];

	sp44 = actor_getAdditionalMem(arg0, 0U);
	if (actor_isAnimAt(arg0, 0.8f) != 0)
	{
		sp44->unk8_31 = 1;
	}
	if ((_subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80801250_chboggyfatboy, D_80801290_chboggyfatboy) != 0) || (_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_8080125C_chboggyfatboy, 0.64f) != 0))
	{
		ml_vec3f_copy(sp38, arg0->position);
		sp38[1] += 120.0f;
		ml_vec3f_copy(sp2C, sp38);
		sp2C[1] -= 30.0f;
		particleEmitter_spawnFromCommands(sp38, sp2C, 1.0f, 8, D_80801264_chboggyfatboy);
	}
}
void chboggyfatboy_playAnimationSounds(Actor* arg0)
{
	if (actor_getAnimIndex(arg0) == 0x246) {
		if (actor_isAnimAt(arg0, 0.0f) != 0) {
			sfxsource_setSoundId(D_808012A0_chboggyfatboy[rand_iBounded(0, 5)]);
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808012BC_chboggyfatboy);
		}
		if (actor_isAnimAt(arg0, 0.5f) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808012CC_chboggyfatboy);
		}
		if (actor_findReachedAnimTime(arg0, D_808012AC_chboggyfatboy) != 0) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_808012E8_chboggyfatboy);
		}
	}
}
void chboggyfatboy_initExpression(Actor* arg0) {
	if (actor_getAdditionalMem(arg0, 1U) == NULL) {
		_suexpression_initActorData(arg0, 1U, 0x3D);
		_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 60.0f, 20.0f);
		_suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x3E8);
	}
}

void chboggyfatboy_freeExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

s32 chboggyfatboy_hasProp(PropId arg0) {
	u32 charIndex;

	charIndex = character_getActiveIndex();
	if (character_includedInTransformMask(charIndex, ALLOW_BK | ALLOW_BANJO) == 0) {
		return 0;
	}
	return character_getInventByProp(charIndex, arg0) > 0;
}