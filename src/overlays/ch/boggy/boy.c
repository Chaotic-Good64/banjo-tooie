#include "ch/boggy/boy.h"

typedef struct boggyBoyStruct1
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
}boggyBoyStruct1;

void chboggyboy_setDialogState(Actor*, s32, s32);
void chboggyboy_setPathPosition(Actor*);
void chboggyboy_startReturnDialog(Actor*, s32);
void chboggyboy_startProgressDialog(Actor*);
void chboggyboy_initExpression(Actor*);
void chboggyboy_freeExpression(Actor*);

s32 timer_countDownRepeating(f32 *, f32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);

typedef struct {
    u8 pad0[0x16];
    s16 sign : 1;
    s16 rest : 15;
} Struct_chboggyboy_86C_b;
typedef struct {
    u8 pad0[0x14];
    u32 pad14_15 : 17;
    u32 unk14_14 : 1;
    u32 unk14_13 : 1;
    u32 pad14_0 : 13;
} Struct_chboggyboy_86C;

void player_turnActorToward(Actor*, s32, s32);
f32 actor_turnToPositionWithEase(Actor*, f32*, f32, f32, f32);
void func_80105BAC(Actor*);
void _subaddiefx_updateParticles(Actor*, s32, s16*);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboggyboy_Anim;

void chboggyboy_update(Actor* arg0);
void chboggyboy_followPath(Actor *this);
void chboggyboy_free(Actor* arg0);
void chboggyboy_init(Actor* arg0);
s32 chboggyboy_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80800C00_chboggyboy[3] = {
    { 0x601, 0x1088, 1, 0 },
    { 0x601, 0x1089, 2, 0 },
    { 0xFFFEDFFF, 0x1222, 3, 0 },
};

s32 D_80800C18_chboggyboy[3] = { 0x00130524, 0x000A00CC, 0x00000000 };
s32 D_80800C24_chboggyboy[3] = { 0x00130525, 0x000D00F3, 0x010C0000 };

Struct_chboggyboy_Anim D_80800C30_chboggyboy[17] = {
    { 0.0f, 0, 0 },
    { 4.3f, 0x242, 1 },
    { 0.65f, 0x243, 1 },
    { 0.65f, 0x243, 1 },
    { 4.3f, 0x242, 1 },
    { 0.65f, 0x243, 1 },
    { 0.65f, 0x243, 1 },
    { 0.65f, 0x243, 1 },
    { 4.3f, 0x242, 1 },
    { 4.3f, 0x242, 1 },
    { 4.3f, 0x242, 1 },
    { 4.3f, 0x242, 1 },
    { 4.3f, 0x242, 1 },
    { 4.3f, 0x242, 1 },
    { 0.8f, 0xB7, 2 },
    { 4.3f, 0x242, 1 },
    { 0.0f, 0, 0 },
};

ActorData D_80800CB8_chboggyboy = {
    /*0x0*/ 0x192,
    /*0x2*/ 0x140,
    /*0x4*/ 0x759,
    /*0x6*/ 1,
    /*0x8*/ D_80800C30_chboggyboy,
    /*0xC*/ chboggyboy_update,
    /*0x10*/ chboggyboy_followPath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0x8C,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x120,
    /*0x28*/ chboggyboy_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chboggyboy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x5014,
    /*0x40*/ chboggyboy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80800D00_chboggyboy = { 184, 0, 400, 59, 0, 14, 0, 0, 4 };
f32 D_80800D10_chboggyboy[4] = { 160.0f, 140.0f, 140.0f, 70.0f };
s32 D_80800D20_chboggyboy[3] = { 0x001304A4, 0x000A0140, 0x00000000 };

ActorData* chboggyboy_getActorData()
{
    return &D_80800CB8_chboggyboy;
}
void chboggyboy_init(Actor* arg0)
{
	boggyBoyStruct1* temp_s1;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	if (_chboggykids_shouldAppear(arg0) == 0) 
	{
		actor_mark_delete(arg0);
		return;
	}
	(arg0->actorDataf)[3] = 300.0f;
	if (flag_getValue(FLAG_0B8_FTT_WW_MOGGY) == 0)
	{
		actor_disableCollision(arg0);
	}
	else
	{
		temp_s1->unk16_6 = 1;
	}
	_subaddieDll_updateActorSurface(arg0);
	_subaddierouteDll_initSearchResult(arg0, &temp_s1->unk8, arg0->position);
	temp_s1->unk14 = 0;
	chboggyboy_setPathPosition(arg0);
}

void chboggyboy_update(Actor* arg0)
{
	boggyBoyStruct1* mem;
	s32 timerDone;
	f32 sp4C[3];
	f32 sp40[3];

	mem = actor_getAdditionalMem(arg0, 0);
	timerDone = timer_reachedZero_dupe(&arg0->unk58);
	if (actor_getAdditionalMem(arg0, 1)) {
		_suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
	}
	switch (arg0->unk70_10) {
	case 1:
		if (!_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D00_chboggyboy, D_80800C00_chboggyboy, 3) && flag_getValue(D_80800D00_chboggyboy.DialogFlag) && timerDone) {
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
		_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D00_chboggyboy, D_80800C00_chboggyboy, 3);
		break;
	case 2:
		actor_playFootstep(arg0, 0);
		if (!_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800D00_chboggyboy, D_80800C00_chboggyboy, 3)) {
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
	case 14:
		_subaddiefx_updateParticles(arg0, -1, mem->unk18);
		if (actor_isAnimStopped(arg0)) {
			_subaddiefx_stopSound(arg0, mem->unk18);
			func_80102424(arg0, 4);
		}
		break;
	}
	if (((Struct_chboggyboy_86C *)mem)->unk14_14) {
		if (actor_getAnimIndex(arg0) == 0x243 && timer_countDownRepeating(&mem->unk20, 3.0f)) {
			_subaddieaudioquick_playSound(arg0, arg0->position, D_80800C24_chboggyboy);
		}
	} else if (((Struct_chboggyboy_86C_b *)mem)->sign && timer_countDownRepeating(&mem->unk20, 2.5f)) {
		_subaddieaudioquick_playSound(arg0, arg0->position, D_80800C18_chboggyboy);
	}
	_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 50.0f, 0xA);
}

s32 chboggyboy_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chboggyboy_setDialogState(arg0, split[0], (s16)arg2); //Ugly
			break;

		case 0x40:
			chboggyboy_startReturnDialog(arg0, arg2);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			_subaddierouteDll_cacheRouteNodes(arg0);
			break;
		case 0x29:
			chboggyboy_initExpression(arg0);
			break;
		case 0x52:
			_gcdialogcamera_setScaledView(D_80800D10_chboggyboy, arg0->scale);
			break;
		case 0x2D:
			_subaddieaudioquick_playSound(arg0, arg0->position, D_80800D20_chboggyboy);
			timedFunc_playSfxAtPosition(1.0f, 0x525U, 1.05f, 0x55F0U, arg0->position, 200.0f, 3000.0f);
			break;
		case 0x30:
			return 3 - flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);
		case 0x2A:
			chboggyboy_freeExpression(arg0);
			break;
		default:
			return 0;
	}
	return 1;
}

void chboggyboy_setDialogState(Actor* arg0, s32 arg1, s32 arg2)
{
	boggyBoyStruct1* sp24;
	s32 temp_v0_2;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case 0x108A:
			flag_setValueTrue(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED);
			event_sendToActorsOfType(0x13F, 0x23, 0);
			func_80102424(arg0, 5);
			_subaddieDll_entrypoint_4(arg0, 1U);
			chboggyboy_startProgressDialog(arg0);
			return;
		case 0x1098:
		case 0x1099:
			sp24->unk16_5 = 0;
			return;
		default:
			temp_v0_2 = _subaddiedialog_findDialogOption(arg0, arg1, D_80800C00_chboggyboy, 3);
			switch (temp_v0_2)
			{
				case 1:
					actor_enableCollision(arg0);
					sp24->unk16_6 = 1;
				case 2:
					actor_setIdealYaw(arg0, arg0->rotation[1] + 180.0f);
					func_80102424(arg0, 3);
					sp24->unk14 = 0;
					return;
				default:
					func_80102424(arg0, 1);
					return;
			}
			break;
	}
}

void chboggyboy_free(Actor* arg0)
{
	_subaddiefx_stopSound(arg0, ((boggyBoyStruct1*)actor_getAdditionalMem(arg0, 0U))->unk18);
	chboggyboy_freeExpression(arg0);
}

void chboggyboy_setPathPosition(Actor* arg0) {
	boggyBoyStruct1* sp24;
	f32 sp18[3];

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp24->unk6 = _glsplinefind_getIndexFromActorId(0x3A1U, &sp18);
	ml_vec3f_to_vec3s(sp24, sp18);
}

void chboggyboy_followPath(Actor *this) {
    boggyBoyStruct1 *mem = actor_getAdditionalMem(this, 0);

    if (((Struct_chboggyboy_86C_b *)mem)->sign && timer_countDownRepeating(&mem->unk20, 1.6f)) {
        _subaddieaudioquick_playSound(this, this->position, D_80800C18_chboggyboy);
    }
    if (this->unk70_10 == 0x10) {
        if (!((Struct_chboggyboy_86C *)mem)->unk14_13) {
            actor_mark_delete(this);
        }
        return;
    }
    func_80105834(this);
    _sudeflect_updateSphereCollisions(this->position, 100.0f, 50.0f, 10);
    actor_playFootstep(this, 0);
    if (actor_isAtPathEnd(this)) {
        if (((Struct_chboggyboy_86C *)mem)->unk14_13) {
            func_80102424(this, 0x10);
            this->unk64_16 = FALSE;
        } else {
            actor_mark_delete(this);
        }
    }
}

void chboggyboy_startReturnDialog(Actor* arg0, s32 arg1)
{
	boggyBoyStruct1* sp2C;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	_subaddiedialog_show(arg0->marker, 0x108AU, 0xEU, arg0->position, 0x3BU);
	func_80102424(arg0, 0xE);
	actor_disableCollision(arg0);
	sp2C->unk16_7 = 1;
	sp2C->unk16_6 = 0;
}

void chboggyboy_startProgressDialog(Actor* arg0) {
	u32 var_a1;
	boggyBoyStruct1* temp_v0;

	if (flag_countSet(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3)
	{
		var_a1 = 0x1099;
	}
	else
	{
		var_a1 = 0x1098;
	}
	_subaddiedialog_show(arg0->marker, var_a1, 0xFU, arg0->position, 0x3BU);
	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk16_5 = 1;
}
void chboggyboy_initExpression(Actor* arg0) 
{
	if (actor_getAdditionalMem(arg0, 1U) == NULL) 
	{
		_suexpression_initActorData(arg0, 1U, 0x3B);
		_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 60.0f, 20.0f);
		_suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x3E8);
	}
}

void chboggyboy_freeExpression(Actor* arg0) 
{
	if (actor_getAdditionalMem(arg0, 1U) != NULL) 
	{
		_suexpression_free(arg0, 1U);
	}
}
