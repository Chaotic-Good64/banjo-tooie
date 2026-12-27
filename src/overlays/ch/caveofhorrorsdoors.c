#include "ch/caveofhorrorsdoors.h"

void chcaveofhorrorsdoors_breakChain(Actor*);
GameFlag chcaveofhorrorsdoors_getBrokenFlag(Actor*);
extern s32 D_80800208_chcaveofhorrorsdoors;

extern ActorData D_808001C0_chcaveofhorrorsdoors;

void actor_mark_delete(Actor*);
void actor_setFlags(Actor*, s32);
void _subaddiefade_setColorFromIndex(Actor*);
void actor_enableMarkerCollision(Actor*);

ActorData* chcaveofhorrorsdoors_getActorData()
{
    return &D_808001C0_chcaveofhorrorsdoors;
}
void chcaveofhorrorsdoors_init(Actor* arg0)
{
	if (flag_getValue(chcaveofhorrorsdoors_getBrokenFlag(arg0)) != 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	actor_setFlags(arg0, 0x40);
	_subaddiefade_setColorFromIndex(arg0);
	actor_enableMarkerCollision(arg0);
}
s32 chcaveofhorrorsdoors_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
	f32 sp2C[3];

	switch (eventType)
	{
		case 0x40:
			ml_vec3f_copy(sp2C, arg0->position);
			sp2C[1] += 150.0f;
			ml_translateAngleDist(sp2C, arg0->rotation[1], -80.0f);
			_chexploder_queueAtPosition(arg0, sp2C, 7U);
			if ((s32)arg0->unk74_7 < 0x34)
			{
				character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
			}
			break;
		case 0x90:
			chcaveofhorrorsdoors_breakChain(arg0);
			break;
		default:
			return 0;
	}
	return 1;
}

void chcaveofhorrorsdoors_breakChain(Actor* arg0)
{
	_chexploder_setScaledCollisionRadius(actorList_getFromMarker(event_getPointerArg()), 0x3C);
	func_800C4AF0(arg0->position, &D_80800208_chcaveofhorrorsdoors);
	flag_setValueTrue(chcaveofhorrorsdoors_getBrokenFlag(arg0));
	actor_mark_delete(arg0);
}


GameFlag chcaveofhorrorsdoors_getBrokenFlag(Actor* arg0)
{
	return (arg0->unk74_7) + 0x65;
}