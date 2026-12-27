#include "common.h"

void _sucoaster_update(Actor *);
void _chbadshad_updateStateShadow(Actor *, f32 *, s32, f32, u16 *);
void chfairgroundworker_spawnParticles(Actor *);
s32 func_800B53A4(s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, u16 *);
extern u16 D_80800430_chfairgroundworker[31];

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_fair_groundworker_arg0;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfairgroundworker_Anim;

void chfairgroundworker_update(Actor *actor);
void func_80105834(Actor *);
void _sucoaster_draw(Actor *, GraphicsBuffers *);
void _sucoaster_free(Actor *);
void *_sucoasterhit_getActorData();
void chfairgroundworker_init(Struct_fair_groundworker_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void chfairgroundworker_eventHandler(s32 arg0, s32 arg1, s32 arg2);

Struct_chfairgroundworker_Anim D_80800270_chfairgroundworker[19] = {
    { 0.0f, 0, 0 },
    { 10.6f, 0xF9, 1 },
    { 10.6f, 0xF9, 1 },
    { 1.33f, 0xDE, 1 },
    { 0.7f, 0xF8, 1 },
    { 1.33f, 0xDE, 1 },
    { 1.33f, 0xDE, 1 },
    { 1.36f, 0xDF, 2 },
    { 0.7f, 0xF8, 1 },
    { 1.67f, 0x428, 2 },
    { 0.7f, 0xF8, 1 },
    { 1.16f, 0x427, 2 },
    { 1.68f, 0xF7, 2 },
    { 1.68f, 0xF7, 132 },
    { 10.6f, 0xF9, 1 },
    { 1.33f, 0xDE, 32 },
    { 0.0f, 0, 0 },
    { 10.6f, 0xF9, 1 },
    { 0.7f, 0xF8, 1 },
};

ActorData D_80800308_chfairgroundworker = {
    /*0x0*/ 0x190,
    /*0x2*/ 0x327,
    /*0x4*/ 0x6B1,
    /*0x6*/ 1,
    /*0x8*/ D_80800270_chfairgroundworker,
    /*0xC*/ chfairgroundworker_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoaster_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfairgroundworker_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x501D,
    /*0x40*/ chfairgroundworker_eventHandler,
    /*0x44*/ 0x8012,
    /*0x46*/ 0x4550,
};

ActorData D_80800350_chfairgroundworker = {
    /*0x0*/ 0x190,
    /*0x2*/ 0x328,
    /*0x4*/ 0x6B3,
    /*0x6*/ 1,
    /*0x8*/ D_80800270_chfairgroundworker,
    /*0xC*/ chfairgroundworker_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoaster_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfairgroundworker_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x501D,
    /*0x40*/ chfairgroundworker_eventHandler,
    /*0x44*/ 0x8012,
    /*0x46*/ 0x4550,
};

ActorData D_80800398_chfairgroundworker = {
    /*0x0*/ 0x190,
    /*0x2*/ 0x329,
    /*0x4*/ 0x6B2,
    /*0x6*/ 1,
    /*0x8*/ D_80800270_chfairgroundworker,
    /*0xC*/ chfairgroundworker_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoaster_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfairgroundworker_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x501D,
    /*0x40*/ chfairgroundworker_eventHandler,
    /*0x44*/ 0x8012,
    /*0x46*/ 0x4550,
};

ActorData D_808003E0_chfairgroundworker = {
    /*0x0*/ 0x190,
    /*0x2*/ 0x32A,
    /*0x4*/ 0x6B4,
    /*0x6*/ 1,
    /*0x8*/ D_80800270_chfairgroundworker,
    /*0xC*/ chfairgroundworker_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoaster_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4305,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoaster_free,
    /*0x2C*/ _sucoasterhit_getActorData,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfairgroundworker_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8432,
    /*0x3E*/ 0x501D,
    /*0x40*/ chfairgroundworker_eventHandler,
    /*0x44*/ 0x8012,
    /*0x46*/ 0x4550,
};

u16 D_80800428_chfairgroundworker[4] = { 0x000C, 0x000D, 0xFFFF, 0x0000 };

u16 D_80800430_chfairgroundworker[31] = {
    0x001D, 0x09DD, 0x002B, 0x0099, 0x00CC, 0x0022, 0x004C, 0x0066,
    0x0100, 0x0133, 0x0015, 0x0000, 0x0066, 0x0027, 0xFF9C, 0xFF9C,
    0x0064, 0x0064, 0x0019, 0x0000, 0x0007, 0x0032, 0x0000, 0x002D,
    0x0096, 0x00FA, 0x0020, 0xDEA7, 0x71C0, 0x011A, 0x0000,
};

ActorData* chfairgroundworker_actor327_getActorData()
{
    return &D_80800308_chfairgroundworker;
}
ActorData* chfairgroundworker_actor328_getActorData()
{
    return &D_80800350_chfairgroundworker;
}
ActorData* chfairgroundworker_actor329_getActorData()
{
    return &D_80800398_chfairgroundworker;
}
ActorData* chfairgroundworker_actor32A_getActorData()
{
    return &D_808003E0_chfairgroundworker;
}
void actor_setScale(Actor*, f32);
void actor_setCollisionScale(Actor*, f32);

void chfairgroundworker_init(Struct_fair_groundworker_arg0 *arg0) {
    _sucoaster_init(arg0, 0);
    actor_setScale(arg0, arg0->unk38 * 0.85f);
    actor_setCollisionScale(arg0, 0.7f);
    ((Actor *)(arg0))->unk94_16 = 1;
}

void chfairgroundworker_update(Actor *actor) {
    _sucoaster_update(actor);
    if (actor->unk7C_12) {
        _chbadshad_updateStateShadow(actor, actor->position, 3, actor->scale * 1.5294117f, &D_80800428_chfairgroundworker);
    }
}

void chfairgroundworker_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xB6) {
        chfairgroundworker_spawnParticles((Actor *)arg0);
    }
    _sucoaster_eventHandler(arg0, arg1, arg2);
}

void chfairgroundworker_spawnParticles(Actor *actor) {
    s32 emitter;
    f32 position[3];
    f32 origin[3];
    s32 i;
    ml_vec3f_copy(origin, actor->position);
    ml_translateAngleDist(origin, actor->rotation[1], actor->scale * 300.0f);
    emitter = func_800B53A4(5);
    for (i = 0; i < 5; i++) {
        ml_vec3f_getVecFromYaw(position, i * 72.0f, 5.0f);
        ml_vec3f_add(position, origin);
        func_800BABB8(emitter, position, origin, 1.0f, &D_80800430_chfairgroundworker);
    }
}
