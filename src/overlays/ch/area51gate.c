#include "common.h"
#include "gameflags.h"

extern ActorData D_80800290_charea51gate;
ActorData* charea51gate_getActorData()
{
    return &D_80800290_charea51gate;
}
void charea51gate_init(Actor *actor) {
    actor_getModelBoundingBox(actor, actor->actorDataf, &actor->actorDataf[4]);
    actor->actorDataf[6] = actor->actorDataf[2] + 40.0f;
    actor_setDrawListBit(actor, 2);
}

s32 rand_percentChance(f32);

void charea51gate_update(Actor *actor) {
    if (actor->unk7C_12 && rand_percentChance(0.15f)) {
        _chelectricfence_emitArc(actor, actor->actorDataf, &actor->actorDataf[4]);
    }
}

typedef struct {
    ActorMarker *marker;
} Struct_charea51gate_arg2;

void charea51gate_spawnExplosion(s32);

s32 charea51gate_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    ActorMarker *marker;
    f32 position[3];
    s32 electrify;
    s32 disable;

    switch (arg1) {
        case 0x3E:
            marker = ((Struct_charea51gate_arg2 *)&arg2)->marker;
            electrify = TRUE;
            actorMarker_getPosition(marker, position);
            if (marker->unk24_22 == 0) {
                if (!character_includedInTransformMask(marker->unk18_5, 0x8000)) {
                    character_tryActorDamageInterrupt(marker->unk18_5, 5, actor->marker, marker);
                } else {
                    electrify = main_getFrameCountBits(3) == 0;
                }
            }
            if (electrify) {
                _chelectricfence_spawnSpark(actor, position);
            }
            return 1;
        case 0x40:
            _chexploder_queueAtMarkerPosition(actor, &((Struct_charea51gate_arg2 *)&arg2)->marker->unk0->unk4, 2);
            break;
        case 0x90:
            charea51gate_spawnExplosion((s32)actor);
            break;
        case 0x95:
            disable = func_800F6438(character_getActiveIndex()) && !character_includedInTransformMask(character_getActiveIndex(), 0x8000);
            if (disable) {
                actor_clearFlags(actor, 1);
            } else {
                actor_addFlags(actor, 1);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

extern s32 D_808002D8_charea51gate;

void charea51gate_spawnExplosion(s32 arg0) {
    _chexploder_setScaledCollisionRadius(actorList_getFromMarker(event_getPointerArg()), 0x3C);
    _subaddieaudioquick_playSound(arg0, arg0 + 4, &D_808002D8_charea51gate);
    actor_mark_delete(arg0);
    flag_setValueTrue(FLAG_0A7_UNK);
}
