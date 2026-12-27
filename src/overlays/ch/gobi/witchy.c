#include "ch/gobi/witchy.h"

void chgobiwitchy_handleDialogueEnded(Actor*, s32, s32);
void chgobiwitchy_startDialogue(Actor*);

extern s32 D_808003C0_chgobiwitchy;
extern f32 D_80800458_chgobiwitchy;
extern s32 D_80800468_chgobiwitchy;

extern ActorData D_80800410_chgobiwitchy;
ActorData* chgobiwitchy_getActorData()
{
    return &D_80800410_chgobiwitchy;
}
void chgobiwitchy_update(Actor* arg0)
{
	_suexpression_update(_suexpression_get(arg0), arg0->marker, 0U);
	_chgobicommon_playAnimationSounds(arg0);
	activePlayer_pushOutOfCylinder(arg0->position, 240.0f, 0.0f, 150.0f);
	switch (arg0->unk70_10)
	{
		case 2:
			break;
		case 1:
			chgobiwitchy_startDialogue(arg0);
			break;
		case 4:
			func_80105834(arg0);
			if (actor_isAtPathEnd(arg0) != 0)
			{
				actor_mark_delete(arg0);
				_capod_entrypoint_14();
				if (_gclevel_isLevelComplete(0x17U) != 0)
				{
					_glcutDll_startCutscene(MAP_127_HP_LAVA_SIDE, 0x47U);
				}
			}
			break;
		default:
			break;
	}
	if (arg0->unk70_10) {}
	_chbadshad_updateSkeletonShadow(arg0, 1, arg0->scale * 2.4f, 0);
}

s32 chgobiwitchy_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
	SUEXPRESSION_STRUCT_2* sp1C;
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chgobiwitchy_handleDialogueEnded(arg0, split[0], split[1]);
			break;
		case 0x52:
			_gcdialogcamera_setScaledView(&D_80800458_chgobiwitchy, arg0->scale);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			sp1C = _suexpression_initActorData(arg0, 1U, 0x38);
			_suexpression_setGazeAngleLimits(sp1C, 40.0f, 60.0f);
			_suexpression_setGazeJointWeights(sp1C, 1.0f, 1.0f);
			break;
		default:
			return 0;
	}
	return 1;
}

void chgobiwitchy_freeExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}

void chgobiwitchy_init(Actor* arg0)
{
	if (flag_getValue(FLAG_097_PROGRESS_WW_GOBI_FREED) != 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	actor_setPathSpeed(arg0, 500.0f);
	actor_setScale(arg0, 0.25f);
	arg0->unk94_16 = 1;
}

void chgobiwitchy_handleDialogueEnded(Actor* arg0, s32 arg1, s32 arg2)
{
	_capod_entrypoint_22();
	if (arg1 == 0x107B)
	{
		_suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
		func_80101FDC(arg0, 4U);
		_capod_entrypoint_13(arg0->marker, NULL, 1U, 0x2031U);
		return;
	}
	func_80101FDC(arg0, 1U);
}

void chgobiwitchy_startDialogue(Actor* arg0)
{
	s32 sp2C;

	sp2C = 0;
	if (flag_getValue(FLAG_097_PROGRESS_WW_GOBI_FREED) != 0)
	{
		if (func_800DB9B0() == 0)
		{
			character_setControlState(character_getActiveIndex(), 0);
			flag_setValueFalse(FLAG_087_UNK);
			_subaddiedialog_show(arg0->marker, 0x107BU, 0xEU, NULL, 0x38U);
			func_80101FDC(arg0, 3U);
			sp2C = 1;
		}
	}
	else
	{
		sp2C = _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)&D_80800468_chgobiwitchy, (s32)&D_808003C0_chgobiwitchy, 5);
	}
	if (sp2C != 0)
	{
		_capod_entrypoint_21(arg0->marker, NULL, 0xA, 0);
	}
}