#include "ch/anglerboss/flare.h"
void changlerbossflare_remove(Actor* actor);
void changlerbossflare_spawnParticles(Actor* actor);
void changlerbossflare_trackTarget(Actor* actor);
extern ActorData D_80800480_changlerbossflare;
extern s32 D_808004C8_changlerbossflare;
extern u32 D_808004DC_changlerbossflare;
extern u32 D_808004F4_changlerbossflare;
extern s32 D_80800500_changlerbossflare;
extern s32 D_8080053C_changlerbossflare;
extern s32 D_80800550_changlerbossflare;
ActorData* changlerbossflare_getActorData()
{
    return &D_80800480_changlerbossflare;
}

void changlerbossflare_init(Actor* actor)
{
    _subaddieaudioquick_playSound(actor, actor->position, &D_808004C8_changlerbossflare);
    actor_setCollisionScale(actor, 0.3f);
    actor->unk54s = light_createNew();
    actor->unk70_0 = 1;
}

void changlerbossflare_update(Actor* actor)
{
    _subaddieaudioloop_update(actor, actor->position, 1U, &D_808004DC_changlerbossflare);
    ((actor->actorDataf)[0]) += (time_getDelta() * 300.0f);
    if ((actor->unk70_10) == 1)
    {
        light_setNearFar(actor->unk54s, actor->scale * 400.0f, actor->scale * 1000.0f);
        light_setColors(actor->unk54s, &D_808004F4_changlerbossflare);
        light_setPosition(actor->unk54s, actor->position);
        changlerbossflare_spawnParticles(actor);
        changlerbossflare_trackTarget(actor);
        if (actor_updateMovement(actor, 0x400007) & 0x20)
        {
            changlerbossflare_remove(actor);
        }
    }
}

s32 changlerbossflare_eventHandler(Actor* actor, s32 eventType, s32 arg2)
{
    switch (eventType)
    {
        case 0x40:
        {
            changlerbossflare_remove(actor);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

void changlerbossflare_remove(Actor* actor)
{
    if (actor->unk54s != 0)
    {
        actor->unk54s = _chlightfader_updateLight(actor->unk54s, 1.4f, 2);
    }
    particleEmitter_spawnFromCommands(actor->position, actor->position, 1.0f, 0xC, &D_80800500_changlerbossflare);
    _subaddieaudioquick_playSound(actor, actor->position, &D_8080053C_changlerbossflare);
    actor_disableCollision(actor);
    actor_mark_delete(actor);
}

void changlerbossflare_spawnParticles(Actor *actor) {
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 distance;
    f32 angle;
    s32 emitter;
    s32 i;

    ml_getPitchYawFromVector(&actor->actorDataf[4], sp94);
    sp94[2] = 0.0f;
    sp94[0] += 90.0f;
    if (!main_getFrameCountBits(1)) {
        distance = actor_getModelRadius(actor) * 0.35f;
        emitter = func_800B53A4(4);
        particleEmitter_setAsset(emitter, 0x9E2);
        for (i = 0, angle = 0.0f; i != 4; i++, angle += 90) {
            ml_vec3f_getVecFromYaw(sp7C, actor->actorDataf[0] + angle, distance);
            ml_rotateOffsetByRotation(sp7C, sp94, sp7C[0], sp7C[1], sp7C[2]);
            ml_vec3f_sum(sp88, actor->position, sp7C);
            func_800BABB8(emitter, sp88, NULL, 1.0f, &D_80800550_changlerbossflare);
        }
    }
}

void changlerbossflare_trackTarget(Actor* actor)
{
    f32 sp34[3];
    f32 sp2C[2];
    if (actor->unk64_20 && func_800F6438(actor->unk6C_0))
    {
        character_getCoords(actor->unk6C_0, sp34);
        if (ml_vec3f_distance_sq(actor->position, sp34) < 1440000.0f)
        {
            actor->unk64_20 = 0;
        }
        else
        {
            ml_getAnglesBetween(actor->position, sp34, &sp2C);
            ml_getOffsetFromRotation(&actor->actorData[4], &sp2C, ml_vec3f_magnitude(&actor->actorData[4]));
        }
    }
}