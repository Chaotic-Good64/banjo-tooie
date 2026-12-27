#include "ch/gobi/hailfire.h"

s32 chgobihailfire_startCutscene(Actor*, s32);

extern s32 D_80800818_chgobihailfire;

extern ActorData D_80800788_chgobihailfire;

s32 _glcutDll_isSpecialCutsceneActive();
void actor_mark_delete(Actor*);
void func_80102424(Actor*, s32);
void actor_setPathSpeed(Actor*, f32);
void actor_setScale(Actor*, f32);

ActorData* chgobihailfire_actor3E3_getActorData()
{
    return &D_80800788_chgobihailfire;
}
extern ActorData D_808007D0_chgobihailfire;
ActorData* chgobihailfire_actor500_getActorData()
{
    return &D_808007D0_chgobihailfire;
}
void chgobihailfire_init(Actor* arg0)
{
	if (_glcutDll_isSpecialCutsceneActive() != 0)
	{
		if (map_getCurrent() != MAP_129_HP_FIRE_TRAIN_STATION)
		{
			actor_mark_delete(arg0);
		}
		func_80102424(arg0, 4);
		actor_setPathProgressAndFacing(arg0, 1.0f);
	}
	else if (flag_getValue(FLAG_097_PROGRESS_WW_GOBI_FREED) == 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	actor_setPathSpeed(arg0, 500.0f);
	actor_setScale(arg0, 0.25f);
	arg0->unk94_16 = 1;
}

void chgobihailfire_update(Actor* arg0)
{

	_chgobicommon_playAnimationSounds();
	switch (arg0->unk70_10)
	{
		case 1:
			if (timer_reachedZero(&arg0->unk58) != 0)
			{
				_subaddiedialog_show(arg0->marker, 0x126EU, 4U, NULL, 0x38U);
			}
			if (arg0->unk58 == 0.0f)
			{
				func_80105834(arg0);
				if (actor_isAtPathEnd(arg0) != 0)
				{
					actor_mark_delete(arg0);
					if (arg0->unk64_20)
					{
						_glcutDll_setCutscene(0x129U, 0xEAU, 0x47U);
					}
					else
					{
						_glcutDll_startCutscene(MAP_129_HP_FIRE_TRAIN_STATION, 0x47U);
					}
				}
			}
			break;
		case 2:
			func_80105834(arg0);
			if (actor_isAtPathEnd(arg0) != 0)
			{
				flag_setValueTrue(FLAG_1C6_UNK);
				func_80102424(arg0, 3);
			}
			break;
		case 5:
			if ((_marker_getCharacterOnTop(arg0->marker) != -1) && (arg0->unk64_19))
			{
				if (!(arg0->unk74_30))
				{
					arg0->unk74_30 = 1;
					_subaddiedialog_show(arg0->marker, 0x12C3U, 4U, arg0->position, 0x38U);
				}
				func_80102424(arg0, 6);
				arg0->unk58 = 0.6f;
			}
			break;
		case 6:
			if ((_marker_getCharacterOnTop(arg0->marker) == -1) || !(arg0->unk64_19))
			{
				if (timer_reachedZero(&arg0->unk58) != 0)
				{
					func_80102424(arg0, 5);
				}
			}
			else
			{
				arg0->unk58 = 0.6f;
			}
			break;
		case 7:
			if (actor_isAnimStopped(arg0) != 0)
			{
				actorMarker_mark_delete(arg0->unk3C);
				arg0->unk3C = NULL;
				func_80102424(arg0, 5);
			}
			break;
		case 8:
			if (actor_isAnimStopped(arg0) != 0)
			{
				func_80102424(arg0, 5);
			}
			break;
	}
	_chbadshad_updateSkeletonShadow(arg0, 1, arg0->scale * 2.4f, 0);
	arg0->unk64_19 = 0;
}

s32 chgobihailfire_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	Actor* sp24;

	switch (arg1)
	{
		case 0x49:
			return chgobihailfire_startCutscene(arg0, arg2);
		case EVENT_3E_ACTOR_TOUCHED:
			arg0->unk64_19 = 1;
			if (activePlayer_getActionForTarget(arg0->marker) == 1)
			{
				if ((flag_getValue(FLAG_171_PHYSICAL_HFP_ChuffysEngineCooled) == 0) && (flag_getValue(FLAG_4F2_STATION_TRAIN_PARKED_IN_HFPL) != 0))
				{
					if ((arg0->unk70_10) != 7)
					{
						activePlayer_setControlsLocked(1);
						_capod_entrypoint_13(arg0->marker, NULL, 0x11U, 0U);
						if (func_800C064C() == 0x12C3)
						{
							func_800C067C(0x12C3);
						}
						_subaddiedialog_show(arg0->marker, 0x12C4U, 4U, arg0->position, 0x38U);
						_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800818_chgobihailfire);
						func_80102424(arg0, 7);
						func_80108B04(arg0, 0U);
						actor_disableCollision(arg0);
						flag_setValueTrue(FLAG_171_PHYSICAL_HFP_ChuffysEngineCooled);
					}
				}
				else if (arg0->unk70_10 != 8)
				{
					func_80102424(arg0, 8);
					_subaddieaudioquick_playSound(arg0, arg0->position, &D_80800818_chgobihailfire);
				}
			}
			break;

		case 0xB:
			if (arg2 == 0x11)
			{
				_subaddiedialog_show(arg0->marker, 0x12C6U, 0x44U, arg0->position, 0x42U);
				activePlayer_setControlsLocked(0);
				actor_enableCollision(arg0);
			}
			return 3;
		case 0x3D:
			sp24 = actor_spawnChild(0x500, &arg0);
			actor_setScale(sp24, arg0->scale);
			arg0->unk3C = sp24->marker;
			actor_setAnimTimer(arg0, 0.0f);
			break;
		default:
			break;
	}
	return 0;
}

s32 chgobihailfire_startCutscene(Actor* arg0, s32 arg1)
{
	s32 sp34;
	s32 sp30;
	s32 sp20;
	u32 var_a3;

	sp30 = flag_getValue(FLAG_1C6_UNK);
	sp34 = _glcutDll_isCutsceneActive(0x47U);
	switch (map_getCurrent())
	{
		case MAP_127_HP_LAVA_SIDE:
			sp20 = flag_getValue(FLAG_097_PROGRESS_WW_GOBI_FREED) != 0 && sp30 == 0 && func_800DB9B0() == 0;
			if (_glcutDll_isSpecialCutsceneActive() != 0)
			{
				actor_mark_delete(arg0);
				break;
			}
			func_80102424(arg0, 1);
			if (sp34 != 0)
			{
				arg0->unk64_20 = 1;
			}
			else
			{
				arg0->unk64_20 = 0;
			}
			if ((sp34 != 0) || (sp20 != 0))
			{
				var_a3 = 0x830;
				if (sp34 != 0)
				{
					var_a3 = 0x2830;
				}
				arg0->unk58 = 5.0f;
				_capod_entrypoint_13(arg0->marker, NULL, 0U, var_a3);
				return 1;
			}
			actor_mark_delete(arg0);
		default:
			return 0;
		case MAP_129_HP_FIRE_TRAIN_STATION:
			if (_glcutDll_isSpecialCutsceneActive() != 0)
			{
				return 0;
			}
			if (sp34 != 0)
			{
				func_80102424(arg0, 2);
				actor_setPathProgressPosition(arg0, 0.0f);
				_capod_entrypoint_13(arg0->marker, NULL, 1U, 0x2900U);
				return 1;
			}
			if (sp30 != 0)
			{
				func_80102424(arg0, 5);
				actor_setPathProgressPosition(arg0, 1.0f);
				actor_updateGroundShadow(arg0);
			}
			else
			{
				actor_mark_delete(arg0);
			}
			break;
	}
	return 0;
}