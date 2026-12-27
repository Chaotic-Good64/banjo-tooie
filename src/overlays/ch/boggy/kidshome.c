#include "ch/boggy/kidshome.h"

extern s32 D_808003C0_chboggykidshome;
extern s32 D_808003E8_chboggykidshome;
extern s32 D_80800408_chboggykidshome;
extern f32 D_80800540_chboggykidshome;
extern f32 D_80800550_chboggykidshome;
extern f32 D_80800560_chboggykidshome;
extern s32 D_80800570_chboggykidshome;
extern s32 D_80800580_chboggykidshome;
extern s32 D_80800590_chboggykidshome;
extern s16 D_808005A0_chboggykidshome[];
extern f32 D_808005AC_chboggykidshome;
extern s32 D_808005BC_chboggykidshome;
extern s32 D_808005CC_chboggykidshome;
extern s32 D_808005E8_chboggykidshome;

void chboggykidshome_updateDialogue(Actor*);
s32 chboggykidshome_getExpressionId(Actor*);
void chboggykidshome_updateAnimationSounds(Actor*);

extern ActorData D_80800468_chboggykidshome;
ActorData* chboggykidshome_actor41D_getActorData()
{
    return &D_80800468_chboggykidshome;
}
extern ActorData D_808004B0_chboggykidshome;
ActorData* chboggykidshome_actor3E4_getActorData()
{
    return &D_808004B0_chboggykidshome;
}
extern ActorData D_808004F8_chboggykidshome;
ActorData* chboggykidshome_actor34E_getActorData()
{
    return &D_808004F8_chboggykidshome;
}
void chboggykidshome_removeIfInactive(Actor* arg0)
{
	if ((flag_getValue(FLAG_1CD_UNK) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0))
	{
		actor_mark_delete(arg0);
	}
}

void chboggykidshome_update(Actor* arg0) 
{
	if ((arg0->unk70_10) == 1)
	{
		chboggykidshome_updateDialogue(arg0);
	}
	_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 50.0f, 0xA);
	_suexpression_update(_suexpression_get(arg0), arg0->marker, 0U);
	chboggykidshome_updateAnimationSounds(arg0);
}

void chboggykidshome_resetExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}

s32 chboggykidshome_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
	s32 sp1C;
	u32 temp_t8;

	switch (eventType)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_80102424(arg0, 1);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			sp1C = _suexpression_initActorData(arg0, 1U, chboggykidshome_getExpressionId(arg0));
			_suexpression_setGazeAngleLimits(sp1C, 60.0f, 20.0f);
			_suexpression_setGazeRange(sp1C, 0x3E8);
			break;
		case 0x52:
			switch (arg0->unk6C_9)
			{
				case 0x41D:
					_gcdialogcamera_setScaledView(&D_80800540_chboggykidshome, arg0->scale);
					break;
				case 0x3E4:
					_gcdialogcamera_setScaledView(&D_80800550_chboggykidshome, arg0->scale);
					break;
				case 0x34E:
					_gcdialogcamera_setScaledView(&D_80800560_chboggykidshome, arg0->scale);
					break;
			}
			break;
		default:
			return 0;
	}
	return 1;
}

void chboggykidshome_updateDialogue(Actor* arg0)
{
	switch (arg0->unk6C_9)
	{
		case 0x41D:
			_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800570_chboggykidshome, &D_808003C0_chboggykidshome, 5);
			break;
		case 0x3E4:
			_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800580_chboggykidshome, &D_808003E8_chboggykidshome, 4);
			break;
		case 0x34E:
			_subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800590_chboggykidshome, &D_80800408_chboggykidshome, 3);
			break;
	}
}

s32 chboggykidshome_getExpressionId(Actor* arg0) 
{
	if (arg0->unk6C_9 == 0x41D)
	{
		return 0x3B;
	}
	else if (arg0->unk6C_9 == 0x3E4)
	{
		return 0x3C;
	}
	else
	{
		return 0x3D;
	}
}

void chboggykidshome_updateAnimationSounds(Actor* arg0)
{
	if (actor_getAnimIndex(arg0) == 0x246)
	{
		if (actor_isAnimAt(arg0, 0.0f) != 0)
		{
			sfxsource_setSoundId(D_808005A0_chboggykidshome[rand_iBounded(0, 5)]);
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_808005BC_chboggykidshome);
		}
		if (actor_isAnimAt(arg0, 0.5f) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_808005CC_chboggykidshome);
		}
		if (actor_findReachedAnimTime(arg0, &D_808005AC_chboggykidshome) != 0)
		{
			_subaddieaudioquick_playSound(arg0, arg0->position, &D_808005E8_chboggykidshome);
		}
	}
}