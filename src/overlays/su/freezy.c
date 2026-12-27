#include "common.h"

f32 rand_fBounded(f32, f32);

s32 actor_disableCollision(Actor *);
s32 actor_enableCollision(Actor *);
s32 _subaddielink_getActor(s32 *);
void _subaddielink_init(s32 *);
void actor_setAnimPaused(Actor *, s32);

int sufreezy_entrypoint_0(arg0)
    u8 *arg0;
{
    *(f32 *)(arg0 + 0x58) = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_init()
{
    sufreezy_entrypoint_0();
}

void sufreezy_resetLinkedActor(Actor *actor) {
    
    Actor *link = (Actor *)_subaddielink_getActor(actor_getAdditionalMem(actor, 1));

    actor_disableCollision(actor);
    if (link != NULL) {
        link->unk7A_2 = FALSE;
        actor_setAnimPaused(link, 0);
        actor_enableCollision(link);
        event_sendToActor(link, 4, 0);
    }
    _subaddielink_init(actor_getAdditionalMem(actor, 1));
}

extern s32 D_80800300_sufreezy;
void _subaddieaudioquick_playSound(void *, s32, s32 *);

void sufreezy_playSound(s32 arg0) {
    _subaddieaudioquick_playSound((void *) arg0, 0, &D_80800300_sufreezy);
}


extern s32 D_80800314_sufreezy;
extern s32 D_80800328_sufreezy;
Actor *func_80106790(ActorMarker *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void actor_spawnHitParticles(f32 *, f32);

void sufreezy_spawnImpact(ActorMarker *marker, s32 arg1) {
    Actor *actor = actorList_getFromMarker(marker);
    particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, arg1, &D_80800328_sufreezy);
    _subaddieaudioquick_playSound(actor, 0, &D_80800314_sufreezy);
    actor_spawnHitParticles(actor->position, actor->scale * 1.4f);
}


void sufreezy_disableCollision(s32 arg0, s32 arg1) {
    actor_disableCollision(actorList_getFromMarker(arg0));
    if (_sueggmisc_isEggActor(arg1) != 0) {
        event_sendToActorByMarker(arg1, 5, 0);
    }
}

void sufreezy_setImpactDelay(ActorMarker *arg0, s32 arg1) {
    Actor *actor = actorList_getFromMarker(arg0);
    actor->unk58 = rand_fBounded(6.0f, 10.0f);
}

s32 _glhittableDll_isHitTypeValid(s32);
s32 _glhittableDll_findHitRule(ActorMarker *, ActorMarker *);
void marker_callCollisionCallback(ActorMarker *, ActorMarker *, s32);
void actorMarker_dispatchCollision(ActorMarker *arg0, s32 arg1, s32 arg2);

void sufreezy_hitLinkedActor(ActorMarker *marker, s32 arg1) {
    Actor *actor;
    s32 pad;
    s32 hittable;
    Actor *link;

    actor = actorList_getFromMarker(marker);
    link = (Actor *)_subaddielink_getActor(actor_getAdditionalMem(actor, 1));
    actor_disableCollision(actor);
    actor_enableCollision(link);
    actor_setAnimPaused(link, 0);
    link->unk7A_2 = FALSE;
    event_sendToActor(link, 4, 0);
    hittable = _glhittableDll_findHitRule(marker, link->marker);
    if (_glhittableDll_isHitTypeValid(hittable)) {
        actorMarker_dispatchCollision(link->marker, (s32)marker, hittable);
    } else {
        marker_callCollisionCallback(link->marker, marker, 2);
    }
    _subaddielink_init(actor_getAdditionalMem(actor, 1));
}
