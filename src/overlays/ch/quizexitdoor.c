#include "common.h"

f32 ml_map_f(f32, f32, f32, f32, f32);
void func_80103110(Actor *, u32);

void chquizexitdoor_update(Actor *this) {
    switch (this->unk70_10) {
        case 1:
            func_80103110(this, 0);
            break;
        case 2:
            if (timer_reachedZero_dupe(&this->unk58)) {
                flag_setValueTrue(0x440);
                actor_mark_delete(this);
            }
            this->alpha = ml_map_f(this->unk58, 2.0f, 0.0f, 255.0f, 0.0f);
            break;
    }
}

void chquizexitdoor_free(s32 arg0) 
{
}
typedef struct {
    u8 pad0[0x58];
    f32 unk58;
} Struct_ch_quizexitdoor_arg0;

s32 chquizexitdoor_eventHandler(Struct_ch_quizexitdoor_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        arg0->unk58 = 2.0f;
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 1);
        return 1;
    }
    return 0;
}

extern ActorData D_80800190_chquizexitdoor;
ActorData* chquizexitdoor_getActorData()
{
    return &D_80800190_chquizexitdoor;
}
