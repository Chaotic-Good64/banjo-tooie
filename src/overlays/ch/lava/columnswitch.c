#include "ch/lavacolumnswitch.h"


s32 _chswitch_actor33F_eventHandler();

s32 chlavacolumnswitch_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x7) {
        _glcutDll_startCutscene(0x127, 0x4E);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chlavacolumnswitch_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_390_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_80800080_chlavacolumnswitch;
ActorData* chlavacolumnswitch_getActorData()
{
    return &D_80800080_chlavacolumnswitch;
}
