#include "ch/lavatraindoorswitch.h"


s32 _chswitch_actor33F_eventHandler();

s32 chlavatraindoorswitch_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x7) {
        _glcutDll_startCutscene(0x129, 0x4D);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chlavatraindoorswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_1D0_STATION_UNLOCKED_HFPL);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_80800080_chlavatraindoorswitch;
ActorData* chlavatraindoorswitch_getActorData()
{
    return &D_80800080_chlavatraindoorswitch;
}
