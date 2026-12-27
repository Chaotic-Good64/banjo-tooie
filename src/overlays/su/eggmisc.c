#include "common.h"
#include "gameflags.h"

s32 _egg_getTypeFromPropId(u32);
u32 character_getActiveIndex(void);
s32 egg_getInventoryId(s32 eggType);
void character_interruptWithValues(u32, s32, s32);
void actor_mark_delete(Actor *);
Actor *actorList_getFromMarker(ActorMarker *);
ActorData *actor_getActorData(Actor *);

void sueggmisc_playEggEffect(s32 arg0, s32 arg1);

s32 sueggmisc_isEggActor(ActorMarker *marker) {
    if (!marker->unk18_16) {
        return FALSE;
    }
    switch ((s32)marker->unk24_22) {
    case 0x16D:
    case 0x26C:
    case 0x26D:
    case 0x26E:
        return TRUE;
    case 0x26F:
    case 0x270:
        return actor_getActorData(actorList_getFromMarker(marker))->unk0 == marker->unk24_22;
    }
    return FALSE;
}

void sueggmisc_collectEgg(Actor *actor) {
    s32 type;
    s32 inventoryId;
    s32 character;

    type = _egg_getTypeFromPropId(actor->unk6C_9);
    sueggmisc_playEggEffect(actor->position, type);
    character = character_getActiveIndex();
    inventoryId = _egg_getInventoryId(type);
    character_interruptWithValues(character, inventoryId, 1);
    actor_mark_delete(actor);
}

void sueggmisc_playEggEffect(s32 arg0, s32 arg1) {
    _fxsparkle_spawnAtPosition(arg0, _gcegg_getEffectParticle(arg1));
    soundEffect_play(_gcegg_getEffectSound(arg1));
}

void sueggmisc_entrypoint_3(void) {
    flag_setValueTrue(FLAG3_A31_UNK);
}
