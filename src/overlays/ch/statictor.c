#include "common.h"

void func_80101870(Actor *, GraphicsBuffers *);
void *refPoints_getBuffer(void);
void refPoints_getPosition(void *, s32, f32 *);
void *_suflamefx_draw(void *, f32 *);

typedef struct {
    u8 pad0[0x5F];
    u8 unk5F;
} Struct_ch_statictor_arg0;

void chstatictorch_update(s32 arg0);
void func_80105834(Actor *);
void chstatictorch_draw(Actor *actor, GraphicsBuffers *buffers);
void chstatictorch_free(Struct_ch_statictor_arg0 *arg0);
void chstatictorch_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstatictorch_eventHandler(Actor *, ActorEventId, s32);

u32 D_80800230_chstatictorch[6] = { 0x00130483, 0x00162710, 0x000E0133, 0x01700180, 0x000101F4, 0x05DC0000 };

ActorData D_80800248_chstatictorch = {
    /*0x0*/ 0x20E,
    /*0x2*/ 0x2AE,
    /*0x4*/ 0x674,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstatictorch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chstatictorch_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x23,
    /*0x28*/ chstatictorch_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstatictorch_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chstatictorch_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chstatictorch_draw(Actor *actor, GraphicsBuffers *buffers) {
    void *memory;
    func_80101870(actor, buffers);
    if (actor->unk7C_12 == 0) {
        return;
    }
    refPoints_getPosition(refPoints_getBuffer(), 5, actor->actorDataf);
    actor->actorDataf[1] += 10.0f;
    memory = actor_getAdditionalMem(actor, 1);
    if (memory != NULL) {
        _suflamefx_draw(actor_getAdditionalMem(actor, 1), (f32 *)buffers);
    }
}

void activePlayer_pushOutOfCylinder(s32, f32, f32, f32);

void chstatictorch_updateSound(Actor *);

void chstatictorch_update(s32 arg0) {
    activePlayer_pushOutOfCylinder(arg0 + 4, 40.0f, 0.0f, 1.0f);
    _suflamefx_update(actor_getAdditionalMem(arg0, 1), arg0 + 0x18);
    chstatictorch_updateSound(arg0);
}

void chstatictorch_init(s32 arg0) 
{
}

void chstatictorch_free(Struct_ch_statictor_arg0 *arg0) {
    u8 temp_a0;

    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suflamefx_freeMemory(arg0, 1);
    }
    temp_a0 = arg0->unk5F;
    if (temp_a0 != 0) {
        sfxsource_freeSfxsourceByIndex(temp_a0);
        arg0->unk5F = 0U;
    }
}

s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void chstatictorch_updateSound(Actor *actor) {
    _subaddieaudioloop_update(actor, actor->unk7C_12 ? actor->actorDataf : actor->position, 1, D_80800230_chstatictorch);
}

void _suflamefx_initMemory(Actor *, u32, u32, u32);
void _suflamefx_configure(void *, void *, u32, u32, f32, s32, f32);

s32 chstatictorch_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    void *memory;

    switch (event) {
    case 0x95:
        _suflamefx_initMemory(actor, 1, 0xF, 0x9EB);
        memory = actor_getAdditionalMem(actor, 1);
        _suflamefx_configure(memory, actor->position, 0x3ECCCCCD, 0x3F000000, 11.0f, 3, 0.95f);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chstatictorch_getActorData()
{
    return &D_80800248_chstatictorch;
}
