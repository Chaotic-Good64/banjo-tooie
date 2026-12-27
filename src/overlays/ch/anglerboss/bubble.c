#include "ch/anglerboss/bubble.h"


void changlerbossbubble_spawnPop(Actor*);
void changlerbossbubble_updatePosition(Actor*);

extern s32 D_80800618_changlerbossbubble;
extern s32 D_80800668_changlerbossbubble;

extern ActorData D_808005D0_changlerbossbubble;

f32 actorMarker_getClosestPoint(s32, f32*);

ActorData* changlerbossbubble_getActorData()
{
    return &D_808005D0_changlerbossbubble;
}
void changlerbossbubble_init(Actor* arg0) {
    f32 sp1C[3];

    actorMarker_getClosestPoint(arg0->marker, sp1C);
    ml_vec3s_clear(arg0->marker->unk1E);
    (arg0->actorDataf)[7] = 0.75f;
}

void changlerbossbubble_update(Actor* arg0) {
    s32 pad[2];
    ActorMarker* temp_a0;
    s32 sp30[3];
    s32 sp2C;

    arg0->unk58 += time_getDelta();
    ml_vec3s_clear(arg0->marker->unk1E);
    switch (arg0->unk70_10)
    {
    case 1:
        if (actor_updateMovement(arg0, 0x400007) & 0x20)
        {
            changlerbossbubble_spawnPop(arg0);
            return;
        }
        return;
    case 2:
        sp2C = character_getControllerIndex(arg0->unk6C_0);
        changlerbossbubble_updatePosition(arg0);
        controller_getFaceButtons(sp2C, sp30);
        if ((sp30[0] == 1) || (sp30[1] == 1))
        {
            arg0->actorData[1]++;
            if ((s32)arg0->actorData[1] >= 0xA)
            {
                character_checkInterrupt(arg0->unk6C_0, 0x70U);
                return;
            }
            character_checkInterrupt(arg0->unk6C_0, 0x7BU);
        }
        if (timer_reachedZero(arg0->actorDataf) != 0)
        {
            temp_a0 = arg0->unk3C;
            if (temp_a0 != NULL) {
                event_sendToActorByMarker(temp_a0, 0xA, 0);
            }
        }
        break;
    }
}

s32 changlerbossbubble_isValidTarget(s32 arg0)
{
    if (character_includedInTransformMask(arg0, ALLOW_BANJO | ALLOW_SUB | ALLOW_BK) == 0)
    {
        return 0;
    }
    if (character_isUncontrolled(arg0) == 0) {
        return 1;
    }
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO)
    {
        return 1;
    }
    return 0;
}

s32 changlerbossbubble_isValidTarget(s32 arg0);

typedef union {
    s32 i;
    ActorMarker *marker;
} Union_changlerbossbubble_arg;

s32 changlerbossbubble_eventHandler(Actor *actor, s32 event, Union_changlerbossbubble_arg arg2) {
    ActorMarker *marker;
    ActorMarker **temp;

    switch (event) {
        case 0x2C:
            changlerbossbubble_spawnPop(actor);
            break;
        case 0x3E:
            temp = &arg2.marker;
            marker = *temp;
            if (marker->unk24_22 == 0 && changlerbossbubble_isValidTarget(marker->unk18_5) && character_checkInterruptWithMarker(marker->unk18_5, 0x6F, actor->marker) == 2) {
                actor_disableCollision(actor);
                if (!marker->unk24_22) {
                }
                func_80101FDC(actor, 2);
                actor->actorDataf[0] = 3.0f;
                actor->unk6C_0 = marker->unk18_5;
                actor_setScale(actor, character_getBoundingSphere(actor->unk6C_0, actor->position) * 0.015f);
            } else {
                changlerbossbubble_spawnPop(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void changlerbossbubble_spawnPop(Actor* arg0)
{
    s32 sp3C;
    unkStruct800BA198* temp_v0_2;
    f32 temp_f20;

    _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800668_changlerbossbubble);
    sp3C = rand_iBounded(3, 4);
    temp_v0_2 = (unkStruct800BA198*)func_800B53A4(sp3C);
    temp_f20 = arg0->scale;
    func_800BABB8(temp_v0_2, arg0->position, arg0->position, 1.0f, &D_80800618_changlerbossbubble);
    particleEmitter_setMaxHeight(temp_v0_2, arg0->position[1] + 1000.0f);
    particleEmitter_setStartSizeRange(temp_v0_2, 0.25f * temp_f20, 0.6f * temp_f20);
    particleEmitter_setAlphaRange(temp_v0_2, 0.1f * temp_f20, 0.2f * temp_f20);
    particleEmitter_emitN(temp_v0_2, sp3C);
    actorMarker_mark_delete(arg0->marker);
}

void changlerbossbubble_updatePosition(Actor* arg0) {
    character_getBoundingSphere(arg0->unk6C_0, arg0->position);
}

void changlerbossbubble_updateCameraBillboard(Actor* arg0, s32 arg1) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp30[2];

    ml_vec3f_copy(sp38, arg0->position);
    camera_getCoords(sp44);
    ml_getAnglesBetween(sp38, sp44, sp30);
    ml_getOffsetFromRotation(sp44, sp30, 75.0f);
    ml_vec3f_add(sp38, sp44);
    sp30[0] = (func_80013970((ml_remainder_f(arg0->unk58, (arg0->actorDataf)[7]) / (arg0->actorDataf)[7]) * 360.0f) * 0.1f) + 1.0f;
    sp30[1] = (func_800138D0((ml_remainder_f(arg0->unk58, (arg0->actorDataf)[7]) / (arg0->actorDataf)[7]) * 360.0f) * 0.15f) + 1.0f;
    arg0->unk7C_12 = _chbubble_draw(arg1, &sp30[2], &sp30[0], arg0->scale, 0.0f);
}
