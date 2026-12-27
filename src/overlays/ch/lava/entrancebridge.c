#include "common.h"
#include "gameflags.h"

void chlavaentrancebridge_update(Actor *actor);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chlavaentrancebridge_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavaentrancebridge_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);

u32 D_80800220_chlavaentrancebridge[2] = { 0x001304AD, 0x00020000 };
s32 D_80800228_chlavaentrancebridge[2] = { 0x001304CC, 0x00020000 };

ActorData D_80800230_chlavaentrancebridge = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x38E,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavaentrancebridge_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavaentrancebridge_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chlavaentrancebridge_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlavaentrancebridge_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x58) = -2750.0f;
}

s32 flag_getValue(s32);
void func_80101FDC(Actor *, u32);

s32 chlavaentrancebridge_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            if (flag_getValue(FLAG_391_PROGRESS_IoH_HFP_BRIDGE_EXTENDED) != 0) {
                func_80101FDC(arg0, 4);
            }
            break;
        case 0x60:
            func_80101FDC(arg0, 2);
            break;
        default:
            return 0;
    }
    return 1;
}

#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

s32 _idworld_getWorldObject(s32);
void func_800EDCEC(s32, f32);
void func_80101FDC(Actor *, u32);
s32 camShake_play(s32, f32, f32);
void rumble_playEven(s32, f32, f32);
f32 time_getDelta(void);

void chlavaentrancebridge_update(Actor *actor) {
    s32 sp34;
    s32 sp30;
    f32 height;

    sp34 = _idworld_getWorldObject(0x190);
    sp30 = _idworld_getWorldObject(0x191);
    height = -2750.0f;
    switch (actor->unk70_10) {
        case 2:
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800220_chlavaentrancebridge);
            actor->unk58 += 450.0f * time_getDelta();
            if (actor->unk58 >= 0.0f) {
                actor->unk58 = 0.0f;
                func_80101FDC(actor, 4);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800228_chlavaentrancebridge);
                camShake_play(0, 20.0f, 0.85f);
                rumble_playEven(0, 1.0f, 0.4f);
            }
            height = actor->unk58;
            break;
        case 4:
            height = 0.0f;
            break;
    }
    if (sp34 != 0) {
        func_800EDCEC(sp34, height);
    }
    if (sp30 != 0) {
        func_800EDCEC(sp30, (height >= -1350.0f) ? height : -1350.0f);
    }
}

ActorData* chlavaentrancebridge_getActorData()
{
    return &D_80800230_chlavaentrancebridge;
}
