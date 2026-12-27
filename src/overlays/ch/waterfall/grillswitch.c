#include "ch/waterfall/grillswitch.h"
#include "gameflags.h"

s32 chwaterfallgrillswitch_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 7) {
        event_sendToActorsOfType(0x11B, 7, 0);
    }
    return _chswitch_actor33F_eventHandler(actor, event, arg2);
}

void chwaterfallgrillswitch_init(Actor *arg0) {
    _chswitch_initWithAnimation(arg0, FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    _chswitch_setFlags(arg0, 0x201);
}

extern ActorData D_80800090_chwaterfallgrillswitch;
ActorData* chwaterfallgrillswitch_getActorData()
{
    return &D_80800090_chwaterfallgrillswitch;
}
