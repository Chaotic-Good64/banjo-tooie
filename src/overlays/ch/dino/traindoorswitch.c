#include "common.h"
#include "gameflags.h"


s32 _chswitch_actor33F_eventHandler();

s32 chdinotraindoorswitch_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x7) {
        _glcutDll_startCutscene(0x114, 0x3C);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chdinotraindoor_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_164_STATION_UNLOCKED_TDL);
    _chswitch_entrypoint_9(arg0);
    actor_updateGroundShadow(arg0);
}

extern ActorData D_80800080_chdinotraindoorswitch;
ActorData* chdinotraindoorswitch_getActorData()
{
    return &D_80800080_chdinotraindoorswitch;
}
