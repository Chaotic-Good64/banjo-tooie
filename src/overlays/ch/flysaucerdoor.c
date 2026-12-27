#include "ch/flysaucerdoor.h"

s32 flag_getAndSetValue(GameFlag, s32);
void _glcutDll_startCutscene(s32, s32);
void _glcutDll_finishMapTransition(void);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 event_sendToActorsOfType(s32, ActorEventId, s32);

typedef struct { u8 pad0[0x48]; f32 unk48; } Struct_chflysaucerdoor_actor;

void _chdoor_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chflysaucerdoor_actor30C_init(Struct_chflysaucerdoor_actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void _chswitch_updateTimedState(Actor *);
void *_chswitch_getContactCallbacks();
void chflysaucerdoor_actor30D_init(s32 arg0);
s32 chflysaucerdoor_actor30D_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800160_chflysaucerdoor = {
    /*0x0*/ 0x2D1,
    /*0x2*/ 0x30C,
    /*0x4*/ 0x76A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0xB3,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0xC04,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chflysaucerdoor_actor30C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808001A8_chflysaucerdoor = {
    /*0x0*/ 0x2D2,
    /*0x2*/ 0x30D,
    /*0x4*/ 0x685,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A298,
    /*0xC*/ _chswitch_updateTimedState,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ _chswitch_getContactCallbacks,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chflysaucerdoor_actor30D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chflysaucerdoor_actor30D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chflysaucerdoor_actor30C_getActorData()
{
    return &D_80800160_chflysaucerdoor;
}
ActorData* chflysaucerdoor_actor30D_getActorData()
{
    return &D_808001A8_chflysaucerdoor;
}
void _chdoormake_openToOffset(Struct_chflysaucerdoor_actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Struct_chflysaucerdoor_actor *, f32);
void _chdoormake_setPreset(Struct_chflysaucerdoor_actor *, s32);
void chflysaucerdoor_actor30C_init(Struct_chflysaucerdoor_actor *arg0) {
    _chdoormake_openToOffset(arg0, arg0->unk48, 90.0f, 300.0f, 0x45, 8);
    _chdoormake_setMotionSpeed(arg0, 3.5f);
    _chdoormake_setPreset(arg0, 0x10);
}

s32 chflysaucerdoor_actor30D_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    switch (event) {
    case 7:
        if (!flag_getAndSetValue(0xB3, 1)) {
            _glcutDll_startCutscene(0xD6, 0x25);
            _capod_entrypoint_13(actor->marker, NULL, 3, 0x830);
            _subaddieDll_entrypoint_4(actor, 1);
        }
        return event_sendToActorsOfType(0x30C, event, arg2);
    case 0xB:
        _glcutDll_finishMapTransition();
        if (flag_getValue(0x91)) {
            _glcutDll_startCutscene(0xCA, 0x16);
            return 3;
        }
        _capod_entrypoint_14();
        return 4;
    default:
        return 0;
    }
}

void chflysaucerdoor_actor30D_init(s32 arg0)
{
    _chswitch_initStateFromFlag(arg0,FLAG0_008_UNK);
}

