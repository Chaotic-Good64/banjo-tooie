#include "ch/digger/fly.h"

extern ActorData D_808000F8_chdiggerfly;
ActorData* chdiggerfly_actor133_getActorData()
{
    return &D_808000F8_chdiggerfly;
}
extern ActorData D_80800140_chdiggerfly;
ActorData* chdiggerfly_actor134_getActorData()
{
    return &D_80800140_chdiggerfly;
}
void actor_setScale(Actor*, f32);
void actor_setCollisionScale(Actor*, f32);

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_digger_fly_arg0;

void chdiggerfly_init(Struct_digger_fly_arg0 *arg0) {
    _sucoasterfly_init(arg0, 0);
    actor_setScale(arg0, arg0->unk38 * 0.75f);
    actor_setCollisionScale(arg0, 0.75f);
}
