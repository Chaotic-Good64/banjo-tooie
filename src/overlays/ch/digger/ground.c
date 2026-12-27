#include "ch/digger/ground.h"

void chdiggerground_initCoaster(Actor *);

extern ActorData D_80800408_chdiggerground;
ActorData* chdiggerground_getActorData()
{
    return &D_80800408_chdiggerground;
}
void* actor_getAdditionalMem(Actor*, u32);
typedef struct { u8 pad[0x64]; u32 hi : 11; u32 b : 1; u32 lo : 20; } BF_w64_20;

void chdiggerground_update(void *arg0) {
    if (((BF_w64_20 *)(arg0))->b) {
        if (actor_getAdditionalMem(arg0, 0) == 0) {
            chdiggerground_initCoaster(arg0);
            event_sendToActor(arg0, 0x95, 0);
        }
        _sucoaster_update(arg0);
    }
}

void func_80101FDC(Actor*, u32);
void actor_setCollisionScale(Actor*, f32);

typedef struct {
    u8 pad0[0x6C];
    u32 unk6C;
} Struct_digger_ground_arg0;

void chdiggerground_init(Struct_digger_ground_arg0 *arg0) {
    if (((u32) arg0->unk6C >> 0x15) != 0) {
        func_80101FDC(arg0, 1);
        chdiggerground_initCoaster(arg0);
        ((Actor *)(arg0))->unk64_20 = 1;
    }
    actor_setCollisionScale(arg0, 0.75f);
}

s32 _sucoaster_init(Actor *, s32);
void _sucoaster_setState(Actor *, s32);

void chdiggerground_initCoaster(Actor *actor) {
    _subaddieDll_updateActorSurface(actor);
    if (_sucoaster_init(actor, 0)) {
        _sucoaster_setState(actor, rand_percentChance(0.65f) ? 3 : 2);
        if (actor->unk6C_21 == 0) {
            actor->unk6C_0 = timer_secondsToTicks(1.5f);
        }
        actor->unk64_24 = TRUE;
        actor_enableCollision(actor);
    }
}


s32 chdiggerground_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (actor_getAdditionalMem(arg0, 0) == 0) {
        return 0;
    }
    if (arg1 == 0xB6) {
        chdiggerground_spawnDust(arg0);
    }
    return _sucoaster_eventHandler(arg0, arg1, arg2);
}


void chdiggerground_drawCoaster(s32 arg0, s32 arg1) {
    if (actor_getAdditionalMem(arg0, 0) == 0) {
        func_80101870(arg0, arg1);
        return;
    }
    _sucoaster_draw(arg0, arg1);
}

extern s32 D_80800450_chdiggerground;
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);

int chdiggerground_spawnDust(Actor *actor) {
    s32 i;
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    s32 emitter;

    ml_vec3f_copy(sp6C, actor->position);
    ml_translateAngleDist(sp6C, actor->rotation[1], actor->scale * 80.0f);
    ml_vec3f_copy(sp60, sp6C);
    sp60[1] -= 10.0f;
    emitter = func_800B53A4(8);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp78, i * 45.0f, 20.0f);
        ml_vec3f_add(sp78, sp6C);
        func_800BABB8(emitter, sp78, sp60, 1.0f, &D_80800450_chdiggerground);
    }
}
