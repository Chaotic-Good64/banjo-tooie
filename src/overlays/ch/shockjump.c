#include "ch/shockjump.h"

extern ActorData D_808002B0_chshockjump;
extern s32 D_80800340_chshockjump;

ActorData* chshockjump_entrypoint_0() //Shock Spring Pad
{
    return &D_808002B0_chshockjump;
}
extern ActorData D_808002F8_chshockjump;
ActorData* chshockjump_entrypoint_1() //Flight Pad
{
    return &D_808002F8_chshockjump;
}
s32 chshockjump_updateEvent(s32 arg0, s32 arg1, s32 arg2)
{
	Actor* temp_v0;

	switch (arg1)
	{
	case 0x90:
		temp_v0 = actorList_getFromMarker(event_getPointerArg());
		_chexploder_setVelocityRange(temp_v0, 400.0f, 600.0f);
		_chexploder_setVerticalVelocityRange(temp_v0, -600.0f, -400.0f);
		break;
	case EVENT_91_ACTOR_STOOD_ON:
		character_checkInterrupt(arg2, 0x49U);
		break;
	default:
		return 0;
	}
	return 1;
}

s32 chshockjump_handleStandEvent(s32 arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
	case EVENT_91_ACTOR_STOOD_ON:
		character_checkInterrupt(arg2, 0x4AU);
		break;
	default:
		return 0;
	}
	return 1;
}

void chshockjump_spawnDebris(ActorMarker* arg0)
{
	Actor* temp_v0;

	temp_v0 = actorList_getFromMarker(arg0);
	_chexploder_queueModelAtPosition(temp_v0, 0x756, temp_v0->position, temp_v0->rotation[1], temp_v0->scale, 0xC);
	_subaddieaudioquick_playSound(temp_v0, temp_v0->position, &D_80800340_chshockjump);
}

void chshockjump_draw(Actor* arg0, GraphicsBuffers* arg1)
{
	AbilityId var_a0;
	s32 sp18;
	s32 var_a1;

	sp18 = _subaddiefade_getAlpha(arg0);
	if (arg0->unk6C_9 == PROP_210_SHOCK_SPRING_PAD)
	{
		var_a0 = ABILITY_0D_BK_SHOCK_SPRING_JUMP;
	}
	else
	{
		var_a0 = ABILITY_09_BK_FLYING;
	}
	if ((ability_getValue(var_a0) != 0) && (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK | ALLOW_KAZOOIE) != 0))
	{
		var_a1 = (s32)ml_moveTowards_f((f32)sp18, 255.0f, 5.0f);
	}
	else
	{
		var_a1 = (s32)ml_moveTowards_f((f32)sp18, 90.0f, 5.0f);
	}
	_subaddiefade_setAlphaClamped(arg0, var_a1);
	func_80101870(arg0, arg1);
}

void chshockjump_initSection(Actor* arg0)
{
	u32 temp_v0;
	temp_v0 = _subaddiesect_findSection(arg0);
	arg0->actorData[4] = temp_v0;
	if (temp_v0 == -1U)
	{
		if (arg0->unk74_7 != 0x33)
		{
			actor_snapToGround(arg0);
		}
	}
	else
	{
		_subaddiesect_snapToSection(arg0, (s32)arg0->actorData[4], arg0->unk74_7 != 0x33);
	}
	actor_setMarkerCollision(arg0, flag_getValue(FLAG2_661_UNK));
}
