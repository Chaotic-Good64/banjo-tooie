#include "ch/bad/beehive.h"

extern u8 D_8012762C;

typedef struct BADBEEHIVESTRUCT1 {
	s32 unk0;
	u16 unk4;
	u16 unk6;
	s32 unk8;
	s32 unkC;
	f32 unk10[3];
}BADBEEHIVESTRUCT1;

extern s32 D_80800ABC_chbadbeehive;
extern s32 D_80800AEC_chbadbeehive;
extern s32 D_80800AFC_chbadbeehive;
extern s32 D_80800B0C_chbadbeehive;
extern ActorData D_80800B1C_chbadbeehive;
extern f32 D_80800B64_chbadbeehive;
extern f32 D_80800B74_chbadbeehive;
extern Vec2f D_80800B90_chbadbeehive;
extern Struct_801026CC D_80800BD8_chbadbeehive;
extern s32 D_80800BE4_chbadbeehive;

void chbadbeehive_setState(Actor*, s32);
s32 chbadbeehive_isAttackReady(Actor*);

ActorData* chbadbeehive_getActorData()
{
    return &D_80800B1C_chbadbeehive;
}
f32 chbadbeehive_getAttackHeight(void)
{
	switch (D_8012762C)
	{
		case 19:
			return 420.0f;
		case 16:
			return 440.0f;
		case 15:
			return 460.0f;
		case 18:
			return 480.0f;
		case 20:
			return 500.0f;
		case 21:
			return 550.0f;
		case 22:
			return 600.0f;
		case 23:
			return 650.0f;
		case 24:
			return 700.0f;
		case 25:
			return 630.0f;
		case 26:
			return 700.0f;
		default:
			return 0.0f;
	}
}
void chbadbeehive_init(Actor* arg0)
{
	BADBEEHIVESTRUCT1* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	_subaddierouteDll_initSearchResult(arg0, sp24, arg0->position);
	arg0->actorDataf[3] = 0;
	arg0->actorDataf[5] = 0;
	ml_vec3f_copy(sp24->unk10, arg0->position);
	arg0->actorDataf[6] = chbadbeehive_getAttackHeight();
}
void chbadbeehive_playAnimationSounds(Actor* arg0)
{
	s32 sp2C;

	sp2C = 0;
	switch (actor_getAnimIndex(arg0))
	{
	case 0x1C7:
		if ((actor_isAnimAt(arg0, 0.48f) != 0) || (actor_isAnimAt(arg0, 0.98f) != 0))
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AEC_chbadbeehive);
		}
		if (actor_findReachedAnimTime(arg0, &D_80800B74_chbadbeehive) != 0)
		{
			sp2C = 1;
		}
		break;
	case 0x54:
		if (actor_findReachedAnimTime(arg0, &D_80800B64_chbadbeehive) != 0)
		{
			sp2C = 1;
		}
		break;
	}
	if (sp2C != 0)
	{
		sfxsource_stop(arg0->unk5F);
		sfxsource_setSfxId(arg0->unk5F, 0x447);
		sfxsource_setVolume(arg0->unk5F, 0x2EE0);
		sfxsource_setPitch(arg0->unk5F, actor_getAnimTimer(arg0) + 0.5f);
		sfxsource_setPosition(arg0->unk5F, arg0->position);
		sfxsource_set_fade_distances(arg0->unk5F, 300.0f, 1500.0f);
		sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
		sfxsource_play(arg0->unk5F);
	}
}
void chbadbeehive_update(Actor* arg0)
{
	BADBEEHIVESTRUCT1* sp3C;
	f32 sp38;
	f32 sp34;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	sp38 = func_800F3780(actor_getAnimTimer(arg0), &D_80800B90_chbadbeehive, 9);
	if (!arg0->unk7A_2)
	{
		timer_reachedZero(&arg0->unk58);
		switch (arg0->unk70_10)
		{
		case 1:
			if (arg0->unk64_29)
			{
				if (_subaddiejoy_updateStickMovement(arg0, NULL, 0) > 0.1f)
				{
					chbadbeehive_setState(arg0, 2);
				}
			}
			else if (chbadbeehive_isAttackReady(arg0) != 0)
			{
				chbadbeehive_setState(arg0, 2);
			}
			break;
		case 2:
			actor_setAnimDurationByDistance(arg0, D_80800BD8_chbadbeehive, arg0->actorDataf[3]);

			player_getCachedCoords(arg0->actorDataf);
			if (arg0->unk64_29)
			{
				sp34 = _subaddiejoy_updateStickMovement(arg0, &arg0->unk54, 3);
				arg0->actorDataf[3] = arg0->actorDataf[5];
				func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
				actor_moveWithScale(arg0, 0x205015U, sp34 * sp38);
				if (_subaddiejoy_updateStickMovement(arg0, NULL, 0) == 0.0f)
				{
					chbadbeehive_setState(arg0, 1);
				}
			}
			else
			{
				if (_subaddierouteDll_isUpdateFrame(arg0) != 0)
				{
					arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
					_subaddierouteDll_findOpenRouteDirection(arg0, sp3C, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
					sp3C->unkC = (s32)sp3C->unk6;
				}
				_subaddierouteDll_updateIdealYaw(arg0, sp3C, sp3C->unkC, 0.15f, 8.0f, 200.0f);
				arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], arg0->actorDataf[5], time_getDelta() * 400.0f);
				actor_moveWithScale(arg0, 0x305115U, sp38);
				if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (rand_percentChance(0.2f) != 0) && ((func_8010C9B0(arg0->position, 0x3E8U) == 0) || (actor_isWithinActiveRegion(arg0) == 0)))
				{
					chbadbeehive_setState(arg0, 3);
				}
			}
			break;
		case 3:
			actor_setAnimDurationByDistance(arg0, D_80800BD8_chbadbeehive, arg0->actorDataf[3]);
			if (chbadbeehive_isAttackReady(arg0) != 0)
			{
				chbadbeehive_setState(arg0, 2);
			}
			if (_subaddierouteDll_isUpdateFrame(arg0) != 0)
			{
				arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
				_subaddierouteDll_findOpenRouteDirection(arg0, sp3C, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
				sp3C->unkC = sp3C->unk6;
			}
			_subaddierouteDll_updateIdealYaw(arg0, sp3C, sp3C->unkC, 0.15f, 8.0f, 200.0f);
			arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], arg0->actorDataf[5], time_getDelta() * 400.0f);
			actor_moveWithScale(arg0, 0x305115U, sp38);
			if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (rand_percentChance(0.2f) != 0) && (position_isWithinRangeOf(arg0->position, 100.0f, sp3C->unk10) != 0))
			{
				chbadbeehive_setState(arg0, 1);
			}
			break;
		}
		if ((s32)arg0->unk70_10 < 4)
		{
			player_pushOutOfActorBody(arg0, arg0->position);
		}
		chbadbeehive_playAnimationSounds(arg0);
	}
}

s32 chbadbeehive_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	f32 sp34[3];
	Actor* sp30;
	switch (arg1)
	{
		case EVENT_95_ACTOR_SPAWNED:
			arg0->unk5F = sfxsource_new();
			_subaddierouteDll_cacheRouteNodes(arg0);
			break;
		case 0x40:
			ml_vec3s_to_vec3f(sp34, &((ActorMarker*)arg2)->unk0->unk4);
			sp34[1] = arg0->position[1];
			_chexploder_queueAtPosition(arg0, &sp34, 0x20U);
			break;
		case 0x90:
			sp30 = actorList_getFromMarker(event_getPointerArg());
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AFC_chbadbeehive);
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800B0C_chbadbeehive);
			particleEmitter_spawnFromCommands(arg0->position, NULL, arg0->scale, 1, &D_80800BE4_chbadbeehive);
			if (actor_setStorageState(arg0, 3) == 0)
			{
				actor_mark_delete(arg0);
			}
			_chexploder_setParticleEffect(sp30, 2U, 1.0f);
			_chexploder_setAppendageVisibility(sp30, 3, 2);
			break;

		case 0x1:
			chbadbeehive_setState(arg0, 2);
			break;
		case 0x2:
			if (_subaddieDll_updateSurfaceRegion(arg0) == 0)
			{
				if (actor_setStorageState(arg0, 1) == 0)
				{
					_subaddiefade_startFadeOut(arg0);
				}
			}
			else
			{
				chbadbeehive_setState(arg0, 3);
			}
			break;

		case EVENT_1F_ACTOR_ONSCREEN:
			actor_preDraw(arg0);
			modelRender_setAppendageVisibility(3, 2);
			break;
		case 0x38:
			event_setPointerArg(&D_80800ABC_chbadbeehive);
			return 4;
		default:
			return 0;
	}
	return 1;

}
void chbadbeehive_free(s32 arg0) 
{
}
void chbadbeehive_setState(Actor* arg0, s32 arg1) 
{
	BADBEEHIVESTRUCT1* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	func_80102424(arg0, arg1);
	switch (arg1)
	{
		case 2:
			arg0->actorDataf[5] = arg0->actorDataf[6];
			return;
		case 3:
			ml_vec3f_copy(arg0->actorDataf, sp24->unk10);
			arg0->actorDataf[5] = (arg0->actorDataf[5] * 0.5f);
		case 1:
			return;
	}
}
s32 chbadbeehive_isAttackReady(Actor* arg0)
{
	if (arg0->unk58 > 0.0f)
	{
		return 0;
	}
	if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (func_8010C9B0(arg0->position, 0x3E8U) != 0) && (_suchase_isNearestActor(arg0) != 0) && (actor_isWithinActiveRegion(arg0) != 0))
	{
		return 1;
	}
	return 0;
}