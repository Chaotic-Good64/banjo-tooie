#include "ch/billdrillboulder.h"

extern s32 D_80800618_chbilldrillboulder;
extern s32 D_80800684_chbilldrillboulder;
extern s32 D_808006F0_chbilldrillboulder;


GameFlag chbilldrillboulder_getFlag(Actor*);

extern ActorData D_80800540_chbilldrillboulder;
ActorData* chbilldrillboulder_actor10F_getActorData()
{
    return &D_80800540_chbilldrillboulder;
}
extern ActorData D_80800588_chbilldrillboulder;
ActorData* chbilldrillboulder_actor322_getActorData()
{
    return &D_80800588_chbilldrillboulder;
}
extern ActorData D_808005D0_chbilldrillboulder;
ActorData* chbilldrillboulder_actor3CF_getActorData()
{
    return &D_808005D0_chbilldrillboulder;
}
#include "gameflags.h"

extern void _spawnQueue_bundle_f32();

void chbilldrillboulder_spawnRewards(Actor *actor) {
    GameFlag flag;
    s32 is322;
    s32 pad;
    f32 playerPos[3];
    s32 bundleId;
    f32 spawnPos[3];

    flag = chbilldrillboulder_getFlag(actor);
    is322 = actor->unk6C_9 == 0x322;
    func_800BABB8(0, actor->position, actor->position, actor->scale, is322 ? &D_80800684_chbilldrillboulder : &D_80800618_chbilldrillboulder);
    _subaddieaudioquick_playSound(actor, actor->position, &D_808006F0_chbilldrillboulder);
    if (flag != 0) {
        flag_setValueTrue(flag);
        if (flag == FLAG_514_UNK) {
            if (actor->unk64_20) {
                ml_vec3f_copy(playerPos, actor->position);
                ml_translateAngleDist(playerPos, actor->rotation[1] - 70.0f, 450.0f);
                character_launchToPosition(character_getActiveIndex(), playerPos);
            }
            character_setControlsLocked(character_getActiveIndex(), 1);
            _capod_entrypoint_21(_subaddiefind_findActorByPropId(0x117, 0)->marker, NULL, 0x1D, 0);
            flag_setValueTrue(FLAG_05B_FTT_MT_DilbertaIntro);
        }
    }
    if (actor->unk6C_9 == 0x3CF) {
        bundleId = -1;
        switch (actor->unk74_7) {
        case 0x33:
            collectable_spawnItem(actor->unk6C_0, TYPE_4_CHEATO, actor->position, 0, NULL);
            break;
        case 0x34:
            bundleId = 2;
            break;
        case 0x35:
            bundleId = 0x15;
            break;
        case 0x36:
            bundleId = 0x16;
            break;
        case 0x37:
            bundleId = 0x17;
            break;
        case 0x38:
            collectable_spawnItem(actor->unk6C_0, TYPE_2_EMPTY_HONEYCOMB, actor->position, 0, NULL);
            break;
        }
        if (bundleId != -1) {
            ml_vec3f_copy(spawnPos, actor->position);
            spawnPos[1] += 0.5f * actor_getModelHeight(actor);
            _chbaddiesetup_addCallbackWithFourArgs(_spawnQueue_bundle_f32, bundleId, *(s32 *)&spawnPos[0], *(s32 *)&spawnPos[1], *(s32 *)&spawnPos[2]);
        }
    }
}

void chbilldrillboulder_spawnExplosion(Actor* actor)
{
	if ((actor->unk70_10 == 2) && (_subaddieDll_offsetBoundsIfNotTargeted(actor, 0xB) != 0))
	{
		actor_disableCollision(actor);
		_chexploder_queueAtPosition(actor, actor->position, 2U);
	}
}

void chbilldrillboulder_removeCollected(Actor* actor)
{
	GameFlag temp_v0;

	temp_v0 = chbilldrillboulder_getFlag(actor);
	if ((temp_v0 != FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) && (flag_getValue(temp_v0) != 0))
	{
		actor_mark_delete(actor);
		return;
	}
	if (actor->unk6C_9 == 0x3CF)
	{
		switch ((actor->unk74_7) - 0x32)
		{
		case 1:
			actor->unk6C_0 = _gspropctrl_entrypoint_12(_nodeprop_findByActorIdAndActorPosition(PROP_201_CHEATOPAGE_SPAWN, actor));
			if (collectable_isSpawned(actor->unk6C_0, TYPE_4_CHEATO) != 0)
			{
				actor_mark_delete(actor);
				return;
			}
			break;
		case 6:
			actor->unk6C_0 = _gspropctrl_entrypoint_12(_nodeprop_findByActorIdAndActorPosition(PROP_1F7_HONEYCOMB_SPAWN, actor));
			if (collectable_isSpawned(actor->unk6C_0, TYPE_2_EMPTY_HONEYCOMB) != 0)
			{
				actor_mark_delete(actor);
			}
			break;
		}
	}
}

typedef struct {
    u8 pad0[0x65];
    u8 pad65_5 : 3;
    u8 unk65_4 : 1;
    u8 pad65_0 : 4;
    u8 pad66[0xC];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chbilldrillboulder_3F0;
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chbilldrillboulder_3F0_arg2;

s32 chbilldrillboulder_updateEvent(Actor *actor, s32 arg1, Struct_chbilldrillboulder_3F0_arg2 arg2) {
    s32 temp;

    switch (arg1) {
        case 0x3F:
            temp = *(s32 *)&arg2;
            if (((Struct_chbilldrillboulder_3F0 *)actor)->unk72_10 != 2 && _subaddieDll_isPlayerTargetingActor(actor, temp)) {
                ((Struct_chbilldrillboulder_3F0 *)actor)->unk65_4 = 1;
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
            }
            break;
        case 0x40:
            actor_disableCollision(actor);
            _chexploder_queueAtPosition(actor, actor->position, 2);
            break;
        case 0x90:
            chbilldrillboulder_spawnRewards(actor);
            actor_mark_delete(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

GameFlag chbilldrillboulder_getFlag(Actor* actor)
{
	s32 temp_v1;

	if (actor->unk6C_9 == 0x3CF)
	{
		return FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG;
	}
	temp_v1 = (actor->unk74_7) - 0x33;
	if ((temp_v1 < 0) || (temp_v1 >= 0x1E))
	{
		return FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG;
	}
	return temp_v1 + 0x514;
}