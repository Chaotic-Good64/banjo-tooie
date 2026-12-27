#include "ch/lavaentrancebridgeswitch.h"


s32 chlavaentrancebridgeswitch_updateEvent(s32 *arg0, s32 arg1) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x38E, 0x60, 0);
        _capod_entrypoint_13(*arg0, 0, 5, 0x10);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0);
}

void chlavaentrancebridgeswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_391_PROGRESS_IoH_HFP_BRIDGE_EXTENDED);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_808000A0_chlavaentrancebridgeswitch;
ActorData* chlavaentrancebridgeswitch_getActorData()
{
    return &D_808000A0_chlavaentrancebridgeswitch;
}
