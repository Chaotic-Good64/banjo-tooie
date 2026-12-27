#include "common.h"

void chmumboskulls_setModel(Actor *);
void actor_enableMarkerCollision(Actor *);

void chmumboskulls_update(s32 arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chmumboskulls_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmumboskulls_eventHandler(Actor *, ActorEventId, s32);

ActorData D_808000C0_chmumboskulls = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x463,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmumboskulls_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmumboskulls_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chmumboskulls_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u16 D_80800108_chmumboskulls[4] = { 0x0648, 0x08E0, 0x08E1, 0x0867 };

ActorData* chmumboskulls_getActorData()
{
    return &D_808000C0_chmumboskulls;
}
void chmumboskulls_init(s32 arg0)
{
    actor_setDrawListBit(arg0,1);
}

void chmumboskulls_update(s32 arg0) 
{
}
s32 chmumboskulls_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x95) {
        chmumboskulls_setModel(actor);
        actor_enableMarkerCollision(actor);
    } else {
        return 0;
    }
    return 1;
}

void chmumboskulls_setModel(Actor *arg0) {
    s32 idx = *(u16 *)((u8 *)arg0 + 0x76);
    idx = ((u32)idx >> 7) - 0x32;
    func_80103140(arg0, D_80800108_chmumboskulls[idx], 0);
}
