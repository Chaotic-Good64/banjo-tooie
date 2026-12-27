#include "common.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chzubba_actor;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chzubba_Anim;

void chzubba_update(Actor *);
void func_80105834(Actor *);
void _sucoasterfly_draw(Actor *, GraphicsBuffers *);
void _sucoasterfly_update(Actor *);
void _sucoasterfly_free(Actor *);
void *_sucoasterfly_getConfigTable();
void chzubba_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 _sucoasterfly_eventHandler(Actor *, ActorEventId, s32);

Struct_chzubba_Anim D_808000F0_chzubba[17] = {
    { 0.0f, 0, 0 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.0f, 0, 0 },
    { 0.65f, 0x3CC, 1 },
    { 0.65f, 0x3CC, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.5f, 0x165, 2 },
    { 0.2f, 0x3CD, 1 },
    { 1.0f, 0x3CE, 2 },
    { 1.0f, 0x3CE, 132 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
    { 0.65f, 0x3CB, 1 },
};

ActorData D_80800178_chzubba = {
    /*0x0*/ 0x2AA,
    /*0x2*/ 0x213,
    /*0x4*/ 0x85F,
    /*0x6*/ 1,
    /*0x8*/ D_808000F0_chzubba,
    /*0xC*/ chzubba_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _sucoasterfly_draw,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x327,
    /*0x26*/ 0x329,
    /*0x28*/ _sucoasterfly_free,
    /*0x2C*/ _sucoasterfly_getConfigTable,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chzubba_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8032,
    /*0x3E*/ 0x401D,
    /*0x40*/ _sucoasterfly_eventHandler,
    /*0x44*/ 0x8012,
    /*0x46*/ 0x4564,
};

s32 D_808001C0_chzubba[5] = { 0x0013049B, 0x00161770, 0x000E00E6, 0x01190180, 0x00000000 };

ActorData* chzubba_getActorData()
{
    return &D_80800178_chzubba;
}
void actor_setCollisionScale(s32, f32);

void chzubba_init(s32 arg0) {
    _sucoasterfly_init(arg0, 0);
    actor_setCollisionScale(arg0, 0.65f);
}

void chzubba_update(Actor *actor) {
    s32 active;

    _sucoasterfly_update(actor);
    switch (((Struct_chzubba_actor *)actor)->unk72_10 - 1) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            active = 1;
            break;
        default:
            active = 0;
            break;
    }
    _subaddieaudioloop_updateNear(actor, actor->position, active, -1, D_808001C0_chzubba);
}
