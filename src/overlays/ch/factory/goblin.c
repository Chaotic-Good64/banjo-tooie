#include "common.h"

extern ActorData D_80800298_chfactorygoblin;

void actor_setCollisionScale(Actor *, f32);

ActorData* chfactorygoblin_getActorData()
{
    return &D_80800298_chfactorygoblin;
}
void chfactorygoblin_spawnParticles();

void chfactorygoblin_init(Actor *arg0) {
    _sucoaster_init(arg0, 0);
    actor_setCollisionScale(arg0, 0.75f);
}


void chfactorygoblin_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xB6) {
        chfactorygoblin_spawnParticles();
    }
    _sucoaster_eventHandler(arg0, arg1, arg2);
}

extern s32 D_808002E0_chfactorygoblin[];

s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void ml_translateAngleDist(f32[3], f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);

void chfactorygoblin_spawnParticles(Actor *actor) {
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    s32 emitter;
    s32 count;
    s32 i;

    count = rand_iBounded(6, 8);
    ml_vec3f_copy(sp84, actor->position);
    ml_translateAngleDist(sp84, actor->rotation[1], actor->scale * 200.0f);
    ml_vec3f_copy(sp78, sp84);
    sp78[1] -= 5.0f;
    emitter = func_800B53A4(count);
    for (i = 0; i < count; i++) {
        ml_vec3f_getVecFromYaw(sp6C, i * (360.0f / count), 20.0f);
        ml_vec3f_add(sp6C, sp84);
        func_800BABB8(emitter, sp6C, sp78, actor->scale * 0.5f, D_808002E0_chfactorygoblin);
    }
}
