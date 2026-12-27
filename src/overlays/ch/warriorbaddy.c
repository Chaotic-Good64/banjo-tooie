#include "common.h"

extern ActorData D_80800128_chwarriorbaddy;
ActorData* chwarriorbaddy_getActorData()
{
    return &D_80800128_chwarriorbaddy;
}
void actor_setScale(Actor*, f32);
void actor_setCollisionScale(Actor*, f32);
typedef struct { u8 pad[0x78]; u32 hi : 26; u32 b : 1; u32 lo : 5; } BF_w78_5;

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_ch_warriorbaddy_arg0;

void chwarriorbaddy_initCoaster(Struct_ch_warriorbaddy_arg0 *arg0) {
    if (_sucoaster_init(arg0, 0) != 0) {
        actor_setScale(arg0, arg0->unk38 * 1.5f);
        actor_setCollisionScale(arg0, 0.4f);
        if (!(((BF_w78_5 *)(arg0))->b)) {
            _sucoaster_setState(arg0, 2);
        }
    }
}
