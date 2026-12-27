#include "common.h"


void chdeflect_init(s32 arg0) {
    if (ability_getValue(0x14) != 0) {
        actor_mark_delete(arg0);
    }
}

void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);

void chdeflect_update(Actor *actor) {
    _sudeflect_updateSphereCollisions(actor->position, 0.0f, actor->scale * 100.0f, 2);
}

extern ActorData D_80800090_chdeflect;
ActorData* chdeflect_getActorData()
{
    return &D_80800090_chdeflect;
}
