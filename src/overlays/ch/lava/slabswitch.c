#include "ch/lavaslabswitch.h"


s32 chlavaslabswitch_eventHandler(s32 *arg0, s32 arg1) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x250, 7, 0);
        _capod_entrypoint_13(*arg0, 0, 0x16, 0x10);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0);
}

void chlavaslabswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_38F_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_808000A0_chlavaslabswitch;
ActorData* chlavaslabswitch_getActorData()
{
    return &D_808000A0_chlavaslabswitch;
}
