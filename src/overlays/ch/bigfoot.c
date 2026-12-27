#include "common.h"

extern ActorData D_808000C8_chbigfoot;
ActorData* chbigfoot_getActorData()
{
    return &D_808000C8_chbigfoot;
}
void chbigfoot_initCoaster(s32 arg0) {
    _sucoaster_init(arg0, 0);
}
