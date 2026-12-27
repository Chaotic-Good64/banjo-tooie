#include "ch/pumproomgrill.h"

void chpumproomgrill_break(Actor* arg0);
extern s32 D_80800128_chpumproomgrill;

extern ActorData D_808000E0_chpumproomgrill;
ActorData* chpumproomgrill_getActorData()
{
    return &D_808000E0_chpumproomgrill;
}
void chpumproomgrill_init(s32 arg0) 
{
}
s32 chpumproomgrill_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
    f32 sp1C[3];

    switch (eventType)
    {
        case 0x40:
            ml_vec3f_copy(sp1C, arg0->position);
            ml_translateAngleDist(sp1C, arg0->rotation[1], -400.0f);
            _chexploder_queueAtPosition(arg0, sp1C, 0xFU);
            break;
        case 0x90:
            chpumproomgrill_break(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chpumproomgrill_break(Actor* arg0) {
    _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800128_chpumproomgrill);
    flag_setValueTrue(FLAG_162_UNK);
}

