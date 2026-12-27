#include "common.h"

extern ActorData D_808000F8_chlagoonpirate;
ActorData* chlagoonpirate_getActorData()
{
    return &D_808000F8_chlagoonpirate;
}
void actor_setScale(Actor*, f32);
void actor_setCollisionScale(Actor*, f32);

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_lagoon_pirate_arg0;

void chlagoonpirate_initCoaster(Struct_lagoon_pirate_arg0 *arg0) {
    _sucoaster_init(arg0, 0);
    actor_setScale(arg0, arg0->unk38 * 1.5f);
    actor_setCollisionScale(arg0, 0.8f);
}
