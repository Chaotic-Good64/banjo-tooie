#include "common.h"


extern ActorData D_80800070_chjiggybeam;
ActorData* chjiggybeam_getActorData()
{
    return &D_80800070_chjiggybeam;
}
void chjiggybeam_init(u8 *arg0) {
    *(f32 *)(arg0 + 0x18) = 1.0f;
}

void chjiggybeam_update(void) {
}

void chjiggybeam_draw(s32 arg0, s32 arg1) {
    f32 sp1C[3];

    coords_setTargetRotation(sp1C);
    func_80101870(arg0, arg1);
}

s32 chjiggybeam_eventHandler(s32 arg0, u32 arg1, u32 arg2) {
    return 0;
}
