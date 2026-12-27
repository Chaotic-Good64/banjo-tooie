#include "common.h"

extern ActorData D_808000C8_chlilterry;
ActorData* chlilterry_getActorData()
{
    return &D_808000C8_chlilterry;
}
void actor_setCollisionScale(Actor *, f32);
void chlilterry_initCoaster(Actor *arg0) {
    _sucoasterfly_init(arg0, 0);
    actor_setCollisionScale(arg0, 0.5f);
}
