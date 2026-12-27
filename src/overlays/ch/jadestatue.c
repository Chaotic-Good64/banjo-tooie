#include "ch/jadestatue.h"

extern ActorData D_80800310_chjadestatue;
extern ActorData D_80800358_chjadestatue;

void chjadestatue_collect(Actor*);

ActorData* chjadestatue_actor2B3_getActorData()
{
    return &D_80800310_chjadestatue;
}
s32 collectable_isCollected(s32, CollectableId);
s32 collectable_getCollected(CollectableId);
s32 actor_setCollision(Actor *, s32);

void chjadestatue_init(Actor *arg0) {
    s32 isCollected;
    s32 total;

    actor_setScale(arg0, 0.75f);
    isCollected = collectable_isCollected(arg0->unk74_7 - 0x32, TYPE_5_JADE_TOTEM);
    total = collectable_getCollected(TYPE_5_JADE_TOTEM);
    if (isCollected != 0 || total >= 0x14) {
        actorMarker_mark_delete(arg0->marker);
    }
    arg0->unk64_20 = 0;
    actor_setCollision(arg0, flag_getValue(0x680) == 0);
}

void chjadestatue_update(Actor* arg0) {
	arg0->rotation[1] -= time_getDelta() * 120.0f;
	func_80103110(arg0, 0U);
	if (arg0->unk64_20)
	{
		chjadestatue_collect(arg0);
		actorMarker_mark_delete(arg0->marker);
	}
}

void chjadestatue_draw(Actor* arg0, GraphicsBuffers* arg1)
{
	func_80101870(arg0, arg1);
	if (arg0->unk7C_12) {
		func_80103110(arg0, 1U);
	}
}

s32 chjadestatue_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{

		case EVENT_95_ACTOR_SPAWNED:
			actor_setFlags(arg0, 0x44);
			break;
		case EVENT_3E_ACTOR_TOUCHED:
			arg0->unk64_20 = 1;
			_subaddieDll_entrypoint_4(arg0, 1U);
			break;

		case 0x2C:
			actor_mark_delete(arg0);
			return 1;
		default:
			return 0;
	}
	return 1;
}

void chjadestatue_collect(Actor* arg0)
{
	s32 temp_v0;
	_fxsparkle_spawnAtPosition(arg0->position, 0xCU);
	collectable_collectItem((arg0->unk74_7) - 0x32, 5U);
	temp_v0 = collectable_getCollected(TYPE_5_JADE_TOTEM);
	func_800D24E8(0xEE, temp_v0, 0);
	comusic_restartTrack(0xEU, 0x3E80U);
	switch (temp_v0)
	{
	case 10:
		event_sendToActorsOfType(0x2B4, 7, 0);
		return;
	case 20:
		event_sendToActorsOfType(0x2B4, 7, 1);
		return;
	}
}

void chjadestatue_removeIfCollected(Actor* arg0)
{
	if (collectable_getCollected(TYPE_5_JADE_TOTEM) >= 0x14)
	{
		actor_mark_delete(arg0);
	}
}

void chjadestatue_updateProgress(Actor* arg0)
{
	s32 sp1C;
	s32 temp_v0;

	temp_v0 = collectable_getCollected(TYPE_5_JADE_TOTEM);
	sp1C = temp_v0;
	func_800D24E8(0xEE, temp_v0, 0);
	if (sp1C >= 0x14)
	{
		event_sendToActorsOfType(PROP_2B3_JADETOTEM, 0x2C, 0);
		actor_mark_delete(arg0);
	}
}

ActorData* chjadestatue_actor53C_getActorData()
{
    return &D_80800358_chjadestatue;
}
