#include "common.h"
#include "gameflags.h"

s32 event_sendToActorsOfType(s32, s32, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);

void _chswitch_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *_chswitch_getInitCallbacks();
void chperspexboxswitch_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chperspexboxswitch_eventHandler(Actor *actor, s32 event, s32 arg2);

ActorData D_808000D0_chperspexboxswitch = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x4C1,
    /*0x4*/ 0x7B8,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ _chswitch_getInitCallbacks,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chperspexboxswitch_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chperspexboxswitch_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chperspexboxswitch_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 7) {
        event_sendToActorsOfType(0x4C0, 7, 0);
        _capod_entrypoint_13(actor->marker, NULL, 0xE, 0x10);
        return _chswitch_actor33F_eventHandler(actor, event, arg2);
    }
    return _chswitch_actor33F_eventHandler(actor, event, arg2);
}

void _chswitch_setFlags(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);

void chperspexboxswitch_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_43A_UNK);
    _chswitch_setFlags(arg0, 0x201);
    _chswitch_entrypoint_9(arg0);
    actor_updateGroundShadow(arg0);
}

ActorData* chperspexboxswitch_getActorData()
{
    return &D_808000D0_chperspexboxswitch;
}
