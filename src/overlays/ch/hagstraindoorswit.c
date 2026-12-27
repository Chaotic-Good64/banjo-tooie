#include "ch/hagstraindoorswit.h"

s32 _chswitch_actor33F_eventHandler();
s32 chhagstraindoorswitch_updateEvent(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x38C, 7, 0);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chhagstraindoorswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_403_STATION_UNLOCKED_IoH);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_80800080_chhagstraindoorswitch;
ActorData* chhagstraindoorswitch_getActorData()
{
    return &D_80800080_chhagstraindoorswitch;
}
