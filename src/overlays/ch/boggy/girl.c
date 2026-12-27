#include "ch/boggy/girl.h"

typedef struct boggyGirlStruct1
{
	s16 unk0[3];
	s16 unk6;
	s32 unk8;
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
}boggyGirlStruct1;

void chboggygirl_handleDialogueEvent(Actor*, s32, s32);
void chboggygirl_findPathStart(Actor*);
void chboggygirl_startReturnDialogue(Actor*);
void chboggygirl_initExpression(Actor*);
s32 chboggygirl_hasRequiredProp(PropId);

void player_turnActorToward(Actor*, s32, s32);
f32 actor_turnToPositionWithEase(Actor*, f32*, f32, f32, f32);
void func_80105BAC(Actor*);
s32 player_isCachedWithinRange(f32*, s32);
s32 _subaddieitem_updateInteraction(Actor*, s32*, void*);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboggygirl_Anim;

void chboggygirl_update(Actor* arg0);
void chboggygirl_followPath(Actor* arg0);
void chboggygirl_free(Actor* arg0);
void chboggygirl_init(Actor* arg0);
s32 chboggygirl_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80800C50_chboggygirl[3] = {
    { 0x601, -1, 1, 0 },
    { 0x601, -2, 2, 0 },
    { 0xFFFEDFFF, 0x1222, 3, 0 },
};

Struct_chboggygirl_Anim D_80800C68_chboggygirl[17] = {
    { 0.0f, 0, 0 },
    { 2.3f, 0x244, 1 },
    { 0.6f, 0x245, 1 },
    { 0.6f, 0x245, 1 },
    { 2.3f, 0x244, 1 },
    { 0.6f, 0x245, 1 },
    { 0.6f, 0x245, 1 },
    { 0.6f, 0x245, 1 },
    { 2.3f, 0x244, 1 },
    { 2.3f, 0x244, 1 },
    { 2.3f, 0x244, 1 },
    { 2.3f, 0x244, 1 },
    { 2.3f, 0x244, 1 },
    { 2.3f, 0x244, 1 },
    { 0.8f, 0xB7, 2 },
    { 2.3f, 0x244, 1 },
    { 0.0f, 0, 0 },
};

ActorData D_80800CF0_chboggygirl = {
    /*0x0*/ 0x193,
    /*0x2*/ 0x141,
    /*0x4*/ 0x75A,
    /*0x6*/ 2,
    /*0x8*/ D_80800C68_chboggygirl,
    /*0xC*/ chboggygirl_update,
    /*0x10*/ chboggygirl_followPath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0x8D,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x128,
    /*0x28*/ chboggygirl_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x30,
    /*0x32*/ 0,
    /*0x34*/ chboggygirl_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x5016,
    /*0x40*/ chboggygirl_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80800D38_chboggygirl = { 0, 0, 400, 60, 0, 14, 64, 0, 4 };
f32 D_80800D48_chboggygirl[4] = { 160.0f, 140.0f, 140.0f, 70.0f };
s32 D_80800D58_chboggygirl[3] = { 0x001304A4, 0x000A0140, 0x00000000 };

ActorData* chboggygirl_getActorData()
{
    return &D_80800CF0_chboggygirl;
}
void chboggygirl_init(Actor* arg0)
{
	boggyGirlStruct1* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	if (_chboggykids_shouldAppear(arg0) == 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	(arg0->actorDataf)[3] = 240.0f;
	_subaddieDll_updateActorSurface(arg0);
	_subaddierouteDll_initSearchResult(arg0, &sp24->unk8, arg0->position);
	_subaddieitem_init(&sp24->unk18, 0x3CBU, 0x190, 1);
	sp24->unk14 = 0;
	chboggygirl_findPathStart(arg0);
}

void chboggygirl_update(Actor* arg0)
{
	boggyGirlStruct1* mem;
	s32 timerDone;
	f32 sp4C[3];
	f32 sp40[3];
	s32 pad;

	mem = actor_getAdditionalMem(arg0, 0);
	if (flag_getValue(FLAG_0B9_FTT_WW_SOGGY) && chboggygirl_hasRequiredProp(0x3CB) && !player_isCachedWithinRange(arg0->position, 0x320)) {
		arg0->unk74_30 = FALSE;
	}
	timerDone = timer_reachedZero_dupe(&arg0->unk58);
	if (actor_getAdditionalMem(arg0, 1)) {
		_suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
	}
	switch (arg0->unk70_10) {
	case 1:
		if (!_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D38_chboggygirl, D_80800C50_chboggygirl, 3) && timerDone) {
			actor_setIdealYaw(arg0, arg0->rotation[1] + rand_fBounded(90.0f, 270.0f));
			func_80102424(arg0, 3);
			mem->unk14 = 0;
		}
		break;
	case 4:
		player_turnActorToward(arg0, 0xA, -1);
		break;
	case 3:
		func_80102BF8(arg0, 0.2f, 60.0f, 180.0f);
		if (actor_isNearIdealYaw(arg0, 15.0f)) {
			arg0->unk58 = rand_fBounded(8.0f, 12.0f);
			func_80102424(arg0, 2);
		}
		_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D38_chboggygirl, D_80800C50_chboggygirl, 3);
		break;
	case 2:
		actor_playFootstep(arg0, 0);
		if (!_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D38_chboggygirl, D_80800C50_chboggygirl, 3)) {
			_subaddierouteDll_updateRandomYaw(arg0, &mem->unk8, mem->unk14, 7, 0.7f, 8, 0xC);
			if (_subaddierouteDll_isUpdateFrame(arg0)) {
				_subaddierouteDll_findOpenRouteDirection(arg0, &mem->unk8, arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
				mem->unk14 = mem->unkE;
			}
			func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
			if (actor_updateMovement(arg0, 0x1305) & 4) {
				actor_setIdealYaw(arg0, arg0->rotation[1] + 180.0f);
				func_80102424(arg0, 3);
				mem->unk14 = 0;
			} else if (timerDone) {
				func_80102424(arg0, 1);
				arg0->unk58 = rand_fBounded(4.0f, 6.0f);
			}
		}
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
	case 15:
		if (_subaddieitem_updateInteraction(arg0, NULL, mem->unk18)) {
			_subaddiedialog_show(arg0->marker, 0x1090, 0xE, arg0->position, 0x3B);
			func_80102424(arg0, 4);
		}
		break;
	}
	_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 50.0f, 0xA);
}

s32 chboggygirl_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	s32 temp_t3;
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chboggygirl_handleDialogueEvent(arg0, split[0], split[1]);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			_subaddierouteDll_cacheRouteNodes(arg0);
			arg0->unk74_30 = flag_getValue(FLAG_0B9_FTT_WW_SOGGY);
			break;
		case 41:
			chboggygirl_initExpression(arg0);
			break;
		case 0x52:
			_gcdialogcamera_setScaledView(D_80800D48_chboggygirl, arg0->scale);
			break;
		case 0xB8:
			switch (arg2 & 0xFFFF)
			{
			case 1:
				if (flag_getValue(FLAG_0B9_FTT_WW_SOGGY))
				{
					return chboggygirl_hasRequiredProp(0x3CB) ? 0x108E : 0x108C;
				}
				return 0x108C;
			case 2:
				return chboggygirl_hasRequiredProp(0x3CB) ? 0x108E : 0x108C;
			}
			break;
		case 45:
			_subaddieaudioquick_playSound(arg0, arg0->position, D_80800D58_chboggygirl);
			timedFunc_playSfxAtPosition(1.0f, 0x525U, 1.05f, 0x55F0U, arg0->position, 200.0f, 3000.0f);
			break;
		case 48:
			return 3 - flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);
		case 42:
			chboggygirl_freeExpression(arg0);
			break;
		default:
			return 0;
	}

	return 1;
}

void chboggygirl_handleDialogueEvent(Actor* arg0, s32 arg1, s32 arg2)
{
	boggyGirlStruct1* sp2C;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case 0x1090:
			func_80102424(arg0, 5);
			_subaddieDll_entrypoint_4(arg0, 1U);
			flag_setValueTrue(FLAG_08D_PROGRESS_WW_SOGGY_RETURNED);
			chboggygirl_startReturnDialogue(arg0);
			event_sendToActorsOfType(0x13F, 0x23, 0);
			return;
		case 0x108F:
			actor_setIdealYaw(arg0, arg0->rotation[1] + 180.0f);
			func_80102424(arg0, 3);
			sp2C->unk14 = 0;
			return;
		case 0x108E:
			_subaddiedialog_show(arg0->marker, 0x108BU, 0x4EU, arg0->position, 0x3CU);
			return;
		case 0x108B:
			if (arg2 > 0)
			{
				func_80102424(arg0, 0xF);
				_subaddieitem_lockControls(&sp2C->unk18);
				return;
			}
			_subaddiedialog_show(arg0->marker, 0x108FU, 0xEU, arg0->position, 0x3CU);
			return;
		case 0x1098:
		case 0x1099:
			sp2C->unk16_6 = 0;
			return;
		default:
			switch (_subaddiedialog_findDialogOption(arg0, arg1, D_80800C50_chboggygirl, 3))
			{
				case 1:
					flag_setValueTrue(FLAG_0B9_FTT_WW_SOGGY);
					if (chboggygirl_hasRequiredProp(0x3CB) != 0) {
						_subaddiedialog_show(arg0->marker, 0x108EU, 0xEU, arg0->position, 0x3CU);
						return;
					}
					func_800C01A8(0x64, 0);
					func_800C0850();
				case 2:
					actor_setIdealYaw(arg0, arg0->rotation[1] + 180.0f);
					func_80102424(arg0, 3);
					sp2C->unk14 = 0;
					return;
				default:
					func_80102424(arg0, 1);
					return;
			}
			break;
	}
}

void chboggygirl_free(Actor* arg0)
{
    chboggygirl_freeExpression(arg0);
}

void chboggygirl_findPathStart(Actor* arg0)
{
	boggyGirlStruct1* sp24;
	f32 sp18[3];

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp24->unk6 = _glsplinefind_getIndexFromActorId(0x3A1U, sp18);
	ml_vec3f_to_vec3s(sp24, sp18);
}

void chboggygirl_followPath(Actor* arg0)
{
	boggyGirlStruct1* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	if ((arg0->unk70_10) == 0x10)
	{
		if (!(sp24->unk16_6))
		{
			actor_mark_delete(arg0);
		}
	}
	else
	{
		func_80105834(arg0);
		_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 50.0f, 0xA);
		actor_playFootstep(arg0, 0);
		if (actor_isAtPathEnd(arg0) != 0)
		{
			if (sp24->unk16_6)
			{
				func_80102424(arg0, 0x10);
				arg0->unk64_16 = 0;
				return;
			}
			actor_mark_delete(arg0);
		}
	}
}

void chboggygirl_startReturnDialogue(Actor* arg0) 
{
	boggyGirlStruct1* temp_v0;

	_subaddiedialog_show(arg0->marker, flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3 ? 0x1099 : 0x1098, 0xFU, arg0->position, 0x3CU);
	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk16_6 = 1;
}

void chboggygirl_initExpression(Actor* arg0) {
	if (actor_getAdditionalMem(arg0, 1U) == NULL) {
		_suexpression_initActorData(arg0, 1U, 0x3C);
		_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 60.0f, 20.0f);
		_suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x3E8);
	}
}

void chboggygirl_freeExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

s32 chboggygirl_hasRequiredProp(PropId arg0)
{
	u32 sp1C;
	u32 temp_v0;

	temp_v0 = character_getActiveIndex();
	sp1C = temp_v0;
	if (character_includedInTransformMask(temp_v0, ALLOW_BK | ALLOW_BANJO) == 0) {
		return 0;
	}
	return character_getInventByProp(sp1C, arg0) > 0;
}